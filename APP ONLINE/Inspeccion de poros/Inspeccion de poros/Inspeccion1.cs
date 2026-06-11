using EXEN;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace Inspeccion_de_poros
{
    public partial class Inspeccion1 : Form
    {
        ConPLC con = new ConPLC();
        public Inspeccion1()
        {
            InitializeComponent();
        }

        private void bPinza1_MouseDown(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.PinzaE1.OrdenAvance = !HMIMovimientos.PinzaE1.OrdenAvance;
            con.eActuadoresHMI();
        }

        private void bPinza1_MouseUp(object sender, MouseEventArgs e)
        {
        }

        private void bGiro1_MouseDown(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.GiroE1.OrdenAvance=true;
            con.eActuadoresHMI();
        }

        private void bGiro1_MouseUp(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.GiroE1.OrdenAvance = false;
            con.eActuadoresHMI();
        }

        private void tbVelocidad1_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (e.KeyChar == '\r')
            {
                string a = (sender as TextBox).Text;
                try
                {
                    short val = Int16.Parse(a);
                    if (val < 0) { val = 0; }
                    else if (val > 100) { val = 100; }
                    (sender as TextBox).Text = val.ToString();

                    con.lDatosHMI();
                    Estados.VelocidadGiroE1_man = val;
                    con.eDatosHMI();

                    label3.Focus();
                }
                catch (Exception) { }
            }
        }

        private void ActualizarDatos_Tick(object sender, EventArgs e)
        {
            ActualizarDatos.Stop();
            SuspendLayout();

            //tbVelocidad
            if (!tbVelocidad1.Focused)
                tbVelocidad1.Text = Estados.VelocidadGiroE1_man.ToString("N0");

            //ConexionPerfilometro1
            //ConexionPerfilometro2
            //ConexionPerfilometro3
            Control[] lPerfs = { lP1, lP2, lP3 };
            for (int i = 0; i < lPerfs.Length; i++)
            {
                if (!EXEN_Conexion.EstadoPerfilometros[i])
                {
                    lPerfs[i].ForeColor = Color.White;
                    lPerfs[i].BackColor = Color.Tomato;
                    lPerfs[i].Text = "COMUNICACIÓN NOK";
                }
                else
                {
                    lPerfs[i].ForeColor = Color.Black;
                    lPerfs[i].BackColor = Color.GreenYellow;
                    lPerfs[i].Text = "COMUNICACIÓN OK";
                }
            }
            lPerfs = null;


            //DetecciónDisco
            if (!Estados.DeteccionDiscoPuesto1)
            {
                lDetectorDiscoINS1.ForeColor = Color.White;
                lDetectorDiscoINS1.BackColor = Color.FromArgb(21, 108, 163);
                lDetectorDiscoINS1.Text = "SIN DISCO";
            }
            else
            {
                lDetectorDiscoINS1.ForeColor = Color.Black;
                lDetectorDiscoINS1.BackColor = Color.GreenYellow;
                lDetectorDiscoINS1.Text = "DISCO DETECTADO";
            }


            // Boton Desbloqueo
            if (HMIMovimientos.PinzaE1.OrdenAvance)
                bPinzaE1.Text = "DISCO LIBRE";
            else
                bPinzaE1.Text = "DISCO BLOQUEADO";

            ResumeLayout();
            PerformLayout();
            ActualizarDatos.Start();
        }
    }
}
