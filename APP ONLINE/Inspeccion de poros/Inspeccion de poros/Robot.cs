using OpenCvSharp;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Windows.Forms;
using static Emgu.CV.DISOpticalFlow;
using System.Windows.Shapes;

namespace Inspeccion_de_poros
{
    public partial class Robot : Form
    {
        public Robot()
        {
            InitializeComponent();
            InitTextos();
        }


        ConPLC con = new ConPLC();
        string[] TextoCodTrabajo = new string[0];
        string[] TextoEstados = new string[0];

        void InitTextos()
        {
            // Leemos el archivo de Textos Robot
            using (StreamReader sr = new StreamReader(aux.pathRecursos + "\\CodTrabajoRobot.exn"))
            {
                string linea;

                while ((linea = sr.ReadLine()) != null)
                {
                    TextoCodTrabajo = TextoCodTrabajo.Append(linea).ToArray();
                }
            }// Leemos el archivo de Textos Robot
            using (StreamReader sr = new StreamReader(aux.pathRecursos + "\\EstadosRobot.exn"))
            {
                string linea;

                while ((linea = sr.ReadLine()) != null)
                {
                    TextoEstados = TextoEstados.Append(linea).ToArray();
                }
            }
        }

        void CambiarEstado(Label l, bool estado)
        {
            if(estado)
                l.BackColor = Color.GreenYellow;
            else
                l.BackColor = Color.LightGray;
        }

        void CambiarEstado(Label l, bool estado, Color ON, Color OFF)
        {
            if (estado)
                l.BackColor = ON;
            else
                l.BackColor = OFF;
        }

