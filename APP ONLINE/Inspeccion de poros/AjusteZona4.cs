using Emgu.CV;
using EXEN;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Windows.Forms.DataVisualization.Charting;
using System.Windows.Media.Media3D;
using static EXEN.EXEN_Configuracion;
using static EXEN.EXEN_Procesamiento;

namespace Inspeccion_de_poros
{
    public partial class AjusteZona4 : Form
    {

        static int NumPerfilometro = 3;
        public AjusteZona4()
        {
            InitializeComponent();
            object valor;

            // Parámetros de perfilómetro
            {
                valor = f.db.LeerDato("Perfilometros", "AoiHeight",
                    new string[] { "NumPerf", "Receta", "NumCaptura" }, new object[] { 1, (int)Estados.Receta, NumCaptura });
                tbAlturaAOI.Text = valor != null && valor != DBNull.Value ? valor.ToString() : "";
                valor = f.db.LeerDato("Perfilometros", "AoiOffsetY",
                    new string[] { "NumPerf", "Receta", "NumCaptura" }, new object[] { 1, (int)Estados.Receta, NumCaptura });
                tbOffsetAOI.Text = valor != null && valor != DBNull.Value ? valor.ToString() : "";
                valor = f.db.LeerDato("Perfilometros", "TiempoExposicion",
                    new string[] { "NumPerf", "Receta", "NumCaptura" }, new object[] { 1, (int)Estados.Receta, NumCaptura });
                tbTiempoExp.Text = valor != null && valor != DBNull.Value ? valor.ToString() : "";
                valor = f.db.LeerDato("Perfilometros", "LightBrightness",
                    new string[] { "NumPerf", "Receta", "NumCaptura" }, new object[] { 1, (int)Estados.Receta, NumCaptura });
                tbLaser.Text = valor != null && valor != DBNull.Value ? valor.ToString() : "";
            }

            // Parámetros de Diametro Interior
            {
                valor = f.db.LeerDato("DiamInt", "FiltMed_Kernel", "Receta", (int)Estados.Receta);
                cbDiamInt_FiltMed_Kernel.SelectedIndex = valor != null && valor != DBNull.Value ? cbDiamInt_FiltMed_Kernel.Items.IndexOf(valor.ToString()) : -1;
                valor = f.db.LeerDato("DiamInt", "FiltMed_Iter", "Receta", (int)Estados.Receta);
                tbDiamInt_FiltMed_Iter.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("DiamInt", "BinGrad_min", "Receta", (int)Estados.Receta);
                tbDiamInt_BinGrad_Min.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("DiamInt", "BinGrad_max", "Receta", (int)Estados.Receta);
                tbDiamInt_BinGrad_Max.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("DiamInt", "MejorBin_Cierre", "Receta", (int)Estados.Receta);
                tbDiamInt_MejoraBin_Cierre.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("DiamInt", "MejorBin_Apert", "Receta", (int)Estados.Receta);
                tbDiamInt_MejoraBin_Apert.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
            }

            // Parámetros Taladros
            {
                ROITal = new ImgROI(pbROITal, new Point(461, 108), new Size(758, 613), this);
                valor = f.db.LeerDato("TalSup", "InicioROI", "Receta", (int)Estados.Receta);
                tbAgujeros_InicioROI.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("TalSup", "FinROI", "Receta", (int)Estados.Receta);
                tbAgujeros_FinROI.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("TalSup", "BinGrad_min", "Receta", (int)Estados.Receta);
                tbAgujeros_BinGrad_Min.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("TalSup", "BinGrad_max", "Receta", (int)Estados.Receta);
                tbAgujeros_BinGrad_Max.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("TalSup", "MejoraBin_ApertCierre", "Receta", (int)Estados.Receta);
                tbAgujeros_MejoraBin_ApertCierre.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("TalSup", "SelTal_AreaMin", "Receta", (int)Estados.Receta);
                tbAgujeros_SelTal_AreaMin.Text = valor != null && valor != DBNull.Value ? (1000 * Convert.ToSingle(valor)).ToString() : "";
                valor = f.db.LeerDato("TalSup", "SelTal_AreaMax", "Receta", (int)Estados.Receta);
                tbAgujeros_SelTal_AreaMax.Text = valor != null && valor != DBNull.Value ? (1000 * Convert.ToSingle(valor)).ToString() : "";
                valor = f.db.LeerDato("TalSup", "IterMaxAgujeroPartido", "Receta", (int)Estados.Receta);
                tbAgujeros_IterMaxAgujeroPartido.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
            }

            // Parámetros Avellanado
            {
                ROIAve = new ImgROI(pbROIAve, new Point(461, 108), new Size(758, 613), this);
                valor = f.db.LeerDato("Avellanado", "ROI_X1", "Receta", (int)Estados.Receta);
                tbAveX1.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("Avellanado", "ROI_X2", "Receta", (int)Estados.Receta);
                tbAveX2.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("Avellanado", "ROI_Y1", "Receta", (int)Estados.Receta);
                tbAveY1.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("Avellanado", "ROI_Y2", "Receta", (int)Estados.Receta);
                tbAveY2.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("Avellanado", "margenMascTal_ancho", "Receta", (int)Estados.Receta);
                tbAv_margenMascTal_ancho.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("Avellanado", "margenMascTal_alto", "Receta", (int)Estados.Receta);
                tbAv_margenMascTal_alto.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
            }

            // Parámetros ROIs
            {
                cbNumROI.SelectedIndex = 0;
                ROIs = new ImgROI(pbROIs, new Point(461, 108), new Size(758, 613), this);
                SeccionROIs = new ChartSeccion(cSeccionDisco, new Point(12, 19), new Size(1564, 738), this);
                aux.ActualizarDatosGraficoAlturasPerfilometro(this, cSeccionDisco, MedidaColumnas, NumPerfilometro);
            }

            // Parámetros ROI2
            {
                int NumRoi = 1;
                valor = f.db.LeerDato("ROIs", "margenMascTal_alto",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_margenMascTal_alto.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "margenMascTal_ancho",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_margenMascTal_ancho.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltRefl_CotaRelativa",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_FiltRefl_CotaRelativa.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                cbRoi1_FiltHamp_Kernel.SelectedIndex = valor != null && valor != DBNull.Value ? cbRoi1_FiltHamp_Kernel.Items.IndexOf(valor.ToString()) : -1;
                valor = f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_FiltHamp_NDevTip.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_FiltBilat_Fuerza.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_FiltBilat_Tamano.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_Ventana",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_BinCand_Ventana.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolSup",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_BinCand_TolSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolInf",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_BinCand_TolInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Cierre",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_MejBin_Cierre.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Apert",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_MejBin_Apert.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_FiltCand_DiamMin.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_FiltDef_ProfMin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Num",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_Rech_Num.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Diam",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_Rech_Diam.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Prof",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_Rech_Prof.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_AND",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                cbRoi4_Rech_Visible.Checked = valor != null && valor != DBNull.Value ? (bool)valor : true;
                valor = f.db.LeerDato("ROIs", "Rech_Dist",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_Rech_Dist.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }

            // Parámetros ROI3
            {
                int NumRoi = 2;
                valor = f.db.LeerDato("ROIs", "AnchoROICircular",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_AnchoROICircular.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";

                valor = f.db.LeerDato("ROIs", "Rech_Num",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_Rech_Num.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Diam",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_Rech_Diam.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Prof",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_Rech_Prof.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_AND",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                cbRoi2_Rech_Visible.Checked = valor != null && valor != DBNull.Value ? (bool)valor : true;
                valor = f.db.LeerDato("ROIs", "Rech_Dist",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_Rech_Dist.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }

        }

        // Variables del formulario
        FormMenuPrincipal f = (FormMenuPrincipal)Application.OpenForms["FormMenuPrincipal"];
        static ImgROI ROITal, ROIAve, ROIs;
        static ChartSeccion SeccionROIs;
        static float[] MedidaColumnas;
        private static readonly int NumCaptura = 4;



        // Parámetros de perfilómetro
        private void tbAlturaAOI_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 1, 1088, out float val))
            {
                f.db.EscribirDato("Perfilometros", "AoiHeight",
                    new string[] { "NumPerf", "Receta", "NumCaptura" }, new object[] { 1, (int)Estados.Receta, NumCaptura },
                    val);
            }
        }

        private void tbOffsetAOI_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 838, out float val))
            {
                f.db.EscribirDato("Perfilometros", "AoiOffsetY",
                    new string[] { "NumPerf", "Receta", "NumCaptura" }, new object[] { 1, (int)Estados.Receta, NumCaptura },
                    val);
            }
        }
        private void tbTiempoExp_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 100, 1000, out float val))
            {
                f.db.EscribirDato("Perfilometros", "TiempoExposicion",
                    new string[] { "NumPerf", "Receta", "NumCaptura" }, new object[] { 1, (int)Estados.Receta, NumCaptura },
                    val);
            }
        }
        private void tbLaser_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 100, out int val))
            {
                f.db.EscribirDato("Perfilometros", "LightBrightness",
                    new string[] { "NumPerf", "Receta", "NumCaptura" }, new object[] { 1, (int)Estados.Receta, NumCaptura },
                    val);
            }
        }


        // Para dibujar las pestañas de opciones
        private void tcParametros_DrawItem(object sender, DrawItemEventArgs e)
        {
            SuspendLayout();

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
            ResumeLayout();
            PerformLayout();
        }

        private void tcParametros_SelectedIndexChanged(object sender, EventArgs e)
        {

            SuspendLayout();

            if ((sender as TabControl).SelectedIndex != 1 && ROITal.Grande) ROITal.Reset();
            if ((sender as TabControl).SelectedIndex != 2 && ROIAve.Grande) ROIAve.Reset();
            if ((sender as TabControl).SelectedIndex != 3 && ROIs.Grande) ROIs.Reset();
            if ((sender as TabControl).SelectedIndex != 3 && SeccionROIs.Grande) SeccionROIs.Reset();


            GC.Collect();
            ResumeLayout();
            PerformLayout();

        }


        // Parámetros Diametro Interior
        private void cbDiamInt_FiltMed_Kernel_SelectedIndexChanged(object sender, EventArgs e)
        {
            f.db.EscribirDato("DiamInt", "FiltMed_Kernel", "Receta", (int)Estados.Receta ,
                Convert.ToInt32((sender as ComboBox).SelectedItem));
            DiametroInterior_KernelMediana = Convert.ToInt32((sender as ComboBox).SelectedItem);
        }

        private void tbDiamIntFiltMedIter_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                f.db.EscribirDato("DiamInt", "FiltMed_Iter", "Receta", (int)Estados.Receta, val);
                DiametroInterior_IterMediana = val;
            }
        }

        private void tbDiamInt_BinGrad_Min_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloatCompruebaMax(sender, e, tbDiamInt_BinGrad_Max, label7, -5, 5, out float val))
            {
                f.db.EscribirDato("DiamInt", "BinGrad_min", "Receta", (int)Estados.Receta, val);
                DiametroInterior_UmbralMinGrad = val;
            }
        }

        private void tbDiamInt_BinGrad_Max_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloatCompruebaMin(sender, e, tbDiamInt_BinGrad_Min, label7, -5, 5, out float val))
            {
                f.db.EscribirDato("DiamInt", "BinGrad_max", "Receta", (int)Estados.Receta, val);
                DiametroInterior_UmbralMinGrad = val;
            }
        }

        private void tbDiamInt_MejoraBin_Cierre_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                f.db.EscribirDato("DiamInt", "MejorBin_Cierre", "Receta", (int)Estados.Receta, val);
                DiametroInterior_IterCierre = val;
            }
        }

        private void tbDiamInt_MejoraBin_Apert_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                f.db.EscribirDato("DiamInt", "MejorBin_Apert", "Receta", (int)Estados.Receta, val);
                DiametroInterior_IterApertura = val;
            }
        }


        // Parámetros Taladros
        private void tbAgujeros_InicioROI_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseIntCompruebaMax(sender, e, tbAgujeros_FinROI, label7, 0, 2048, out int val))
            {
                f.db.EscribirDato("TalSup", "InicioROI", "Receta", (int)Estados.Receta, val);

                int temp = Agujeros1_ROI_Busqueda.Right;
                Agujeros1_ROI_Busqueda.X = val;
                Agujeros1_ROI_Busqueda.Width = temp - val;
                Refresh();
            }
        }

        private void tbAgujeros_FinROI_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseIntCompruebaMin(sender, e, tbAgujeros_InicioROI, label7, 0, 2048, out int val))
            {
                f.db.EscribirDato("TalSup", "FinROI", "Receta", (int)Estados.Receta, val);

                Agujeros1_ROI_Busqueda.Width = val - Agujeros1_ROI_Busqueda.X;
                Refresh();
            }
        }

        private void pbROITal_Paint(object sender, PaintEventArgs e)
        {
            SuspendLayout();

            Rectangle rect = new Rectangle(0, 0, (sender as PictureBox).Width, (sender as PictureBox).Height);
            e.Graphics.Clear(Color.Transparent);
            Bitmap bm = new Bitmap(aux.pathImgROI + "\\" + NumPerfilometro + ".tiff");
            float posInicioEscalada = (float)Agujeros1_ROI_Busqueda.X / bm.Width * (sender as PictureBox).Width;
            float posFinalEscalada = (float)Agujeros1_ROI_Busqueda.Right / bm.Width * (sender as PictureBox).Width;

            e.Graphics.DrawImage(bm, rect);

            e.Graphics.DrawLine(new Pen(Color.GreenYellow), posInicioEscalada, 0, posInicioEscalada, (sender as PictureBox).Height);
            e.Graphics.DrawLine(new Pen(Color.Tomato), posFinalEscalada, 0, posFinalEscalada, (sender as PictureBox).Height);

            bm.Dispose();
            ResumeLayout();
            PerformLayout();
        }

        private void pbROITal_Click(object sender, EventArgs e) { ROITal.CambiarTamano(); }

        private void tbAgujeros_BinGrad_Min_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseIntCompruebaMax(sender, e, tbAgujeros_BinGrad_Max, label7, -300, 300, out int val))
            {
                f.db.EscribirDato("TalSup", "BinGrad_min", "Receta", (int)Estados.Receta, val);
                Agujeros1_GradMin = val;
            }
        }

        private void tbAgujeros_BinGrad_Max_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseIntCompruebaMin(sender, e, tbAgujeros_BinGrad_Min, label7, -300, 300, out int val))
            {
                f.db.EscribirDato("TalSup", "BinGrad_max", "Receta", (int)Estados.Receta, val);
                Agujeros1_GradMax = val;
            }
        }

        private void tbAgujeros_MejoraBin_ApertCierre_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                f.db.EscribirDato("TalSup", "MejoraBin_ApertCierre", "Receta", (int)Estados.Receta, val);
                Agujeros1_IterAperturaCierre = val;
            }
        }

        private void tbAgujeros_SelTal_AreaMin_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloatCompruebaMax(sender, e, tbAgujeros_SelTal_AreaMax, label7, 0.1f, 15, out float val))
            {
                f.db.EscribirDato("TalSup", "SelTal_AreaMin", "Receta", (int)Estados.Receta, val / 1000);
                Agujeros1_AreaMinComp = val / 1000;
            }
        }

        private void tbAgujeros_SelTal_AreaMax_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloatCompruebaMin(sender, e, tbAgujeros_SelTal_AreaMin, label7, 0.1f, 15, out float val))
            {
                f.db.EscribirDato("TalSup", "SelTal_AreaMax", "Receta", (int)Estados.Receta, val / 1000);
                Agujeros1_AreaMaxComp = val / 1000;
            }
        }


        // Parámetros Avellanado
        private void tbAveX1_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseIntCompruebaMax(sender, e, tbAveX2, label7, 0, 2048, out int val))
            {
                f.db.EscribirDato("Avellanado", "ROI_X1", "Receta", (int)Estados.Receta, val);

                int temp = Agujeros1_ROI_Avellanado.Right;
                Agujeros1_ROI_Avellanado.X = val;
                Agujeros1_ROI_Avellanado.Width = temp - val;
                Refresh();
            }
        }

        private void tbAveX2_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseIntCompruebaMin(sender, e, tbAveX1, label7, 0, 2048, out int val))
            {
                f.db.EscribirDato("Avellanado", "ROI_X2", "Receta", (int)Estados.Receta, val);

                Agujeros1_ROI_Avellanado.Width = val - Agujeros1_ROI_Avellanado.X;
                Refresh();
            }
        }

        private void tbAveY1_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseIntCompruebaMax(sender, e, tbAveY2, label7, 0, 10000, out int val))
            {
                f.db.EscribirDato("Avellanado", "ROI_Y1", "Receta", (int)Estados.Receta, val);

                int temp = Agujeros1_ROI_Avellanado.Bottom;
                Agujeros1_ROI_Avellanado.Y = val;
                Agujeros1_ROI_Avellanado.Height = temp - val;
                Refresh();
            }
        }

        private void tbAveY2_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseIntCompruebaMin(sender, e, tbAveY1, label7, 0, 10000, out int val))
            {
                f.db.EscribirDato("Avellanado", "ROI_Y2", "Receta", (int)Estados.Receta, val);

                Agujeros1_ROI_Avellanado.Height = val - Agujeros1_ROI_Avellanado.Y;
                Refresh();
            }
        }

        private void pbROIAve_Click(object sender, EventArgs e) { ROIAve.CambiarTamano(); }

        private void pbROIAve_Paint(object sender, PaintEventArgs e)
        {
            SuspendLayout();

            Rectangle rect = new Rectangle(0, 0, (sender as PictureBox).Width, (sender as PictureBox).Height);
            e.Graphics.Clear(Color.Transparent);
            Bitmap bm = new Bitmap(aux.pathImgROI + "\\Avellanado.tif");
            float posX1Escalada = (float)Agujeros1_ROI_Avellanado.X / bm.Width * (sender as PictureBox).Width;
            float posX2Escalada = (float)Agujeros1_ROI_Avellanado.Right / bm.Width * (sender as PictureBox).Width;
            float posY1Escalada = (float)Agujeros1_ROI_Avellanado.Y / bm.Height * (sender as PictureBox).Height;
            float posY2Escalada = (float)Agujeros1_ROI_Avellanado.Bottom / bm.Height * (sender as PictureBox).Height;

            e.Graphics.DrawImage(bm, rect);

            e.Graphics.DrawLine(new Pen(Color.GreenYellow), posX1Escalada, 0, posX1Escalada, (sender as PictureBox).Height);
            e.Graphics.DrawLine(new Pen(Color.Tomato), posX2Escalada, 0, posX2Escalada, (sender as PictureBox).Height);
            e.Graphics.DrawLine(new Pen(Color.Blue), 0, posY1Escalada, (sender as PictureBox).Width, posY1Escalada);
            e.Graphics.DrawLine(new Pen(Color.Yellow), 0, posY2Escalada, (sender as PictureBox).Width, posY2Escalada);

            bm.Dispose();
            ResumeLayout();
            PerformLayout();
        }

        private void tbAve_Porcentaje_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 100, out int val))
            {
                f.db.EscribirDato("Avellanado", "Porcentaje", "Receta", (int)Estados.Receta, val);
                Agujeros1_PorcentajeCoincidenciaAvell = val / 100f;
            }
        }

        private void tbAve_NumObjetivo_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 100, out int val))
            {
                f.db.EscribirDato("Avellanado", "NumObjetivo", "Receta", (int)Estados.Receta, val);
                Agujeros1_NumAvellanadosObjetivo = val;
            }
        }


        // Parámetros ROIs - inicio y fin ROI
        private void cbNumROI_SelectedIndexChanged(object sender, EventArgs e)
        {
            switch ((sender as ComboBox).SelectedIndex)
            {
                default:
                    tbROIs_Inicio.Text = "";
                    tbROIs_Fin.Text = "";
                    break;
                case 0:
                    tbROIs_Inicio.Text = "";
                    tbROIs_Fin.Text = "";
                    break;
                case 1:
                    tbROIs_Inicio.Text = poros3_ROIs[(sender as ComboBox).SelectedIndex].X.ToString();
                    tbROIs_Fin.Text = poros3_ROIs[(sender as ComboBox).SelectedIndex].Right.ToString();
                    break;

            }

            Refresh();
        }

        private void pbROIs_Click(object sender, EventArgs e) { ROIs.CambiarTamano(); }

        private void pbROIs_Paint(object sender, PaintEventArgs e)
        {
            SuspendLayout();

            Rectangle rect = new Rectangle(0, 0, (sender as PictureBox).Width, (sender as PictureBox).Height);
            e.Graphics.Clear(Color.Transparent);
            Bitmap bm = new Bitmap(aux.pathImgROI + "\\" + NumPerfilometro +".tiff");

            e.Graphics.DrawImage(bm, rect);

            if (cbNumROI.SelectedIndex > 0)
            {
                float posInicioEscalada = (float)poros3_ROIs[cbNumROI.SelectedIndex].X / bm.Width * (sender as PictureBox).Width;
                float posFinalEscalada = (float)poros3_ROIs[cbNumROI.SelectedIndex].Right / bm.Width * (sender as PictureBox).Width;

                e.Graphics.DrawLine(new Pen(Color.GreenYellow), posInicioEscalada, 0, posInicioEscalada, (sender as PictureBox).Height);
                e.Graphics.DrawLine(new Pen(Color.Tomato), posFinalEscalada, 0, posFinalEscalada, (sender as PictureBox).Height);
            }

            bm.Dispose();
            ResumeLayout();
            PerformLayout();
        }

        private void tbROIs_Inicio_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (cbNumROI.SelectedIndex > 0)
            {
                if (aux.ParseIntCompruebaMax(sender, e, tbROIs_Fin, label7, 0, 2048, out int val))
                {
                    f.db.EscribirDato("ROIs", "InicioROI", 
                        new string[] { "Receta", "Perfilometro", "ROI" }, 
                        new object[] { (int)Estados.Receta, NumPerfilometro, cbNumROI.SelectedIndex }, val);

                    int temp = poros3_ROIs[cbNumROI.SelectedIndex].Right;
                    poros3_ROIs[cbNumROI.SelectedIndex].X = val;
                    poros3_ROIs[cbNumROI.SelectedIndex].Width = temp - val;
                    Refresh();
                }
            }
        }

        private void tbROIs_Fin_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (cbNumROI.SelectedIndex > 0)
            {
                if (aux.ParseIntCompruebaMin(sender, e, tbROIs_Inicio, label7, 0, 2048, out int val))
                {
                    f.db.EscribirDato("ROIs", "FinROI",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, cbNumROI.SelectedIndex }, val);

                    poros3_ROIs[cbNumROI.SelectedIndex].Width =
                        val - poros3_ROIs[cbNumROI.SelectedIndex].X;

                    Refresh();
                }
            }
        }

        private void tbROIs_Inicio_Click(object sender, EventArgs e)
        {
            if (cbNumROI.SelectedIndex <= 0)
            {
                (sender as TextBox).Text = "";
                label7.Focus();
            }
        }

        private void tbROIs_Fin_Click(object sender, EventArgs e)
        {
            if (cbNumROI.SelectedIndex <= 0)
            {
                (sender as TextBox).Text = "";
                label7.Focus();
            }
        }

        private void bActualizarCap_Click(object sender, EventArgs e)
        {
            OFD.InitialDirectory = DirectorioGuardado;


            if (OFD.ShowDialog() == DialogResult.OK)
            {
                int indiceRuta;
                char[] nombreCarpetaChars = new char[OFD.FileName.Length];
                string nombreCarpeta;
                string nombreArchivo;

                // A partir del nombre del archivo, sacamos el nombre de la carpeta
                indiceRuta = OFD.FileName.LastIndexOf('\\');
                OFD.FileName.CopyTo(0, nombreCarpetaChars, 0, indiceRuta);
                nombreCarpeta = new string(nombreCarpetaChars, 0, indiceRuta);
                nombreArchivo = nombreCarpeta + "\\" + NumPerfilometro + ".tiff";

                if (File.Exists(nombreArchivo))
                {
                    // Guardamos la captura normal
                    File.Copy(nombreArchivo, aux.pathImgROI + "\\" + NumPerfilometro + ".tiff", true);

                    // Creamos y guardamos la captura con los taladros alineados
                    Mat cap = new Mat(nombreArchivo, Emgu.CV.CvEnum.ImreadModes.AnyDepth);
                    analisisTaladros tal = MideTaladrosINS1(cap.Clone());
                    int indexZero = 0;
                    int dplz = calcDplzTaladrosINS1(tal, ref indexZero);
                    dplzCapturaY(ref cap, dplz);
                    cap.Save(aux.pathImgROI + "\\Avellanado.tif");

                    // Creamos y guardamos la sección de la captura
                    Mat dst = CalculaMatrizPosiciones(cap, NumPerfilometro).Split()[2];
                    MedidaColumnas = new float[cap.Cols];
                    for (int c = 0; c < MedidaColumnas.Length; c++)
                    {
                        float[] col = new float[cap.Rows];
                        dst.Col(c).CopyTo(col);

                        col = col.Where(x => !float.IsNaN(x)).ToArray();

                        if (col.Length == 0) MedidaColumnas[c] = float.NaN;
                        else
                        {
                            Array.Sort(col);
                            MedidaColumnas[c] = col[col.Length / 2];
                        }
                    }
                    cap.Dispose();
                    dst.Dispose();
                    using (StreamWriter sw = new StreamWriter(aux.pathImgROI + "\\" + NumPerfilometro + ".dat", false))
                    {
                        for (int i = 0; i < MedidaColumnas.Length; i++)
                            sw.WriteLine(MedidaColumnas[i].ToString());

                        sw.Close();
                    }


                    aux.ActualizarDatosGraficoAlturasPerfilometro(this, cSeccionDisco, MedidaColumnas, NumPerfilometro);
                    Refresh();
                }
                else
                {
                    aux.AnadirAlarma("No se encuentra el archivo: " + nombreArchivo);
                }

            }

            OFD.Dispose();
        }

        private void cSeccionDisco_Click(object sender, EventArgs e)
        {
            SeccionROIs.CambiarTamano();
            aux.ActualizarDatosGraficoAlturasPerfilometro(this, cSeccionDisco, MedidaColumnas, NumPerfilometro);
        }

        private void cSeccionDisco_Paint(object sender, PaintEventArgs e)
        {
            aux.DibujarROIsEnGrafico(this, sender as Chart, e, poros3_ROIs);
        }


        // Parámetros ROIs - parámetros y criterios rechazo (se usan en todas las ROIs

        private void tbRoi_margenMascTal_alto_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 150, out int val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "margenMascTal_alto",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        poros3_margenMascTal_alto = val;
                        break;
                }
            }
        }

        private void tbRoi_margenMascTal_ancho_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 150, out int val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "margenMascTal_ancho",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        poros3_margenMascTal_ancho = val;
                        break;
                }
            }
        }

        private void tbRoi_FiltRefl_CotaRelativa_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 15, out float val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "FiltRefl_CotaRelativa",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        poros3_distUmbralFiltReflejos_ROIgorro2 = val;
                        break;
                }
            }
        }

        private void tbRoi_AnchoROICircular_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 15, out float val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "AnchoROICircular",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 2:
                        poros3_ancho_banda_ROItal = val;
                        break;
                }
            }
        }

        private void cbRoi_FiltHamp_Kernel_SelectedIndexChanged(object sender, EventArgs e)
        {
            int NumRoi = Convert.ToInt32((sender as ComboBox).Name.ToCharArray()[5]) - '0';

            f.db.EscribirDato("ROIs", "FiltHamp_Kernel",
                new string[] { "Receta", "Perfilometro", "ROI" },
                new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, Convert.ToInt32((sender as ComboBox).SelectedItem));

            switch (NumRoi)
            {
                default:
                    break;
                case 1:
                    cap31_param.Hampel_kSize = Convert.ToInt32((sender as ComboBox).SelectedItem);
                    break;
            }
        }

        private void tbRoi_FiltHamp_NDevTip_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0.1f, 3, out float val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "FiltHamp_NDevTip",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_param.Hampel_nDevTip = val;
                        break;
                }
            }
        }

        private void tbRoi_FiltBilat_Fuerza_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 200, out int val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "FiltBilat_Fuerza",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_param.Bilat_sigmaValor = val;
                        break;
                }
            }
        }

        private void tbRoi_FiltBilat_Tamano_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 200, out int val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "FiltBilat_Tamano",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_param.Bilat_sigmaEspacio = val;
                        break;
                }
            }
        }

        private void tbRoi_BinCand_Ventana_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 500, out int val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "BinCand_Ventana",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_param.DimVentana = val;
                        break;
                }
            }
        }

        private void tbRoi_BinCand_TolSup_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0.1f, 1, out float val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "BinCand_TolSup",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_param.bandaSuperior_superf = val;
                        break;
                }
            }
        }

        private void tbRoi_BinCand_TolInf_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0.1f, 1, out float val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "BinCand_TolInf",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_param.bandaInferior_superf = val;
                        break;
                }
            }
        }

        private void tbRoi_MejBin_Cierre_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "MejBin_Cierre",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_param.iterCierre = val;
                        break;
                }
            }
        }

        private void tbRoi_MejBin_Apert_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "MejBin_Apert",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_param.iterApertura = val;
                        break;
                }
            }
        }

        private void tbRoi_FiltCand_DiamMin_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "FiltCand_DiamMin",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_param.DiamPxMin = val;
                        break;
                }
            }
        }

        private void tbRoi_FiltDef_ProfMin_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 1, out float val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "FiltDef_ProfMin",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_param.UmbralTamano = val;
                        break;
                }
            }
        }

        private void tbRoi_Rech_Num_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "Rech_Num",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_crit.numMax = val;
                        break;
                    case 2:
                        cap3circ_crit.numMax = val;
                        break;
                }

            }
        }

        private void tbRoi_Rech_Prof_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 10, out float val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "Rech_Prof",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_crit.profMax = val;
                        break;
                    case 2:
                        cap3circ_crit.profMax = val;
                        break;
                }
            }
        }

        private void tbAgujeros_IterMaxAgujeroPartido_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 5, 20, out int val))
            {
                f.db.EscribirDato("TalSup", "IterMaxAgujeroPartido", "Receta", (int)Estados.Receta, val);
                Agujeros1_IterMaxAgujeroPartido = val;
            }
        }

        private void tbAgujeros_NumTaladros(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 1, 20, out int val))
            {
                f.db.EscribirDato("TalSup", "NumTaladros", "Receta", (int)Estados.Receta, val);
                Agujeros1_NumTaladros = val;
            }
        }

        private void tbRoi_Rech_Diam_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 10, out float val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "Rech_Diam",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_crit.diamMax = val;
                        break;
                    case 2:
                        cap3circ_crit.diamMax = val;
                        break;
                }
            }
        }

        private void tbAv_margenMascTal_alto_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 150, out int val))
            {
                f.db.EscribirDato("Avellanado", "margenMascTal_alto", "Receta", (int)Estados.Receta, val);

                poros3_margenMascAv_alto = val;

            }
        }

        private void tbAv_margenMascTal_ancho_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 150, out int val))
            {
                f.db.EscribirDato("Avellanado", "margenMascTal_ancho", "Receta",(int)Estados.Receta, val);

                poros3_margenMascAv_ancho = val;

            }
        }

        private void cbRoi_Rech_Visible_CheckedChanged(object sender, EventArgs e)
        {
            int NumRoi = Convert.ToInt32((sender as CheckBox).Name.ToCharArray()[3]) - '0';

            f.db.EscribirDato("ROIs", "Rech_AND",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, (sender as CheckBox).Checked);

            switch (NumRoi)
            {
                default:
                    break;
                case 1:
                    cap31_crit.and = (sender as CheckBox).Checked;
                        break;
                case 2:
                    cap3circ_crit.and = (sender as CheckBox).Checked;
                    break;
            }
        }

        private void tbRoi_Rech_Dist_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 150, out float val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[3]) - '0';

                f.db.EscribirDato("ROIs", "Rech_Dist",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap31_crit.distMin = val;
                        break;
                    case 2:
                        cap3circ_crit.distMin = val;
                        break;
                }
            }
        }
        
    }
}
