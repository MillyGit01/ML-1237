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
    public partial class AjusteZona8 : Form
    {
        public AjusteZona8()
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
                valor = f.db.LeerDato("ROIs", "FiltRefl_CotaInf",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_FiltRefl_CotaInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltRefl_CotaSup",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_FiltRefl_CotaSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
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
                cbRoi1_Rech_Visible.Checked = valor != null && valor != DBNull.Value ? (bool)valor : true;
                valor = f.db.LeerDato("ROIs", "Rech_Dist",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi1_Rech_Dist.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }

            // Parámetros ROI2
            {
                int NumRoi = 2;
                valor = f.db.LeerDato("ROIs", "FiltRefl_CotaInf",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_FiltRefl_CotaInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltRefl_CotaSup",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_FiltRefl_CotaSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                cbRoi2_FiltHamp_Kernel.SelectedIndex = valor != null && valor != DBNull.Value ? cbRoi2_FiltHamp_Kernel.Items.IndexOf(valor.ToString()) : -1;
                valor = f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_FiltHamp_NDevTip.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_FiltBilat_Fuerza.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_FiltBilat_Tamano.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_Ventana",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_BinCand_Ventana.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolSup",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_BinCand_TolSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolInf",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_BinCand_TolInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Cierre",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_MejBin_Cierre.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Apert",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_MejBin_Apert.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_FiltCand_DiamMin.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi2_FiltDef_ProfMin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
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

            // Parámetros ROI3
            {
                int NumRoi = 3;
                valor = f.db.LeerDato("ROIs", "FiltRefl_CotaInf",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_FiltRefl_CotaInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltRefl_CotaSup",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_FiltRefl_CotaSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                cbRoi3_FiltHamp_Kernel.SelectedIndex = valor != null && valor != DBNull.Value ? cbRoi3_FiltHamp_Kernel.Items.IndexOf(valor.ToString()) : -1;
                valor = f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_FiltHamp_NDevTip.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_FiltBilat_Fuerza.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_FiltBilat_Tamano.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_Ventana",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_BinCand_Ventana.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolSup",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_BinCand_TolSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolInf",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_BinCand_TolInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Cierre",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_MejBin_Cierre.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Apert",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_MejBin_Apert.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_FiltCand_DiamMin.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_FiltDef_ProfMin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Num",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_Rech_Num.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Diam",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_Rech_Diam.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Prof",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_Rech_Prof.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_AND",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                cbRoi3_Rech_Visible.Checked = valor != null && valor != DBNull.Value ? (bool)valor : true;
                valor = f.db.LeerDato("ROIs", "Rech_Dist",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi3_Rech_Dist.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }

            // Parámetros ROI4
            {
                int NumRoi = 4;

                valor = f.db.LeerDato("ROIs", "FiltRefl_CotaInf",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_FiltRefl_CotaInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltRefl_CotaSup",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_FiltRefl_CotaSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                cbRoi4_FiltHamp_Kernel.SelectedIndex = valor != null && valor != DBNull.Value ? cbRoi4_FiltHamp_Kernel.Items.IndexOf(valor.ToString()) : -1;
                valor = f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_FiltHamp_NDevTip.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_FiltBilat_Fuerza.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_FiltBilat_Tamano.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_Ventana",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_BinCand_Ventana.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolSup",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_BinCand_TolSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolInf",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_BinCand_TolInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Cierre",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_MejBin_Cierre.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Apert",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_MejBin_Apert.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_FiltCand_DiamMin.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_FiltDef_ProfMin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Num",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_Rech_Num.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Diam",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_Rech_Diam.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_Prof",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_Rech_Prof.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "Rech_AND",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                cbRoi4_Rech_Visible.Checked = valor != null && valor != DBNull.Value ? (bool)valor : true;
                valor = f.db.LeerDato("ROIs", "Rech_Dist",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi4_Rech_Dist.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }

            // Parámetros ROI5
            {
                int NumRoi = 5;
                valor = f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                cbRoi5_FiltHamp_Kernel.SelectedIndex = valor != null && valor != DBNull.Value ? cbRoi5_FiltHamp_Kernel.Items.IndexOf(valor.ToString()) : -1;
                valor = f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi5_FiltHamp_NDevTip.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi5_FiltBilat_Fuerza.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi5_FiltBilat_Tamano.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_Ventana",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi5_BinCand_Ventana.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolSup",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi5_BinCand_TolSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "BinCand_TolInf",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi5_BinCand_TolInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Cierre",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi5_MejBin_Cierre.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "MejBin_Apert",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi5_MejBin_Apert.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi5_FiltCand_DiamMin.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi });
                tbRoi5_FiltDef_ProfMin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }         

        }

        // Variables del formulario
        FormMenuPrincipal f = (FormMenuPrincipal)Application.OpenForms["FormMenuPrincipal"];
        static ImgROI ROIs;
        static ChartSeccion SeccionROIs;
        static float[] MedidaColumnas;
        private static readonly int NumPerfilometro = 7;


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

        private void tbTiempoExp_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 100, 1000, out float val))
            {
                //ActualizarParametroFloat(NumPerfilometro, "Std::ExposureTime", val);

                f.db.EscribirDato("Perfilometros", "TiempoExposicion",
                    new string[] { "Perfilometro", "Receta" }, new object[] { NumPerfilometro, (int)Estados.Receta },
                    val);
            }
        }

        private void tbLaser_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 100, out int val))
            {
                ActualizarParametroFloat(NumPerfilometro, "Std::LightBrightness", val);

                f.db.EscribirDato("Perfilometros", "Laser",
                    new string[] { "Perfilometro", "Receta" }, new object[] { NumPerfilometro, (int)Estados.Receta },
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
            if ((sender as TabControl).SelectedIndex != 1 && ROIs.Grande) ROIs.Reset();
            if ((sender as TabControl).SelectedIndex != 1 && SeccionROIs.Grande) SeccionROIs.Reset();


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
                case 5:
                    tbROIs_Inicio.Text = poros7_ROIs[(sender as ComboBox).SelectedIndex].X.ToString();
                    tbROIs_Fin.Text = poros7_ROIs[(sender as ComboBox).SelectedIndex].Right.ToString();
                    break;
                case 6:
                    tbROIs_Inicio.Text = poros7_ROIs[(sender as ComboBox).SelectedIndex + 1].X.ToString();
                    tbROIs_Fin.Text = poros7_ROIs[(sender as ComboBox).SelectedIndex + 1].Right.ToString();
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

            if (cbNumROI.SelectedIndex > 0 && cbNumROI.SelectedIndex <= 5)
            {
                float posInicioEscalada = (float)poros7_ROIs[cbNumROI.SelectedIndex].X / bm.Width * (sender as PictureBox).Width;
                float posFinalEscalada = (float)poros7_ROIs[cbNumROI.SelectedIndex].Right / bm.Width * (sender as PictureBox).Width;

                e.Graphics.DrawLine(new Pen(Color.GreenYellow), posInicioEscalada, 0, posInicioEscalada, (sender as PictureBox).Height);
                e.Graphics.DrawLine(new Pen(Color.Tomato), posFinalEscalada, 0, posFinalEscalada, (sender as PictureBox).Height);
            }
            else if (cbNumROI.SelectedIndex > 0 && cbNumROI.SelectedIndex >= 6)
            {
                float posInicioEscalada = (float)poros7_ROIs[cbNumROI.SelectedIndex + 1].X / bm.Width * (sender as PictureBox).Width;
                float posFinalEscalada = (float)poros7_ROIs[cbNumROI.SelectedIndex + 1].Right / bm.Width * (sender as PictureBox).Width;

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
                    if (cbNumROI.SelectedIndex <= 5)
                    {
                        f.db.EscribirDato("ROIs", "InicioROI",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { (int)Estados.Receta, NumPerfilometro, cbNumROI.SelectedIndex }, val);
                        
                        int temp = poros7_ROIs[cbNumROI.SelectedIndex].Right;
                        poros7_ROIs[cbNumROI.SelectedIndex].X = val;
                        poros7_ROIs[cbNumROI.SelectedIndex].Width = temp - val;
                    }
                    else if (cbNumROI.SelectedIndex >= 6)
                    {
                        f.db.EscribirDato("ROIs", "InicioROI",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { (int)Estados.Receta, NumPerfilometro, cbNumROI.SelectedIndex + 1 }, val);

                        int temp = poros7_ROIs[cbNumROI.SelectedIndex + 1].Right;
                        poros7_ROIs[cbNumROI.SelectedIndex + 1 ].X = val;
                        poros7_ROIs[cbNumROI.SelectedIndex + 1 ].Width = temp - val;
                    }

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
                    
                    if (cbNumROI.SelectedIndex <= 5)
                    {
                        poros7_ROIs[cbNumROI.SelectedIndex].Width =
                        val - poros7_ROIs[cbNumROI.SelectedIndex].X;

                        f.db.EscribirDato("ROIs", "FinROI",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, cbNumROI.SelectedIndex }, val);

                    }
                    else if (cbNumROI.SelectedIndex >= 6)
                    {
                        poros7_ROIs[cbNumROI.SelectedIndex + 1].Width =
                        val - poros7_ROIs[cbNumROI.SelectedIndex + 1].X;

                        f.db.EscribirDato("ROIs", "FinROI",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { (int)Estados.Receta, NumPerfilometro, cbNumROI.SelectedIndex + 1}, val);
                    }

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
            aux.DibujarROIsEnGrafico(this, sender as Chart, e, new int[] { 6 }, poros7_ROIs);
        }


        // Parámetros ROIs - parámetros y criterios rechazo (se usan en todas las ROIs)
        private void tbRoi_FiltRefl_CotaInf_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloatCompruebaMax(sender, e, tbRoi2_FiltRefl_CotaSup, label7, -50, 50, out float val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "FiltRefl_CotaInf",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                
                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        poros7_distUmbralInfFiltReflejos_ROI1 = val;
                        break;
                    case 2:
                        poros7_distUmbralInfFiltReflejos_ROI2 = val;
                        break;
                    case 3:
                        poros7_distUmbralInfFiltReflejos_ROI3 = val;
                        break;
                    case 4:
                        poros7_distUmbralInfFiltReflejos_ROI4 = val;
                        break;
                    case 5:
                        break;
                }
            }
        }

        private void tbRoi_FiltRefl_CotaSup_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloatCompruebaMin(sender, e, tbRoi4_FiltRefl_CotaInf, label7, -50, 50, out float val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "FiltRefl_CotaSup",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        poros7_distUmbralSupFiltReflejos_ROI1 = val;
                        break;
                    case 2:
                        poros7_distUmbralSupFiltReflejos_ROI2 = val;
                        break;
                    case 3:
                        poros7_distUmbralSupFiltReflejos_ROI3 = val;
                        break;
                    case 4:
                        poros7_distUmbralSupFiltReflejos_ROI4 = val;
                        break;
                    case 5:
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
                    cap71_param.Hampel_kSize = Convert.ToInt32((sender as ComboBox).SelectedItem);
                    break;
                case 2:
                    cap72_param.Hampel_kSize = Convert.ToInt32((sender as ComboBox).SelectedItem);
                    break;
                case 3:
                    cap73_param.Hampel_kSize = Convert.ToInt32((sender as ComboBox).SelectedItem);
                    break;
                case 4:
                    cap74_param.Hampel_kSize = Convert.ToInt32((sender as ComboBox).SelectedItem);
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
                        cap71_param.Hampel_nDevTip = val;
                        break;
                    case 2:
                        cap72_param.Hampel_nDevTip = val;
                        break;
                    case 3:
                        cap73_param.Hampel_nDevTip = val;
                        break;
                    case 4:
                        cap74_param.Hampel_nDevTip = val;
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
                        cap71_param.Bilat_sigmaValor = val;
                        break;
                    case 2:
                        cap72_param.Bilat_sigmaValor = val;
                        break;
                    case 3:
                        cap73_param.Bilat_sigmaValor = val;
                        break;
                    case 4:
                        cap74_param.Bilat_sigmaValor = val;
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
                        cap71_param.Bilat_sigmaEspacio = val;
                        break;
                    case 2:
                        cap72_param.Bilat_sigmaEspacio = val;
                        break;
                    case 3:
                        cap73_param.Bilat_sigmaEspacio = val;
                        break;
                    case 4:
                        cap74_param.Bilat_sigmaEspacio = val;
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
                        cap71_param.DimVentana = val;
                        break;
                    case 2:
                        cap72_param.DimVentana = val;
                        break;
                    case 3:
                        cap73_param.DimVentana = val;
                        break;
                    case 4:
                        cap74_param.DimVentana = val;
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
                        cap71_param.bandaSuperior_superf = val;
                        break;
                    case 2:
                        cap72_param.bandaSuperior_superf = val;
                        break;
                    case 3:
                        cap73_param.bandaSuperior_superf = val;
                        break;
                    case 4:
                        cap74_param.bandaSuperior_superf = val;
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
                        cap71_param.bandaInferior_superf = val;
                        break;
                    case 2:
                        cap72_param.bandaInferior_superf = val;
                        break;
                    case 3:
                        cap73_param.bandaInferior_superf = val;
                        break;
                    case 4:
                        cap74_param.bandaInferior_superf = val;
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
                        cap71_param.iterCierre = val;
                        break;
                    case 2:
                        cap72_param.iterCierre = val;
                        break;
                    case 3:
                        cap73_param.iterCierre = val;
                        break;
                    case 4:
                        cap74_param.iterCierre = val;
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
                        cap71_param.iterApertura = val;
                        break;
                    case 2:
                        cap72_param.iterApertura = val;
                        break;
                    case 3:
                        cap73_param.iterApertura = val;
                        break;
                    case 4:
                        cap74_param.iterApertura = val;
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
                        cap71_param.DiamPxMin = val;
                        break;
                    case 2:
                        cap72_param.DiamPxMin = val;
                        break;
                    case 3:
                        cap73_param.DiamPxMin = val;
                        break;
                    case 4:
                        cap74_param.DiamPxMin = val;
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
                        cap71_param.UmbralTamano = val;
                        break;
                    case 2:
                        cap72_param.UmbralTamano = val;
                        break;
                    case 3:
                        cap73_param.UmbralTamano = val;
                        break;
                    case 4:
                        cap74_param.UmbralTamano = val;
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
                        cap71_crit.numMax = val;
                        break;
                    case 2:
                        cap72_crit.numMax = val;
                        break;
                    case 3:
                        cap73_crit.numMax = val;
                        break;
                    case 4:
                        cap74_crit.numMax = val;
                        break;
                }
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
                        cap71_crit.diamMax = val;
                        break;
                    case 2:
                        cap72_crit.diamMax = val;
                        break;
                    case 3:
                        cap73_crit.diamMax = val;
                        break;
                    case 4:
                        cap74_crit.diamMax = val;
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
                        cap71_crit.profMax = val;
                        break;
                    case 2:
                        cap72_crit.profMax = val;
                        break;
                    case 3:
                        cap73_crit.profMax = val;
                        break;
                    case 4:
                        cap74_crit.profMax = val;
                        break;
                }
            }
        }

        private void cbRoi_Rech_Visible_CheckedChanged(object sender, EventArgs e)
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
                    cap71_crit.and = (sender as CheckBox).Checked;
                        break;
                case 2:
                    cap72_crit.and = (sender as CheckBox).Checked;
                        break;
                case 3:
                    cap73_crit.and = (sender as CheckBox).Checked;
                        break;
                case 4:
                    cap74_crit.and = (sender as CheckBox).Checked;
                        break;
            }
        }

        private void tbAgujeros_IterMaxAgujeroPartido_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 5, 20, out int val))
            {
                f.db.EscribirDato("TalInf", "IterMaxAgujeroPartido", "Receta", (int)Estados.Receta, val);
                Agujeros2_IterMaxAgujeroPartido = val;
            }
        }

        private void tbRoi_Rech_Dist_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 150, out float val))
            {
                int NumRoi = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[5]) - '0';

                f.db.EscribirDato("ROIs", "Rech_Dist",
                    new string[] { "Receta", "Perfilometro", "ROI" },
                    new object[] { (int)Estados.Receta, NumPerfilometro, NumRoi }, val);

                switch (NumRoi)
                {
                    default:
                        break;
                    case 1:
                        cap71_crit.distMin = val;
                        break;
                    case 2:
                        cap72_crit.distMin = val;
                        break;
                    case 3:
                        cap73_crit.distMin = val;
                        break;
                    case 4:
                        cap74_crit.distMin = val;
                        break;
                }
            }
        }
        
    }
}