        private void ActualizarDatos_Tick(object sender, System.EventArgs e)
        {
            ActualizarDatos.Stop();
            SuspendLayout();


            //
            // Estado del Robot
            //
            {
                lCodTrabajoRobotNum.Text = Estados.NumCodTrabajoRobot.ToString();
                lCodTrabajoRobotTxt.Text = TextoCodTrabajo[Estados.NumCodTrabajoRobot];
            
                lEstadoRobotNum.Text = Estados.NumEstadoRobot.ToString();
                lEstadoRobotTxt.Text = TextoEstados[Estados.NumEstadoRobot];

                CambiarEstado(lTeachON, Estados.Robot_TeachON, Color.Tomato, Color.GreenYellow);
                CambiarEstado(lAuto, Estados.Robot_Auto, Color.GreenYellow, Color.Tomato);
                CambiarEstado(lT1, Estados.Robot_T1, Color.Tomato, Color.GreenYellow);
                CambiarEstado(lT2, Estados.Robot_T2, Color.Tomato, Color.GreenYellow);
                CambiarEstado(lProgPaused, Estados.Robot_ProgPaus, Color.Orange, Color.LightGray);
                CambiarEstado(lProgRun, Estados.Robot_ProgEjec, Color.GreenYellow, Color.Orange);
                lNumProg.Text = Estados.NumProgEjecucion.ToString();
                CambiarEstado(lCMDEnable, Estados.Robot_CmdEnable, Color.GreenYellow, Color.Tomato);
                CambiarEstado(lSystemReady, Estados.Robot_SysReady, Color.GreenYellow, Color.Tomato);
                CambiarEstado(lBusy, Estados.Robot_Busy, Color.Orange, Color.LightGray);
                CambiarEstado(lHome, Estados.Robot_EnHome);
                CambiarEstado(lHeld, !Estados.Robot_Held, Color.GreenYellow, Color.Tomato);
                CambiarEstado(lFallo, Estados.Robot_Fallo, Color.Tomato, Color.GreenYellow);
                CambiarEstado(lExEmg, Estados.Robot_PEExterna, Color.GreenYellow, Color.Tomato);
                CambiarEstado(lFence, Estados.Robot_Fence, Color.GreenYellow, Color.Tomato);
            }
            //
            // lPosActual
            //
            {
                if (Estados.Robot_EnHome)
                    lPosActual.Text = "EN HOME";
                else if (Estados.Robot_PosEspera1)
                    lPosActual.Text = "POSICIÓN DE ESPERA 1";
                else if (Estados.Robot_PosEspera2)
                    lPosActual.Text = "POSICIÓN DE ESPERA 2";
                else if (Estados.Robot_PosEspera3)
                    lPosActual.Text = "POSICIÓN DE ESPERA 3";
                else if (Estados.NumEstadoRobot == 90)
                    lPosActual.Text = "EN POSICIÓN DE MANTENIMIENTO";
                else if (Estados.NumEstadoRobot == 91)
                    lPosActual.Text = "EN POSICIÓN DE LIMPIEZA";
                else
                    lPosActual.Text = "DESCONOCIDA";
            }
            // bActivarPosicionesEspeciales
            {
                if ((Estados.MANAUTO && !Estados.Confirmacion_PS) || Estados.Robot_btn_ActivarProgramasEspeciales)
                {
                    bActivarPosicionesEspeciales.Enabled = true;
                    bActivarPosicionesEspeciales.Text = "ACTIVAR PROGRAMAS PARA POSICIONES ESPECIALES";
                }
                else
                {
                    bActivarPosicionesEspeciales.Enabled = false;
                    bActivarPosicionesEspeciales.Text = "ACTIVAR PROGRAMAS PARA POSICIONES ESPECIALES (AUTOMÁTICO y SIN SERVICIO)";
                }





                if (Estados.Robot_btn_ActivarProgramasEspeciales)
                {
                    bActivarPosicionesEspeciales.ForeColor = Color.Black;
                    bActivarPosicionesEspeciales.BackColor = Color.GreenYellow;
                }
                else
                {
                    bActivarPosicionesEspeciales.ForeColor = Color.White;
                    bActivarPosicionesEspeciales.BackColor = Color.FromArgb(128, 128, 255);
                }
            }
            // bHome, bLimpieza, bMant y bValidarPosEspecial
            {
                if (Estados.Robot_EnHome && Estados.Robot_btn_ActivarProgramasEspeciales)
                {
                    bHome.Enabled = false;
                    bLimpieza.Enabled = true;
                    bMant.Enabled = true;
                }
                else if (!Estados.Robot_EnHome && Estados.Robot_btn_ActivarProgramasEspeciales)
                {
                    bHome.Enabled = true;
                    bLimpieza.Enabled = false;
                    bMant.Enabled = false;
                }
                else if (!Estados.Robot_btn_ActivarProgramasEspeciales)
                {
                    bHome.Enabled = false;
                    bLimpieza.Enabled = false;
                    bMant.Enabled = false;
                }

                if (Estados.NumEstadoRobot == 90 || Estados.NumEstadoRobot == 91)
                {
                    bLimpieza.Visible = false;
                    bMant.Visible = false;
                    bValidarPosEspecial.Visible = true;
                }
                else
                {
                    bLimpieza.Visible = true;
                    bMant.Visible = true;
                    bValidarPosEspecial.Visible = false;
                }


                if (!bHome.Enabled && Estados.Robot_btn_IrHome)
                {
                    con.lDatosHMI();
                    Estados.Robot_btn_IrHome = false;
                    con.eDatosHMI();
                }
                if ((!bLimpieza.Enabled || !bLimpieza.Visible) && Estados.Robot_btn_IrLimpieza)
                {
                    con.lDatosHMI();
                    Estados.Robot_btn_IrLimpieza = false;
                    con.eDatosHMI();
                }
                if ((!bMant.Enabled || !bMant.Visible) && Estados.Robot_btn_IrMantenimiento)
                {
                    con.lDatosHMI();
                    Estados.Robot_btn_IrMantenimiento = false;
                    con.eDatosHMI();
                }
                if ((!bValidarPosEspecial.Enabled || !bValidarPosEspecial.Visible) && Estados.Validar_PosEspecial)
                {
                    con.lDatosHMI();
                    Estados.Validar_PosEspecial = false;
                    con.eDatosHMI();
                }
            }
            //
            // InfoGarra1
            //
            {
                lIdG1.Text = "ID: " + Estados.infoDisco_Garra1.ID_Disco;
                if (Estados.infoDisco_Garra1.Trabajado_Puesto1)
                {
                    lInsE1G1.BackColor = Color.GreenYellow;
                    lInsE1G1.ForeColor = Color.Black;
                }
                else
                {
                    lInsE1G1.BackColor = Color.LightGray;
                    lInsE1G1.ForeColor = Color.Black;
                }
                if (Estados.infoDisco_Garra1.Trabajado_Puesto2)
                {
                    lInsE2G1.BackColor = Color.GreenYellow;
                    lInsE2G1.ForeColor = Color.Black;
                }
                else
                {
                    lInsE2G1.BackColor = Color.LightGray;
                    lInsE2G1.ForeColor = Color.Black;
                }
                if (Estados.infoDisco_Garra1.Resultado_Puesto1 == 1)
                {
                    lResE1G1.BackColor = Color.GreenYellow;
                    lResE1G1.ForeColor = Color.Black;
                }
                else if (Estados.infoDisco_Garra1.Resultado_Puesto1 == 2)
                {
                    lResE1G1.BackColor = Color.Tomato;
                    lResE1G1.ForeColor = Color.White;
                }
                else
                {
                    lResE1G1.BackColor = Color.LightGray;
                    lResE1G1.ForeColor = Color.Black;
                }
                if (Estados.infoDisco_Garra1.Resultado_Puesto2 == 1)
                {
                    lResE2G1.BackColor = Color.GreenYellow;
                    lResE2G1.ForeColor = Color.Black;
                }
                else if (Estados.infoDisco_Garra1.Resultado_Puesto2 == 2)
                {
                    lResE2G1.BackColor = Color.Tomato;
                    lResE2G1.ForeColor = Color.White;
                }
                else
                {
                    lResE2G1.BackColor = Color.LightGray;
                    lResE2G1.ForeColor = Color.Black;
                }

                if (!Estados.DeteccionDiscoGarra1)
                {
                    lDetDiscoG1.ForeColor = Color.White;
                    lDetDiscoG1.BackColor = Color.FromArgb(21, 108, 163);
                    lDetDiscoG1.Text = "SIN DISCO";
                }
                else
                {
                    lDetDiscoG1.ForeColor = Color.Black;
                    lDetDiscoG1.BackColor = Color.GreenYellow;
                    lDetDiscoG1.Text = "DISCO DETECTADO";
                }
            }
            //
            // InfoGarra2
            //
            {
                lIdG2.Text = "ID: " + Estados.infoDisco_Garra2.ID_Disco;
                if (Estados.infoDisco_Garra2.Trabajado_Puesto1)
                {
                    lInsE1G2.BackColor = Color.GreenYellow;
                    lInsE1G2.ForeColor = Color.Black;
                }
                else
                {
                    lInsE1G2.BackColor = Color.LightGray;
                    lInsE1G2.ForeColor = Color.Black;
                }
                if (Estados.infoDisco_Garra2.Trabajado_Puesto2)
                {
                    lInsE2G2.BackColor = Color.GreenYellow;
                    lInsE2G2.ForeColor = Color.Black;
                }
                else
                {
                    lInsE2G2.BackColor = Color.LightGray;
                    lInsE2G2.ForeColor = Color.Black;
                }
                if (Estados.infoDisco_Garra2.Resultado_Puesto1 == 1)
                {
                    lResE1G2.BackColor = Color.GreenYellow;
                    lResE1G2.ForeColor = Color.Black;
                }
                else if (Estados.infoDisco_Garra2.Resultado_Puesto1 == 2)
                {
                    lResE1G2.BackColor = Color.Tomato;
                    lResE1G2.ForeColor = Color.White;
                }
                else
                {
                    lResE1G2.BackColor = Color.LightGray;
                    lResE1G2.ForeColor = Color.Black;
                }
                if (Estados.infoDisco_Garra2.Resultado_Puesto2 == 1)
                {
                    lResE2G2.BackColor = Color.GreenYellow;
                    lResE2G2.ForeColor = Color.Black;
                }
                else if (Estados.infoDisco_Garra2.Resultado_Puesto2 == 2)
                {
                    lResE2G2.BackColor = Color.Tomato;
                    lResE2G2.ForeColor = Color.White;
                }
                else
                {
                    lResE2G2.BackColor = Color.LightGray;
                    lResE2G2.ForeColor = Color.Black;
                }

                if (!Estados.DeteccionDiscoGarra2)
                {
                    lDetDiscoG2.ForeColor = Color.White;
                    lDetDiscoG2.BackColor = Color.FromArgb(21, 108, 163);
                    lDetDiscoG2.Text = "SIN DISCO";
                }
                else
                {
                    lDetDiscoG2.ForeColor = Color.Black;
                    lDetDiscoG2.BackColor = Color.GreenYellow;
                    lDetDiscoG2.Text = "DISCO DETECTADO";
                }
            }

            // Boton Pinza 1
            bPinza1.Enabled = !Estados.MANAUTO;
            if (Estados.AbrirPinza1Robot)
                bPinza1.Text = "DISCO LIBRE";
            else
                bPinza1.Text = "DISCO BLOQUEADO";

            // Boton Pinza 2
            bPinza2.Enabled = !Estados.MANAUTO;
            if (Estados.AbrirPinza2Robot)
                bPinza2.Text = "DISCO LIBRE";
            else
                bPinza2.Text = "DISCO BLOQUEADO";

            ResumeLayout();
            PerformLayout();
            ActualizarDatos.Start();
        }

