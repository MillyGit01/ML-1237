using EXEN;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Reflection.Emit;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace Inspeccion_de_poros
{
    public partial class Inspeccion2 : Form
    {
        ConPLC con = new ConPLC();
        public Inspeccion2()
        {
            InitializeComponent();
        }

        private void ActualizarDatos_Tick(object sender, EventArgs e)
        {
            ActualizarDatos.Stop();
            SuspendLayout();

            //tbVelocidad
            if (!tbVelocidad2.Focused)
                tbVelocidad2.Text = Estados.VelocidadGiroE2_man.ToString("N0");

            //ConexionPerfilometro4
            //ConexionPerfilometro5
            Control[] lPerfs = { lP4, lP5 };
            for (int i = 0; i < lPerfs.Length; i++)
            {
                if (!EXEN_Conexion.EstadoPerfilometros[i + 3])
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
            if (!Estados.DeteccionDiscoPuesto2)
            {
                lDetectorDiscoINS2.ForeColor = Color.White;
                lDetectorDiscoINS2.BackColor = Color.FromArgb(21, 108, 163);
                lDetectorDiscoINS2.Text = "SIN DISCO";
            }
            else
            {
                lDetectorDiscoINS2.ForeColor = Color.Black;
                lDetectorDiscoINS2.BackColor = Color.GreenYellow;
                lDetectorDiscoINS2.Text = "DISCO DETECTADO";
            }


            // Boton Desbloqueo
            if (HMIMovimientos.PinzaE2.OrdenAvance)
                bPinzaE2.Text = "DISCO LIBRE";
            else
                bPinzaE2.Text = "DISCO BLOQUEADO";

            ResumeLayout();
            PerformLayout();
            ActualizarDatos.Start();
        }

        private void bPinza2_MouseDown(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.PinzaE2.OrdenAvance = !HMIMovimientos.PinzaE2.OrdenAvance;
            con.eActuadoresHMI();
        }

        private void bPinza2_MouseUp(object sender, MouseEventArgs e)
        {
        }

        private void bGiro2_MouseDown(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.GiroE2.OrdenAvance = true;
            con.eActuadoresHMI();
        }

        private void bGiro2_MouseUp(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.GiroE2.OrdenAvance = false;
            con.eActuadoresHMI();
        }

        private void tbVelocidad2_KeyPress(object sender, KeyPressEventArgs e)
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
                    Estados.VelocidadGiroE2_man = val;
                    con.eDatosHMI();

                    label3.Focus();
                }
                catch (Exception) { }
            }
        }

    }
}
