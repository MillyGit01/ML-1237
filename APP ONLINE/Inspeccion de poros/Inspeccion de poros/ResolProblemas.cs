using EXEN;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Data.SqlClient;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace Inspeccion_de_poros
{
    public partial class ResolProblemas : Form
    {
        public ResolProblemas()
        {
            InitializeComponent();

            DatosHMICopiados = false;
            infoDiscoPortapapeles = new InfoEstacion();
        }

        FormMenuPrincipal f = Application.OpenForms["FormMenuPrincipal"] as FormMenuPrincipal;
        ConPLC con = new ConPLC();



        private void ActualizarPictureBoxConEstados(PictureBox[] pb, bool[] estado)
        {
            for(int i = 0; i < pb.Length && i < estado.Length; i++)
            {
                if (estado[i])
                    pb[i].ImageLocation = aux.pathRecursosHMI + "\\EN POSICION.PNG";
                else
                    pb[i].ImageLocation = aux.pathRecursosHMI + "\\SIN SEGURIDAD.PNG";
            }
        }

        bool DatosHMICopiados;
        InfoEstacion[] infoDisco = new InfoEstacion[10];
        InfoEstacion infoDiscoPortapapeles = new InfoEstacion();

        private void TraerDatosDiscosDesdePLC()
        {
            infoDisco[0] = new InfoEstacion();
            infoDisco[1] = (InfoEstacion)Estados.infoDisco_Entrada.Clone();
            infoDisco[2] = (InfoEstacion)Estados.infoDisco_Puesto1.Clone();
            infoDisco[3] = (InfoEstacion)Estados.infoDisco_Puesto2.Clone();
            infoDisco[4] = (InfoEstacion)Estados.infoDisco_Salida.Clone();
            infoDisco[5] = (InfoEstacion)Estados.infoDisco_Garra1.Clone();
            infoDisco[6] = (InfoEstacion)Estados.infoDisco_Garra2.Clone();
            infoDisco[7] = (InfoEstacion)Estados.infoDisco_ParkingArriba.Clone();
            infoDisco[8] = (InfoEstacion)Estados.infoDisco_ParkingAbajo.Clone();
            infoDisco[9] = (InfoEstacion)Estados.infoDisco_Rechazo.Clone();

            DatosHMICopiados = true;
        }

        private void VolcarDatosDiscosEnPLC()
        {
            Estados.infoDisco_Entrada = (InfoEstacion)infoDisco[1].Clone();
            Estados.infoDisco_Puesto1 = (InfoEstacion)infoDisco[2].Clone();
            Estados.infoDisco_Puesto2 = (InfoEstacion)infoDisco[3].Clone();
            Estados.infoDisco_Salida = (InfoEstacion)infoDisco[4].Clone();
            Estados.infoDisco_Garra1 = (InfoEstacion)infoDisco[5].Clone();
            Estados.infoDisco_Garra2 = (InfoEstacion)infoDisco[6].Clone();
            Estados.infoDisco_ParkingArriba = (InfoEstacion)infoDisco[7].Clone();
            Estados.infoDisco_ParkingAbajo = (InfoEstacion)infoDisco[8].Clone();
            Estados.infoDisco_Rechazo = (InfoEstacion)infoDisco[9].Clone();
        }

        private void ActualizarDatosDiscos(InfoEstacion info, TextBox ID, Label InsE1, Label ResE1, Label InsE2, Label ResE2, TextBox Tipo, TextBox Receta)
        {

            if (!ID.Focused)
                ID.Text = "ID: " + info.ID_Disco;


            if (info.Trabajado_Puesto1)
            {
                InsE1.BackColor = Color.GreenYellow;
                InsE1.ForeColor = Color.Black;
            }
            else
            {
                InsE1.BackColor = Color.LightGray;
                InsE1.ForeColor = Color.Black;
            }
            if (info.Trabajado_Puesto2)
            {
                InsE2.BackColor = Color.GreenYellow;
                InsE2.ForeColor = Color.Black;
            }
            else
            {
                InsE2.BackColor = Color.LightGray;
                InsE2.ForeColor = Color.Black;
            }
            if (info.Resultado_Puesto1 == 1)
            {
                ResE1.BackColor = Color.GreenYellow;
                ResE2.ForeColor = Color.Black;
            }
            else if (info.Resultado_Puesto1 == 2)
            {
                ResE1.BackColor = Color.Tomato;
                ResE1.ForeColor = Color.White;
            }
            else
            {
                ResE1.BackColor = Color.LightGray;
                ResE1.ForeColor = Color.Black;
            }
            if (info.Resultado_Puesto2 == 1)
            {
                ResE2.BackColor = Color.GreenYellow;
                ResE2.ForeColor = Color.Black;
            }
            else if (info.Resultado_Puesto2 == 2)
            {
                ResE2.BackColor = Color.Tomato;
                ResE2.ForeColor = Color.White;
            }
            else
            {
                ResE2.BackColor = Color.LightGray;
                ResE2.ForeColor = Color.Black;
            }
            if(!Tipo.Focused)
                Tipo.Text = info.Tipo.ToString();
            if (!Receta.Focused)
                Receta.Text = info.Receta.ToString();

        }

        private void ActualizarDatos_Tick(object sender, EventArgs e)
        {
            ActualizarDatos.Stop();
            SuspendLayout();

            //
            // tcSecciones
            // 
            if (tcSecciones.SelectedIndex != 1) DatosHMICopiados = false;
            // tcSegMovimiento
            if (tcSecciones.SelectedIndex == 0)
            {
                ActualizarPictureBoxConEstados(
                new PictureBox[] { pbAct3Seg1, pbAct4Seg1, pbAct5Seg1, pbAct6Seg1 },
                new bool[] { !HMIMovimientos.GiroE1.EnAvance, !HMIMovimientos.GiroE2.EnAvance, !HMIMovimientos.PinzaE1.EnAvance, !HMIMovimientos.PinzaE2.EnAvance });
            }
            // tcMovimientoDiscos
            else if (tcSecciones.SelectedIndex == 1)
            {
                if (!DatosHMICopiados) TraerDatosDiscosDesdePLC();

                //Datos Disco1
                if (cbDisco1.SelectedIndex >= 0) ActualizarDatosDiscos(infoDisco[cbDisco1.SelectedIndex], tbId1, lInsE11, lResE11, lInsE21, lResE21, tbTipo1, tbReceta1);
                //Datos Disco2
                if (cbDisco2.SelectedIndex >= 0) ActualizarDatosDiscos(infoDisco[cbDisco2.SelectedIndex], tbId2, lInsE12, lResE12, lInsE22, lResE22, tbTipo2, tbReceta2);
                //Datos Disco Portapapeles
                ActualizarDatosDiscos(infoDiscoPortapapeles, tbIdP, lInsE1P, lResE1P, lInsE2P, lResE2P, tbTipoP, tbRecetaP);
            }
            else if (tcSecciones.SelectedIndex == 2)
            {
                bPiezaEntrada.BackColor = Estados.Marca_PiezaEntrada ? Color.GreenYellow : Color.FromArgb(128, 128, 255);
                bPiezaEntrada.ForeColor = Estados.Marca_PiezaEntrada ? Color.Black : Color.White;

                bMarcaSalida.BackColor = Estados.MarcaPieza_Salida ? Color.GreenYellow : Color.FromArgb(128, 128, 255);
                bMarcaSalida.ForeColor = Estados.MarcaPieza_Salida ? Color.Black : Color.White;

                bMarcaRechazo.BackColor = Estados.Marca_PiezaRechazo ? Color.GreenYellow : Color.FromArgb(128, 128, 255);
                bMarcaRechazo.ForeColor = Estados.Marca_PiezaRechazo ? Color.Black : Color.White;
            }

            ResumeLayout();
            PerformLayout();
            ActualizarDatos.Start();
        }

        private void tcSecciones_DrawItem(object sender, DrawItemEventArgs e)
        {
            this.SuspendLayout();

            TabPage CurrentTab = (sender as TabControl).TabPages[e.Index];
            Rectangle ItemRect = (sender as TabControl).GetTabRect(e.Index);
            SolidBrush FillBrush = new SolidBrush(Color.FromArgb(4, 41, 68));
            SolidBrush TextBrush = new SolidBrush(Color.White);
            StringFormat sf = new StringFormat();
            sf.Alignment = StringAlignment.Center;
            sf.LineAlignment = StringAlignment.Center;

            //If we are currently painting the Selected TabItem we'll
            //change the brush colors and inflate the rectangle.
            if (Convert.ToBoolean(e.State & DrawItemState.Selected))
            {
                FillBrush.Color = Color.FromArgb(12, 61, 92);
                TextBrush.Color = Color.White;
                ItemRect.Inflate(2, 2);
            }

            //Set up rotation for left and right aligned tabs
            if ((sender as TabControl).Alignment == TabAlignment.Left || (sender as TabControl).Alignment == TabAlignment.Right)
            {
                float RotateAngle = 90;
                if ((sender as TabControl).Alignment == TabAlignment.Left)
                    RotateAngle = 270;
                PointF cp = new PointF(ItemRect.Left + (ItemRect.Width / 2), ItemRect.Top + (ItemRect.Height / 2));
                e.Graphics.TranslateTransform(cp.X, cp.Y);
                e.Graphics.RotateTransform(RotateAngle);
                ItemRect = new Rectangle(-(ItemRect.Height / 2), -(ItemRect.Width / 2), ItemRect.Height, ItemRect.Width);
            }

            //Next we'll paint the TabItem with our Fill Brush
            e.Graphics.FillRectangle(FillBrush, ItemRect);


            //Now draw the text.
            e.Graphics.DrawString(CurrentTab.Text, e.Font, TextBrush, (RectangleF)ItemRect, sf);

            //Reset any Graphics rotation
            e.Graphics.ResetTransform();

            //Finally, we should Dispose of our brushes.
            FillBrush.Dispose();
            TextBrush.Dispose();


            //GC.Collect();
            this.ResumeLayout();
            this.PerformLayout();
        }

        private void bCopiar1_Click(object sender, EventArgs e)
        {
            if (cbDisco1.SelectedIndex >= 0) infoDiscoPortapapeles = (InfoEstacion)infoDisco[cbDisco1.SelectedIndex].Clone();
        }

        private void bCopiar2_Click(object sender, EventArgs e)
        {
            if (cbDisco2.SelectedIndex >= 0) infoDiscoPortapapeles = (InfoEstacion)infoDisco[cbDisco2.SelectedIndex].Clone();
        }

        private void bPegar1_Click(object sender, EventArgs e)
        {
            if (cbDisco1.SelectedIndex > 0) infoDisco[cbDisco1.SelectedIndex] = (InfoEstacion)infoDiscoPortapapeles.Clone();
        }

        private void bPegar2_Click(object sender, EventArgs e)
        {
            if (cbDisco2.SelectedIndex > 0) infoDisco[cbDisco2.SelectedIndex] = (InfoEstacion)infoDiscoPortapapeles.Clone();
        }

        private void bBorrar1_Click(object sender, EventArgs e)
        {
            if (cbDisco1.SelectedIndex >= 0) infoDisco[cbDisco1.SelectedIndex] = (InfoEstacion)infoDisco[0].Clone();
        }

        private void bBorrar2_Click(object sender, EventArgs e)
        {
            if (cbDisco2.SelectedIndex >= 0) infoDisco[cbDisco2.SelectedIndex] = (InfoEstacion)infoDisco[0].Clone();
        }

        private void bBorrarP_Click(object sender, EventArgs e)
        {
            infoDiscoPortapapeles = (InfoEstacion)infoDisco[0].Clone();
        }

        private void bActualizarDatosDiscos_Click(object sender, EventArgs e)
        {
            if (aux.CheckLogIn())
            {
                con.lDatosHMI();
                Estados.ActualizarDatosDiscos = true;
                con.eDatosHMI();
                VolcarDatosDiscosEnPLC();
                con.eDatosHMI();
                Estados.ActualizarDatosDiscos = false;
                con.eDatosHMI();
            }
        }

        public bool ParseInt(object sender, KeyPressEventArgs e, int min, int max, out int val)
        {
            if (e.KeyChar == '\r')
            {
                string a = (sender as TextBox).Text;
                try
                {
                    val = Int32.Parse(a);
                    if (val < min) { val = min; }
                    else if (val > max) { val = max; }

                    (sender as TextBox).Text = val.ToString();
                    label7.Focus();

                    return true;
                }
                catch (Exception)
                {
                    val = 0;
                    return false;
                }
            }

            val = 0;
            return false;
        }

        private void tbId1_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (cbDisco1.SelectedIndex > 0 && ParseInt(sender, e, 0, ushort.MaxValue, out int val))
            {
                infoDisco[cbDisco1.SelectedIndex].ID_Disco = (ushort)val;
                label3.Focus();
            }
        }

        private void tbTipo1_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (cbDisco1.SelectedIndex > 0 && ParseInt(sender, e, 0, 2, out int val))
            {
                infoDisco[cbDisco1.SelectedIndex].Tipo = (short)val;
                label3.Focus();
            }
        }

        private void tbReceta1_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (cbDisco1.SelectedIndex > 0 && ParseInt(sender, e, 320, 350, out int val))
            {
                infoDisco[cbDisco1.SelectedIndex].Receta = (ushort)val;
                label3.Focus();
            }
        }

        private void tbId2_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (cbDisco2.SelectedIndex > 0 && ParseInt(sender, e, 0, ushort.MaxValue, out int val))
            {
                infoDisco[cbDisco2.SelectedIndex].ID_Disco = (ushort)val;
                label3.Focus();
            }
        }

        private void tbTipo2_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (cbDisco2.SelectedIndex > 0 && ParseInt(sender, e, 0, 2, out int val))
            {
                infoDisco[cbDisco2.SelectedIndex].Tipo = (short)val;
                label3.Focus();
            }
        }

        private void tbReceta2_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (cbDisco2.SelectedIndex > 0 && ParseInt(sender, e, 320, 350, out int val))
            {
                infoDisco[cbDisco2.SelectedIndex].Receta = (ushort)val;
                label3.Focus();
            }
        }

        private void tbIdP_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (ParseInt(sender, e, 0, ushort.MaxValue, out int val))
            {
                infoDiscoPortapapeles.ID_Disco = (ushort)val;
                label3.Focus();
            }
        }

        private void tbTipoP_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (ParseInt(sender, e, 0, 2, out int val))
            {
                infoDiscoPortapapeles.Tipo = (short)val;
                label3.Focus();
            }
        }

        private void tbRecetaP_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (ParseInt(sender, e, 320, 350, out int val))
            {
                infoDiscoPortapapeles.Receta = (ushort)val;
                label3.Focus();
            }
        }

        private void tbId1_Click(object sender, EventArgs e)
        {
            if (cbDisco1.SelectedIndex > 0)
                (sender as TextBox).Text = "";
            else
                label3.Focus();
        }
        private void tbTipo1_Click(object sender, EventArgs e)
        {
            if (cbDisco1.SelectedIndex > 0)
                (sender as TextBox).Text = "";
            else
                label3.Focus();
        }
        private void tbReceta1_Click(object sender, EventArgs e)
        {
            if (cbDisco1.SelectedIndex > 0)
                (sender as TextBox).Text = "";
            else
                label3.Focus();
        }

        private void tbId2_Click(object sender, EventArgs e)
        {
            if (cbDisco2.SelectedIndex > 0)
                (sender as TextBox).Text = "";
            else
                label3.Focus();
        }
        private void tbTipo2_Click(object sender, EventArgs e)
        {
            if (cbDisco2.SelectedIndex > 0)
                (sender as TextBox).Text = "";
            else
                label3.Focus();
        }
        private void tbReceta2_Click(object sender, EventArgs e)
        {
            if (cbDisco2.SelectedIndex > 0)
                (sender as TextBox).Text = "";
            else
                label3.Focus();
        }

        private void tbIdP_Click(object sender, EventArgs e)
        {
            (sender as TextBox).Text = "";
        }
        private void tbTipoP_Click(object sender, EventArgs e)
        {
            (sender as TextBox).Text = "";
        }
        private void tbRecetaP_Click(object sender, EventArgs e)
        {
            (sender as TextBox).Text = "";
        }

        private void lInsE11_Click(object sender, EventArgs e)
        {
            if (cbDisco1.SelectedIndex > 0)
                infoDisco[cbDisco1.SelectedIndex].Trabajado_Puesto1 = !infoDisco[cbDisco1.SelectedIndex].Trabajado_Puesto1;
        }

        private void lInsE21_Click(object sender, EventArgs e)
        {
            if (cbDisco1.SelectedIndex > 0)
                infoDisco[cbDisco1.SelectedIndex].Trabajado_Puesto2 = !infoDisco[cbDisco1.SelectedIndex].Trabajado_Puesto2;
        }

        private void lResE11_Click(object sender, EventArgs e)
        {
            if (cbDisco1.SelectedIndex > 0)
            {
                infoDisco[cbDisco1.SelectedIndex].Resultado_Puesto1++;
                if (infoDisco[cbDisco1.SelectedIndex].Resultado_Puesto1 > 2)
                    infoDisco[cbDisco1.SelectedIndex].Resultado_Puesto1 = 0;
            }
        }

        private void lResE21_Click(object sender, EventArgs e)
        {
            if (cbDisco1.SelectedIndex > 0)
            {
                infoDisco[cbDisco1.SelectedIndex].Resultado_Puesto2++;
                if (infoDisco[cbDisco1.SelectedIndex].Resultado_Puesto2 > 2)
                    infoDisco[cbDisco1.SelectedIndex].Resultado_Puesto2 = 0;
            }
        }

        private void lInsE12_Click(object sender, EventArgs e)
        {
            if (cbDisco2.SelectedIndex > 0)
                infoDisco[cbDisco2.SelectedIndex].Trabajado_Puesto1 = !infoDisco[cbDisco2.SelectedIndex].Trabajado_Puesto1;
        }

        private void lInsE22_Click(object sender, EventArgs e)
        {
            if (cbDisco2.SelectedIndex > 0)
                infoDisco[cbDisco1.SelectedIndex].Trabajado_Puesto2 = !infoDisco[cbDisco2.SelectedIndex].Trabajado_Puesto2;
        }

        private void lResE12_Click(object sender, EventArgs e)
        {
            if (cbDisco2.SelectedIndex > 0)
            {
                infoDisco[cbDisco2.SelectedIndex].Resultado_Puesto1++;
                if (infoDisco[cbDisco2.SelectedIndex].Resultado_Puesto1 > 2)
                    infoDisco[cbDisco2.SelectedIndex].Resultado_Puesto1 = 0;
            }
        }

        private void lResE22_Click(object sender, EventArgs e)
        {
            if (cbDisco2.SelectedIndex > 0)
            {
                infoDisco[cbDisco2.SelectedIndex].Resultado_Puesto2++;
                if (infoDisco[cbDisco2.SelectedIndex].Resultado_Puesto2 > 2)
                    infoDisco[cbDisco2.SelectedIndex].Resultado_Puesto2 = 0;
            }
        }

        private void lInsE1P_Click(object sender, EventArgs e)
        {
            infoDiscoPortapapeles.Trabajado_Puesto1 = !infoDiscoPortapapeles.Trabajado_Puesto1;
        }

        private void lInsE2P_Click(object sender, EventArgs e)
        {
            infoDiscoPortapapeles.Trabajado_Puesto2 = !infoDiscoPortapapeles.Trabajado_Puesto2;
        }

        private void lResE1P_Click(object sender, EventArgs e)
        {
            infoDiscoPortapapeles.Resultado_Puesto1++;
            if (infoDiscoPortapapeles.Resultado_Puesto1 > 2)
                infoDiscoPortapapeles.Resultado_Puesto1 = 0;
        }

        private void lResE2P_Click(object sender, EventArgs e)
        {
            infoDiscoPortapapeles.Resultado_Puesto2++;
                if (infoDiscoPortapapeles.Resultado_Puesto2 > 2)
                    infoDiscoPortapapeles.Resultado_Puesto2 = 0;
        }

        private void bResetDatosDisco_Click(object sender, EventArgs e)
        {
            if (aux.CheckLogIn())
            {
                con.lDatosHMI();
                Estados.ActualizarDatosDiscos = true;
                Estados.ResetContadorIdDiscos = true;
                con.eDatosHMI();

                // Nos aseguramos que todos los datos del vector estén exportados a CSV
                if (EXEN_Procesamiento.result.Count() != EXEN_Procesamiento.IDsExportadosCSV.Length)
                {
                    int[] IdNoExportados = EXEN_Procesamiento.result.Select(x => x.ID).Except(EXEN_Procesamiento.IDsExportadosCSV).ToArray();
                    for (int i = 0; i < IdNoExportados.Length; i++)
                        EXEN_Procesamiento.ExportaDatosDiscos(IdNoExportados[i]);
                }


                // Cambiamos nombre de carpeta
                string nombreCarpetaNueva = "01_Antes del "
                        + DateTime.Now.Year.ToString("0000") + DateTime.Now.Month.ToString("00") + DateTime.Now.Day.ToString("00") + " "
                        + DateTime.Now.Hour.ToString("00") + DateTime.Now.Minute.ToString("00");
                try
                {
                    Directory.Move(EXEN_Procesamiento.DirectorioGuardado, EXEN_Procesamiento.DirectorioGuardado + "\\..\\" + nombreCarpetaNueva);
                }
                catch (IOException ex)
                {
                    if (ex.Message != "No se puede crear un archivo que ya existe.\r\n")
                    {
                        aux.AnadirAlarma("Excepción moviendo datos de análisis en archivos PC: " + ex.Message);
                    }
                }

                // Creamos nueva carpeta
                Directory.CreateDirectory(EXEN_Procesamiento.DirectorioGuardado);



                // Cambiamos de nombre la Tabla en la BBDD
                string nombreTablaNueva = "AnalisisHasta_" + DateTime.Now.Year.ToString("0000") + DateTime.Now.Month.ToString("00") +
                    DateTime.Now.Day.ToString("00") + "_" + DateTime.Now.Hour.ToString("00") +
                    DateTime.Now.Minute.ToString("00");
                string queryRenombrarTabla = "EXEC sp_rename AnalisisActual, " + nombreTablaNueva;
                try
                {
                    // Ejecutar la consulta
                    SqlCommand command = new SqlCommand(queryRenombrarTabla, f.db.cox);
                    command.ExecuteNonQuery();
                }
                catch (Exception ex)
                {
                    aux.AnadirAlarma("Excepción cambiando nombre a Tabla de resultados de BBDD: " + ex.Message);
                }

                // Cambiamos las rutas de las carpetas
                string queryActualizarRuta = "UPDATE " + nombreTablaNueva + " SET RutaCarpetaDatos = REPLACE(\"RutaCarpetaDatos\", " +
                  "\'00_Actuales\', \'" + nombreCarpetaNueva + "\');";
                try
                {
                    // Ejecutar la consulta
                    SqlCommand command = new SqlCommand(queryActualizarRuta, f.db.cox);
                    command.ExecuteNonQuery();
                }
                catch (Exception ex)
                {
                    aux.AnadirAlarma("Excepción actualizando rutas de datos en antigua tabla de resultados: " + ex.Message);
                }


                // Generamos la nueva tabla a partir de tabla vacía
                string queryCopiarTabla = "SELECT * INTO AnalisisActual FROM AnalisisVacio";
                try
                {
                    // Ejecutar la consulta
                    SqlCommand command = new SqlCommand(queryCopiarTabla, f.db.cox);
                    command.ExecuteNonQuery();
                }
                catch (Exception ex)
                {
                    aux.AnadirAlarma("Excepción cambiando nombre a nueva Tabla de BBDD: " + ex.Message);
                }


                // Borramos los datos de resultados
                EXEN_Procesamiento.result.Clear();
                EXEN_Procesamiento.IDsExportadosCSV = new int[0];
                FormMenuPrincipal.tablaResultados = null;

                // Quitamos señales a PLC
                con.lDatosHMI();
                Estados.ResetContadorIdDiscos = false;
                Estados.ActualizarDatosDiscos = false;
                con.eDatosHMI();

                // Notificamos al usuario de que se ha terminado
                aux.AnadirAlarma("Se ha finalizado el reset del contador de discos y de los resultados.");
            }
        }

        private void bMarcaSalida_Click(object sender, EventArgs e)
        {
            con.lDatosHMI();
            Estados.Reset_MarcaPiezaSalida = true;
            con.eDatosHMI();
            con.lDatosHMI();
            Estados.Reset_MarcaPiezaSalida = false;
            con.eDatosHMI();
        }

        private void bMarcaRechazo_Click(object sender, EventArgs e)
        {
            con.lDatosHMI();
            Estados.Reset_PiezaMarcaRechazo = true;
            con.eDatosHMI();
            con.lDatosHMI();
            Estados.Reset_PiezaMarcaRechazo = false;
            con.eDatosHMI();
        }

        private void bPiezaEntrada_Click(object sender, EventArgs e)
        {
            con.lDatosHMI();
            Estados.Reset_PiezaEntrada = true;
            con.eDatosHMI();
            con.lDatosHMI();
            Estados.Reset_PiezaEntrada = false;
            con.eDatosHMI();
        }
    }
}
