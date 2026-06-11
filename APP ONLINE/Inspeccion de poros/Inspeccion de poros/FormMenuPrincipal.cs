using System;
using System.Collections.Generic;
using System.Drawing;
using System.Linq;
using System.Windows.Forms;
using System.Runtime.InteropServices;
using S7.Net;
using System.Threading;
using AT.cx.NET;
using EXEN;
using static EXEN.EXEN_Procesamiento;
using System.IO;
using System.Threading.Tasks;

namespace Inspeccion_de_poros
{
    public partial class FormMenuPrincipal : Form
    {
        //Constructor
        public FormMenuPrincipal()
        {
            InitializeComponent();
            //Estas lineas eliminan los parpadeos del formulario o controles en la interfaz grafica (Pero no en un 100%)
            this.SetStyle(ControlStyles.ResizeRedraw, true);
            this.DoubleBuffered = true;

            // tarea para conectarse a PLC
            Tk_ComprobarCoxPLC = new Task(() => ConsultarPLC());
            // tarea para monitorear bit de vida PLC
            Tk_BitVidaPLC = new Task(Tk_BitVidaPLC_action);
            Tk_BitVidaPLC.Start();

            // Variables globales de perfilometros
            EXEN_Conexion.PerfilometrosConectados = new Device[5];
            EXEN_Adquisicion.CapINS1 = new Emgu.CV.Mat[6];
            EXEN_Adquisicion.CapINS2 = new Emgu.CV.Mat[6];
            EXEN_Adquisicion.semafCapINS1 = new SemaphoreSlim(1);
            EXEN_Adquisicion.semafCapINS2 = new SemaphoreSlim(1);

            //inicialización de los avisos
            InitAvisos();
            semafAlarmasApp = new SemaphoreSlim(1);

            // Inicio de hilos para ciclos estaciones 
            Thread hiloCicloINS1 = new Thread(() => Ciclo_INS1(EXEN_Conexion.PerfilometrosConectados, EXEN_Adquisicion.semafCapINS1));
            Thread hiloCicloINS2 = new Thread(() => Ciclo_INS2(EXEN_Conexion.PerfilometrosConectados, EXEN_Adquisicion.semafCapINS2));
            hiloCicloINS1.Start();
            hiloCicloINS2.Start();

            // Conexión con la BBDD
            db.AbrirConexion();
            new Task(() =>
            {
                while (Application.OpenForms.Count == 0) { }
                db.LeerEstadoMaquina();
                ActualizarParametrosDesdeBBDD();
            }).Start();

            // Mensaje de APP Iniciada
            aux.AnadirAlarma("APLICACIÓN INICIADA. Pulsar Reset para borrar mensajes.");

        }
        [DllImport("user32.DLL", EntryPoint = "ReleaseCapture")]
        private extern static void ReleaseCapture();
        [DllImport("user32.DLL", EntryPoint = "SendMessage")]
        private extern static void SendMessage(System.IntPtr hWnd, int wMsg, int wParam, int lParam);

        // para caducidad de sesión
        System.Diagnostics.Stopwatch swSesion = new System.Diagnostics.Stopwatch();
        public static int TiempoInicioSesion_milisegundos = 10 * 60 * 1000;
        public static bool login = false;
        public static string usuario = "";

        // tabla de resultados
        public static TableLayoutPanel tablaResultados;
        public static int NumResultadosEnTabla;

        // Texto Alarma
        ushort[] AlarmasVisualizadas;
        ushort[] WarningsVisualizados;
        string[] TextoAlarmas = new string[0];
        string[] TextoWarnings = new string[0];
        public static string[] TextoAlarmasApp = new string[0];
        public static SemaphoreSlim semafAlarmasApp;
        Size tbAlarmasSizeOrig;
        Point tbAlarmasLocationOrig;
        Control tbAlarmasParentOrig;
        void InitAvisos()
        {
            // Leemos el archivo de Alarmas
            using (StreamReader sr = new StreamReader(aux.pathRecursos + "\\Alarmas.exn"))
            {
                string linea;

                while ((linea = sr.ReadLine()) != null)
                    TextoAlarmas = TextoAlarmas.Append(linea).ToArray();
            }
            // Leemos el archivo de Warnings
            using (StreamReader sr = new StreamReader(aux.pathRecursos + "\\Warnings.exn"))
            {
                string linea;

                while ((linea = sr.ReadLine()) != null)
                    TextoWarnings = TextoWarnings.Append(linea).ToArray();
            }

            HMIAlarmas.Alarma = new ushort[TextoAlarmas.Length / 16 + 1];
            AlarmasVisualizadas = new ushort[TextoAlarmas.Length / 16 + 1];
            HMIAlarmas.Warnings = new ushort[TextoWarnings.Length / 16 + 1];
            WarningsVisualizados = new ushort[TextoWarnings.Length / 16 + 1];
            tbAlarmasSizeOrig = tbAlarmas.Size;
            tbAlarmasLocationOrig = tbAlarmas.Location;
            tbAlarmasParentOrig = tbAlarmas.Parent;
        }


        // Conexión PLC
        public static Plc PLC_Poros = new Plc(CpuType.S71200, "192.168.250.1", 0, 1);
        public PCPLC entradasPLC = new PCPLC();
        public PLCPC salidasPLC = new PLCPC();
        public ConPLC con = new ConPLC();
        public static bool PLC_responde = true;
        Task Tk_ComprobarCoxPLC, Tk_BitVidaPLC;
        Action Tk_BitVidaPLC_action = new Action(() =>
        {
            // Mantenemos el hilo hasta que se abra el formulario
            while (Application.OpenForms.Count == 0) { }

            System.Diagnostics.Stopwatch sw = System.Diagnostics.Stopwatch.StartNew();
            bool EstadoAnterior = Estados.BitVidaPLCPC;
            while(Application.OpenForms.Count > 0)
            {
                if(Estados.BitVidaPLCPC != EstadoAnterior)
                {
                    EstadoAnterior = Estados.BitVidaPLCPC;
                    sw.Restart();
                    PLC_responde = true;
                }
                
                if (sw.ElapsedMilliseconds > 6000)
                {
                    if (PLC_responde)
                    {
                        PLC_responde = false;

                        (Application.OpenForms["FormMenuPrincipal"] as FormMenuPrincipal).con.lDatosHMI();
                        (Application.OpenForms["FormMenuPrincipal"] as FormMenuPrincipal).con.eDatosHMI();
                    }

                    aux.AnadirAlarma("SE PERDIÓ LA COMUNICACIÓN CON EL PLC");
                }
            }
        });

        // Conexión BBDD
        public BBDD db = new BBDD();

        //RESIZE METODO PARA REDIMENCIONAR/CAMBIAR TAMAÑO A FORMULARIO EN TIEMPO DE EJECUCION ----------------------------------------------------------
        private int tolerance = 12;
        private const int WM_NCHITTEST = 132;
        private const int HTBOTTOMRIGHT = 17;
        private Rectangle sizeGripRectangle;
        public string formabierto = "FormMenuPrincipal";

        protected override void WndProc(ref Message m)
        {
            switch (m.Msg)
            {
                case WM_NCHITTEST:
                    base.WndProc(ref m);
                    var hitPoint = this.PointToClient(new Point(m.LParam.ToInt32() & 0xffff, m.LParam.ToInt32() >> 16));
                    if (sizeGripRectangle.Contains(hitPoint))
                        m.Result = new IntPtr(HTBOTTOMRIGHT);
                    break;
                default:
                    base.WndProc(ref m);
                    break;
            }
        }
        //----------------DIBUJAR RECTANGULO / EXCLUIR ESQUINA PANEL 
        protected override void OnSizeChanged(EventArgs e)
        {
            base.OnSizeChanged(e);
            var region = new Region(new Rectangle(0, 0, this.ClientRectangle.Width, this.ClientRectangle.Height));

            sizeGripRectangle = new Rectangle(this.ClientRectangle.Width - tolerance, this.ClientRectangle.Height - tolerance, tolerance, tolerance);

            region.Exclude(sizeGripRectangle);
            this.panelContenedor.Region = region;
            this.Invalidate();
        }
        //----------------COLOR Y GRIP DE RECTANGULO INFERIOR
        protected override void OnPaint(PaintEventArgs e)
        {
            SolidBrush blueBrush = new SolidBrush(Color.FromArgb(244, 244, 244));
            e.Graphics.FillRectangle(blueBrush, sizeGripRectangle);

            base.OnPaint(e);
            ControlPaint.DrawSizeGrip(e.Graphics, Color.Transparent, sizeGripRectangle);
        }
        private void btnCerrar_Click(object sender, EventArgs e)
        {
            db.cox.Close();

            Application.Exit();
        }
        //Capturar posicion y tamaño antes de maximizar para restaurar
        int lx, ly;
        int sw, sh;
        private void btnMaximizar_Click(object sender, EventArgs e)
        {
            lx = this.Location.X;
            ly = this.Location.Y;
            sw = this.Size.Width;

            sh = this.Size.Height;
            btnMaximizar.Visible = false;
            btnRestaurar.Visible = true;
            this.Size = Screen.PrimaryScreen.WorkingArea.Size;
            this.Location = Screen.PrimaryScreen.WorkingArea.Location;
        }
        private void btnRestaurar_Click(object sender, EventArgs e)
        {
            btnMaximizar.Visible = true;
            btnRestaurar.Visible = false;
            this.Size = new Size(sw, sh);
            this.Location = new Point(lx, ly);
        }
        private void btnMinimizar_Click(object sender, EventArgs e)
        {
            this.WindowState = FormWindowState.Minimized;
        }

        private void bHome_Click(object sender, EventArgs e)
        {
            if(formabierto != "FormMenuPrincipal")
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(12, 61, 92);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                formabierto = "FormMenuPrincipal";
            }
        }

