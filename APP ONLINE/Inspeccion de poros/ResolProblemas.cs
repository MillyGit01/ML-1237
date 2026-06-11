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

            //DatosHMICopiados = false;
            //infoDiscoPortapapeles = new InfoEstacion();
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

       
        private void ActualizarDatos_Tick(object sender, EventArgs e)
        {
            ActualizarDatos.Stop();
            SuspendLayout();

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
            //if (cbDisco1.SelectedIndex >= 0) infoDiscoPortapapeles = (InfoEstacion)infoDisco[cbDisco1.SelectedIndex].Clone();
        }

        private void bCopiar2_Click(object sender, EventArgs e)
        {
            //if (cbDisco2.SelectedIndex >= 0) infoDiscoPortapapeles = (InfoEstacion)infoDisco[cbDisco2.SelectedIndex].Clone();
        }

        private void bPegar1_Click(object sender, EventArgs e)
        {
            //if (cbDisco1.SelectedIndex > 0) infoDisco[cbDisco1.SelectedIndex] = (InfoEstacion)infoDiscoPortapapeles.Clone();
        }

        private void bPegar2_Click(object sender, EventArgs e)
        {
            //if (cbDisco2.SelectedIndex > 0) infoDisco[cbDisco2.SelectedIndex] = (InfoEstacion)infoDiscoPortapapeles.Clone();
        }

        private void bBorrar1_Click(object sender, EventArgs e)
        {
            //if (cbDisco1.SelectedIndex >= 0) infoDisco[cbDisco1.SelectedIndex] = (InfoEstacion)infoDisco[0].Clone();
        }

        private void bBorrar2_Click(object sender, EventArgs e)
        {
            //if (cbDisco2.SelectedIndex >= 0) infoDisco[cbDisco2.SelectedIndex] = (InfoEstacion)infoDisco[0].Clone();
        }

        private void bBorrarP_Click(object sender, EventArgs e)
        {
            //infoDiscoPortapapeles = (InfoEstacion)infoDisco[0].Clone();
        }

        private void bActualizarDatosDiscos_Click(object sender, EventArgs e)
        {
            if (aux.CheckLogIn())
            {
                con.lDatosHMI();
                Estados.ActualizarDatosDiscos = true;
                con.eDatosHMI();
                //VolcarDatosDiscosEnPLC();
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
            //if (cbDisco1.SelectedIndex > 0 && ParseInt(sender, e, 0, ushort.MaxValue, out int val))
            //{
            //    infoDisco[cbDisco1.SelectedIndex].ID_Disco = (ushort)val;
            //    label3.Focus();
            //}
        }

        private void tbTipo1_KeyPress(object sender, KeyPressEventArgs e)
        {
            //if (cbDisco1.SelectedIndex > 0 && ParseInt(sender, e, 0, 2, out int val))
            //{
            //    infoDisco[cbDisco1.SelectedIndex].Tipo = (short)val;
            //    label3.Focus();
            //}
        }

        private void tbReceta1_KeyPress(object sender, KeyPressEventArgs e)
        {
            //if (cbDisco1.SelectedIndex > 0 && ParseInt(sender, e, 320, 350, out int val))
            //{
            //    infoDisco[cbDisco1.SelectedIndex].Receta = (ushort)val;
            //    label3.Focus();
            //}
        }

        private void tbId2_KeyPress(object sender, KeyPressEventArgs e)
        {
            //if (cbDisco2.SelectedIndex > 0 && ParseInt(sender, e, 0, ushort.MaxValue, out int val))
            //{
            //    infoDisco[cbDisco2.SelectedIndex].ID_Disco = (ushort)val;
            //    label3.Focus();
            //}
        }

        private void tbTipo2_KeyPress(object sender, KeyPressEventArgs e)
        {
            //if (cbDisco2.SelectedIndex > 0 && ParseInt(sender, e, 0, 2, out int val))
            //{
            //    infoDisco[cbDisco2.SelectedIndex].Tipo = (short)val;
            //    label3.Focus();
            //}
        }

        private void tbReceta2_KeyPress(object sender, KeyPressEventArgs e)
        {
            //if (cbDisco2.SelectedIndex > 0 && ParseInt(sender, e, 320, 350, out int val))
            //{
            //    infoDisco[cbDisco2.SelectedIndex].Receta = (ushort)val;
            //    label3.Focus();
            //}
        }

        private void tbIdP_KeyPress(object sender, KeyPressEventArgs e)
        {
            //if (ParseInt(sender, e, 0, ushort.MaxValue, out int val))
            //{
            //    infoDiscoPortapapeles.ID_Disco = (ushort)val;
            //    label3.Focus();
            //}
        }

        private void tbTipoP_KeyPress(object sender, KeyPressEventArgs e)
        {
            //if (ParseInt(sender, e, 0, 2, out int val))
            //{
            //    infoDiscoPortapapeles.Tipo = (short)val;
            //    label3.Focus();
            //}
        }

        private void tbRecetaP_KeyPress(object sender, KeyPressEventArgs e)
        {
            //if (ParseInt(sender, e, 320, 350, out int val))
            //{
            //    infoDiscoPortapapeles.Receta = (ushort)val;
            //    label3.Focus();
            //}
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
            //if (cbDisco1.SelectedIndex > 0)
            //    infoDisco[cbDisco1.SelectedIndex].Trabajado_Puesto1 = !infoDisco[cbDisco1.SelectedIndex].Trabajado_Puesto1;
        }

        private void lInsE21_Click(object sender, EventArgs e)
        {
            //if (cbDisco1.SelectedIndex > 0)
            //    infoDisco[cbDisco1.SelectedIndex].Trabajado_Puesto2 = !infoDisco[cbDisco1.SelectedIndex].Trabajado_Puesto2;
        }

        private void lResE11_Click(object sender, EventArgs e)
        {
            //if (cbDisco1.SelectedIndex > 0)
            //{
            //    infoDisco[cbDisco1.SelectedIndex].Resultado_Puesto1++;
            //    if (infoDisco[cbDisco1.SelectedIndex].Resultado_Puesto1 > 2)
            //        infoDisco[cbDisco1.SelectedIndex].Resultado_Puesto1 = 0;
            //}
        }

        private void lResE21_Click(object sender, EventArgs e)
        {
            //if (cbDisco1.SelectedIndex > 0)
            //{
            //    infoDisco[cbDisco1.SelectedIndex].Resultado_Puesto2++;
            //    if (infoDisco[cbDisco1.SelectedIndex].Resultado_Puesto2 > 2)
            //        infoDisco[cbDisco1.SelectedIndex].Resultado_Puesto2 = 0;
            //}
        }

        private void lInsE12_Click(object sender, EventArgs e)
        {
            //if (cbDisco2.SelectedIndex > 0)
            //    infoDisco[cbDisco2.SelectedIndex].Trabajado_Puesto1 = !infoDisco[cbDisco2.SelectedIndex].Trabajado_Puesto1;
        }

        private void lInsE22_Click(object sender, EventArgs e)
        {
            //if (cbDisco2.SelectedIndex > 0)
            //    infoDisco[cbDisco1.SelectedIndex].Trabajado_Puesto2 = !infoDisco[cbDisco2.SelectedIndex].Trabajado_Puesto2;
        }

        private void lResE12_Click(object sender, EventArgs e)
        {
            //if (cbDisco2.SelectedIndex > 0)
            //{
            //    infoDisco[cbDisco2.SelectedIndex].Resultado_Puesto1++;
            //    if (infoDisco[cbDisco2.SelectedIndex].Resultado_Puesto1 > 2)
            //        infoDisco[cbDisco2.SelectedIndex].Resultado_Puesto1 = 0;
            //}
        }

        private void lResE22_Click(object sender, EventArgs e)
        {
            //if (cbDisco2.SelectedIndex > 0)
            //{
            //    infoDisco[cbDisco2.SelectedIndex].Resultado_Puesto2++;
            //    if (infoDisco[cbDisco2.SelectedIndex].Resultado_Puesto2 > 2)
            //        infoDisco[cbDisco2.SelectedIndex].Resultado_Puesto2 = 0;
            //}
        }

        private void lInsE1P_Click(object sender, EventArgs e)
        {
            //infoDiscoPortapapeles.Trabajado_Puesto1 = !infoDiscoPortapapeles.Trabajado_Puesto1;
        }

        private void lInsE2P_Click(object sender, EventArgs e)
        {
            //infoDiscoPortapapeles.Trabajado_Puesto2 = !infoDiscoPortapapeles.Trabajado_Puesto2;
        }

        private void lResE1P_Click(object sender, EventArgs e)
        {
            //infoDiscoPortapapeles.Resultado_Puesto1++;
            //if (infoDiscoPortapapeles.Resultado_Puesto1 > 2)
            //    infoDiscoPortapapeles.Resultado_Puesto1 = 0;
        }

        private void lResE2P_Click(object sender, EventArgs e)
        {
            //infoDiscoPortapapeles.Resultado_Puesto2++;
            //    if (infoDiscoPortapapeles.Resultado_Puesto2 > 2)
            //        infoDiscoPortapapeles.Resultado_Puesto2 = 0;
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
                    ulong[] IdNoExportados = EXEN_Procesamiento.result.Select(x => x.ID).Except(EXEN_Procesamiento.IDsExportadosCSV).ToArray();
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
                EXEN_Procesamiento.IDsExportadosCSV = new ulong[0];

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
