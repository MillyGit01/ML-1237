using AT.cx.NET;
using Emgu.CV;
using EXEN;
using Microsoft.EntityFrameworkCore;
using S7.Net;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Windows.Markup;
using static EXEN.EXEN_Procesamiento;

namespace Inspeccion_de_poros
{
    public partial class FormMenuPrincipal : Form
    {
        private readonly ApplicationDBContext _context;
        private Ciclos _ciclos;
        private CancellationTokenSource _ctsCiclo1, _ctsCiclo2, _ctsPLC;
        private Task _tCicloEst1, _tCicloEst2, _PLCTask;
        private bool _plcStarted;
        private Stopwatch _swVida = Stopwatch.StartNew();

        // Modo de pruebas
        public static bool _pruebas;
        private bool _visualPanelPruebas;

        //Constructor
        public FormMenuPrincipal(ApplicationDBContext context)
        {
            _context = context;
            _ciclos = new Ciclos();

            InitializeComponent();
            //Estas lineas eliminan los parpadeos del formulario o controles en la interfaz grafica (Pero no en un 100%)
            this.SetStyle(ControlStyles.ResizeRedraw, true);
            this.DoubleBuffered = true;

            // Variables globales de perfilometros
            EXEN_Adquisicion.semafCapINS1 = new SemaphoreSlim(1);
            EXEN_Adquisicion.semafCapINS2 = new SemaphoreSlim(1);

            //inicialización de los avisos
            InitAvisos();
            semafAlarmasApp = new SemaphoreSlim(1);

            // Conexión con la BBDD
            db.AbrirConexion();
            new Task(() =>
            {
                while (Application.OpenForms.Count == 0) { }
                db.LeerEstadoMaquina();
                ActualizarParametrosDesdeBBDD();
            }).Start();

            this.Shown += FormMenuPrincipal_Shown;
            this.Load += FormMenuPrincipal_Load;

            // Mensaje de APP Iniciada
            aux.AnadirAlarma("APLICACIÓN INICIADA. Pulsar Reset para borrar mensajes.");

            dgResultadosPruebas.AutoGenerateColumns = true;
            dgResultadosPruebas.DataSource = _rows;
        }
        [DllImport("user32.DLL", EntryPoint = "ReleaseCapture")]
        private extern static void ReleaseCapture();
        [DllImport("user32.DLL", EntryPoint = "SendMessage")]
        private extern static void SendMessage(System.IntPtr hWnd, int wMsg, int wParam, int lParam);

        // para caducidad de sesión
        System.Diagnostics.Stopwatch swSesion = new System.Diagnostics.Stopwatch();
        public static int TiempoInicioSesion_milisegundos = 30 * 60 * 1000;
        public static bool login = false;
        public static string usuario = "";

        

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
        //private readonly SemaphoreSlim _connectLock = new(1, 1);

        //PLC1237
        public static Plc PLC_Poros = new Plc(CpuType.S71200, "192.168.0.15", 0, 1);
        //PLC Oficina
        //public static Plc PLC_Poros = new Plc(CpuType.S71200, "192.168.0.132", 0, 1);
        public PCPLC entradasPLC = new PCPLC();
        public PLCPC salidasPLC = new PLCPC();
        public ConPLC con = new ConPLC();
        public static bool PLC_responde = true;
        private async Task ComprobarPLCAsync(CancellationToken ct)
        {

            int intervalo = 1000;
            _swVida.Restart();

            while (!ct.IsCancellationRequested)
            {
                try
                {
                    intervalo = await ConsultaPLCAsync(ct); // 100 si OK, 1000 si no

                    if (_swVida.ElapsedMilliseconds > 6000)
                    {
                        aux.AnadirAlarma("SE PERDIÓ LA COMUNICACIÓN CON EL PLC");
                        _swVida.Restart(); // evita spam
                    }
                }
                catch (OperationCanceledException) { break; }
                catch { intervalo = 1000; }

                try { await Task.Delay(intervalo, ct); }
                catch (OperationCanceledException) { break; }
            }
        }