        private void bHome_MouseDown(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            Estados.Robot_btn_IrHome = true;
            Estados.PuestaServicio = true;
            con.eDatosHMI();
        }

        private void bHome_MouseUp(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            Estados.Robot_btn_IrHome = false;
            Estados.PuestaServicio = false;
            Estados.Paro = true;
            con.eDatosHMI();
            con.lDatosHMI(); 
            Estados.Paro = false;
            con.eDatosHMI();
        }

        private void bLimpieza_MouseDown(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            Estados.Robot_btn_IrLimpieza = true;
            con.eDatosHMI();
        }

        private void bLimpieza_MouseUp(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            Estados.Robot_btn_IrLimpieza = false;
            con.eDatosHMI();
        }

        private void bMant_MouseDown(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            Estados.Robot_btn_IrMantenimiento = true;
            con.eDatosHMI();
        }

        private void bMant_MouseUp(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            Estados.Robot_btn_IrMantenimiento = false;
            con.eDatosHMI();
        }

        private void bValidarPosEspecial_MouseDown(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            Estados.Validar_PosEspecial = true;
            con.eDatosHMI();
        }

        private void bValidarPosEspecial_MouseUp(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            Estados.Validar_PosEspecial = false;
            con.eDatosHMI();
        }

        private void bHome_VisibleChanged(object sender, System.EventArgs e)
        {
            if(!(sender as Button).Visible)
            {
                con.lDatosHMI();
                Estados.Robot_btn_IrHome = false;
                con.eDatosHMI();
            }
        }