        private void bZona1_Click(object sender, EventArgs e)
        {
            if (formabierto != "Inspeccion1")
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(12, 61, 92);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario<Inspeccion1>();
            }
        }

        private void bZona2_Click(object sender, EventArgs e)
        {
            if (formabierto != "Inspeccion2")
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(12, 61, 92);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario<Inspeccion2>();
            }
        }

        private void bHistorico_Click(object sender, EventArgs e)
        {
            if (formabierto != "Historico")
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(12, 61, 92);
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario<Historico>();
            }
        }

        private void bRobot_Click(object sender, EventArgs e)
        {
            if (formabierto != "Robot")
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bRobot.BackColor = Color.FromArgb(12, 61, 92);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario<Robot>();
            }
        }

        private void panelBarraTitulo_MouseMove(object sender, MouseEventArgs e)
        {
            if(btnMaximizar.Visible == true)
            {
                ReleaseCapture();
                SendMessage(this.Handle, 0x112, 0xf012, 0);
            }
        }

        public void cerrarForm()
        {
            switch (formabierto)
            {
                case "FormMenuPrincipal":
                    //panelformularios.Controls.OfType<Inspeccion1>().FirstOrDefault().Close();
                    break;
                case "Inspeccion1":
                    panelformularios.Controls.OfType<Inspeccion1>().FirstOrDefault().Close();
                    break;
                case "Inspeccion2":
                    panelformularios.Controls.OfType<Inspeccion2>().FirstOrDefault().Close();
                    break;
                case "Entrada":
                    panelformularios.Controls.OfType<Entrada>().FirstOrDefault().Close();
                    break;
                case "Historico":
                    panelformularios.Controls.OfType<Historico>().FirstOrDefault().Close();
                    break;
                case "Robot":
                    panelformularios.Controls.OfType<Robot>().FirstOrDefault().Close();
                    break;
                case "ResolProblemas":
                    panelformularios.Controls.OfType<ResolProblemas>().FirstOrDefault().Close();
                    break;
                case "AjusteP1":
                    panelformularios.Controls.OfType<AjusteP1>().FirstOrDefault().Close();
                    break;
                case "AjusteP2":
                    panelformularios.Controls.OfType<AjusteP2>().FirstOrDefault().Close();
                    break;
                case "AjusteP3":
                    panelformularios.Controls.OfType<AjusteP3>().FirstOrDefault().Close();
                    break;
                case "AjusteP4":
                    panelformularios.Controls.OfType<AjusteP4>().FirstOrDefault().Close();
                    break;
                case "AjusteP5":
                    panelformularios.Controls.OfType<AjusteP5>().FirstOrDefault().Close();
                    break;
                case "Configuracion":
                    panelformularios.Controls.OfType<Configuracion>().FirstOrDefault().Close();
                    break;
                case "Configuracion2":
                    panelformularios.Controls.OfType<Configuracion2>().FirstOrDefault().Close();
                    break;
                case "Home":
                    break;
                default:
                    break;
            }
        }

        private void ConsultarPLC()
        {
            Invoke((Action)(() => ConsultaPLC.Stop() ));
            
            try
            {
                if (PLC_Poros.IsConnected == false)
                {
                    PLC_Poros.Open();
                }
                else
                {
                    byte[] PC_PLC = { 0, 0 };
                    var datInterPLC = new byte[216];
                    datInterPLC = PLC_Poros.ReadBytes(DataType.DataBlock, 151, 0, 70);
                    con.lecturaPLCE1(datInterPLC);
                    con.lecturaPLCE2(datInterPLC);
                    con.lDatosHMI();
                    Estados.BitVidaPCPLC = !Estados.BitVidaPCPLC;
                    con.eDatosHMI();

                    if (!PLC_responde)
                        throw new Exception();

                    Invoke((Action)(() =>
                    {
                        iEstCom.BackColor = Color.GreenYellow;
                        iEstCom.ForeColor = Color.Black;
                        iEstCom.Text = "PLC conectado";
                        ConsultaPLC.Interval = 100;
                    }));
                }
            }
            catch
            {
                Invoke((Action)(() =>
                {
                    iEstCom.BackColor = Color.Tomato;
                    iEstCom.ForeColor = Color.White;
                    iEstCom.Text = "PLC no conectado";
                    ConsultaPLC.Interval = 1000;
                }));
            }

            try
            {
                if (ConsultaPLC.Container != null)
                    Invoke((Action)(() => ConsultaPLC.Start()));
            }
            catch { }
        }

        private void ConsultaPLC_Tick(object sender, EventArgs e)
        {
            if (PLC_Poros != null && (Tk_ComprobarCoxPLC.Status == TaskStatus.RanToCompletion ||
                    Tk_ComprobarCoxPLC.Status == TaskStatus.Canceled || Tk_ComprobarCoxPLC.Status == TaskStatus.Faulted ||
                    Tk_ComprobarCoxPLC.Status == TaskStatus.Created))
            {
                if (Tk_ComprobarCoxPLC.Status != TaskStatus.Created)
                    Tk_ComprobarCoxPLC = new Task(() => ConsultarPLC());
                Tk_ComprobarCoxPLC.Start();
            }
            
        }

        private void bAuto_Click(object sender, EventArgs e)
        {
            if (PLC_responde)
            {
                con.lDatosHMI();
                Estados.MANAUTO = !Estados.MANAUTO;
                con.eDatosHMI();
            }
        }

        private void bReset_MouseDown(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            Estados.Reset = true;
            tbAlarmas.Lines = new string[0];
            AlarmasVisualizadas = new ushort[AlarmasVisualizadas.Length];
            WarningsVisualizados = new ushort[WarningsVisualizados.Length];
            con.eDatosHMI();
        }

        private void bReset_MouseUp(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            Estados.Reset = false;
            con.eDatosHMI();
        }

        private void bPuestaServicio_MouseDown(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            if (!Estados.Confirmacion_PS) Estados.PuestaServicio = true;
            else Estados.Paro = true;
            con.eDatosHMI();
        }

        private void bPuestaServicio_MouseUp(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            Estados.PuestaServicio = false;
            Estados.Paro = false;
            con.eDatosHMI();
            con.lDatosHMI();
            if(Estados.Confirmacion_PS)
            {
                bPuestaServicio.ForeColor = Color.Black;
                bPuestaServicio.BackColor = Color.GreenYellow;
                bPuestaServicio.Text = "EN SERVICIO";
            }
            else
            {
                bPuestaServicio.ForeColor = Color.White;
                bPuestaServicio.BackColor = Color.Tomato;
                bPuestaServicio.Text = "SIN SERVICIO";
            }
        }

        public void AbrirFormulario<MiForm>() where MiForm : Form, new()
        {
            Form formulario;
            formulario = panelformularios.Controls.OfType<MiForm>().FirstOrDefault();//Busca en la colecion el formulario
                                                                                     //si el formulario/instancia no existe

            if (formulario == null)
            {
                formulario = new MiForm();
                formulario.TopLevel = false;
                formulario.FormBorderStyle = FormBorderStyle.None;
                formulario.Dock = DockStyle.Fill;
                panelformularios.Controls.Add(formulario);
                panelformularios.Tag = formulario;
                formabierto = formulario.Text;
                formulario.Show();
                formulario.BringToFront();
                formulario.FormClosed += new FormClosedEventHandler(CloseForms);
            }
            //si el formulario/instancia existe
            else
            {
                formabierto = formulario.Text;
                formulario.BringToFront();
                //formulario.Close();
            }
        }
        
        private void CloseForms(object sender, FormClosedEventArgs e)
        {
            if (Application.OpenForms["FormMenuPrincipal"] == null)
                bHome.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["Inspeccion1"] == null)
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["Inspeccion2"] == null)
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["Entrada"] == null)
                bEntrada.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["Historico"] == null)
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["Robot"] == null)
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["AjusteP1"] == null)
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["AjusteP2"] == null)
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["AjusteP3"] == null)
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["AjusteP4"] == null)
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["AjusteP5"] == null)
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["Configuracion"] == null)
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
        }

        private void ConsultaPerfs_Tick(object sender, EventArgs e)
        {
            ConsultaPerfs.Stop();

            if (!EXEN_Conexion.PerfilometrosOnline)
                EXEN_Conexion.ConectarPerfilometrosBackGround();

            EXEN_Conexion.ComprobarConexion();

            ConsultaPerfs.Start();
        }

        private void bAjusteP1_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteP1" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario<AjusteP1>();
            }
        }
        private void ActualizarPantalla_Tick(object sender, EventArgs e)
        {
            ActualizarPantalla.Stop();
            SuspendLayout();

            
            // Reset desde PLC
            if (Estados.ResetDesdePLC)
            {
                con.lDatosHMI();
                Estados.Reset = true;
                tbAlarmas.Lines = new string[0];
                AlarmasVisualizadas = new ushort[AlarmasVisualizadas.Length];
                WarningsVisualizados = new ushort[WarningsVisualizados.Length];
                con.eDatosHMI();
                con.lDatosHMI();
                Estados.Reset = false;
                con.eDatosHMI();
            }

            // Aviso de disco en zona de entrada
            if (Estados.DeteccionDiscoEntrada && Estados.infoDisco_Entrada.ID_Disco == 0)
            {
                AvisoDiscoEntrada f = new AvisoDiscoEntrada();
                f.ShowDialog();
            }

            // Aviso de programas Especiales Activos
            string AvisoProgEspeciales = "No se continuará ciclo habitual porque están activos programas para posiciones especiales del Robot. Reset para actualizar.";
            if (Estados.Robot_btn_ActivarProgramasEspeciales)
                aux.AnadirAlarma(AvisoProgEspeciales);


            //bGestionUsuarios
            {
                if (swSesion.ElapsedMilliseconds >= TiempoInicioSesion_milisegundos && login)
                    login = false;

                if(login)
                {
                    if (!swSesion.IsRunning)
                        swSesion.Restart();

                    bControlUsuarios.Text = "SESIÓN INICIADA COMO: " + usuario;
                    bControlUsuarios.BackColor = Color.DarkSeaGreen;
                    bControlUsuarios.ForeColor = Color.Black;
                }
                else
                {
                    swSesion.Reset();
                    bControlUsuarios.Text = "INICIAR SESIÓN";
                    bControlUsuarios.BackColor = Color.IndianRed;
                    bControlUsuarios.ForeColor = Color.White;
                }
            }

            // lBBDD
            {
                if (db.cox.State == System.Data.ConnectionState.Open)
                {
                    lBBDD.BackColor = Color.GreenYellow;
                    lBBDD.ForeColor = Color.Black;
                    lBBDD.Text = "BBDD Conectadas";
                }
                else
                {
                    lBBDD.BackColor = Color.Tomato;
                    lBBDD.ForeColor = Color.White;
                    lBBDD.Text = "BBDD no conectadas";
                }
            }

            // bManAuto
            {
                if (Estados.MANAUTO == true)
                {
                    bAuto.Text = "AUTOMATICO";
                    bAuto.ForeColor = Color.Black;
                    bAuto.BackColor = Color.GreenYellow;
                    bPuestaServicio.Visible = true;
                }
                else
                {
                    bAuto.Text = "MANUAL";
                    bAuto.ForeColor = Color.White;
                    bAuto.BackColor = Color.Tomato;

                    bPuestaServicio.Text = "SIN SERVICIO";
                    bPuestaServicio.ForeColor = Color.White;
                    bPuestaServicio.BackColor = Color.Tomato;
                    bPuestaServicio.Visible = false;
                }
            }

            // bEnServicio
            {
                if (Estados.Confirmacion_PS && aux.EstadoReferenciaCambiada != 0)
                {
                    con.lDatosHMI();
                    Estados.Paro = true;
                    con.eDatosHMI();
                    con.lDatosHMI();
                    Estados.Paro = false;
                    con.eDatosHMI();
                }
                if (Estados.Confirmacion_PS == true)
                {
                    bPuestaServicio.Text = "EN SERVICIO";
                    bPuestaServicio.ForeColor = Color.Black;
                    bPuestaServicio.BackColor = Color.GreenYellow;
                }
                else
                {
                    bPuestaServicio.Text = "SIN SERVICIO";
                    bPuestaServicio.ForeColor = Color.White;
                    bPuestaServicio.BackColor = Color.Tomato;
                }
                if (aux.EstadoReferenciaCambiada != 0 && !Estados.Robot_btn_ActivarProgramasEspeciales) // Para confirmar cambio de dedos
                    bPuestaServicio.Enabled = false;
                else if(EXEN_Configuracion.semafAccesoConfigPerfs.CurrentCount != 1) // Se están actualizando perfilometros
                    bPuestaServicio.Enabled = false;
                else
                    bPuestaServicio.Enabled = true;
            }

            // TextoAlarmas
            ActualizarAvisosHMI();
            ActualizarAvisosAplicacion();


            // Linea Anterior Saturada
            lLineaAntSat.Visible = Estados.LineaAnteriorSaturada;

            // Aviso para cambio de garras en robot
            {
                // 0-> Ref confirmada, 1-> Necesario abrir puerta, 2-> Necesario pulsar en label
                if (aux.EstadoReferenciaCambiada == 1 && Estados.PuertaAbierta)
                    aux.EstadoReferenciaCambiada = 2;
                switch (aux.EstadoReferenciaCambiada)
                {
                    default:
                    case 0:
                        lCambioRef.Visible = false;
                        break;
                    case 1:
                        lCambioRef.Visible = true;
                        lCambioRef.Text = "AL CAMBIAR DE REFERENCIA HAY QUE CAMBIAR LOS DEDOS DE LAS PINZAS DEL ROBOT.\n" +
                            "Abrir la puerta para realizar el cambio de garras.\n" +
                            "Luego pulsar en esta ventana para confirmar haber hecho el cambio.";
                        break;
                    case 2:
                        lCambioRef.Visible = true;
                        lCambioRef.Text = "AL CAMBIAR DE REFERENCIA HAY QUE CAMBIAR LOS DEDOS DE LAS PINZAS DEL ROBOT.\n" +
                            "Puerta abierta, cambio de garras realizado.\n" +
                            "Pulsar en esta ventana para confirmar haber hecho el cambio.";
                        break;
                }
            }

            // Linea Posterior Saturada
            lLineaPosSat.Visible = Estados.LineaPosteriorSaturada;

            // Linea de Rechazo Saturada
            lRechazoSat.Visible = Estados.LineaRechazoSaturada;


            // Lo de la pantalla pcpal si está abierto el home
            if (formabierto == "FormMenuPrincipal")
            {
                // Info Puesto 1
                {
                    lIdE1.Text = "ID: " + Estados.infoDisco_Puesto1.ID_Disco;
                    if (Estados.infoDisco_Puesto1.Trabajado_Puesto1)
                    {
                        lInsE1E1.BackColor = Color.GreenYellow;
                        lInsE1E1.ForeColor = Color.Black;
                    }
                    else
                    {
                        lInsE1E1.BackColor = Color.LightGray;
                        lInsE1E1.ForeColor = Color.Black;
                    }
                    if (Estados.infoDisco_Puesto1.Trabajado_Puesto2)
                    {
                        lInsE2E1.BackColor = Color.GreenYellow;
                        lInsE2E1.ForeColor = Color.Black;
                    }
                    else
                    {
                        lInsE2E1.BackColor = Color.LightGray;
                        lInsE2E1.ForeColor = Color.Black;
                    }
                    if (Estados.infoDisco_Puesto1.Resultado_Puesto1 == 1)
                    {
                        lResE1E1.BackColor = Color.GreenYellow;
                        lResE1E1.ForeColor = Color.Black;
                    }
                    else if (Estados.infoDisco_Puesto1.Resultado_Puesto1 == 2)
                    {
                        lResE1E1.BackColor = Color.Tomato;
                        lResE1E1.ForeColor = Color.White;
                    }
                    else
                    {
                        lResE1E1.BackColor = Color.LightGray;
                        lResE1E1.ForeColor = Color.Black;
                    }
                    if (Estados.infoDisco_Puesto1.Resultado_Puesto2 == 1)
                    {
                        lResE2E1.BackColor = Color.GreenYellow;
                        lResE2E1.ForeColor = Color.Black;
                    }
                    else if (Estados.infoDisco_Puesto1.Resultado_Puesto2 == 2)
                    {
                        lResE2E1.BackColor = Color.Tomato;
                        lResE2E1.ForeColor = Color.White;
                    }
                    else
                    {
                        lResE2E1.BackColor = Color.LightGray;
                        lResE2E1.ForeColor = Color.Black;
                    }
                }
                // bBypassE1
                {
                    if (Estados.DeteccionDiscoGarra1 || Estados.infoDisco_Garra1.ID_Disco != 0 ||
                        Estados.DeteccionDiscoGarra2 || Estados.infoDisco_Garra2.ID_Disco != 0)
                    {
                        bBypassE1.Enabled = false;

                        if (Estados.BypassEstacion1)
                        {
                            bBypassE1.Text = "TRABAJAR CON ESTACIÓN 1 (QUITAR DISCOS ROBOT)";
                            lTxtE1.BackColor = Color.Tomato;
                        }
                        else
                        {
                            bBypassE1.Text = "BYPASS A ESTACIÓN 1 (QUITAR DICOS ROBOT)";
                            lTxtE1.BackColor = Color.FromArgb(12, 61, 92);
                        }
                    }
                    else
                    {
                        bBypassE1.Enabled = true;

                        if (Estados.BypassEstacion1)
                        {
                            bBypassE1.Text = "TRABAJAR CON ESTACIÓN 1";
                            lTxtE1.BackColor = Color.Tomato;
                        }
                        else
                        {
                            bBypassE1.Text = "BYPASS A ESTACIÓN 1";
                            lTxtE1.BackColor = Color.FromArgb(12, 61, 92);
                        }
                    }


                    
                }
                // Contador E1
                {
                    lNumDiscosE1.Text = "DISCOS ANALIZADOS DESDE " +
                        FechaResetContador_E1.Day.ToString("00") + "-" + FechaResetContador_E1.Month.ToString("00") + "-" +
                        FechaResetContador_E1.Year.ToString("0000") + " " + FechaResetContador_E1.Hour.ToString("00") + ":" +
                        FechaResetContador_E1.Minute.ToString("00") + ":\n" + NumDiscosAnalizados_E1;
                }
                // Rechazos E1
                {
                    lPorcentRechE1.Text = "RECHAZOS:\n";
                    if (NumDiscosAnalizados_E1 == 0)
                        lPorcentRechE1.Text += "0,0 %";
                    else
                        lPorcentRechE1.Text += ((float)NumDiscosRechazados_E1 / (float)NumDiscosAnalizados_E1 * 100f).ToString("N1") + "%";
                }


                // Info Puesto 2
                {
                    lIdE2.Text = "ID: " + Estados.infoDisco_Puesto2.ID_Disco;
                    if (Estados.infoDisco_Puesto2.Trabajado_Puesto1)
                    {
                        lInsE1E2.BackColor = Color.GreenYellow;
                        lInsE1E2.ForeColor = Color.Black;
                    }
                    else
                    {
                        lInsE1E2.BackColor = Color.LightGray;
                        lInsE1E2.ForeColor = Color.Black;
                    }
                    if (Estados.infoDisco_Puesto2.Trabajado_Puesto2)
                    {
                        lInsE2E2.BackColor = Color.GreenYellow;
                        lInsE2E2.ForeColor = Color.Black;
                    }
                    else
                    {
                        lInsE2E2.BackColor = Color.LightGray;
                        lInsE2E2.ForeColor = Color.Black;
                    }
                    if (Estados.infoDisco_Puesto2.Resultado_Puesto1 == 1)
                    {
                        lResE1E2.BackColor = Color.GreenYellow;
                        lResE1E2.ForeColor = Color.Black;
                    }
                    else if (Estados.infoDisco_Puesto2.Resultado_Puesto1 == 2)
                    {
                        lResE1E2.BackColor = Color.Tomato;
                        lResE1E2.ForeColor = Color.White;
                    }
                    else
                    {
                        lResE1E2.BackColor = Color.LightGray;
                        lResE1E2.ForeColor = Color.Black;
                    }
                    if (Estados.infoDisco_Puesto2.Resultado_Puesto2 == 1)
                    {
                        lResE2E2.BackColor = Color.GreenYellow;
                        lResE2E2.ForeColor = Color.Black;
                    }
                    else if (Estados.infoDisco_Puesto2.Resultado_Puesto2 == 2)
                    {
                        lResE2E2.BackColor = Color.Tomato;
                        lResE2E2.ForeColor = Color.White;
                    }
                    else
                    {
                        lResE2E2.BackColor = Color.LightGray;
                        lResE2E2.ForeColor = Color.Black;
                    }
                }
                // bBypassE2
                {

                    if (Estados.DeteccionDiscoGarra1 || Estados.infoDisco_Garra1.ID_Disco != 0 ||
                        Estados.DeteccionDiscoGarra2 || Estados.infoDisco_Garra2.ID_Disco != 0)
                    {
                        bBypassE2.Enabled = false;
                        if (Estados.BypassEstacion2)
                        {
                            bBypassE2.Text = "TRABAJAR CON ESTACIÓN 2 (QUITAR DISCOS ROBOT)";
                            lTxtE2.BackColor = Color.Tomato;
                        }
                        else
                        {
                            bBypassE2.Text = "BYPASS A ESTACIÓN 2 (QUITAR DISCOS ROBOT)";
                            lTxtE2.BackColor = Color.FromArgb(12, 61, 92);
                        }
                    }
                    else
                    {
                        bBypassE2.Enabled = true;
                        if (Estados.BypassEstacion2)
                        {
                            bBypassE2.Text = "TRABAJAR CON ESTACIÓN 2";
                            lTxtE2.BackColor = Color.Tomato;
                        }
                        else
                        {
                            bBypassE2.Text = "BYPASS A ESTACIÓN 2";
                            lTxtE2.BackColor = Color.FromArgb(12, 61, 92);
                        }
                    }
                }
                // Contador E2
                {
                    lNumDiscosE2.Text = "DISCOS ANALIZADOS DESDE " +
                        FechaResetContador_E2.Day.ToString("00") + "-" + FechaResetContador_E2.Month.ToString("00") + "-" +
                        FechaResetContador_E2.Year.ToString("0000") + " " + FechaResetContador_E2.Hour.ToString("00") + ":" +
                        FechaResetContador_E2.Minute.ToString("00") + ":\n" + NumDiscosAnalizados_E2;
                }
                // Rechazos E2
                {
                    lPorcentRechE2.Text = "RECHAZOS:\n";
                    if (NumDiscosAnalizados_E2 == 0)
                        lPorcentRechE2.Text += "0,0 %";
                    else
                        lPorcentRechE2.Text += ((float)NumDiscosRechazados_E2 / (float)NumDiscosAnalizados_E2 * 100f).ToString("N1") + "%";
                }


                // Info Salida
                {
                    lIdS.Text = "ID: " + Estados.infoDisco_Salida.ID_Disco;
                    if (Estados.infoDisco_Salida.Trabajado_Puesto1)
                    {
                        lInsE1S.BackColor = Color.GreenYellow;
                        lInsE1S.ForeColor = Color.Black;
                    }
                    else
                    {
                        lInsE1S.BackColor = Color.LightGray;
                        lInsE1S.ForeColor = Color.Black;
                    }
                    if (Estados.infoDisco_Salida.Trabajado_Puesto2)
                    {
                        lInsE2S.BackColor = Color.GreenYellow;
                        lInsE2S.ForeColor = Color.Black;
                    }
                    else
                    {
                        lInsE2S.BackColor = Color.LightGray;
                        lInsE2S.ForeColor = Color.Black;
                    }
                    if (Estados.infoDisco_Salida.Resultado_Puesto1 == 1)
                    {
                        lResE1S.BackColor = Color.GreenYellow;
                        lResE1S.ForeColor = Color.Black;
                    }
                    else if (Estados.infoDisco_Salida.Resultado_Puesto1 == 2)
                    {
                        lResE1S.BackColor = Color.Tomato;
                        lResE1S.ForeColor = Color.White;
                    }
                    else
                    {
                        lResE1S.BackColor = Color.LightGray;
                        lResE1S.ForeColor = Color.Black;
                    }
                    if (Estados.infoDisco_Salida.Resultado_Puesto2 == 1)
                    {
                        lResE2S.BackColor = Color.GreenYellow;
                        lResE2S.ForeColor = Color.Black;
                    }
                    else if (Estados.infoDisco_Salida.Resultado_Puesto2 == 2)
                    {
                        lResE2S.BackColor = Color.Tomato;
                        lResE2S.ForeColor = Color.White;
                    }
                    else
                    {
                        lResE2S.BackColor = Color.LightGray;
                        lResE2S.ForeColor = Color.Black;
                    }
                }
                // bDesactivarSalida
                {
                    if (Estados.DeteccionDiscoGarra1 || Estados.infoDisco_Garra1.ID_Disco != 0 ||
                        Estados.DeteccionDiscoGarra2 || Estados.infoDisco_Garra2.ID_Disco != 0)
                    {
                        bDesactivarSalida.Enabled = false;

                        if (Estados.DesactivarSalida)
                        {
                            bDesactivarSalida.Text = "ACTIVAR SALIDA (QUITAR DISCOS ROBOT)";
                            lSalida.BackColor = Color.Tomato;
                        }
                        else
                        {
                            bDesactivarSalida.Text = "DESACTIVAR SALIDA (QUITAR DISCOS ROBOT)";
                            lSalida.BackColor = Color.FromArgb(12, 61, 92);
                        }
                    }
                    else
                    {
                        bDesactivarSalida.Enabled = true;

                        if (Estados.DesactivarSalida)
                        {
                            bDesactivarSalida.Text = "ACTIVAR SALIDA";
                            lSalida.BackColor = Color.Tomato;
                        }
                        else
                        {
                            bDesactivarSalida.Text = "DESACTIVAR SALIDA";
                            lSalida.BackColor = Color.FromArgb(12, 61, 92);
                        }
                    }
                }


                // Info Rechazo
                {
                    lIdR.Text = "ID: " + Estados.infoDisco_Rechazo.ID_Disco;
                    if (Estados.infoDisco_Rechazo.Trabajado_Puesto1)
                    {
                        lInsE1R.BackColor = Color.GreenYellow;
                        lInsE1R.ForeColor = Color.Black;
                    }
                    else
                    {
                        lInsE1R.BackColor = Color.LightGray;
                        lInsE1R.ForeColor = Color.Black;
                    }
                    if (Estados.infoDisco_Rechazo.Trabajado_Puesto2)
                    {
                        lInsE2R.BackColor = Color.GreenYellow;
                        lInsE2R.ForeColor = Color.Black;
                    }
                    else
                    {
                        lInsE2R.BackColor = Color.LightGray;
                        lInsE2R.ForeColor = Color.Black;
                    }
                    if (Estados.infoDisco_Rechazo.Resultado_Puesto1 == 1)
                    {
                        lResE1R.BackColor = Color.GreenYellow;
                        lResE1R.ForeColor = Color.Black;
                    }
                    else if (Estados.infoDisco_Rechazo.Resultado_Puesto1 == 2)
                    {
                        lResE1R.BackColor = Color.Tomato;
                        lResE1R.ForeColor = Color.White;
                    }
                    else
                    {
                        lResE1R.BackColor = Color.LightGray;
                        lResE1R.ForeColor = Color.Black;
                    }
                    if (Estados.infoDisco_Rechazo.Resultado_Puesto2 == 1)
                    {
                        lResE2R.BackColor = Color.GreenYellow;
                        lResE2R.ForeColor = Color.Black;
                    }
                    else if (Estados.infoDisco_Rechazo.Resultado_Puesto2 == 2)
                    {
                        lResE2R.BackColor = Color.Tomato;
                        lResE2R.ForeColor = Color.White;
                    }
                    else
                    {
                        lResE2R.BackColor = Color.LightGray;
                        lResE2R.ForeColor = Color.Black;
                    }
                }
                // bDesactivarRechazo
                {
                    if (Estados.DeteccionDiscoGarra1 || Estados.infoDisco_Garra1.ID_Disco != 0 ||
                        Estados.DeteccionDiscoGarra2 || Estados.infoDisco_Garra2.ID_Disco != 0)
                    {
                        bDesactivarRechazo.Enabled = false;
                        if (Estados.DesactivarRechazo)
                        {
                            bDesactivarRechazo.Text = "ACTIVAR RECHAZO (QUITAR DISCOS ROBOT)";
                            lRechazo.BackColor = Color.Tomato;
                        }
                        else
                        {
                            bDesactivarRechazo.Text = "DESACTIVAR RECHAZO (QUITAR DISCOS ROBOT)";
                            lRechazo.BackColor = Color.FromArgb(12, 61, 92);
                        }
                    }
                    else
                    {
                        bDesactivarRechazo.Enabled = true;

                        if (Estados.DesactivarRechazo)
                        {
                            bDesactivarRechazo.Text = "ACTIVAR RECHAZO";
                            lRechazo.BackColor = Color.Tomato;
                        }
                        else
                        {
                            bDesactivarRechazo.Text = "DESACTIVAR RECHAZO";
                            lRechazo.BackColor = Color.FromArgb(12, 61, 92);
                        }
                    }

                    
                }

                // bParoControlado
                {
                    if (Estados.PeticionParoControladoActiva)
                    {
                        bParoControlado.BackColor = Color.Orange;
                        bParoControlado.ForeColor = Color.Black;
                        bParoControlado.Text = "PETICIÓN DE PARO ACTIVA";
                    }
                    else
                    {
                        bParoControlado.BackColor = Color.FromArgb(128, 128, 255);
                        bParoControlado.ForeColor = Color.White;
                        bParoControlado.Text = "PAUSAR EN POSICIÓN CONOCIDA";
                    }
                    bParoControlado.FlatAppearance.MouseOverBackColor = bParoControlado.BackColor;
                }
                // bVaciarIsla
                {
                    if(Estados.VaciarIsla)
                    {
                        bVaciarIsla.BackColor = Color.Orange;
                        bVaciarIsla.ForeColor = Color.Black;
                        bVaciarIsla.Text = "ISLA VACIÁNDOSE";
                    }
                    else
                    {
                        bVaciarIsla.BackColor = Color.FromArgb(128, 128, 255);
                        bVaciarIsla.ForeColor = Color.White;
                        bVaciarIsla.Text = "VACIAR ISLA";
                    }
                    bVaciarIsla.FlatAppearance.MouseOverBackColor = bVaciarIsla.BackColor;
                }


                // Info Patrones
                {
                    if (Estados.DeteccionDiscoParkingArriba && Estados.DeteccionDiscoParkingAbajo)
                        pbPatrones.ImageLocation = aux.pathRecursosHMI + "\\PARKING LLENO.png";
                    if (!Estados.DeteccionDiscoParkingArriba && Estados.DeteccionDiscoParkingAbajo)
                        pbPatrones.ImageLocation = aux.pathRecursosHMI + "\\PARKING SOLO 350.png";
                    if (Estados.DeteccionDiscoParkingArriba && !Estados.DeteccionDiscoParkingAbajo)
                        pbPatrones.ImageLocation = aux.pathRecursosHMI + "\\PARKING SOLO 320.png";
                    if (!Estados.DeteccionDiscoParkingArriba && !Estados.DeteccionDiscoParkingAbajo)
                        pbPatrones.ImageLocation = aux.pathRecursosHMI + "\\PARKING VACIO.png";
                }


                // Label activo Bypass
                lBypass.Visible = Estados.BypassEstacion1 || Estados.BypassEstacion2;
                    

                // Puerta Abierta
                if (Estados.PuertaAbierta)
                    lPuertaAbierta.Visible = !lPuertaAbierta.Visible;
                else
                    lPuertaAbierta.Visible = false;

                // PECerrojo
                if (!Estados.PECerrojo)
                    pbPECerrojo.Visible = !pbPECerrojo.Visible;
                else
                    pbPECerrojo.Visible = false;

                // PERobot
                if (!Estados.PERobot)
                    pbPERobot.Visible = !pbPERobot.Visible;
                else
                    pbPERobot.Visible = false;

                // PEArmario
                if (!Estados.PEArmario)
                    pbPEArmario.Visible = !pbPEArmario.Visible;
                else
                    pbPEArmario.Visible = false;

                // Luces baliza
                pLuzRoja.Visible = Estados.BalizaRoja;
                pLuzAmarilla.Visible = Estados.BalizaAmarilla;
                pLuzVerde.Visible = Estados.BalizaVerde;
            }
            ResumeLayout();
            PerformLayout();
            ActualizarPantalla.Start();
        }

        public void Ciclo_INS1(Device[] Perfs, SemaphoreSlim SemafAdq)
        {
            int IDAdq = 0;
            int IDProc = 0;
            bool resultadoDisponible = false;
            CancellationTokenSource tokenSource = new CancellationTokenSource();
            CancellationToken token = tokenSource.Token;
            ThreadStart hiloAdq_start = new ThreadStart(() => EXEN_Adquisicion.CapturasSimultaneasINS1(Perfs, SemafAdq, token));
            ThreadStart hiloProc_start = new ThreadStart(() =>
            {
                try
                {
                    Estaciones.sEstacion1.Resultado = Procesar_INS1_auto(EXEN_Adquisicion.CapINS1[1].Clone(),
                    EXEN_Adquisicion.CapINS1[2].Clone(), EXEN_Adquisicion.CapINS1[3].Clone(), IDProc);
                }
                catch (Exception ex)
                {
                    Estaciones.sEstacion1.Resultado = 2;
                    aux.AnadirAlarma("Excepción capturada procesando en automático en Estación 1: " + ex.Message);
                }
                resultadoDisponible = true;
            });
            ThreadStart hiloProcPat_start = new ThreadStart(() =>
            {
                try
                {
                    CalcularPatron_ins1(path_pat);
                }
                catch (Exception ex)
                {
                    aux.AnadirAlarma("Excepción capturada procesando patrón en Estación 1: " + ex.Message);
                }
                resultadoDisponible = true;
            });
            ThreadStart hiloGuard_start = new ThreadStart(() =>
            {
                try
                {
                    GuardarINS1(SemafAdq, DirectorioGuardado, IDAdq);
                }
                catch (Exception ex)
                {
                    aux.AnadirAlarma("Excepción capturada guardando en auto de Estación 1: " + ex.Message);
                }
            });
            ThreadStart hiloGuardPat_start = new ThreadStart(() =>
            {
                try
                {
                    GuardarINS1(SemafAdq, path_pat, IDAdq);
                }
                catch (Exception ex)
                {
                    aux.AnadirAlarma("Excepción capturada guardando patrón de Estación 1: " + ex.Message);
                }
            });

            Thread hiloAdq = new Thread(hiloAdq_start);
            Thread hiloProc = new Thread(hiloProc_start);
            Thread hiloProcPat = new Thread(hiloProcPat_start);
            Thread hiloGuard = new Thread(hiloGuard_start);
            Thread hiloGuardPat = new Thread(hiloGuardPat_start);

            ThreadStart hiloAbortarAdq_start = new ThreadStart(() =>
            {

                // Mandar token de cancelación a los hilos de captura individual
                tokenSource.Cancel();

                hiloAdq.Join();
                hiloAdq = new Thread(hiloAdq_start);

                // Accedemos a cada perfilómetro, abortamos adquisición y liberamos buffers
                for (int i = 0; i < 2; i++)
                {
                    if (Perfs[i] != null)
                    {
                        Perfs[i].stopAcquisition();
                        Perfs[i].freeBuffers();
                    }
                }

                tokenSource = new CancellationTokenSource();
                token = tokenSource.Token;

                if (SemafAdq.CurrentCount == 0)
                    SemafAdq.Release();

            });
            Thread hiloAbortarAdq = new Thread(hiloAbortarAdq_start);

            int NumCapturasPatron = 3;
            int contadorCapsPatron = 0;

            System.Diagnostics.Stopwatch sw = System.Diagnostics.Stopwatch.StartNew();
            int millisEntrePulsosDeVidaApp = 1000;

            // Mantenemos el hilo hasta que se haya abierto el formulario
            while (Application.OpenForms.Count == 0) { }

            while (Application.OpenForms.Count > 0)
            {
                // Ciclo si no hay auto o PS
                if (!Estados.MANAUTO || !Estados.Confirmacion_PS)
                {
                    // Si tiene orden de giro pero sin medir
                    if (Estaciones.sEstacion1.Estado == true &&
                        Estaciones.sEstacion1.Midiendo == false)
                    {
                        Estaciones.sEstacion1.Estado = false;
                        Estaciones.sEstacion1.Giro = false;

                        Console.WriteLine("INS 1 - Orden de giro abortada");
                    }

                    // Si la estación está adquiriendo, abortamos la adquisición
                    if (Estaciones.sEstacion1.Midiendo == true && // Si está en proceso de medicion
                        (hiloAdq.ThreadState == ThreadState.Running || hiloAdq.ThreadState == ThreadState.WaitSleepJoin))
                    {
                        hiloAbortarAdq = new Thread(hiloAbortarAdq_start);
                        hiloAbortarAdq.Start();

                        Estaciones.sEstacion1.Midiendo = false;
                        Estaciones.sEstacion1.Giro = false;

                        Console.WriteLine("INS 1 - Abortando medición");
                    }

                    if (hiloAbortarAdq.ThreadState == ThreadState.Stopped)
                        hiloAbortarAdq = new Thread(hiloAbortarAdq_start);


                    // Condicion fin Adquisicion
                    if (Estaciones.sEstacion1.Midiendo == true && // Si está en proceso de medicion
                        hiloAdq.ThreadState == ThreadState.Stopped) // Y se ha terminado de Adquirir
                    {
                        hiloAdq = new Thread(hiloAdq_start);

                        hiloGuard = new Thread(hiloGuard_start);
                        hiloGuard.Start();

                        IDProc = IDAdq;
                        hiloProc = new Thread(hiloProc_start);
                        hiloProc.Start();

                        Estaciones.sEstacion1.Midiendo = false;
                        Estaciones.sEstacion1.Giro = false;
                        Estaciones.sEstacion1.Finalizado = true;

                        Console.WriteLine("INS 1 - Procesando");
                    }

                    // Condicion fin Procesamiento
                    if (resultadoDisponible)
                    {
                        resultadoDisponible = false;

                        Estaciones.sEstacion1.IDCalculado = IDProc;
                        Estaciones.sEstacion1.Calculado = true;
                        Estaciones.sEstacion1.Finalizado = false;

                        NumDiscosAnalizados_E1++;
                        if (Estaciones.sEstacion1.Resultado != 1)
                            NumDiscosRechazados_E1++;

                        Console.WriteLine("INS 1 - Envia Datos: " + Estaciones.sEstacion1.IDCalculado + ", " + Estaciones.sEstacion1.Resultado);
                    }

                    // ACK de los datos de procesamiento
                    if (Estaciones.sEstacion1.Calculado == true &&
                        Estaciones.eEstacion1.DatosGuardados == true)
                    {
                        Estaciones.sEstacion1.IDCalculado = 0;
                        Estaciones.sEstacion1.Resultado = 0;
                        Estaciones.sEstacion1.Calculado = false;

                        Console.WriteLine("INS 1 - ACK Datos");
                    }
                }
                // Ciclo normal en auto con PS
                else if (!Estados.OrdenPatronaje && Estados.MANAUTO && Estados.Confirmacion_PS)
                {
                    // Si el puesto está listo para adquirir
                    if (!Estaciones.sEstacion1.Midiendo &&
                        Estaciones.sEstacion1.Estado == false &&
                    EXEN_Conexion.PerfilometrosConectados[0] != null && EXEN_Conexion.PerfilometrosConectados[0].isOpen() &&
                    EXEN_Conexion.PerfilometrosConectados[1] != null && EXEN_Conexion.PerfilometrosConectados[1].isOpen() &&
                    EXEN_Conexion.PerfilometrosConectados[2] != null && EXEN_Conexion.PerfilometrosConectados[2].isOpen())
                    {
                        Estaciones.sEstacion1.Estado = true;

                        Console.WriteLine("INS 1 - Preparado");
                    }

                    // Orden de incio de giro
                    if (Estaciones.sEstacion1.Estado == true &&
                        Estaciones.sEstacion1.Giro == false &&
                        Estaciones.eEstacion1.IniciarMedida == true)
                    {
                        Estaciones.sEstacion1.Giro = true;

                        Console.WriteLine("INS 1 - Orden de giro");
                    }

                    // Orden de incio de medida
                    if (Estaciones.sEstacion1.Giro == true &&
                        Estaciones.sEstacion1.Midiendo == false &&
                        Estaciones.eEstacion1.Giro == true &&
                        hiloAdq.ThreadState == System.Threading.ThreadState.Unstarted)
                    {
                        hiloAdq.Start();

                        IDAdq = Estaciones.eEstacion1.IDDisco;
                        Estaciones.sEstacion1.Estado = false;
                        Estaciones.sEstacion1.Midiendo = true;

                        Console.WriteLine("INS 1 - Midiendo");
                    }

                    // Reset de marca finalizado 
                    if (Estaciones.sEstacion1.Finalizado == true &&
                       Estaciones.sEstacion1.Midiendo == false)
                    {
                        Estaciones.sEstacion1.Finalizado = false;

                        Console.WriteLine("INS 1 - Quitando marca finalizado");
                    }

                    // Condicion fin Adquisicion
                    if (Estaciones.sEstacion1.Midiendo == true && // Si está en proceso de medicion
                        hiloAdq.ThreadState == System.Threading.ThreadState.Stopped) // Y se ha terminado de Adquirir
                    {
                        hiloAdq = new Thread(hiloAdq_start);

                        hiloGuard = new Thread(hiloGuard_start);
                        hiloGuard.Start();

                        IDProc = IDAdq;
                        hiloProc = new Thread(hiloProc_start);
                        hiloProc.Start();

                        Estaciones.sEstacion1.Midiendo = false;
                        Estaciones.sEstacion1.Giro = false;
                        Estaciones.sEstacion1.Finalizado = true;

                        Console.WriteLine("INS 1 - Procesando");
                    }

                    // Condicion fin Procesamiento
                    if (resultadoDisponible)
                    {
                        resultadoDisponible = false;

                        Estaciones.sEstacion1.IDCalculado = IDProc;
                        Estaciones.sEstacion1.Calculado = true;
                        Estaciones.sEstacion1.Finalizado = false;

                        NumDiscosAnalizados_E1++;
                        if (Estaciones.sEstacion1.Resultado != 1)
                            NumDiscosRechazados_E1++;

                        Console.WriteLine("INS 1 - Envia Datos: " + Estaciones.sEstacion1.IDCalculado + ", " + Estaciones.sEstacion1.Resultado);
                    }

                    // ACK de los datos de procesamiento
                    if (Estaciones.sEstacion1.Calculado == true &&
                        Estaciones.eEstacion1.DatosGuardados == true)
                    {
                        Estaciones.sEstacion1.IDCalculado = 0;
                        Estaciones.sEstacion1.Resultado = 0;
                        Estaciones.sEstacion1.Calculado = false;

                        Console.WriteLine("INS 1 - ACK Datos");
                    }
                }
                // Ciclo para  patronaje en auto con PS
                else if (Estados.OrdenPatronaje && Estados.MANAUTO && Estados.Confirmacion_PS)
                {
                    // Si el puesto está listo para adquirir
                    if (!Estaciones.sEstacion1.Midiendo &&
                        Estaciones.sEstacion1.Estado == false &&
                    EXEN_Conexion.PerfilometrosConectados[0] != null && EXEN_Conexion.PerfilometrosConectados[0].isOpen() &&
                    EXEN_Conexion.PerfilometrosConectados[1] != null && EXEN_Conexion.PerfilometrosConectados[1].isOpen() &&
                    EXEN_Conexion.PerfilometrosConectados[2] != null && EXEN_Conexion.PerfilometrosConectados[2].isOpen())
                    {
                        Estaciones.sEstacion1.Estado = true;

                        Console.WriteLine("INS 1 - Preparado");
                    }

                    // Orden de incio de giro
                    if (Estaciones.sEstacion1.Estado == true &&
                        Estaciones.sEstacion1.Giro == false &&
                        Estaciones.eEstacion1.IniciarMedida == true)
                    {
                        Estaciones.sEstacion1.Giro = true;
                        contadorCapsPatron = 0;

                        Console.WriteLine("INS 1 - Orden de giro");
                    }

                    // Orden de incio de medida
                    if (Estaciones.sEstacion1.Giro == true &&
                        Estaciones.sEstacion1.Midiendo == false &&
                        Estaciones.eEstacion1.Giro == true &&
                        hiloAdq.ThreadState == ThreadState.Unstarted &&
                        (hiloGuardPat.ThreadState == ThreadState.Stopped ||
                        hiloGuardPat.ThreadState == ThreadState.Unstarted))
                    {
                        hiloAdq.Start();

                        IDAdq = contadorCapsPatron + 1;
                        Estaciones.sEstacion1.Estado = false;
                        Estaciones.sEstacion1.Midiendo = true;

                        Console.WriteLine("INS 1 - Midiendo");
                    }

                    // Condicion fin Adquisicion
                    if (Estaciones.sEstacion1.Midiendo == true && // Si está en proceso de medicion
                        hiloAdq.ThreadState == ThreadState.Stopped) // Y se ha terminado de Adquirir
                    {
                        hiloAdq = new Thread(hiloAdq_start);

                        hiloGuardPat = new Thread(hiloGuardPat_start);
                        hiloGuardPat.Start();

                        Estaciones.sEstacion1.Midiendo = false;

                        contadorCapsPatron++;
                        Console.WriteLine("INS 1 - Fin adquisición " + contadorCapsPatron);


                        if (contadorCapsPatron >= NumCapturasPatron)
                        {
                            hiloProcPat = new Thread(hiloProcPat_start);
                            hiloProcPat.Start();

                            Estaciones.sEstacion1.Giro = false;
                            Estaciones.sEstacion1.Finalizado = true;

                            Console.WriteLine("INS 1 - Procesando capturas patrón");
                        }
                    }

                    // Condiciones fin procesamiento patrón
                    if (resultadoDisponible)
                    {
                        resultadoDisponible = false;
                        Estaciones.sEstacion1.Finalizado = false;

                        hiloProcPat = new Thread(hiloProcPat_start);
                        Console.WriteLine("INS 1 - Fin proceso capturas patrón");
                    }
                }

                // Bit de vida APP
                if (sw.ElapsedMilliseconds >= millisEntrePulsosDeVidaApp)
                {
                    Estaciones.sEstacion1.EstadoAPP = !Estaciones.sEstacion1.EstadoAPP;
                    sw.Restart();
                }

                con.escrituraPLCE1();
            }
        }

        public void Ciclo_INS2(Device[] Perfs, SemaphoreSlim SemafAdq)
        {
            int IDAdq = 0;
            int IDProc = 0;
            bool ResultadoDisponible = false;
            Thread hiloAdq;
            ThreadStart hiloAdq_start = new ThreadStart(() => Console.WriteLine());
            hiloAdq_start = new ThreadStart(() =>
            {
                try
                {
                    EXEN_Adquisicion.CapturasSimultaneasINS2(Perfs, SemafAdq);
                }
                catch (Exception ex)
                {
                    if (ex.Message != "Subproceso anulado.")
                        aux.AnadirAlarma("Excepción capturada procesando en automático de Estación 2: " + ex.Message);
                    
                }
            });
            ThreadStart hiloProc_start = new ThreadStart(() =>
            {
                try
                {
                    Estaciones.sEstacion2.Resultado = Procesar_INS2_auto(EXEN_Adquisicion.CapINS2[4].Clone(),
                    EXEN_Adquisicion.CapINS2[5].Clone(), IDProc);

                }
                catch (Exception ex)
                {
                    Estaciones.sEstacion2.Resultado = 2;
                    aux.AnadirAlarma("Excepción capturada procesando en automático de Estación 2: " + ex.Message);
                }

                ResultadoDisponible = true;

            });
            ThreadStart hiloProcPat_start = new ThreadStart(() =>
            {
                try
                {
                    CalcularPatron_ins2(path_pat);
                }
                catch (Exception ex)
                {
                    aux.AnadirAlarma("Excepción capturada procesando patrón en Estación 2: " + ex.Message);
                }

                ResultadoDisponible = true;
            });
            ThreadStart hiloGuardPat_start = new ThreadStart(() =>
            {
                try
                {
                    GuardarINS2(SemafAdq, path_pat, IDAdq);
                }
                catch (Exception ex)
                {
                    aux.AnadirAlarma("Excepción capturada guardando patrón de Estación 2: " + ex.Message);
                }
            });
            ThreadStart hiloGuard_start = new ThreadStart(() =>
            {
                try
                {
                    EXEN_Procesamiento.GuardarINS2(SemafAdq,
                    EXEN_Procesamiento.DirectorioGuardado,
                    IDAdq);
                }
                catch (Exception ex)
                {
                    aux.AnadirAlarma("Excepción capturada guardando de Estación 2: " + ex.Message);
                }
            });

            hiloAdq = new Thread(hiloAdq_start);
            Thread hiloProc = new Thread(hiloProc_start);
            Thread hiloProcPat = new Thread(hiloProcPat_start);
            Thread hiloGuard = new Thread(hiloGuard_start);
            Thread hiloGuardPat = new Thread(hiloGuardPat_start);

            ThreadStart hiloAbortarAdq_start = new ThreadStart(() =>
            {
                hiloAdq.Abort();
                hiloAdq = new Thread(hiloAdq_start);

                if (SemafAdq.CurrentCount == 0)
                    SemafAdq.Release();

                // ¿Abortar primero los hilos de captura individual?
                // el hilo de captura individual se quedaría en un while

                // Accedemos a cada perfilómetro, abortamos adquisición y liberamos buffers
                for (int i = 3; i < Perfs.Length; i++)
                {
                    if (Perfs[i] != null)
                    {
                        Perfs[i].stopAcquisition();
                        Perfs[i].freeBuffers();
                    }
                }

            });
            Thread hiloAbortarAdq = new Thread(hiloAbortarAdq_start);

            int NumCapturasPatron = 3;
            int contadorCapsPatron = 0;

            System.Diagnostics.Stopwatch sw = System.Diagnostics.Stopwatch.StartNew();
            int millisEntrePulsosDeVidaApp = 1000;

            // Mantenemos el hilo hasta que se haya abierto el formulario
            while (Application.OpenForms.Count == 0) { }

            while (Application.OpenForms.Count > 0)
            {
                // Ciclo si no hay auto o PS
                if (!Estados.MANAUTO || !Estados.Confirmacion_PS)
                {
                    // Si tiene orden de giro pero sin medir
                    if (Estaciones.sEstacion2.Estado == true &&
                        Estaciones.sEstacion2.Midiendo == false)
                    {
                        Estaciones.sEstacion2.Estado = false;
                        Estaciones.sEstacion2.Midiendo = false;
                        Estaciones.sEstacion2.Giro = false;
                        Estaciones.sEstacion2.Finalizado = false;
                        Estaciones.sEstacion2.Calculado = false;
                        Estaciones.sEstacion2.IDCalculado = 0;
                        Estaciones.sEstacion2.Resultado = 0;

                        Console.WriteLine("INS 2 - Orden de giro abortada");
                    }

                    // Si la estación está adquiriendo, abortamos la adquisición
                    if (Estaciones.sEstacion2.Midiendo == true && // Si está en proceso de medicion
                        (hiloAdq.ThreadState == ThreadState.Running || hiloAdq.ThreadState == ThreadState.WaitSleepJoin))
                    {
                        hiloAbortarAdq = new Thread(hiloAbortarAdq_start);
                        hiloAbortarAdq.Start();

                        Estaciones.sEstacion2.Midiendo = false;
                        Estaciones.sEstacion2.Giro = false;


                        Console.WriteLine("INS 2 - Abortando medición");
                    }

                    if (hiloAbortarAdq.ThreadState == ThreadState.Stopped)
                        hiloAbortarAdq = new Thread(hiloAbortarAdq_start);


                    // Condicion fin Adquisicion
                    if (Estaciones.sEstacion2.Midiendo == true && // Si está en proceso de medicion
                        hiloAdq.ThreadState == ThreadState.Stopped) // Y se ha terminado de Adquirir
                    {
                        hiloAdq = new Thread(hiloAdq_start);

                        hiloGuard = new Thread(hiloGuard_start);
                        hiloGuard.Start();

                        IDProc = IDAdq;
                        hiloProc = new Thread(hiloProc_start);
                        hiloProc.Start();

                        Estaciones.sEstacion2.Midiendo = false;
                        Estaciones.sEstacion2.Giro = false;
                        Estaciones.sEstacion2.Finalizado = true;

                        Console.WriteLine("INS 2 - Procesando");
                    }

                    // Condicion fin Procesamiento
                    if (ResultadoDisponible)
                    {
                        ResultadoDisponible = false;

                        Estaciones.sEstacion2.IDCalculado = IDProc;
                        Estaciones.sEstacion2.Calculado = true;
                        Estaciones.sEstacion2.Finalizado = false;

                        NumDiscosAnalizados_E2++;
                        if (Estaciones.sEstacion2.Resultado != 1)
                            NumDiscosRechazados_E2++;

                        Console.WriteLine("INS 2 - Envia Datos: " + Estaciones.sEstacion2.IDCalculado + ", " + Estaciones.sEstacion2.Resultado);
                    }

                    // ACK de los datos de procesamiento
                    if (Estaciones.sEstacion2.Calculado == true &&
                        Estaciones.eEstacion2.DatosGuardados == true)
                    {
                        Estaciones.sEstacion2.IDCalculado = 0;
                        Estaciones.sEstacion2.Resultado = 0;
                        Estaciones.sEstacion2.Calculado = false;

                        Console.WriteLine("INS 2 - ACK Datos");
                    }
                }
                // Ciclo normal
                else if (!Estados.OrdenPatronaje && Estados.MANAUTO && Estados.Confirmacion_PS)
                {
                    // Si el puesto está listo para adquirir
                    if (!Estaciones.sEstacion2.Midiendo &&
                    Estaciones.sEstacion2.Estado == false &&
                    EXEN_Conexion.PerfilometrosConectados[3] != null && EXEN_Conexion.PerfilometrosConectados[3].isOpen() &&
                    EXEN_Conexion.PerfilometrosConectados[4] != null && EXEN_Conexion.PerfilometrosConectados[4].isOpen())
                    {
                        Estaciones.sEstacion2.Estado = true;

                        Console.WriteLine("INS 2 - Preparado");
                    }

                    // Orden de incio de giro
                    if (Estaciones.sEstacion2.Estado == true &&
                        Estaciones.sEstacion2.Giro == false &&
                        Estaciones.eEstacion2.IniciarMedida == true)
                    {
                        Estaciones.sEstacion2.Giro = true;

                        Console.WriteLine("INS 2 - Orden de giro");
                    }

                    // Orden de incio de medida
                    if (Estaciones.sEstacion2.Giro == true &&
                        Estaciones.sEstacion2.Midiendo == false &&
                        Estaciones.eEstacion2.Giro == true &&
                        hiloAdq.ThreadState == System.Threading.ThreadState.Unstarted)
                    {
                        hiloAdq.Start();

                        IDAdq = Estaciones.eEstacion2.IDDisco;
                        Estaciones.sEstacion2.Estado = false;
                        Estaciones.sEstacion2.Midiendo = true;

                        Console.WriteLine("INS 2 - Midiendo");
                    }

                    // Reset de marca finalizado 
                    if (Estaciones.sEstacion2.Finalizado == true &&
                       Estaciones.sEstacion2.Midiendo == false)
                    {
                        Estaciones.sEstacion2.Finalizado = false;

                        Console.WriteLine("INS 2 - Quitando marca finalizado");
                    }

                    // Condicion fin Adquisicion
                    if (Estaciones.sEstacion2.Midiendo == true && // Si está en proceso de medicion
                        hiloAdq.ThreadState == System.Threading.ThreadState.Stopped) // Y se ha terminado de Adquirir
                    {
                        hiloAdq = new Thread(hiloAdq_start);

                        hiloGuard = new Thread(hiloGuard_start);
                        hiloGuard.Start();

                        IDProc = IDAdq;
                        hiloProc = new Thread(hiloProc_start);
                        hiloProc.Start();

                        Estaciones.sEstacion2.Midiendo = false;
                        Estaciones.sEstacion2.Giro = false;
                        Estaciones.sEstacion2.Finalizado = true;

                        Console.WriteLine("INS 2 - Procesando");
                    }

                    // Condicion fin Procesamiento
                    if (ResultadoDisponible)
                    {
                        ResultadoDisponible = false;

                        Estaciones.sEstacion2.IDCalculado = IDProc;
                        Estaciones.sEstacion2.Calculado = true;
                        Estaciones.sEstacion2.Finalizado = false;

                        NumDiscosAnalizados_E2++;
                        if (Estaciones.sEstacion2.Resultado != 1)
                            NumDiscosRechazados_E2++;

                        Console.WriteLine("INS 2 - Envia Datos: " + Estaciones.sEstacion2.IDCalculado + ", " + Estaciones.sEstacion2.Resultado);
                    }

                    // ACK de los datos de procesamiento
                    if (Estaciones.sEstacion2.Calculado == true &&
                        Estaciones.eEstacion2.DatosGuardados == true)
                    {
                        Estaciones.sEstacion2.IDCalculado = 0;
                        Estaciones.sEstacion2.Resultado = 0;
                        Estaciones.sEstacion2.Calculado = false;

                        Console.WriteLine("INS 2 - ACK Datos");
                    }
                }
                // Ciclo patronaje
                else if(Estados.OrdenPatronaje && Estados.MANAUTO && Estados.Confirmacion_PS)
                {
                    // Si el puesto está listo para adquirir
                    if (!Estaciones.sEstacion2.Midiendo &&
                    Estaciones.sEstacion2.Estado == false &&
                    EXEN_Conexion.PerfilometrosConectados[3] != null && EXEN_Conexion.PerfilometrosConectados[3].isOpen() &&
                    EXEN_Conexion.PerfilometrosConectados[4] != null && EXEN_Conexion.PerfilometrosConectados[4].isOpen())
                    {
                        Estaciones.sEstacion2.Estado = true;

                        Console.WriteLine("INS 2 - Preparado");
                    }

                    // Orden de incio de giro
                    if (Estaciones.sEstacion2.Estado == true &&
                        Estaciones.sEstacion2.Giro == false &&
                        Estaciones.eEstacion2.IniciarMedida == true)
                    {
                        Estaciones.sEstacion2.Giro = true;

                        Console.WriteLine("INS 2 - Orden de giro");
                    }

                    // Orden de incio de medida
                    if (Estaciones.sEstacion2.Giro == true &&
                        Estaciones.sEstacion2.Midiendo == false &&
                        Estaciones.eEstacion2.Giro == true &&
                        hiloAdq.ThreadState == System.Threading.ThreadState.Unstarted &&
                        (hiloGuardPat.ThreadState == ThreadState.Stopped ||
                        hiloGuardPat.ThreadState == ThreadState.Unstarted))
                    {
                        hiloAdq.Start();

                        IDAdq = contadorCapsPatron + 1;
                        Estaciones.sEstacion2.Estado = false;
                        Estaciones.sEstacion2.Midiendo = true;

                        Console.WriteLine("INS 2 - Midiendo");
                    }

                    // Condicion fin Adquisicion
                    if (Estaciones.sEstacion2.Midiendo == true && // Si está en proceso de medicion
                        hiloAdq.ThreadState == System.Threading.ThreadState.Stopped) // Y se ha terminado de Adquirir
                    {
                        hiloAdq = new Thread(hiloAdq_start);

                        hiloGuardPat = new Thread(hiloGuardPat_start);
                        hiloGuardPat.Start();

                        Estaciones.sEstacion2.Midiendo = false;

                        contadorCapsPatron++;
                        Console.WriteLine("INS 2 - Fin adquisición " + contadorCapsPatron);

                        if (contadorCapsPatron >= NumCapturasPatron)
                        {
                            hiloProcPat = new Thread(hiloProcPat_start);
                            hiloProcPat.Start();

                            Estaciones.sEstacion2.Giro = false;
                            Estaciones.sEstacion2.Finalizado = true;

                            Console.WriteLine("INS 2 - Procesando capturas patrón");
                        }
                    }

                    // Condicion fin Procesamiento patrón
                    if (ResultadoDisponible)
                    {
                        ResultadoDisponible = false;

                        Estaciones.sEstacion2.Finalizado = false;

                        hiloProcPat = new Thread(hiloProcPat_start);
                        Console.WriteLine("INS 2 - Fin proceso capturas patrón");
                    }
                }

                // bit de vida APP
                if (sw.ElapsedMilliseconds >= millisEntrePulsosDeVidaApp)
                {
                    Estaciones.sEstacion2.EstadoAPP = !Estaciones.sEstacion2.EstadoAPP;
                    sw.Restart();
                }

                con.escrituraPLCE2();
            }
        }

        private void tbAlarmas_Click(object sender, EventArgs e)
        {
            this.SuspendLayout();
            tbAlarmas.SelectionLength = 0;

            if (tbAlarmasSizeOrig == tbAlarmas.Size)
            {
                tbAlarmas.Parent = panelContenedor;
                tbAlarmas.Size = new Size(tbAlarmas.Size.Width, panel7.Location.Y + tbAlarmas.Location.Y + tbAlarmas.Size.Height - panelformularios.Location.Y - 4);
                tbAlarmas.Location = new Point(tbAlarmas.Location.X + panelformularios.Location.X, panelformularios.Location.Y + 4);
            }
            else
            {
                tbAlarmas.Parent = tbAlarmasParentOrig;
                tbAlarmas.Size = tbAlarmasSizeOrig;
                tbAlarmas.Location = tbAlarmasLocationOrig;
            }

            tbAlarmas.BringToFront();
            this.ResumeLayout();
            this.PerformLayout();
        }

        private void bBypassE1_Click(object sender, EventArgs e)
        {
            con.lDatosHMI();
            Estados.BypassEstacion1 = !Estados.BypassEstacion1;
            con.eDatosHMI();
        }

        private void bBypassE2_Click(object sender, EventArgs e)
        {
            con.lDatosHMI();
            Estados.BypassEstacion2 = !Estados.BypassEstacion2;
            con.eDatosHMI();
        }

        private void bResetContE1_Click(object sender, EventArgs e)
        {
            NumDiscosAnalizados_E1 = 0;
            NumDiscosRechazados_E1 = 0;
            FechaResetContador_E1 = DateTime.Now;
        }

        private void bResetContE2_Click(object sender, EventArgs e)
        {
            NumDiscosAnalizados_E2 = 0;
            NumDiscosRechazados_E2 = 0;
            FechaResetContador_E2 = DateTime.Now;
        }

        private void bEntrada_Click(object sender, EventArgs e)
        {
            if (formabierto != "Entrada")
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bEntrada.BackColor = Color.FromArgb(12, 61, 92);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario<Entrada>();
            }
        }

        private void bConfigGral_Click(object sender, EventArgs e)
        {
            if (formabierto != "Configuracion" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bEntrada.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(12, 61, 92);
                AbrirFormulario<Configuracion>();
            }
        }

        private void bResolProblemas_Click(object sender, EventArgs e)
        {
            if (formabierto != "ResolProblemas")
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bEntrada.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario<ResolProblemas>();
            }
        }

        private void bDesactivarSalida_Click(object sender, EventArgs e)
        {
            con.lDatosHMI();
            Estados.DesactivarSalida = !Estados.DesactivarSalida;
            if (Estados.DesactivarSalida) Estados.DesactivarRechazo = false;
            con.eDatosHMI();
        }

        private void bControlUsuarios_Click(object sender, EventArgs e)
        {
            GestionUsuarios f = new GestionUsuarios();
            f.ShowDialog();
        }

        private void ActualizarBBDD_Tick(object sender, EventArgs e)
        {
            new Task(() => db.ActualizarEstadoMaquina()).Start();
        }

        private void bAjusteP2_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteP2" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario<AjusteP2>();
            }
        }

        private void bAjusteP3_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteP3" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario<AjusteP3>();
            }
        }

        private void bAjusteP4_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteP4" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario<AjusteP4>();
            }
        }

        private void bAjusteP5_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteP5" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bRobot.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(12, 61, 92);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario<AjusteP5>();
            }
        }

        private void bDesactivarRechazo_Click(object sender, EventArgs e)
        {
            con.lDatosHMI();
            Estados.DesactivarRechazo = !Estados.DesactivarRechazo;
            if (Estados.DesactivarRechazo) Estados.DesactivarSalida = false;
            con.eDatosHMI();
        }

        private void lCambioRef_Click(object sender, EventArgs e)
        {
            // Confirmamos el cambio de referncia
            if (aux.EstadoReferenciaCambiada == 2)
                aux.EstadoReferenciaCambiada = 0;
        }

        private void bVaciarIsla_Click(object sender, EventArgs e)
        {
            con.lDatosHMI();
            Estados.VaciarIsla = !Estados.VaciarIsla;
            con.eDatosHMI();
        }

        private void bParoControlado_Click(object sender, EventArgs e)
        {
            con.lDatosHMI();
            Estados.ParoControlado = !Estados.ParoControlado;
            con.eDatosHMI();
        }

        private void ActualizarAvisosHMI()
        {
            
            byte[] bytes = new byte[2];
            byte[] bytes_anteriores = new byte[2];


            for (int i = 0, j; i < HMIAlarmas.Alarma.Length; i++)
            {
                if (HMIAlarmas.Alarma[i] != AlarmasVisualizadas[i])
                {
                    AlarmasVisualizadas[i] = HMIAlarmas.Alarma[i];

                    bytes = S7.Net.Types.Word.ToByteArray(HMIAlarmas.Alarma[i]);

                    for (j = 0; j < 16 && j + i * 16 < TextoAlarmas.Length; j++)
                       if (bytes[1 - j / 8].SelectBit(j % 8) && !tbAlarmas.Lines.Contains(TextoAlarmas[j + i * 16]))
                            tbAlarmas.Lines = tbAlarmas.Lines.Append(TextoAlarmas[j + i * 16]).ToArray();
                }
            }


            for (int i = 0, j; i < HMIAlarmas.Warnings.Length; i++)
            {
                if (HMIAlarmas.Warnings[i] != WarningsVisualizados[i])
                {
                    bytes = S7.Net.Types.Word.ToByteArray(HMIAlarmas.Warnings[i]);
                    bytes_anteriores = S7.Net.Types.Word.ToByteArray(WarningsVisualizados[i]);
                    WarningsVisualizados[i] = HMIAlarmas.Warnings[i];
                    
                    
                    for (j = 0; j < 16 && j + i * 16< TextoWarnings.Length; j++)
                        if (bytes[1 - j / 8].SelectBit(j % 8) ^ bytes_anteriores[1 - j / 8].SelectBit(j % 8))
                        {
                            if(bytes[1 - j / 8].SelectBit(j % 8))
                                tbAlarmas.Lines = tbAlarmas.Lines.Append(TextoWarnings[j + i * 16]).ToArray();
                            else
                            {
                                List<string> temp = tbAlarmas.Lines.ToList();


                                while (temp.Remove(TextoWarnings[j + i * 16]))
                                { }
                                tbAlarmas.Lines = temp.ToArray();
                                temp.Clear();
                            }
                        }
                }
            }

        }

        private void ActualizarAvisosAplicacion()
        {
            semafAlarmasApp.Wait();

            for (int i = 0; i < TextoAlarmasApp.Length; i ++)
            {
                if (!tbAlarmas.Lines.Contains(TextoAlarmasApp[i]))
                    tbAlarmas.Lines = tbAlarmas.Lines.Append(TextoAlarmasApp[i]).ToArray();
            }
                

            TextoAlarmasApp = new string[0];

            semafAlarmasApp.Release();
        }

    }
}
