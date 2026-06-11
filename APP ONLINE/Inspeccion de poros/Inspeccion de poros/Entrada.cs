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
using static EXEN.EXEN_Procesamiento;

namespace Inspeccion_de_poros
{
    public partial class Entrada : Form
    {
        ConPLC con = new ConPLC();
        public Entrada()
        {
            InitializeComponent();
        }

        private void ActualizarDatos_Tick(object sender, EventArgs e)
        {
            ActualizarDatos.Stop();
            SuspendLayout();

            //
            // Pretope
            //
            //Avanzado
            if (HMIMovimientos.Pretope.FCAvance)
            {
                pbPretopeSegAva.Visible = false;
                lPretopeSegAva.Visible = false;

                pbPretopeAva.Visible = true;
                pbPretopeAva.ImageLocation = aux.pathRecursosHMI + "\\EN POSICION.PNG";
                lPretopeAva.Visible = true;
            }
            else
            {
                pbPretopeAva.Visible = false;
                pbPretopeAva.ImageLocation = aux.pathRecursosHMI + "\\SIN POSICION.PNG";
                lPretopeAva.Visible = false;

                pbPretopeSegAva.Visible = true;
                lPretopeSegAva.Visible = true;
                // Con seguridades
                if (HMIMovimientos.Pretope.HabAvance)
                    pbPretopeSegAva.ImageLocation = aux.pathRecursosHMI + "\\SEGURIDAD ABAJO.PNG";
                // Sin seguridades
                else
                    pbPretopeSegAva.ImageLocation = aux.pathRecursosHMI + "\\SIN SEGURIDAD.PNG";
            }
            //Retrocedido
            if (HMIMovimientos.Pretope.FCRetroceso)
            {
                pbPretopeSegRet.Visible = false;
                lPretopeSegRet.Visible = false;

                pbPretopeRet.Visible = true;
                pbPretopeRet.ImageLocation = aux.pathRecursosHMI + "\\EN POSICION.PNG";
                lPretopeRet.Visible = true;
            }
            else
            {
                pbPretopeRet.Visible = false;
                pbPretopeRet.ImageLocation = aux.pathRecursosHMI + "\\SIN POSICION.PNG";
                lPretopeRet.Visible = false;

                pbPretopeSegRet.Visible = true;
                lPretopeSegRet.Visible = true;
                // Con seguridades
                if (HMIMovimientos.Pretope.HabRetroceso)
                    pbPretopeSegRet.ImageLocation = aux.pathRecursosHMI + "\\SEGURIDAD ARRIBA.PNG";
                // Sin seguridades
                else
                    pbPretopeSegRet.ImageLocation = aux.pathRecursosHMI + "\\SIN SEGURIDAD.PNG";
            }
            //DetecciónDisco
            if (!Estados.DeteccionDiscoPretope)
            {
                lDetectorDiscoPretope.ForeColor = Color.White;
                lDetectorDiscoPretope.BackColor = Color.FromArgb(21, 108, 163);
                lDetectorDiscoPretope.Text = "SIN DISCO";
            }
            else
            {
                lDetectorDiscoPretope.ForeColor = Color.Black;
                lDetectorDiscoPretope.BackColor = Color.GreenYellow;
                lDetectorDiscoPretope.Text = "DISCO DETECTADO";
            }


            //
            // Tope
            //
            //Avanzado
            if (HMIMovimientos.Tope.FCAvance)
            {
                pbTopeSegAva.Visible = false;
                lTopeSegAva.Visible = false;

                pbTopeAva.Visible = true;
                pbTopeAva.ImageLocation = aux.pathRecursosHMI + "\\EN POSICION.PNG";
                lTopeAva.Visible = true;
            }
            else
            {
                pbTopeAva.Visible = false;
                pbTopeAva.ImageLocation = aux.pathRecursosHMI + "\\SIN POSICION.PNG";
                lTopeAva.Visible = false;

                pbTopeSegAva.Visible = true;
                lTopeSegAva.Visible = true;
                // Con seguridades
                if (HMIMovimientos.Tope.HabAvance)
                    pbTopeSegAva.ImageLocation = aux.pathRecursosHMI + "\\SEGURIDAD ABAJO.PNG";
                // Sin seguridades
                else
                    pbTopeSegAva.ImageLocation = aux.pathRecursosHMI + "\\SIN SEGURIDAD.PNG";
            }
            //Retrocedido
            if (HMIMovimientos.Tope.FCRetroceso)
            {
                pbTopeSegRet.Visible = false;
                lTopeSegRet.Visible = false;

                pbTopeRet.Visible = true;
                pbTopeRet.ImageLocation = aux.pathRecursosHMI + "\\EN POSICION.PNG";
                lTopeRet.Visible = true;
            }
            else
            {
                pbTopeRet.Visible = false;
                pbTopeRet.ImageLocation = aux.pathRecursosHMI + "\\SIN POSICION.PNG";
                lTopeRet.Visible = false;

                pbTopeSegRet.Visible = true;
                lTopeSegRet.Visible = true;
                // Con seguridades
                if (HMIMovimientos.Tope.HabRetroceso)
                    pbTopeSegRet.ImageLocation = aux.pathRecursosHMI + "\\SEGURIDAD ARRIBA.PNG";
                // Sin seguridades
                else
                    pbTopeSegRet.ImageLocation = aux.pathRecursosHMI + "\\SIN SEGURIDAD.PNG";
            }
            //DetecciónDisco
            if (!Estados.DeteccionDiscoTope)
            {
                lDetectorDiscoTope.ForeColor = Color.White;
                lDetectorDiscoTope.BackColor = Color.FromArgb(21, 108, 163);
                lDetectorDiscoTope.Text = "SIN DISCO";
            }
            else
            {
                lDetectorDiscoTope.ForeColor = Color.Black;
                lDetectorDiscoTope.BackColor = Color.GreenYellow;
                lDetectorDiscoTope.Text = "DISCO DETECTADO";
            }


            //
            // Datos Entrada
            // 
            lIdE.Text = "ID: " + Estados.infoDisco_Entrada.ID_Disco;
            if (Estados.infoDisco_Entrada.Trabajado_Puesto1)
            {
                lInsE1E.BackColor = Color.GreenYellow;
                lInsE1E.ForeColor = Color.Black;
            }
            else
            {
                lInsE1E.BackColor = Color.LightGray;
                lInsE1E.ForeColor = Color.Black;
            }
            if (Estados.infoDisco_Entrada.Trabajado_Puesto2)
            {
                lInsE2E.BackColor = Color.GreenYellow;
                lInsE2E.ForeColor = Color.Black;
            }
            else
            {
                lInsE2E.BackColor = Color.LightGray;
                lInsE2E.ForeColor = Color.Black;
            }
            if (Estados.infoDisco_Entrada.Resultado_Puesto1 == 1)
            {
                lResE1E.BackColor = Color.GreenYellow;
                lResE1E.ForeColor = Color.Black;
            }
            else if (Estados.infoDisco_Entrada.Resultado_Puesto1 == 2)
            {
                lResE1E.BackColor = Color.Tomato;
                lResE1E.ForeColor = Color.White;
            }
            else
            {
                lResE1E.BackColor = Color.LightGray;
                lResE1E.ForeColor = Color.Black;
            }
            if (Estados.infoDisco_Entrada.Resultado_Puesto2 == 1)
            {
                lResE2E.BackColor = Color.GreenYellow;
                lResE2E.ForeColor = Color.Black;
            }
            else if (Estados.infoDisco_Entrada.Resultado_Puesto2 == 2)
            {
                lResE2E.BackColor = Color.Tomato;
                lResE2E.ForeColor = Color.White;
            }
            else
            {
                lResE2E.BackColor = Color.LightGray;
                lResE2E.ForeColor = Color.Black;
            }
            //DetecciónDisco
            if (!Estados.DeteccionDiscoEntrada)
            {
                lDetectorDiscoEntrada.ForeColor = Color.White;
                lDetectorDiscoEntrada.BackColor = Color.FromArgb(21, 108, 163);
                lDetectorDiscoEntrada.Text = "SIN DISCO";
            }
            else
            {
                lDetectorDiscoEntrada.ForeColor = Color.Black;
                lDetectorDiscoEntrada.BackColor = Color.GreenYellow;
                lDetectorDiscoEntrada.Text = "DISCO DETECTADO";
            }


            ResumeLayout();
            PerformLayout();
            ActualizarDatos.Start();
        }

        private void bPretopeAva_MouseDown(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.Pretope.OrdenAvance = true;
            con.eActuadoresHMI();
        }

        private void bPretopeAva_MouseUp(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.Pretope.OrdenAvance = false;
            con.eActuadoresHMI();
        }

        private void bPretopeRet_MouseDown(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.Pretope.OrdenRetroceso = true;
            con.eActuadoresHMI();
        }

        private void bPretopeRet_MouseUp(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.Pretope.OrdenRetroceso = false;
            con.eActuadoresHMI();
        }

        private void bTopeAva_MouseDown(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.Tope.OrdenAvance = true;
            con.eActuadoresHMI();
        }

        private void bTopeAva_MouseUp(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.Tope.OrdenAvance = false;
            con.eActuadoresHMI();
        }

        private void bTopeRet_MouseDown(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.Tope.OrdenRetroceso = true;
            con.eActuadoresHMI();
        }

        private void bTopeRet_MouseUp(object sender, MouseEventArgs e)
        {
            con.lActuadoresHMI();
            HMIMovimientos.Tope.OrdenRetroceso = false;
            con.eActuadoresHMI();
        }
    }
}