        private void bLimpieza_VisibleChanged(object sender, System.EventArgs e)
        {
            if (!(sender as Button).Visible)
            {
                con.lDatosHMI();
                Estados.Robot_btn_IrLimpieza= false;
                con.eDatosHMI();
            }
        }

        private void bMant_VisibleChanged(object sender, System.EventArgs e)
        {
            if (!(sender as Button).Visible)
            {
                con.lDatosHMI();
                Estados.Robot_btn_IrMantenimiento = false;
                con.eDatosHMI();
            }
        }

        private void bValidarPosEspecial_VisibleChanged(object sender, System.EventArgs e)
        {
            if (!(sender as Button).Visible)
            {
                con.lDatosHMI();
                Estados.Validar_PosEspecial = false;
                con.eDatosHMI();
            }
        }

        private void bActivarPosicionesEspeciales_MouseClick(object sender, MouseEventArgs e)
        {
            con.lDatosHMI();
            Estados.Robot_btn_ActivarProgramasEspeciales = !Estados.Robot_btn_ActivarProgramasEspeciales;
            con.eDatosHMI();
        }


        private void bHome_EnabledChanged(object sender, System.EventArgs e)
        {
            if (!bHome.Enabled && Estados.PuestaServicio)
            {
                con.lDatosHMI();
                Estados.PuestaServicio = false;
                Estados.Paro = true;
                con.eDatosHMI();
                con.lDatosHMI();
                Estados.Paro = false;
                con.eDatosHMI();
            }
        }

        private void bPinza1_Click(object sender, System.EventArgs e)
        {
            con.lDatosHMI();
            Estados.AbrirPinza1Robot = !Estados.AbrirPinza1Robot;
            con.eDatosHMI();
        }

        private void bPinza2_Click(object sender, System.EventArgs e)
        {
            con.lDatosHMI();
            Estados.AbrirPinza2Robot = !Estados.AbrirPinza2Robot;
            con.eDatosHMI();
        }
    }
}