        private readonly SemaphoreSlim _plcOpenLock = new SemaphoreSlim(1);
        private bool _hbSent = false;
        private async Task<int> ConsultaPLCAsync(CancellationToken ct)
        {
            int nextInterval = 1000;

            try
            {
                await _plcOpenLock.WaitAsync(ct);
                if (PLC_Poros == null)
                    PLC_Poros = new Plc(CpuType.S71200, "192.168.0.15", 0, 1);

                // —— Open (evita timeouts “fantasma” reutilizando el mismo objeto) ——
                if (!PLC_Poros.IsConnected)
                {
                    // Si usas un wrapper de timeout, al cancelar SIEMPRE cierra y recrea el Plc.
                    await Task.Run(() => PLC_Poros.Open(), ct);
                    // Si aquí lanza, caerás en catch -> UI rojo.
                }

                // —— LECTURA ——
                var data = await Task.Run(
                    () => PLC_Poros.ReadBytes(DataType.DataBlock, 151, 0, 70), ct);
                con.lecturaPLC(data); // esto actualiza ConPLC.EstadoPLC (eco desde PLC)

                // —— ECO OK: el PLC ya igualó lo que envié la última vez ——
                if (ConPLC.EstadoPLC != ConPLC.EstadoAPP)
                {
                    _swVida.Restart();
                }

                // —— ENVÍO SIGUIENTE LATIDO ——
                bool nextBeat = !_hbSent;
                ConPLC.EstadoAPP = nextBeat; // valor que quiero que el PLC copie
                con.escrituraPLC();          // escribe al PLC
                _hbSent = nextBeat;

                // —— UI OK ——
                nextInterval = 100;
                if (!IsDisposed && IsHandleCreated)
                    BeginInvoke((Action)(() =>
                    {
                        iEstCom.BackColor = Color.GreenYellow;
                        iEstCom.ForeColor = Color.Black;
                        iEstCom.Text = "PLC conectado";
                    }));
            }
            catch (TimeoutException)
            {
                if (!IsDisposed && IsHandleCreated)
                    BeginInvoke((Action)(() =>
                    {
                        iEstCom.BackColor = Color.Orange;
                        iEstCom.ForeColor = Color.Black;
                        iEstCom.Text = "Timeout PLC";
                    }));
            }
            catch
            {
                if (!IsDisposed && IsHandleCreated)
                    BeginInvoke((Action)(() =>
                    {
                        iEstCom.BackColor = Color.Tomato;
                        iEstCom.ForeColor = Color.White;
                        iEstCom.Text = "PLC no conectado";
                    }));

                // Limpieza mínima si algo fue mal al abrir:
                try { PLC_Poros?.Close(); } catch { }
                try { (PLC_Poros as IDisposable)?.Dispose(); } catch { }
                PLC_Poros = null;
            }
            finally
            {
                _plcOpenLock.Release();
            }

            return nextInterval;
        }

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
        private async void btnCerrar_Click(object sender, EventArgs e)
        {
            try
            {
                _ctsPLC?.Cancel();
                if (_PLCTask != null)
                    await Task.WhenAny(_PLCTask, Task.Delay(2000));
            }
            catch { }
            finally
            {
                try { PLC_Poros?.Close(); } catch { }
                try { (PLC_Poros as IDisposable)?.Dispose();} catch { }
                PLC_Poros = null;

                _ctsPLC?.Dispose();
                _ctsPLC = null;
            }

            try
            {
                _ctsCiclo1?.Cancel();
                _ctsCiclo2?.Cancel();

                var tasks = new List<Task>();
                if (_tCicloEst1 != null) tasks.Add(_tCicloEst1);
                if (_tCicloEst2 != null) tasks.Add(_tCicloEst2);

                if (tasks.Count > 0)
                {
                    // Espera a que terminen o timeout de 2 segundos
                    var finished = await Task.WhenAny(Task.WhenAll(tasks), Task.Delay(2000));
                    // si no terminaron en 2 s, seguimos cerrando igualmente
                }
            }
            catch
            {
                // ignora
            }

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
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                formabierto = "FormMenuPrincipal";
            }
        }

