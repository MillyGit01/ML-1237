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
    public partial class AjusteZona1 : Form
    {
        static int NumPerfilometro = 0;
        public AjusteZona1()
        {
            InitializeComponent();
            object valor;

            // Parámetros de perfilómetro
            {
                //valor = f.db.LeerDato("Perfilometros", "NumCaptura",
                //    new string[] { "NumPerf", "Receta" }, new object[] { 1, (int)Estados.Receta });
                //cbNumCap.SelectedIndex = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor) : -1;
                valor = f.db.LeerDato("Perfilometros", "TiempoExposicion",
                    new string[] { "NumPerf", "Receta", "NumCaptura" }, new object[] { 1, (int)Estados.Receta, 1 });
                tbTiempoExp.Text = valor != null && valor != DBNull.Value ? valor.ToString() : "";
                valor = f.db.LeerDato("Perfilometros", "LightBrightness",
                    new string[] { "NumPerf", "Receta", "NumCaptura" }, new object[] { 1, (int)Estados.Receta, 1 });
                tbLaser.Text = valor != null && valor != DBNull.Value ? valor.ToString() : "";
            }

            // Parámetros Diámetro exterior
            {
                valor = f.db.LeerDato("DiamExt", "IterCierre", "Receta", (int)Estados.Receta);
                tbDiamExt_IterCierre.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("DiamExt", "FiltMed_Kernel", "Receta", (int)Estados.Receta);
                cbDiamExt_FiltMed_Kernel.SelectedIndex = valor != null && valor != DBNull.Value ? cbRoi1_FiltHamp_Kernel.Items.IndexOf(valor.ToString()) : -1;
                valor = f.db.LeerDato("DiamExt", "FiltMed_Iter", "Receta", (int)Estados.Receta);
                tbDiamExt_FiltMed_Iter.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("DiamExt", "UmbralMinGrad", "Receta", (int)Estados.Receta);
                tbDiamExt_BinGrad_Min.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("DiamExt", "UmbralMaxGrad", "Receta", (int)Estados.Receta);
                tbDiamExt_BinGrad_Max.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("DiamExt", "Porcentaje_AreaMinComp", "Receta", (int)Estados.Receta);
                tbDiamExt_Porcentaje_AreaMinComp.Text = valor != null && valor != DBNull.Value ? (Convert.ToSingle(valor)*1000).ToString() : "";
            }

            // Parámetros Grosor cantos
            {
                valor = f.db.LeerDato("Cantos", "MedianaK", "Receta", (int)Estados.Receta);
                tbCantos_MedianaK.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "BilateralD", "Receta", (int)Estados.Receta);
                tbCantos_BilateralK.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "SigmaColor", "Receta", (int)Estados.Receta);
                tbCantos_SigmaColor.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "SigmaSpace", "Receta", (int)Estados.Receta);
                tbCantos_SigmaSpace.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "AnchoMinDefecto", "Receta", (int)Estados.Receta);
                tbCantos_AnchoMinDefecto.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "AltoMinDefecto", "Receta", (int)Estados.Receta);
                tbCantos_AltoMinDefecto.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "ROITopFrac", "Receta", (int)Estados.Receta);
                tbCantos_ROITopFrac.Text = valor != null && valor != DBNull.Value ? (Convert.ToSingle(valor)*100).ToString() : "";
                valor = f.db.LeerDato("Cantos", "ROIBotFrac", "Receta", (int)Estados.Receta);
                tbCantos_ROIBotFrac.Text = valor != null && valor != DBNull.Value ? (Convert.ToSingle(valor)*100).ToString() : "";
                valor = f.db.LeerDato("Cantos", "EquilTolX", "Receta", (int)Estados.Receta);
                tbCantos_EquilTolX.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "EquilAlturaMin", "Receta", (int)Estados.Receta);
                tbCantos_EquilAlturaMin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "AnchuraBusqueda", "Receta", (int)Estados.Receta);
                tbCantos_AnchuraBusqueda.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "AnchoBandaInf", "Receta", (int)Estados.Receta);
                tbCantos_AnchoBandaInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "BusquedaAutoI", "Receta", (int)Estados.Receta);
                tsBusquedaAutoInt.Checked = valor != null && valor != DBNull.Value ? (bool)valor : true;
                valor = f.db.LeerDato("Cantos", "BusquedaAutoE", "Receta", (int)Estados.Receta);
                tsBusquedaAutoExt.Checked = valor != null && valor != DBNull.Value ? (bool)valor : true;
                valor = f.db.LeerDato("Cantos", "OffsetAlabeo0", "Receta", (int)Estados.Receta);
                tbCantos_OffsetAlabeo0.Text=valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "OffsetAlabeo1", "Receta", (int)Estados.Receta);
                tbCantos_OffsetAlabeo1.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "OffsetAlabeo2", "Receta", (int)Estados.Receta);
                tbCantos_OffsetAlabeo2.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "OffsetAlabeo3", "Receta", (int)Estados.Receta);
                tbCantos_OffsetAlabeo3.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "ToleranciaBandaInf", "Receta", (int)Estados.Receta);
                tbCantos_ToleranciaBandaInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "AnchoBandaSup", "Receta", (int)Estados.Receta);
                tbCantos_AnchoBandaSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Cantos", "ToleranciaBandaSup", "Receta", (int)Estados.Receta);
                tbCantos_ToleranciaBandaSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }

            // Parámetros Equilibrado
            {
                valor = f.db.LeerDato("Equilibrado", "UmbralMinGrad", "Receta", (int)Estados.Receta);
                tbEquil_UmbralMinGrad.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Equilibrado", "UmbralMaxGrad", "Receta", (int)Estados.Receta);
                tbEquil_UmbralMaxGrad.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Equilibrado", "PorcentajeAnchoMaxComp", "Receta", (int)Estados.Receta);
                tbEquil_PorcentajeAnchoMaxComp.Text = valor != null && valor != DBNull.Value ? (Convert.ToSingle(valor)*1000).ToString() : "";
                valor = f.db.LeerDato("Equilibrado", "DistXMin", "Receta", (int)Estados.Receta);
                tbEquil_DistXMin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Equilibrado", "DistXMax", "Receta", (int)Estados.Receta);
                tbEquil_DistXMax.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Equilibrado", "DistYMax", "Receta", (int)Estados.Receta);
                tbEquil_DistYMax.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Equilibrado", "PorcentajeAltoMinComp", "Receta", (int)Estados.Receta);
                tbEquil_PorcentajeAltoMinComp.Text = valor != null && valor != DBNull.Value ? (Convert.ToSingle(valor)*1000).ToString() : "";
                valor = f.db.LeerDato("Equilibrado", "Alargar", "Receta", (int)Estados.Receta);
                tbEquil_Alargar.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("Equilibrado", "Ensanchar", "Receta", (int)Estados.Receta);
                tbEquil_Ensanchar.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }


            // Parámetros ROIs
            {
                cbNumROI.SelectedIndex = 0;
                ROIs = new ImgROI(pbROIs, new Point(461, 108), new Size(758, 613), this);
                SeccionROIs = new ChartSeccion(cSeccionDisco, new Point(12, 19), new Size(1564, 738), this);
                aux.ActualizarDatosGraficoAlturasPerfilometro(this, cSeccionDisco, MedidaColumnas, NumPerfilometro);
            }

            // Parámetros ROI1
            {
                int NumRoi = 1;
                bool EsEquilibrado = false;
                valor = f.db.LeerDato("ROIs", "Mascara_Cierre",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, 1, 0 });
                tbRoi1_IterCierre.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                tbRoi2_IterCierre.Text = tbRoi1_IterCierre.Text;
                tbRoi3_IterCierre.Text = tbRoi1_IterCierre.Text;
                tbRoi4_IterCierre.Text = tbRoi1_IterCierre.Text;
                valor = f.db.LeerDato("ROIs", "Mascara_Dilat",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, 1, 0 });
                tbRoi1_IterDilat.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                tbRoi2_IterDilat.Text = tbRoi1_IterDilat.Text;
                tbRoi3_IterDilat.Text = tbRoi1_IterDilat.Text;
                tbRoi4_IterDilat.Text = tbRoi1_IterDilat.Text;
                valor = f.db.LeerDato("ROIs", "EliminarVentanas_PorcentFondo",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, 1, 0 });
                tbRoi1_PorcentajeFondoUmbral.Text = valor != null && valor != DBNull.Value ? (Convert.ToSingle(valor) * 100).ToString() : "";
                tbRoi2_PorcentajeFondoUmbral.Text = tbRoi1_PorcentajeFondoUmbral.Text;
                tbRoi3_PorcentajeFondoUmbral.Text = tbRoi1_PorcentajeFondoUmbral.Text;
                tbRoi4_PorcentajeFondoUmbral.Text = tbRoi1_PorcentajeFondoUmbral.Text;
                valor = f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                cbRoi1_FiltHamp_Kernel.SelectedIndex = valor != null && valor != DBNull.Value ? cbRoi1_FiltHamp_Kernel.Items.IndexOf(valor.ToString()) : -1;
                valor = f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_FiltHamp_NDevTip.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_FiltBilat_Fuerza.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_FiltBilat_Tamano.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_Ventana",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_BinCand_Ventana.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolSup",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_BinCand_TolSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolInf",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_BinCand_TolInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Cierre",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_MejBin_Cierre.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Apert",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_MejBin_Apert.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_FiltCand_DiamMin.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltCand_DiamMax",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_FiltCand_DiamMax.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_FiltDef_ProfMin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Num",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_Rech_Num.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Diam",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_Rech_Diam.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Prof",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_Rech_Prof.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_AND",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tsRoi1_Rech_AND.Checked = valor != null && valor != DBNull.Value ? (bool)valor : true;
                valor = f.db.LeerDato("ROIs", "Rech_Dist",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi1_Rech_Dist.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }

            // Parámetros ROI2
            {
                int NumRoi = 2;
                bool EsEquilibrado = false;
                valor = f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                cbRoi2_FiltHamp_Kernel.SelectedIndex = valor != null && valor != DBNull.Value ? cbRoi2_FiltHamp_Kernel.Items.IndexOf(valor.ToString()) : -1;
                valor = f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_FiltHamp_NDevTip.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_FiltBilat_Fuerza.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_FiltBilat_Tamano.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_Ventana",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_BinCand_Ventana.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolSup",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_BinCand_TolSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolInf",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_BinCand_TolInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Cierre",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_MejBin_Cierre.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Apert",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_MejBin_Apert.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_FiltCand_DiamMin.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltCand_DiamMax",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_FiltCand_DiamMax.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_FiltDef_ProfMin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Num",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });

                valor = f.db.LeerDato("ROIs", "Rech_Num",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_Rech_Num.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Diam",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_Rech_Diam.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Prof",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_Rech_Prof.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_AND",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tsRoi2_Rech_AND.Checked = valor != null && valor != DBNull.Value ? (bool)valor : true;
                valor = f.db.LeerDato("ROIs", "Rech_Dist",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi2_Rech_Dist.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }

            // Parámetros ROI1 - Equilibrado
            {
                int NumRoi = 1;
                bool EsEquilibrado = true;
                valor = f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                cbRoi3_FiltHamp_Kernel.SelectedIndex = valor != null && valor != DBNull.Value ? cbRoi3_FiltHamp_Kernel.Items.IndexOf(valor.ToString()) : -1;
                valor = f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi3_FiltHamp_NDevTip.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi3_FiltBilat_Fuerza.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi3_FiltBilat_Tamano.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_Ventana",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi3_BinCand_Ventana.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolSup",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi3_BinCand_TolSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolInf",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi3_BinCand_TolInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Cierre",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi3_MejBin_Cierre.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Apert",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi3_MejBin_Apert.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi3_FiltCand_DiamMin.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi3_FiltDef_ProfMin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }

            // Parámetros ROI2 - Equilibrado
            {
                int NumRoi = 2;
                bool EsEquilibrado = true;
                valor = f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                cbRoi4_FiltHamp_Kernel.SelectedIndex = valor != null && valor != DBNull.Value ? cbRoi4_FiltHamp_Kernel.Items.IndexOf(valor.ToString()) : -1;
                valor = f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi4_FiltHamp_NDevTip.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi4_FiltBilat_Fuerza.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi4_FiltBilat_Tamano.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_Ventana",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi4_BinCand_Ventana.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolSup",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi4_BinCand_TolSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolInf",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi4_BinCand_TolInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Cierre",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi4_MejBin_Cierre.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Apert",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi4_MejBin_Apert.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi4_FiltCand_DiamMin.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(EsEquilibrado) });
                tbRoi4_FiltDef_ProfMin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }
        }

        // Variables del formulario
        FormMenuPrincipal f = (FormMenuPrincipal)Application.OpenForms["FormMenuPrincipal"];
        static ImgROI ROIs;
        static ChartSeccion SeccionROIs;
        static float[] MedidaColumnas;
        


        // Parámetros de perfilómetro
        private void cbNumCap_SelectedIndexChanged(object sender, EventArgs e)
        {
            if (Application.OpenForms.Count > 1)
            {
                string[] parametros = { "Std::AcquisitionFrameCount", "Std::Height", "Std::EncoderDivider" };
                switch ((sender as ComboBox).SelectedIndex)
                {
                    default:
                        return;
                    case 0: //10.000
                        ActualizarParametroInt(NumPerfilometro, parametros, new int[] { 5, 2000, 4 });
                        break;
                    case 1: //8.000
                        ActualizarParametroInt(NumPerfilometro, parametros, new int[] { 5, 1600, 5 });
                        break;
                    case 2: //6.665
                        ActualizarParametroInt(NumPerfilometro, parametros, new int[] { 5, 1333, 6 });
                        break;
                    case 3: //5.000
                        ActualizarParametroInt(NumPerfilometro, parametros, new int[] { 5, 1000, 8 });
                        break;
                }

                f.db.EscribirDato("Perfilometros", "NumCapturasIndex",
                    new string[] { "Perfilometro", "Receta" }, new object[] { NumPerfilometro, (int)Estados.Receta },
                    (sender as ComboBox).SelectedIndex);

                label7.Focus();
            }
        }

        private void tbVelGiroAuto_KeyPress(object sender, KeyPressEventArgs e)
        {
            //if (aux.ParseInt(sender, e, label7, 0, 100, out int val))
            //{
            //    f.db.EscribirDato("Perfilometros", "VelocidadGiroAuto",
            //        new string[] { "Perfilometro", "Receta" }, new object[] { 1, (int)Estados.Receta },
            //        val);
            //    f.db.EscribirDato("Perfilometros", "VelocidadGiroAuto",
            //        new string[] { "Perfilometro", "Receta" }, new object[] { NumPerfilometro, (int)Estados.Receta },
            //        val);
            //    f.db.EscribirDato("Perfilometros", "VelocidadGiroAuto",
            //        new string[] { "Perfilometro", "Receta" }, new object[] { 3, (int)Estados.Receta },
            //        val);

            //    f.con.lDatosHMI();
            //    Estados.VelocidadGiroE1_auto = (short)val;
            //    f.con.eDatosHMI();
            //}
        }

        private void tbTiempoExp_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 100, 1000, out float val))
            {
                //ActualizarParametroFloat(NumPerfilometro, "Std::ExposureTime", val);

                f.db.EscribirDato("Perfilometros", "TiempoExposicion",
                    new string[] { "Perfilometro", "Receta", "NumCaptura" }, new object[] { NumPerfilometro, (int)Estados.Receta,1 },
                    val);
            }
        }

        private void tbLaser_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 100, out int val))
            {
                ActualizarParametroFloat(NumPerfilometro, "Std::LightBrightness", val);

                f.db.EscribirDato("Perfilometros", "Laser",
                    new string[] { "Perfilometro", "Receta","NumCaptura" }, new object[] { NumPerfilometro, (int)Estados.Receta,1 },
                    val);
            }
        }


        // Parámetros Diámetro Exterior
        private void tbDiamExt_IterCierre_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                f.db.EscribirDato("DiamExt", "IterCierre", "Receta", (int)Estados.Receta, val);
                DiametroExterior_IterCierre = val;
            }
        }

        private void cbDiamExt_FiltMed_Kernel_SelectedIndexChanged(object sender, EventArgs e)
        {
            f.db.EscribirDato("DiamExt", "FiltMed_Kernel", "Receta", (int)Estados.Receta,
                Convert.ToInt32((sender as ComboBox).SelectedItem));
            DiametroExterior_KernelMediana = Convert.ToInt32((sender as ComboBox).SelectedItem);
        }

        private void tbDiamExt_FiltMed_Iter_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                f.db.EscribirDato("DiamExt", "FiltMed_Iter", "Receta", (int)Estados.Receta, val);
                DiametroExterior_IterMediana = val;
            }
        }

        private void tbDiamExt_BinGrad_Min_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloatCompruebaMax(sender, e, tbDiamExt_BinGrad_Max, label7, -5, 5, out float val))
            {
                f.db.EscribirDato("DiamExt", "UmbralMinGrad", "Receta", (int)Estados.Receta, val);
                DiametroExterior_UmbralMinGrad = val;
            }
        }

        private void tbDiamExt_BinGrad_Max_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloatCompruebaMin(sender, e, tbDiamExt_BinGrad_Min, label7, -5, 5, out float val))
            {
                f.db.EscribirDato("DiamExt", "UmbralMaxGrad", "Receta", (int)Estados.Receta, val);
                DiametroExterior_UmbralMaxGrad = val;
            }
        }

        private void tbDiamExt_Porcentaje_AreaMinComp_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 5, out float val))
            {
                f.db.EscribirDato("DiamExt", "Porcentaje_AreaMinComp", "Receta", (int)Estados.Receta, val/1000);
                DiametroExterior_AreaMinComp = val/1000;
            }
        }


        // Parámetros Grosor cantos
        private void tbCantos_MedianaK_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 60, out int val))
            {
                f.db.EscribirDato("Cantos", "MedianaK", "Receta", (int)Estados.Receta, val);
                CompCantos_medianaK = val;
            }
        }
        private void tbCantos_BilateralK_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 60, out int val))
            {
                f.db.EscribirDato("Cantos", "BilateralD", "Receta", (int)Estados.Receta, val);
                CompCantos_bilateralD = val;
            }
        }
        private void tbCantos_SigmaColor_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 60, out float val))
            {
                f.db.EscribirDato("Cantos", "SigmaColor", "Receta", (int)Estados.Receta, val);
                CompCantos_sigmaColor = val;
            }
        }
        private void tbCantos_SigmaSpace_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 60, out float val))
            {
                f.db.EscribirDato("Cantos", "SigmaSpace", "Receta", (int)Estados.Receta, val);
                CompCantos_sigmaSpace = val;
            }
        }
        private void tbCantos_AnchuraBusqueda_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 60, out int val))
            {
                f.db.EscribirDato("Cantos", "AnchuraBusqueda", "Receta", (int)Estados.Receta, val);
                CompCantos_anchuraBusqueda = val;
            }
        }
        private void tbCantos_AnchoMinDefecto_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 60, out float val))
            {
                f.db.EscribirDato("Cantos", "AnchoMinDefecto", "Receta", (int)Estados.Receta, val);
                CompCantos_anchoMinDefecto = val;
            }
        }
        private void tbCantos_AltoMinDefecto_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 60, out int val))
            {
                f.db.EscribirDato("Cantos", "AltoMinDefecto", "Receta", (int)Estados.Receta, val);
                CompCantos_altoMinDefecto = val;
            }
        }
        private void tbCantos_ROITopFrac_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 60, out float val))
            {
                f.db.EscribirDato("Cantos", "ROITopFrac", "Receta", (int)Estados.Receta, val/100);
                CompCantos_ROITopFrac = val;
            }
        }
        private void tbCantos_ROIBotFrac_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 60, out float val))
            {
                f.db.EscribirDato("Cantos", "ROIBotFrac", "Receta", (int)Estados.Receta, val/100);
                CompCantos_ROIBotFrac = val;
            }
        }
        private void tbCantos_EquilTolX_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 60, out int val))
            {
                f.db.EscribirDato("Cantos", "EquilTolX", "Receta", (int)Estados.Receta, val);
                CompCantos_equilTolX = val;
            }
        }
        private void tbCantos_EquilAlturaMin_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 60, out int val))
            {
                f.db.EscribirDato("Cantos", "AlturaMin", "Receta", (int)Estados.Receta, val);
                CompCantos_alturaMin = val;
            }
        }
        private void tbCantos_AnchoBandaInf_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 60, out float val))
            {
                f.db.EscribirDato("Cantos", "AnchoBandaInf", "Receta", (int)Estados.Receta, val);
                CompCantos_anchoBandaInf = val;
            }
        }

        private void tbCantos_ToleranciaBandaInf_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 60, out float val))
            {
                f.db.EscribirDato("Cantos", "ToleranciaBandaInf", "Receta", (int)Estados.Receta, val);
                CompCantos_TolBandaInf = val;
            }
        }

        private void tbCantos_AnchoBandaSup_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 60, out float val))
            {
                f.db.EscribirDato("Cantos", "AnchoBandaSup", "Receta", (int)Estados.Receta, val);
                CompCantos_anchoBandaSup = val;
            }
        }

        private void tbCantos_ToleranciaBandaSup_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 60, out float val))
            {
                f.db.EscribirDato("Cantos", "ToleranciaBandaSup", "Receta", (int)Estados.Receta, val);
                CompCantos_TolBandaSup = val;
            }
        }


        // Parámetros búsqueda de equilibrados
        private void tbEquil_UmbralMinGrad_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloatCompruebaMax(sender, e, tbEquil_UmbralMaxGrad, label7, 0, 15, out float val))
            {
                f.db.EscribirDato("Equilibrado", "UmbralMinGrad", "Receta", (int)Estados.Receta, val);
                BuscaEquil_UmbralMinGrad = val;
            }
        }

        private void tbEquil_UmbralMaxGrad_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloatCompruebaMin(sender, e, tbEquil_UmbralMinGrad, label7, 0, 15, out float val))
            {
                f.db.EscribirDato("Equilibrado", "UmbralMaxGrad", "Receta", (int)Estados.Receta, val);
                BuscaEquil_UmbralMaxGrad = val;
            }
        }

        private void tbEquil_IterCierre_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                f.db.EscribirDato("Equilibrado", "IterCierre", "Receta", (int)Estados.Receta, val);
                BuscaEquil_IterCierre = val;
            }
        }

        private void tbEquil_PorcentajeAnchoMaxComp_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 50, out float val))
            {
                f.db.EscribirDato("Equilibrado", "PorcentajeAnchoMaxComp", "Receta", (int)Estados.Receta, val/1000);
                BuscaEquil_AnchoMaxComp = val/1000;
            }
        }

        private void tbEquil_DistXMin_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseIntCompruebaMax(sender, e, tbEquil_DistXMax, label7, 0, 1000, out int val))
            {
                f.db.EscribirDato("Equilibrado", "DistXMin", "Receta", (int)Estados.Receta, val);
                BuscaEquil_DistXMin = val;
            }
        }

        private void tbEquil_DistXMax_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseIntCompruebaMin(sender, e, tbEquil_DistXMin, label7, 0, 1000, out int val))
            {
                f.db.EscribirDato("Equilibrado", "DistXMax", "Receta", (int)Estados.Receta, val);
                BuscaEquil_DistXMax = val;
            }
        }

        private void tbEquil_DistYMax_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 1000, out int val))
            {
                f.db.EscribirDato("Equilibrado", "DistYMax", "Receta", (int)Estados.Receta, val);
                BuscaEquil_DistYMax = val;
            }
        }

        private void tbEquil_PorcentajeAltoMinComp_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 25, out float val))
            {
                f.db.EscribirDato("Equilibrado", "PorcentajeAltoMinComp", "Receta", (int)Estados.Receta, val / 1000);
                BuscaEquil_AltoMinComp = val / 1000;
            }
        }

        private void tbEquil_Alargar_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 100, out int val))
            {
                f.db.EscribirDato("Equilibrado", "Alargar", "Receta", (int)Estados.Receta, val);
                BuscaEquil_alargar = val;
            }
        }

        private void tbEquil_Ensanchar_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 100, out int val))
            {
                f.db.EscribirDato("Equilibrado", "Ensanchar", "Receta", (int)Estados.Receta, val);
                BuscaEquil_ensanchar = val;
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

            if ((sender as TabControl).SelectedIndex != 3 && ROIs.Grande) ROIs.Reset();
            if ((sender as TabControl).SelectedIndex != 3 && SeccionROIs.Grande) SeccionROIs.Reset();


            GC.Collect();
            ResumeLayout();
            PerformLayout();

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
                case 2:
                case 3:
                case 4:
                    tbROIs_Inicio.Text = poros0_ROIs[(sender as ComboBox).SelectedIndex].X.ToString();
                    tbROIs_Fin.Text = poros0_ROIs[(sender as ComboBox).SelectedIndex].Right.ToString();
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
                float posInicioEscalada = (float)poros0_ROIs[cbNumROI.SelectedIndex].X / bm.Width * (sender as PictureBox).Width;
                float posFinalEscalada = (float)poros0_ROIs[cbNumROI.SelectedIndex].Right / bm.Width * (sender as PictureBox).Width;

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
                    if (cbNumROI.SelectedIndex < 3)
                        f.db.EscribirDato("ROIs", "InicioROI", 
                            new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" }, 
                            new object[] { (int)Estados.Receta, NumPerfilometro, cbNumROI.SelectedIndex, 0}, val);
                    else
                        f.db.EscribirDato("ROIs", "InicioROI",
                            new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                            new object[] { (int)Estados.Receta, NumPerfilometro, (cbNumROI.SelectedIndex - 2), 1 }, val);
                    int temp = poros0_ROIs[cbNumROI.SelectedIndex].Right;
                    poros0_ROIs[cbNumROI.SelectedIndex].X = val;
                    poros0_ROIs[cbNumROI.SelectedIndex].Width = temp - val;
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
                    if (cbNumROI.SelectedIndex < 3)
                        f.db.EscribirDato("ROIs", "FinROI",
                            new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                            new object[] { (int)Estados.Receta, NumPerfilometro, cbNumROI.SelectedIndex, 0}, val);
                    else
                        f.db.EscribirDato("ROIs", "FinROI",
                            new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                            new object[] { (int)Estados.Receta, NumPerfilometro, (cbNumROI.SelectedIndex - 2), 1 }, val);

                    poros0_ROIs[cbNumROI.SelectedIndex].Width = val - poros0_ROIs[cbNumROI.SelectedIndex].X;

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

                    // Creamos y guardamos la sección de la captura
                    Mat cap = new Mat(nombreArchivo, Emgu.CV.CvEnum.ImreadModes.AnyDepth);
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
                    aux.AnadirAlarma("No se encuentra el archivo: " + nombreArchivo);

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
            aux.DibujarROIsEnGrafico(this, sender as Chart, e, poros0_ROIs);
        }


        // Parámetros ROIs - parámetros y criterios rechazo (se usan en todas las ROIs)

        private void tbRoi_IterCierre_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 50, out int val))
            {
                f.db.EscribirDato("ROIs", "Mascara_Cierre",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, 1, 0 }, val);
                poros0_IterCierre = val;

                tbRoi1_IterCierre.Text = val.ToString();
                tbRoi2_IterCierre.Text = val.ToString();
                tbRoi3_IterCierre.Text = val.ToString();
                tbRoi4_IterCierre.Text = val.ToString();
            }
        }

        private void tbRoi_IterDilat_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 15, out int val))
            {
                f.db.EscribirDato("ROIs", "Mascara_Dilat",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, 1, 0 }, val);
                poros0_IterDilat = val;

                tbRoi1_IterDilat.Text = val.ToString();
                tbRoi2_IterDilat.Text = val.ToString();
                tbRoi3_IterDilat.Text = val.ToString();
                tbRoi4_IterDilat.Text = val.ToString();
            }
        }

        private void tbRoi_PorcentajeFondoUmbral_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 100, out int val))
            {
                f.db.EscribirDato("ROIs", "EliminarVentanas_PorcentFondo",
                        new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, 1, 0 }, (float)val / 100f);
                poros0_porcentajeFondoEliminarColventanas = val;

                tbRoi1_PorcentajeFondoUmbral.Text = val.ToString();
                tbRoi2_PorcentajeFondoUmbral.Text = val.ToString();
                tbRoi3_PorcentajeFondoUmbral.Text = val.ToString();
                tbRoi4_PorcentajeFondoUmbral.Text = val.ToString();
            }
        }

        private void cbRoi_FiltHamp_Kernel_SelectedIndexChanged(object sender, EventArgs e)
        {
            int OrdenRoi = Convert.ToInt32((sender as ComboBox).Name.ToCharArray()[5]) - '0';
            int NumRoi;
            if (OrdenRoi <= 2) NumRoi = OrdenRoi;
            else NumRoi = OrdenRoi - 2;

            f.db.EscribirDato("ROIs", "FiltHamp_Kernel",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(OrdenRoi > 2) }, 
                    Convert.ToInt32((sender as ComboBox).SelectedItem));

            switch (OrdenRoi)
            {
                default:
                    break;
                case 1:
                    cap0banda1_param.Hampel_kSize = Convert.ToInt32((sender as ComboBox).SelectedItem);
                    break;
                case 2:
                    cap0banda2_param.Hampel_kSize = Convert.ToInt32((sender as ComboBox).SelectedItem);
                    break;
                case 3:
                    cap0Equilbanda1_param.Hampel_kSize = Convert.ToInt32((sender as ComboBox).SelectedItem);
                    break;
                case 4:
                    cap0Equilbanda2_param.Hampel_kSize = Convert.ToInt32((sender as ComboBox).SelectedItem);
                    break;
            }
        }

        private void tbRoi_FiltHamp_NDevTip_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0.1f, 3, out float val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';
                int NumRoi;
                if (OrdenRoi <= 2) NumRoi = OrdenRoi;
                else NumRoi = OrdenRoi - 2;

                f.db.EscribirDato("ROIs", "FiltHamp_NDevTip",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(OrdenRoi > 2) }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0banda1_param.Hampel_nDevTip = val;
                        break;
                    case 2:
                        cap0banda2_param.Hampel_nDevTip = val;
                        break;
                    case 3:
                        cap0Equilbanda1_param.Hampel_nDevTip = val;
                        break;
                    case 4:
                        cap0Equilbanda2_param.Hampel_nDevTip = val;
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_FiltBilat_Fuerza_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 200, out int val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';
                int NumRoi;
                if (OrdenRoi <= 2) NumRoi = OrdenRoi;
                else NumRoi = OrdenRoi - 2;

                f.db.EscribirDato("ROIs", "FiltBilat_Fuerza",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(OrdenRoi > 2) }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0banda1_param.Bilat_sigmaValor = val;
                        break;
                    case 2:
                        cap0banda2_param.Bilat_sigmaValor = val;
                        break;
                    case 3:
                        cap0Equilbanda1_param.Bilat_sigmaValor = val;
                        break;
                    case 4:
                        cap0Equilbanda2_param.Bilat_sigmaValor = val;
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_FiltBilat_Tamano_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 200, out int val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';
                int NumRoi;
                if (OrdenRoi <= 2) NumRoi = OrdenRoi;
                else NumRoi = OrdenRoi - 2;

                f.db.EscribirDato("ROIs", "FiltBilat_Tamano",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(OrdenRoi > 2) }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0banda1_param.Bilat_sigmaEspacio = val;
                        break;
                    case 2:
                        cap0banda2_param.Bilat_sigmaEspacio = val;
                        break;
                    case 3:
                        cap0Equilbanda1_param.Bilat_sigmaEspacio = val;
                        break;
                    case 4:
                        cap0Equilbanda2_param.Bilat_sigmaEspacio = val;
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_BinCand_Ventana_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 500, out int val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';
                int NumRoi;
                if (OrdenRoi <= 2) NumRoi = OrdenRoi;
                else NumRoi = OrdenRoi - 2;

                f.db.EscribirDato("ROIs", "BinCand_Ventana",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(OrdenRoi > 2) }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0banda1_param.DimVentana = val;
                        break;
                    case 2:
                        cap0banda2_param.DimVentana = val;
                        break;
                    case 3:
                        cap0Equilbanda1_param.DimVentana = val;
                        break;
                    case 4:
                        cap0Equilbanda2_param.DimVentana = val;
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_BinCand_TolSup_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0.1f, 1, out float val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';
                int NumRoi;
                if (OrdenRoi <= 2) NumRoi = OrdenRoi;
                else NumRoi = OrdenRoi - 2;

                f.db.EscribirDato("ROIs", "BinCand_TolSup",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(OrdenRoi > 2) }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0banda1_param.bandaSuperior_superf = val;
                        break;
                    case 2:
                        cap0banda2_param.bandaSuperior_superf = val;
                        break;
                    case 3:
                        cap0Equilbanda1_param.bandaSuperior_superf = val;
                        break;
                    case 4:
                        cap0Equilbanda2_param.bandaSuperior_superf = val;
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_BinCand_TolInf_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0.1f, 3, out float val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';
                int NumRoi;
                if (OrdenRoi <= 2) NumRoi = OrdenRoi;
                else NumRoi = OrdenRoi - 2;

                f.db.EscribirDato("ROIs", "BinCand_TolInf",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(OrdenRoi > 2) }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0banda1_param.bandaInferior_superf = val;
                        break;
                    case 2:
                        cap0banda2_param.bandaInferior_superf = val;
                        break;
                    case 3:
                        cap0Equilbanda1_param.bandaInferior_superf = val;
                        break;
                    case 4:
                        cap0Equilbanda2_param.bandaInferior_superf = val;
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_MejBin_Cierre_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';
                int NumRoi;
                if (OrdenRoi <= 2) NumRoi = OrdenRoi;
                else NumRoi = OrdenRoi - 2;

                f.db.EscribirDato("ROIs", "MejBin_Cierre",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(OrdenRoi > 2) }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0banda1_param.iterCierre = val;
                        break;
                    case 2:
                        cap0banda2_param.iterCierre = val;
                        break;
                    case 3:
                        cap0Equilbanda1_param.iterCierre = val;
                        break;
                    case 4:
                        cap0Equilbanda2_param.iterCierre = val;
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_MejBin_Apert_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';
                int NumRoi;
                if (OrdenRoi <= 2) NumRoi = OrdenRoi;
                else NumRoi = OrdenRoi - 2;

                f.db.EscribirDato("ROIs", "MejBin_Apert",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(OrdenRoi > 2) }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0banda1_param.iterApertura = val;
                        break;
                    case 2:
                        cap0banda2_param.iterApertura = val;
                        break;
                    case 3:
                        cap0Equilbanda1_param.iterApertura = val;
                        break;
                    case 4:
                        cap0Equilbanda2_param.iterApertura = val;
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_FiltCand_DiamMin_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';
                int NumRoi;
                if (OrdenRoi <= 2) NumRoi = OrdenRoi;
                else NumRoi = OrdenRoi - 2;

                f.db.EscribirDato("ROIs", "FiltCand_DiamMin",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(OrdenRoi > 2) }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0banda1_param.DiamPxMin = val;
                        break;
                    case 2:
                        cap0banda2_param.DiamPxMin = val;
                        break;
                    case 3:
                        cap0Equilbanda1_param.DiamPxMin = val;
                        break;
                    case 4:
                        cap0Equilbanda2_param.DiamPxMin = val;
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_FiltCand_DiamMax_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 5000, out int val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';
                int NumRoi;
                if (OrdenRoi <= 2) NumRoi = OrdenRoi;
                else NumRoi = OrdenRoi - 2;

                f.db.EscribirDato("ROIs", "FiltCand_DiamMax",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(OrdenRoi > 2) }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0banda1_param.DiamPxMax = val;
                        break;
                    case 2:
                        cap0banda2_param.DiamPxMax = val;
                        break;
                    case 3:
                        cap0Equilbanda1_param.DiamPxMax = val;
                        break;
                    case 4:
                        cap0Equilbanda2_param.DiamPxMax = val;
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_FiltDef_ProfMin_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 1, out float val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';
                int NumRoi;
                if (OrdenRoi <= 2) NumRoi = OrdenRoi;
                else NumRoi = OrdenRoi - 2;

                f.db.EscribirDato("ROIs", "FiltDef_ProfMin",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi, Convert.ToInt32(OrdenRoi > 2) }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0banda1_param.UmbralTamano = val;
                        break;
                    case 2:
                        cap0banda2_param.UmbralTamano = val;
                        break;
                    case 3:
                        cap0Equilbanda1_param.UmbralTamano = val;
                        break;
                    case 4:
                        cap0Equilbanda2_param.UmbralTamano = val;
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_Rech_Num_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 10, out int val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "Rech_Num",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, 1, 0 }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0canto_crit.numMax = val;
                        break;
                    case 2:
                        cap1canto_crit.numMax = val;
                        break;
                    case 3:
                        break;
                    case 4:
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_Rech_Diam_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 10, out float val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "Rech_Diam",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, 1, 0 }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0canto_crit.diamMax = val;
                        break;
                    case 2:
                        cap1canto_crit.diamMax = val;
                        break;
                    case 3:
                        break;
                    case 4:
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_Rech_Prof_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 10, out float val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "Rech_Prof",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, 1, 0 }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0canto_crit.profMax = val;
                        break;
                    case 2:
                        cap1canto_crit.profMax = val;
                        break;
                    case 3:
                        break;
                    case 4:
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_Rech_Dist_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 150, out float val))
            {
                int OrdenRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "Rech_Dist",
                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, 1, 0 }, val);

                switch (OrdenRoi)
                {
                    default:
                        break;
                    case 1:
                        cap0canto_crit.distMin = val;
                        break;
                    case 2:
                        cap1canto_crit.distMin = val;
                        break;
                    case 3:
                        break;
                    case 4:
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tsBusquedaAuto_CheckedChanged(object sender, EventArgs e)
        {
            char Borde = (sender as CheckBox).Name.ToCharArray()[14];

            if (Borde == 'I')
            {
                f.db.EscribirDato("Cantos", "BusquedaAutoI", "Receta", (int)Estados.Receta, (sender as CheckBox).Checked);
                CompCantos_busquedaAutoI = (sender as CheckBox).Checked;
            }    
            else
            {
                f.db.EscribirDato("Cantos", "BusquedaAutoE", "Receta", (int)Estados.Receta, (sender as CheckBox).Checked);
                CompCantos_busquedaAutoE = (sender as CheckBox).Checked;
            }
                
            
        }

        private void tbCantos_OffsetAlabeo_KeyPress(object sender, KeyPressEventArgs e)
        {
            int NumArista = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[21]) - '0';

            if (aux.ParseInt(sender, e, label7, 0, 60, out int val))
            {
                f.db.EscribirDato("Cantos", "OffsetAlabeo" + NumArista.ToString(), "Receta", (int)Estados.Receta, val);

                CompCantos_offsetAlabeo[NumArista] = val;
            }
        }

        private void tsRoi1_Rech_AND_CheckedChanged(object sender, EventArgs e)
        {
            int NumRoi = Convert.ToInt32((sender as CheckBox).Name.ToCharArray()[5]) - '0';

            f.db.EscribirDato("ROIs", "Rech_AND",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, (sender as CheckBox).Checked);

            switch (NumRoi)
            {
                default:
                    break;
                case 1:
                    cap0canto_crit.and = (sender as CheckBox).Checked;
                    break;
                case 2:
                    cap1canto_crit.and = (sender as CheckBox).Checked;
                    break;
            }
        }
    }
}