        private void bZona1_Click(object sender, EventArgs e)
        {
            if (formabierto != "Estacion1")
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(12, 61, 92);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario(new Estacion1(_context));
            }
        }

        private void bZona2_Click(object sender, EventArgs e)
        {
            if (formabierto != "Estacion2")
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(12, 61, 92);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario(new Estacion2(_context));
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
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario(new Historico());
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
                    //panelformularios.Controls.OfType<FormMenuPrincipal>().FirstOrDefault().Close();
                    break;
                case "Estacion1":
                    panelformularios.Controls.OfType<Estacion1>().FirstOrDefault().Close();
                    break;
                case "Estacion2":
                    panelformularios.Controls.OfType<Estacion2>().FirstOrDefault().Close();
                    break;
                case "Historico":
                    panelformularios.Controls.OfType<Historico>().FirstOrDefault().Close();
                    break;
                case "ResolProblemas":
                    panelformularios.Controls.OfType<ResolProblemas>().FirstOrDefault().Close();
                    break;
                case "AjusteZona1":
                    panelformularios.Controls.OfType<AjusteZona1>().FirstOrDefault().Close();
                    break;
                case "AjusteZona2":
                    panelformularios.Controls.OfType<AjusteZona2>().FirstOrDefault().Close();
                    break;
                case "AjusteZona3":
                    panelformularios.Controls.OfType<AjusteZona3>().FirstOrDefault().Close();
                    break;
                case "AjusteZona4":
                    panelformularios.Controls.OfType<AjusteZona4>().FirstOrDefault().Close();
                    break;
                case "AjusteZona5":
                    panelformularios.Controls.OfType<AjusteZona5>().FirstOrDefault().Close();
                    break;
                case "AjusteZona6":
                    panelformularios.Controls.OfType<AjusteZona6>().FirstOrDefault().Close();
                    break;
                case "AjusteZona7":
                    panelformularios.Controls.OfType<AjusteZona7>().FirstOrDefault().Close();
                    break;
                case "AjusteZona8":
                    panelformularios.Controls.OfType<AjusteZona8>().FirstOrDefault().Close();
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

        private void bReset_MouseDown(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            tbAlarmas.Lines = new string[0];
            AlarmasVisualizadas = new ushort[AlarmasVisualizadas.Length];
            WarningsVisualizados = new ushort[WarningsVisualizados.Length];
            con.eDatosHMI();
        }

        public void AbrirFormulario(Form formulario) 
        {
            var yaAbierto = panelformularios.Controls
                            .OfType<Form>()
                            .FirstOrDefault(f => f.GetType() == formulario.GetType());
            //Busca en la colecion el formulario
            //si el formulario/instancia no existe

            if (yaAbierto == null)
            {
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
            else
            {
                formabierto = yaAbierto.Text;
                yaAbierto.BringToFront();
            }
        }
        
        private void CloseForms(object sender, FormClosedEventArgs e)
        {
            if (Application.OpenForms["FormMenuPrincipal"] == null)
                bHome.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["Estacion1"] == null)
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["Inspeccion2"] == null)
                bZona2.BackColor = Color.FromArgb(4, 41, 68);

            if (Application.OpenForms["Historico"] == null)
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);

            if (Application.OpenForms["AjusteP1"] == null)
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["AjusteP2"] == null)
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["AjusteP3"] == null)
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["AjusteP4"] == null)
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
            if (Application.OpenForms["AjusteP5"] == null)
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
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


        // Búfer de última detección (escrito por el hilo de análisis, leído por el Timer)
        private readonly object _lock = new object();
        private analisisDefectos[][] _ultimaMatriz;  // snapshot más reciente

        // Fuente de datos para el DataGridView
        private readonly BindingList<DefectoPruebas> _rows = new BindingList<DefectoPruebas>();

        private void ActualizarPantalla_Tick(object sender, EventArgs e)
        {
            ActualizarPantalla.Stop();
            SuspendLayout();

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

            // TextoAlarmas
            ActualizarAvisosHMI();
            ActualizarAvisosAplicacion();

            // Lo de la pantalla pcpal si está abierto el home
            if (formabierto == "FormMenuPrincipal")
            {
                // Info Puesto 1
                {
                    lIdE1.Text = "ID: " + Estaciones.eEstacion1.IDDisco;
                    if (Estaciones.sEstacion1.Midiendo)
                    {
                        lInsE1E1.BackColor = Color.GreenYellow;
                        lInsE1E1.ForeColor = Color.Black;
                    }
                    else
                    {
                        lInsE1E1.BackColor = Color.LightGray;
                        lInsE1E1.ForeColor = Color.Black;
                    }
                    
                    if (Estaciones.sEstacion1.Resultado == 3)
                    {
                        lResE1E1.BackColor = Color.GreenYellow;
                        lResE1E1.ForeColor = Color.Black;
                    }
                    else if (Estaciones.sEstacion1.Resultado == 1)
                    {
                        lResE1E1.BackColor = Color.Tomato;
                        lResE1E1.ForeColor = Color.White;
                    }
                    else
                    {
                        lResE1E1.BackColor = Color.LightGray;
                        lResE1E1.ForeColor = Color.Black;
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
                    lIdE2.Text = "ID: " + Estaciones.eEstacion2.IDDisco;
                    if (Estaciones.sEstacion2.Midiendo)
                    {
                        lInsE2E2.BackColor = Color.GreenYellow;
                        lInsE2E2.ForeColor = Color.Black;
                    }
                    else
                    {
                        lInsE2E2.BackColor = Color.LightGray;
                        lInsE2E2.ForeColor = Color.Black;
                    }

                    if (Estaciones.sEstacion2.Resultado == 3)
                    {
                        lResE2E2.BackColor = Color.GreenYellow;
                        lResE2E2.ForeColor = Color.Black;
                    }
                    else if (Estaciones.sEstacion2.Resultado == 1)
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

                // Contador diario
                {
                    try
                    {
                        using (var context = new ApplicationDBContext())
                        {
                            var discosTotal = context.Inspecciones.Where(x => x.Fecha > (FechaResetContadorDia > DateTime.Today ? FechaResetContadorDia : DateTime.Today));
                            int discosRech = discosTotal.Where(x => x.Resultado == false).Count();

                            lContTotal.Text = discosTotal.Count().ToString();
                            lContRech.Text = discosRech.ToString();
                            lHoraReset.Text = "Hora reset: " + FechaResetContadorDia.Hour.ToString() + ":" + FechaResetContadorDia.Minute.ToString("00");
                        }
                    }
                    catch
                    {
                    }
                }

                // Pruebas
                {
                    if (_pruebas == false)
                        _rows.Clear();
                }


                // Info Patrones
                /*
                {
                    if (Estados.DeteccionDiscoParkingArriba && Estados.DeteccionDiscoParkingAbajo)
                        pbPatrones.ImageLocation = aux.pathRecursosHMI + "\\PARKING LLENO.png";
                    if (!Estados.DeteccionDiscoParkingArriba && Estados.DeteccionDiscoParkingAbajo)
                        pbPatrones.ImageLocation = aux.pathRecursosHMI + "\\PARKING SOLO 350.png";
                    if (Estados.DeteccionDiscoParkingArriba && !Estados.DeteccionDiscoParkingAbajo)
                        pbPatrones.ImageLocation = aux.pathRecursosHMI + "\\PARKING SOLO 320.png";
                    if (!Estados.DeteccionDiscoParkingArriba && !Estados.DeteccionDiscoParkingAbajo)
                        pbPatrones.ImageLocation = aux.pathRecursosHMI + "\\PARKING VACIO.png";
                }*/

            }
            ResumeLayout();
            PerformLayout();
            ActualizarPantalla.Start();
        }//Fin de timer actualizar pantalla

        public string CrearDirectorio() 
        {
            // Recogemos la fecha actual
            DateTime fecha = DateTime.Now;

            // Creamos la ruta de la carpeta. 
            // Primero carpeta del día, luego carpeta del momento (H+min+seg)
            string NombreCarpeta = DirectorioGuardado + "\\" +
                fecha.ToString("yyyyMMdd") + "\\" +
                fecha.ToString("HHmmss");
            try
            {
                // Creamos la carpeta
                Directory.CreateDirectory(NombreCarpeta);
                return NombreCarpeta;
            }
            catch (Exception ex)
            {
                aux.AnadirAlarma("Excepción creando carpeta: " + ex.Message);
                return "Error";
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

        private void bConfigGral_Click(object sender, EventArgs e)
        {
            if (formabierto != "Configuracion" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(12, 61, 92);
                AbrirFormulario(new Configuracion());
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
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario(new ResolProblemas());
            }
        }

        private void bControlUsuarios_Click(object sender, EventArgs e)
        {
            GestionUsuarios f = new GestionUsuarios();
            f.ShowDialog();
        }

        private void ActualizarBBDD_Tick(object sender, EventArgs e)
        {
            new Task(() => db.ActualizarEstadoMaquina()).Start();
            // Creamos la carpeta del día si no se ha reiniciado la app
            Ciclos.NombreCarpeta = Path.Combine(DirectorioGuardado, DateTime.Now.ToString("yyyyMMdd"));
            Directory.CreateDirectory(Ciclos.NombreCarpeta);
        }
        private void bAjusteP1_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteZona1" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario(new AjusteZona1());
            }
        }

        private void bAjusteP2_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteZona2" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario(new AjusteZona2());
            }
        }

        private void bAjusteP3_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteZona3" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario(new AjusteZona3());
            }
        }

        private void bAjusteP4_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteZona4" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario(new AjusteZona4());
            }
        }
        private void bAjusteP5_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteZona5" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario(new AjusteZona5());
            }
        }
        private void bAjusteP6_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteZona6" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario(new AjusteZona6());
            }
        }

        private void bAjusteP7_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteZona7" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(12, 61, 92);
                bAjusteP8.BackColor = Color.FromArgb(4, 41, 68);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario(new AjusteZona7());
            }
        }

        private void bAjusteP8_Click(object sender, EventArgs e)
        {
            if (formabierto != "AjusteZona8" && aux.CheckLogIn())
            {
                cerrarForm();
                bHome.BackColor = Color.FromArgb(4, 41, 68);
                bZona1.BackColor = Color.FromArgb(4, 41, 68);
                bZona2.BackColor = Color.FromArgb(4, 41, 68);
                bHistorico.BackColor = Color.FromArgb(4, 41, 68);
                bResolProblemas.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP1.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP2.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP3.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP4.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP5.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP6.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP7.BackColor = Color.FromArgb(4, 41, 68);
                bAjusteP8.BackColor = Color.FromArgb(12, 61, 92);
                bConfigGral.BackColor = Color.FromArgb(4, 41, 68);
                AbrirFormulario(new AjusteZona8());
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

        private void FormMenuPrincipal_Shown(object sender, EventArgs e)
        {
            if (_plcStarted) return;
            _plcStarted = true;

            _ctsPLC = new CancellationTokenSource();
            _PLCTask = Task.Run(() => ComprobarPLCAsync(_ctsPLC.Token));

            // Inicio de hilos para ciclos estaciones

            _ctsCiclo1 = new CancellationTokenSource();
            _ctsCiclo2 = new CancellationTokenSource();

            _tCicloEst1 = Task.Factory
                .StartNew(() => _ciclos.Ciclo_Est1(EXEN_Adquisicion.semafCapINS1, _ctsCiclo1.Token), _ctsCiclo1.Token,
                TaskCreationOptions.LongRunning,   // hilo dedicado
                TaskScheduler.Default)
                .Unwrap();
            _tCicloEst2 = Task.Factory
                .StartNew(() => _ciclos.Ciclo_Est2(EXEN_Adquisicion.semafCapINS2, _ctsCiclo2.Token), _ctsCiclo2.Token,
                TaskCreationOptions.LongRunning,   // hilo dedicado
                TaskScheduler.Default)
                .Unwrap();
        }

        private void FormMenuPrincipal_Load(object sender, EventArgs e)
        {
            
        }

        private async void bPruebaCantos_Click(object sender, EventArgs e)
        {
            bPruebaCantos.Enabled = false;
            Cursor = Cursors.WaitCursor;
            try
            {
                // Ejecuta el análisis en segundo plano
                await Task.Run(() => PruebasOffline(0));
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error en el análisis: " + ex.Message);
            }
            finally
            {
                Cursor = Cursors.Default;
                bPruebaCantos.Enabled = true;
            }

            
        }
        private async void bPruebaGorro_Click(object sender, EventArgs e)
        {
            bPruebaGorro.Enabled = false;
            Cursor = Cursors.WaitCursor;
            try
            {
                // Ejecuta el análisis en segundo plano
                await Task.Run(() => PruebasOffline(1));
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error en el análisis: " + ex.Message);
            }
            finally
            {
                Cursor = Cursors.Default;
                bPruebaGorro.Enabled = true;
            }
        }

        private async void bPruebaPista_Click(object sender, EventArgs e)
        {
            bPruebaPista.Enabled = false;
            Cursor = Cursors.WaitCursor;
            try
            {
                // Ejecuta el análisis en segundo plano
                await Task.Run(() => PruebasOffline(2));
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error en el análisis: " + ex.Message);
            }
            finally
            {
                Cursor = Cursors.Default;
                bPruebaPista.Enabled = true;
            }
        }

        private async void bPruebaTaladros_Click(object sender, EventArgs e)
        {
            bPruebaTaladros.Enabled = false;
            Cursor = Cursors.WaitCursor;
            try
            {
                // Ejecuta el análisis en segundo plano
                await Task.Run(() => PruebasOffline(3));
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error en el análisis: " + ex.Message);
            }
            finally
            {
                Cursor = Cursors.Default;
                bPruebaTaladros.Enabled = true;
            }
        }

        private async void bPruebaInf45_Click(object sender, EventArgs e)
        {
            bPruebaInf45.Enabled = false;
            Cursor = Cursors.WaitCursor;
            try
            {
                // Ejecuta el análisis en segundo plano
                await Task.Run(() => PruebasOffline(7));
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error en el análisis: " + ex.Message);
            }
            finally
            {
                Cursor = Cursors.Default;
                bPruebaInf45.Enabled = true;
            }
        }

        private async void bPruebaInfTaladros_Click(object sender, EventArgs e)
        {
            bPruebaInfTaladros.Enabled = false;
            Cursor = Cursors.WaitCursor;
            try
            {
                // Ejecuta el análisis en segundo plano
                await Task.Run(() => PruebasOffline(6));
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error en el análisis: " + ex.Message);
            }
            finally
            {
                Cursor = Cursors.Default;
                bPruebaInfTaladros.Enabled = true;
            }
        }

        private async void bPruebaInfFrenado_Click(object sender, EventArgs e)
        {
            bPruebaInfFrenado.Enabled = false;
            Cursor = Cursors.WaitCursor;
            try
            {
                // Ejecuta el análisis en segundo plano
                await Task.Run(() => PruebasOffline(5));
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error en el análisis: " + ex.Message);
            }
            finally
            {
                Cursor = Cursors.Default;
                bPruebaInfFrenado.Enabled = true;
            }
        }

        private void bResetContDia_Click(object sender, EventArgs e)
        {
            FechaResetContadorDia = DateTime.Now;
        }

        private void bResetE2_Click(object sender, EventArgs e)
        {
            Estaciones.ResetCiclo2 = true;
        }

        private void tsPanelPruebas_CheckedChanged(object sender, EventArgs e)
        {
            _visualPanelPruebas = tsPanelPruebas.Checked;
            pPruebas.Visible = _visualPanelPruebas;
        }

        private void bResetE1_Click(object sender, EventArgs e)
        {
            Estaciones.ResetCiclo1 = true;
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

        private void PruebasOffline(int perf)
        {
            ActualizarParametrosDesdeBBDD();
            byte resultado = 0;
            _pruebas = true;
            Directory.CreateDirectory(Ciclos.NombreCarpeta + "\\1");
            DefectosListos -= OnDefectosListos; // evitar dobles suscripciones
            DefectosListos += OnDefectosListos;
            string DirectorioOrigen = Environment.MachineName == "LAPTOP-A9VDML27" ? "C:\\01_Pruebas\\" : "D:\\01_Pruebas\\";

            try 
            {
                switch (perf)
                {
                    case 0:
                        EXEN_Adquisicion.CapINS1 = EXEN_Adquisicion.CapturarOffline(DirectorioOrigen + "0.tiff");
                        resultado = Procesar_INS1_auto(EXEN_Adquisicion.CapINS1[0].Clone(), 1, 0, true);
                        break;
                    case 1:
                        EXEN_Adquisicion.CapINS1 = EXEN_Adquisicion.CapturarOffline(DirectorioOrigen + "1.tiff");
                        resultado = Procesar_INS1_auto(EXEN_Adquisicion.CapINS1[1].Clone(), 1, 1, true);
                        break;
                    case 2:
                        EXEN_Adquisicion.CapINS1 = EXEN_Adquisicion.CapturarOffline(DirectorioOrigen + "2.tiff");
                        resultado = Procesar_INS1_auto(EXEN_Adquisicion.CapINS1[2].Clone(), 1, 2, true);
                        break;
                    case 3:
                        EXEN_Adquisicion.CapINS1 = EXEN_Adquisicion.CapturarOffline(DirectorioOrigen + "3.tiff");
                        resultado = Procesar_INS1_auto(EXEN_Adquisicion.CapINS1[3].Clone(), 1, 3, true);
                        break;
                    case 5:
                        EXEN_Adquisicion.CapINS1 = EXEN_Adquisicion.CapturarOffline(DirectorioOrigen + "5.tiff");
                        resultado = Procesar_INS2_auto(EXEN_Adquisicion.CapINS1[5].Clone(), 1, 1, true);
                        break;
                    case 6:
                        EXEN_Adquisicion.CapINS1 = EXEN_Adquisicion.CapturarOffline(DirectorioOrigen + "6.tiff");
                        resultado = Procesar_INS2_auto(EXEN_Adquisicion.CapINS1[6].Clone(), 1, 2, true);
                        break;
                    case 7:
                        EXEN_Adquisicion.CapINS1 = EXEN_Adquisicion.CapturarOffline(DirectorioOrigen + "7.tiff");
                        resultado = Procesar_INS2_auto(EXEN_Adquisicion.CapINS1[7].Clone(), 1, 3, true);
                        break;
                    default:
                        aux.AnadirAlarma("Prueba offline no implementada");
                        break;
                }
            }
            catch
            {
                aux.AnadirAlarma("Error en la prueba offline");
            }
            finally
            {
                DefectosListos -= OnDefectosListos;
            }
        }

        private void OnDefectosListos(analisisDefectos[][] def)
        {
            if (InvokeRequired)
            {
                BeginInvoke(new Action(() => OnDefectosListos(def)));
                return;
            }

            // Ya en hilo UI: proyecta y pinta
            var nuevos = Proyectar(def);   // crea List<DefectoPruebas> SIN tocar la UI
            AplicarAlGrid(nuevos);         // modifica _rows / DataGridView (solo UI)
        }

        private static List<DefectoPruebas> Proyectar(analisisDefectos[][] snapshot)
        {
            var nuevos = new List<DefectoPruebas>();
            if (snapshot == null) return nuevos;

            for (int roi = 0; roi < snapshot.Length; roi++)
            {
                var lista = snapshot[roi];
                if (lista == null) continue;

                for (int i = 0; i < lista.Length; i++)
                {
                    var d = lista[i];
                    // si necesitas filtrar: if (!d.defValido) continue;

                    nuevos.Add(new DefectoPruebas
                    {
                        ROI = roi+1,
                        PosicionX = d.posXpx,
                        PosicionY = d.posYpx,
                        Altura = d.marco.Height,
                        Anchura = d.marco.Width,
                        Diametro = d.diammm,
                        Profundidad = d.prof
                    });
                }
            }
            return nuevos;
        }

        private void AplicarAlGrid(List<DefectoPruebas> nuevos)
        {
            // Formato 4 decimales (hazlo una sola vez si quieres)
            var colProf = dgResultadosPruebas.Columns[nameof(DefectoPruebas.Profundidad)];
            if (colProf != null) colProf.DefaultCellStyle.Format = "N3";

            var colDiamm = dgResultadosPruebas.Columns[nameof(DefectoPruebas.Diametro)];
            if (colDiamm != null) colDiamm.DefaultCellStyle.Format = "N3";

            dgResultadosPruebas.SuspendLayout();
            try
            {
                _rows.RaiseListChangedEvents = false;
                _rows.Clear();
                foreach (var r in nuevos) _rows.Add(r);
            }
            finally
            {
                _rows.RaiseListChangedEvents = true;
                _rows.ResetBindings();         // <- esto ya está en el hilo UI
                dgResultadosPruebas.ResumeLayout();
            }
        }
    }
}
