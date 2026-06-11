using AT.cx.NET;
using Emgu.CV;
using Emgu.CV.CvEnum;
using Emgu.CV.Structure;
using Emgu.CV.Util;
using Inspeccion_de_poros;
using System;
using System.Collections.Generic;
using System.Data;
using System.Data.SqlClient;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Windows.Media;
using System.Windows.Media.Animation;
using System.Xml;
using System.Xml.Serialization;

namespace EXEN
{
    public class EXEN_Procesamiento
    {

        public class Resultados
        {
            public int ID;
            public DateTime fecha;
            public resultadoDisco DiscoRes;
            public resultadoDiam DiamIntRes;
            public float[] DiamIntData;
            public resultadoDiam DiamExtRes;
            public float[] DiamExtData;
            public analisisTaladros TalSup;
            public int NumAvellanados;
            public analisisTaladros TalInf;
            public resultadoCantos CantInfRes;
            public resultadoCantos CantSupRes;
            public float[,] CantData;
            public resultadoPoros PorosRes;
            public defecto[] defectos;

        }
        public struct defecto
        {
            public int Perfilometro;
            public int ROI;
            public float diam;
            public float prof;
            public bool Valido;
        }

        public static List<Resultados> result = new List<Resultados>();


        // Variables contaje discos
        public static int NumDiscosAnalizados_E1 = 0;
        public static int NumDiscosRechazados_E1 = 0;
        public static DateTime FechaResetContador_E1;
        public static int NumDiscosAnalizados_E2 = 0;
        public static int NumDiscosRechazados_E2 = 0;
        public static DateTime FechaResetContador_E2;


        // Variables globales
        static string nombrePC = Environment.MachineName;
        public static string DirectorioGuardado = nombrePC != "DESKTOP-OR2I72T" ? "D:\\00_Datos\\00_Actuales" : "C:\\00_Datos\\00_Actuales";
        static SemaphoreSlim semafResultados = new SemaphoreSlim(1);
        public static int[] IDsExportadosCSV = { };
        public static int ModoGuardadoMatrices = 0; // 0 = Guardamos todo, 1 = solo OK, 2 = solo NOK, 3 = no guardamos
        static AutoResetEvent MarcaFinAnalisisINS1 = new AutoResetEvent(false);
        static AutoResetEvent MarcaFinAnalisisINS2 = new AutoResetEvent(false);



        // Variables de configuración de patron
        public static string path_pat = "C:\\Recursos\\01_Laseres\\07_Patron";
        public static int patron_refNumTal = 7;
        public static int patron_ExcentMaxTalSup = 5; // en pixeles
        public static int patron_posXref_TalSup = 1004;
        public static float patron_TolerDistTalSup = 2f; // en grados 
        public static float patron_RefDistTalSupGrande = 72f;
        public static float patron_RefDistTalSupPeque = 36f;
        public static float patron_RefCirculTalSup = 0.785f; // en tanto por uno
        public static float patron_TolerCirculTalSup = 0.05f;
        public static float patron_RefDiamTalSup = 15.4f; // en mm
        public static float patron_TolerDiamTalSup = 0.4f;
        public static int patron_ExcentMaxTalInf = 8; // en pixeles
        public static int patron_posXref_TalInf = 1341;
        public static float patron_TolerDistTalInf = 2f; // en grados
        public static float patron_RefDistTalInfGrande = 72;
        public static float patron_RefDistTalInfPeque = 36;
        public static float patron_RefCirculTalInf = 0.825f; // en tanto por uno
        public static float patron_TolerCirculTalInf = 0.05f;
        public static float patron_RefDiamTalInf_Grande = 15.6f; // en mm
        public static float patron_TolerDiamTalInf_Grande = 0.4f;
        public static float patron_RefDiamTalInf_Peque = 8f; // en mm
        public static float patron_TolerDiamTalInf_Peque = 0.3f;
        public static float patron_RefDiamExt = 350; // en mm
        public static float patron_TolerDiamExt = 0.3f;
        public static float patron_ExcentDiamExt = 0.6f;
        public static float patron_RefDiamInt = 68; // en mm
        public static float patron_TolerDiamInt = 0.3f;
        public static float patron_ExcentDiamInt = 0.6f;

        // DiametroInterior
        public static int DiametroInterior_KernelMediana = 3;
        public static int DiametroInterior_IterMediana = 5;
        public static double DiametroInterior_UmbralMinGrad = -0.12;
        public static double DiametroInterior_UmbralMaxGrad = -0.01;
        public static int DiametroInterior_IterCierre = 2;
        public static int DiametroInterior_IterApertura = 3;

        // DiametroExterior
        public static int DiametroExterior_IterCierre = 1;
        public static int DiametroExterior_KernelMediana = 3;
        public static int DiametroExterior_IterMediana = 5;
        public static double DiametroExterior_UmbralMinGrad = -0.1;
        public static double DiametroExterior_UmbralMaxGrad = 0.1;
        public static double DiametroExterior_AreaMinComp = 0.0009765;

        // BuscaEquilibrado
        public static double BuscaEquil_UmbralMinGrad = 1;
        public static double BuscaEquil_UmbralMaxGrad = 5;
        public static int BuscaEquil_IterCierre = 3;
        public static double BuscaEquil_AnchoMaxComp = 0.009766;
        public static double BuscaEquil_AltoMinComp = 0.02;
        public static int BuscaEquil_DistXMin = 400;
        public static int BuscaEquil_DistXMax = 460;
        public static int BuscaEquil_DistYMax = 50;
        public static int BuscaEquil_alargar = 60;
        public static int BuscaEquil_ensanchar = 0;

        // MideTaladrosINS1
        public static Rectangle Agujeros1_ROI_Busqueda = new Rectangle(790, 0, 390, 0);     // La altura del rectángulo se modifica antes de usarse para que se a la altura de la captura
        public static int Agujeros1_GradMin = -180;
        public static int Agujeros1_GradMax = -160;
        public static int Agujeros1_IterAperturaCierre = 3;
        public static double Agujeros1_AreaMaxComp = 0.005859;
        public static double Agujeros1_AreaMinComp = 0.0004882;
        public static int Agujeros1_IterMaxAgujeroPartido = 15;

        // Busca avellanado INS1
        public static Rectangle Agujeros1_ROI_Avellanado = new Rectangle(830, 2940, 370, 500);
        public static float Agujeros1_PorcentajeCoincidenciaAvell = 0.85f;
        public static float Agujeros1_NumAvellanadosObjetivo = 2;

        // MideTaladrosINS2
        public static int Agujeros2_KernelMediana = 3;
        public static int Agujeros2_IterMediana = 3;
        public static Rectangle Agujeros2_ROI_Busqueda = new Rectangle(1100, 0, 450, 0);     // La altura del rectángulo se modifica antes de usarse para que se a la altura de la captura
        public static int Agujeros2_GradMin = 50;
        public static int Agujeros2_GradMax = 70;
        public static int Agujeros2_IterAperturaCierre = 3;
        public static double Agujeros2_AreaMaxComp = 0.005859;
        public static double Agujeros2_AreaMinComp = 0.0004882;
        public static int Agujeros2_IterMaxAgujeroPartido = 15;

        //Alineacion taladros
        public static int AlinearIns1_posYprimerTal = 800;
        public static int AlinearIns2_posYprimerTal = 800;


        // Comprobación de grosor cantos
        public static float CompCantos_porcentajeFondo_DetectMinCanto = 0.05f;
        public static float CompCantos_porcentajeFondo_DetectMaxCanto = 0.55f;
        public static float CompCantos_anchoCantoDisco = 30; // en mm
        public static float CompCantos_anchoBandaInf = 9.0f; // en mm
        public static float CompCantos_TolBandaInf = 0.9f; // en mm
        public static float CompCantos_anchoBandaSup = 8.5f; // en mm
        public static float CompCantos_TolBandaSup = 0.9f; // en mm


        //poros captura 1
        public static int poros1_margenMascTal_alto = 8;
        public static int poros1_margenMascTal_ancho = 6;
        public static float poros1_distUmbralFiltReflejos_ROIpared = 9.7f;
        public static float poros1_distUmbralFiltReflejos_ROIgorro2 = 6.5f;
        public static double poros1_ancho_banda_ROItal = 5.0;
        public static Rectangle[] poros1_ROIs = new Rectangle[]{ new Rectangle(),
            new Rectangle(430, 0, 122, 0), new Rectangle(552, 0, 34, 0), new Rectangle(586, 0, 89, 0), new Rectangle(695, 0, 590, 0) };
        public static ParamBusqPoros cap1pared_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 2,
            iterApertura = 4,
            DimVentana = 50,
            Hampel_kSize = 5,
            Hampel_nDevTip = 0.5f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 3,
            UmbralTamano = 0.2f
        };
        public static ParamBusqPoros cap1chaf_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 6,
            iterApertura = 2,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 0.6f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap1gorro1_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 6,
            iterApertura = 2,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 1f,
            Bilat_sigmaValor = 35,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap1gorro2_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 6,
            iterApertura = 2,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 1f,
            Bilat_sigmaValor = 35,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static CritRechPoros cap1pared_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 3.0,
            profMax = 1,
            fondoVis = true,
            distMin = 35.0
        };
        public static CritRechPoros cap1chaf_crit = new CritRechPoros()
        {
            numMax = 1,
            diamMax = 4.0,  
            profMax = 2.0,
            fondoVis = true,
            distMin = 0
        };
        public static CritRechPoros cap1gorro1_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 3.0,
            profMax = 1.0,
            fondoVis = true,
            distMin = 35.0
        };
        public static CritRechPoros cap1gorro2_crit = new CritRechPoros()
        {
            numMax = 4,
            diamMax = 2.0,
            profMax = 0.5,
            fondoVis = true,
            distMin = 35.0
        };
        public static CritRechPoros cap1circ_crit = new CritRechPoros()
        {
            numMax = 0,
            diamMax = 0.3,
            profMax = 0.3,
            fondoVis = false,
            distMin = 0
        };

        //poros captura 2
        public static int poros2_IterCierre = 40;
        public static int poros2_IterDilat = 4;
        public static float poros2_porcentajeFondoEliminarColventanas = 0.04f;
        public static Rectangle[] poros2_ROIs = new Rectangle[]{ new Rectangle(),
            new Rectangle(741, 0, 151, 0), new Rectangle(1170, 0, 135, 0),
            new Rectangle(750, 0, 100, 8000), new Rectangle(1180, 0, 100, 8000)};
        public static ParamBusqPoros cap2banda1_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 2,
            iterApertura = 2,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 1.5f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap2banda2_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 2,
            iterApertura = 2,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 1.5f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap2Equilbanda1_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 2,
            iterApertura = 2,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 1.5f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap2Equilbanda2_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 2,
            iterApertura = 2,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 1.5f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static CritRechPoros cap2canto_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 2.0,
            profMax = 0.5,
            fondoVis = true,
            distMin = 35.0
        };

        //poros captura 3
        public static Rectangle[] poros3_ROIs = new Rectangle[]{ new Rectangle(),
            new Rectangle(120, 0, 1198, 0), new Rectangle(1313, 0, 59, 0), new Rectangle(1794, 0, 45, 0)};
        public static ParamBusqPoros cap3fren1_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 4,
            iterApertura = 1,
            DimVentana = 350,
            Hampel_kSize = 5,
            Hampel_nDevTip = 1f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap3fren2_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 4,
            iterApertura = 1,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 1f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap3anillo_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 4,
            iterApertura = 1,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 1f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static CritRechPoros cap3fren_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 2.0,
            profMax = 0.5,
            fondoVis = true,
            distMin = 35.0
        };
        public static CritRechPoros cap3anillo_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 3.0,
            profMax = 1.0,
            fondoVis = true,
            distMin = 35.0
        };

        //poros captura 4
        public static int poros4_margenMascTal_ancho = 6;
        public static int poros4_margenMascTal_alto = 8;
        public static float poros4_distUmbralInfFiltReflejos_ROIpared2 = -15;
        public static float poros4_distUmbralSupFiltReflejos_ROIpared2 = -8.5f;
        public static float poros4_distUmbralInfFiltReflejos_ROIcost = -15;
        public static float poros4_distUmbralSupFiltReflejos_ROIcost = -8.5f;
        public static double poros4_ancho_banda_ROItal = 5.0;
        public static Rectangle[] poros4_ROIs = new Rectangle[]{ new Rectangle(),
            new Rectangle(717, 0, 50, 0), new Rectangle(925, 0, 35, 0), new Rectangle(985, 0, 75, 0),
            new Rectangle(1061, 0, 619, 0), new Rectangle(1681, 0, 94, 0), new Rectangle(800, 0, 50, 0),
            new Rectangle()};
        public static ParamBusqPoros cap4prd1_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.15f,
            bandaSuperior_superf = 0.15f,
            iterCierre = 4,
            iterApertura = 3,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 0.5f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap4prd2_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.14f,
            bandaSuperior_superf = 0.15f,
            iterCierre = 5,
            iterApertura = 2,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 0.4f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0.35f
        };
        public static ParamBusqPoros cap4cost_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.15f,
            bandaSuperior_superf = 0.15f,
            iterCierre = 4,
            iterApertura = 3,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 0.5f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap4gorr_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 6,
            iterApertura = 2,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 0.6f,
            Bilat_sigmaValor = 35,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap4chaf_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 6,
            iterApertura = 2,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 0.6f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap4extra_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 4,
            iterApertura = 1,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 1f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static CritRechPoros cap4prd_crit = new CritRechPoros()
        {
            numMax = 4,
            diamMax = 3.0,
            profMax = 1.0,
            fondoVis = true,
            distMin = 35.0
        };
        public static CritRechPoros cap4cost_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 3.0,
            profMax = 1.0,
            fondoVis = true,
            distMin = 35.0
        };
        public static CritRechPoros cap4gorr_crit = new CritRechPoros()
        {
            numMax = 4,
            diamMax = 2.0,
            profMax = 0.5,
            fondoVis = true,
            distMin = 35.0
        };
        public static CritRechPoros cap4chaf_crit = new CritRechPoros()
        {
            numMax = 4,
            diamMax = 2.0,
            profMax = 0.5,
            fondoVis = true,
            distMin = 35.0
        };
        public static CritRechPoros cap4circ_crit = new CritRechPoros()
        {
            numMax = 0,
            diamMax = 0.1,
            profMax = 0.1,
            fondoVis = false,
            distMin = 0
        };

        //poros captura 5
        public static Rectangle[] poros5_ROIs = new Rectangle[]{ new Rectangle(),
            new Rectangle(207, 0, 1165, 0), new Rectangle(1400, 0, 369, 0), new Rectangle(1745, 0, 259, 0)};
        public static ParamBusqPoros cap5ext_param = new ParamBusqPoros()   
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 4,
            iterApertura = 1,
            DimVentana = 350,
            Hampel_kSize = 5,
            Hampel_nDevTip = 0.7f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap5med_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 4,
            iterApertura = 1,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 1f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap5inc_param = new ParamBusqPoros()
        {
            bandaInferior_superf = 0.1f,
            bandaSuperior_superf = 0.1f,
            iterCierre = 5,
            iterApertura = 1,
            DimVentana = 100,
            Hampel_kSize = 5,
            Hampel_nDevTip = 1.5f,
            Bilat_sigmaValor = 45,
            Bilat_sigmaEspacio = 10,
            DiamPxMin = 2,
            UmbralTamano = 0
        };
        public static CritRechPoros cap5ext_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 2.0,
            profMax = 1.0,
            fondoVis = true,
            distMin = 35.0
        };
        public static CritRechPoros cap5med_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 2.0,  // antes 2.0
            profMax = 1.0,
            fondoVis = true,
            distMin = 35.0
        };
        public static CritRechPoros cap5inc_crit = new CritRechPoros()
        {
            numMax = 2,  
            diamMax = 2.0, 
            profMax = 1.0,
            fondoVis = true,
            distMin = 35.0 
        };


        // Analisis candidatos coord. Polares
        public static float AnalisCandPol_Hampel_nDevTip = 1.2f;
        public static float AnalisCandPol_Bilat_sigma = 40;
        public static float AnalisCandPol_umbralBin = 0.07f;
        public static float AnalisCandPol_areaPixel = 0.05f * 0.05f;

        public static float rechazoCandidPol_minArea = 0.02f;
        public static float rechazoCandidPol_minProf = 0.15f;
        public static float rechazoCandidPol_relAreaRebaba = 0.1f;
        public static float rechazoCandidPol_alturaRebaba = 0.5f;
        public static float rechazoCandidPol_MaxRelVol = 15;

        // Analisis candidatos coord. Cartesianas
        public static float AnalisCandCart_Hampel_nDevTip = 1.2f;
        public static float AnalisCandCart_Bilat_sigma = 40;
        public static float AnalisCandCart_umbralBin = 0.07f;
        public static float AnalisCandCart_areaPixel = 0.05f * 0.05f;

        public static float rechazoCandidCart_minArea = 0.02f;
        public static float rechazoCandidCart_minProf = 0.15f;
        public static float rechazoCandidCart_relAreaRebaba = 0.1f;
        public static float rechazoCandidCart_alturaRebaba = 0.5f;
        public static float rechazoCandidCart_MaxRelVol = 15;
        public static float rechazoCandidCart_proporcionLargoEquil = 0.8f;
        public static float rechazoCandidCart_alturaMinEquil = 1.4f;


        // Variables dimensionales
        public static double angPerf_P1 = 45; // sacado de planos
        public static double dstXPerf_centDisc_P1 = 22.2 + 34 + 0.7; //medida con cxExplorer (+ ajuste en 3D) + radio interior + chaflan en X  
        public static double dstXPerf_centDisc_P2 = -15.11; // medida con cxExplorer al canto inferior
        public static double dstXPerf_centDisc_P3 = 95 + 68 / 2; // medida con cxExplorer + diam interior / 2
        public static double angPerf_P4 = -21.5; // sacado de planos
        public static double dstXPerf_centDisc_P4 = 77.2; // medida con cxExplorer + diam interior / 2
        public static double dstXPerf_centDisc_P5 = 132.5; // medida con cxExplorer
        public static double mmPx_X = 0.045;
        public static double correccionMedidaDiamExt_350 = 341.6;
        public static double correccionMedidaDiamExt_320 = 326.55;
        public static double correccionMedidaDiamInt = 53.3;
        public static double radioCentTornillos = 57.15;
        public static double radioDisco = 175; // Se utiliza para la transformación de px a mm en el canto

        // Visualización
        public static double factorAncho = 0.3;
        public static double factorAlto = 0.1;


        // Variables globales
        public static SemaphoreSlim semafPatron = new SemaphoreSlim(1, 1);
        public static Mat ImgAvellanado = new Mat(); // recorte del avellando para su busqueda

        public struct analisisTaladros
        {
            public ResTal resultado;
            public resultTal result;
            public int numTaladros;
            public double[] circul;
            public double[] posX;
            public double[] posY;
            public double[] diam;
            public double[] alto;
            public double[] ancho;
        }

        public struct analisisDefectos
        {
            public bool defValido;
            public int posXpx;
            public int posYpx;
            public int diampx;
            public Rectangle marco;
            public double posRmm;
            public double posArad;
            public double posXmm;
            public double posYmm;
            public double diammm;
            public double alto1;
            public double alto2;
            public double ancho1;
            public double ancho2;
            public double prof;
        }

        public struct ParamBusqPoros
        {
            public float bandaInferior_superf;
            public float bandaSuperior_superf;
            public int iterCierre;
            public int iterApertura;
            public int DimVentana;
            public int Hampel_kSize;
            public float Hampel_nDevTip;
            public float Bilat_sigmaValor;
            public float Bilat_sigmaEspacio;
            public int DiamPxMin;
            public float UmbralTamano;
        }

        public struct CritRechPoros
        {
            public int numMax;
            public double diamMax;
            public double profMax;
            public bool fondoVis;
            public double distMin;
        }

        public enum resultadoPoros
        {
            NOK = 1,
            OK = 2,
            NumDefectosExcedido = 3,
            DefectosCerca = 4,
            DefectoExce
        }

        public enum resultadoDiam
        {
            OK = 1,
            DiamNOK = 2,
            Excentrico = 3,
            DiamNOK_y_Excent = 4
        }

        //Almacenamos el resultado de los taladros por bits
        [Flags]
        public enum ResTal : byte
        {
            SinResultado        = 0b_0000_0000,
            OK                  = 0b_0000_0001,
            Numero_NOK          = 0b_0000_0010,
            Excentricidad_NOK   = 0b_0000_0100,
            Distancia_NOK       = 0b_0000_1000,
            Circularidad_NOK    = 0b_0001_0000,
            Diametro_NOK        = 0b_0010_0000,
            Avellanado_NOK      = 0b_0100_0000,
            Av_SinResultado     = 0b_1000_0000
        }

        public enum resultTal
        {
            OK = 1,
            Numero_NOK = 2,
            Excentricidad_NOK = 3,
            Distancia_NOK = 4,
            Circularidad_NOK = 5,
            Diametro_NOK = 6,
            Avellanado_NOK = 7
        }

        public enum resultadoCantos
        {
            OK = 1,
            Exceso_Material = 2,
            Defecto_Material = 3
        }

        public enum resultadoDisco
        {
            OK = 1,
            NOK = 2
        }


        public struct datosCand
        {
            public float area;
            public RotatedRect marco;
            public float diampx;
            public float circul;
            public float rectang;
            public float volumen;
            public float profundidad;
        }

        public static void ActualizarParametrosDesdeBBDD()
        {
            FormMenuPrincipal f = (FormMenuPrincipal)Application.OpenForms["FormMenuPrincipal"];

            if (f.db.cox.State == System.Data.ConnectionState.Open)
            {

                int NumPerf, NumRoi, Receta;
#if OFFLINE
                Receta = FormMenuPrincipal.Receta;
#endif
#if !OFFLINE
                Receta = Estados.Receta;

                // Velocidades de giro estaciones
                {
                    f.con.lDatosHMI();
                    Estados.VelocidadGiroE1_auto = Convert.ToInt16(f.db.LeerDato("Perfilometros", "VelocidadGiroAuto",
                        new string[] { "Perfilometro", "Receta" }, new object[] { 1, Receta }));
                    Estados.VelocidadGiroE2_auto = Convert.ToInt16(f.db.LeerDato("Perfilometros", "VelocidadGiroAuto",
                        new string[] { "Perfilometro", "Receta" }, new object[] { 4, Receta }));
                    f.con.eDatosHMI();
                }
#endif

                // Diametro Interior
                {
                    DiametroInterior_KernelMediana = (int)f.db.LeerDato("DiamInt", "FiltMed_Kernel", "Receta", Receta);
                    DiametroInterior_IterMediana = (int)f.db.LeerDato("DiamInt", "FiltMed_Iter", "Receta", Receta);
                    DiametroInterior_UmbralMinGrad = Convert.ToSingle(f.db.LeerDato("DiamInt", "BinGrad_min", "Receta", Receta));
                    DiametroInterior_UmbralMaxGrad = Convert.ToSingle(f.db.LeerDato("DiamInt", "BinGrad_max", "Receta", Receta));
                    DiametroInterior_IterCierre = (int)f.db.LeerDato("DiamInt", "MejorBin_Cierre", "Receta", Receta);
                    DiametroInterior_IterApertura = (int)f.db.LeerDato("DiamInt", "MejorBin_Apert", "Receta", Receta);
                }

                // Taladros Superiores
                {
                    Agujeros1_ROI_Busqueda.X = (int)f.db.LeerDato("TalSup", "InicioROI", "Receta", Receta);
                    Agujeros1_ROI_Busqueda.Width =
                        (int)f.db.LeerDato("TalSup", "FinROI", "Receta", Receta) - Agujeros1_ROI_Busqueda.X;
                    Agujeros1_GradMin = (int)f.db.LeerDato("TalSup", "BinGrad_min", "Receta", Receta);
                    Agujeros1_GradMax = (int)f.db.LeerDato("TalSup", "BinGrad_max", "Receta", Receta);
                    Agujeros1_IterAperturaCierre = (int)f.db.LeerDato("TalSup", "MejoraBin_ApertCierre", "Receta", Receta);
                    Agujeros1_AreaMinComp = Convert.ToSingle(f.db.LeerDato("TalSup", "SelTal_AreaMin", "Receta", Receta));
                    Agujeros1_AreaMaxComp = Convert.ToSingle(f.db.LeerDato("TalSup", "SelTal_AreaMax", "Receta", Receta));
                    Agujeros1_IterMaxAgujeroPartido = Convert.ToInt32(f.db.LeerDato("TalSup", "IterMaxAgujeroPartido", "Receta", Receta));
                }

                // Avellanado
                {
                    Agujeros1_ROI_Avellanado.X = (int)f.db.LeerDato("Avellanado", "ROI_X1", "Receta", Receta);
                    Agujeros1_ROI_Avellanado.Width =
                        (int)f.db.LeerDato("Avellanado", "ROI_X2", "Receta", Receta) - Agujeros1_ROI_Avellanado.X;
                    Agujeros1_ROI_Avellanado.Y = (int)f.db.LeerDato("Avellanado", "ROI_Y1", "Receta", Receta);
                    Agujeros1_ROI_Avellanado.Height =
                        (int)f.db.LeerDato("Avellanado", "ROI_Y2", "Receta", Receta) - Agujeros1_ROI_Avellanado.Y;
                    Agujeros1_PorcentajeCoincidenciaAvell = (int)f.db.LeerDato("Avellanado", "Porcentaje", "Receta", Receta) / 100f;
                    Agujeros1_NumAvellanadosObjetivo = (int)f.db.LeerDato("Avellanado", "NumObjetivo", "Receta", Receta);
                }

                // Diametro Exterior
                {
                    DiametroExterior_IterCierre = Convert.ToInt32(f.db.LeerDato("DiamExt", "IterCierre", "Receta", Receta));
                    DiametroExterior_KernelMediana = Convert.ToInt32(f.db.LeerDato("DiamExt", "FiltMed_Kernel", "Receta", Receta));
                    DiametroExterior_IterMediana = Convert.ToInt32(f.db.LeerDato("DiamExt", "FiltMed_Iter", "Receta", Receta));
                    DiametroExterior_UmbralMinGrad = Convert.ToSingle(f.db.LeerDato("DiamExt", "UmbralMinGrad", "Receta", Receta));
                    DiametroExterior_UmbralMaxGrad = Convert.ToSingle(f.db.LeerDato("DiamExt", "UmbralMaxGrad", "Receta", Receta));
                    DiametroExterior_AreaMinComp = Convert.ToSingle(f.db.LeerDato("DiamExt", "Porcentaje_AreaMinComp", "Receta", Receta));
                }

                // Grosor Cantos
                {
                    CompCantos_porcentajeFondo_DetectMinCanto = Convert.ToSingle(f.db.LeerDato("Cantos", "PorcentajeFondo_DetectMinCanto", "Receta", Receta));
                    CompCantos_porcentajeFondo_DetectMaxCanto = Convert.ToSingle(f.db.LeerDato("Cantos", "PorcentajeFondo_DetectMaxCanto", "Receta", Receta));
                    CompCantos_anchoCantoDisco = Convert.ToSingle(f.db.LeerDato("Cantos", "AnchoCantoDisco", "Receta", Receta));
                    CompCantos_anchoBandaInf = Convert.ToSingle(f.db.LeerDato("Cantos", "AnchoBandaInf", "Receta", Receta));
                    CompCantos_TolBandaInf = Convert.ToSingle(f.db.LeerDato("Cantos", "ToleranciaBandaInf", "Receta", Receta));
                    CompCantos_anchoBandaSup = Convert.ToSingle(f.db.LeerDato("Cantos", "AnchoBandaSup", "Receta", Receta));
                    CompCantos_TolBandaSup = Convert.ToSingle(f.db.LeerDato("Cantos", "ToleranciaBandaSup", "Receta", Receta));
                }

                // Equilibrado
                {
                    BuscaEquil_UmbralMinGrad = Convert.ToSingle(f.db.LeerDato("Equilibrado", "UmbralMinGrad", "Receta", Receta));
                    BuscaEquil_UmbralMaxGrad = Convert.ToSingle(f.db.LeerDato("Equilibrado", "UmbralMaxGrad", "Receta", Receta));
                    BuscaEquil_IterCierre = Convert.ToInt32(f.db.LeerDato("Equilibrado", "IterCierre", "Receta", Receta));
                    BuscaEquil_AnchoMaxComp = Convert.ToSingle(f.db.LeerDato("Equilibrado", "PorcentajeAnchoMaxComp", "Receta", Receta));
                    BuscaEquil_AltoMinComp = Convert.ToSingle(f.db.LeerDato("Equilibrado", "PorcentajeAltoMinComp", "Receta", Receta));
                    BuscaEquil_DistXMin = Convert.ToInt32(f.db.LeerDato("Equilibrado", "DistXMin", "Receta", Receta));
                    BuscaEquil_DistXMax = Convert.ToInt32(f.db.LeerDato("Equilibrado", "DistXMax", "Receta", Receta));
                    BuscaEquil_DistYMax = Convert.ToInt32(f.db.LeerDato("Equilibrado", "DistYMax", "Receta", Receta));
                    BuscaEquil_alargar = Convert.ToInt32(f.db.LeerDato("Equilibrado", "Alargar", "Receta", Receta));
                    BuscaEquil_ensanchar = Convert.ToInt32(f.db.LeerDato("Equilibrado", "Ensanchar", "Receta", Receta));
                }

                // Taladros Inferiores
                {
                    Agujeros2_KernelMediana = Convert.ToInt32(f.db.LeerDato("TalInf", "FiltMed_Kernel", "Receta", Receta));
                    Agujeros2_IterMediana = Convert.ToInt32(f.db.LeerDato("TalInf", "FiltMed_Iter", "Receta", Receta));
                    Agujeros2_GradMin = Convert.ToInt32(f.db.LeerDato("TalInf", "BinGrad_min", "Receta", Receta));
                    Agujeros2_GradMax = Convert.ToInt32(f.db.LeerDato("TalInf", "BinGrad_max", "Receta", Receta));
                    Agujeros2_IterAperturaCierre = Convert.ToInt32(f.db.LeerDato("TalInf", "MejoraBin_ApertCierre", "Receta", Receta));
                    Agujeros2_AreaMaxComp = Convert.ToSingle(f.db.LeerDato("TalInf", "SelTal_AreaMax", "Receta", Receta));
                    Agujeros2_AreaMinComp = Convert.ToSingle(f.db.LeerDato("TalInf", "SelTal_AreaMin", "Receta", Receta));
                    Agujeros2_IterMaxAgujeroPartido = Convert.ToInt32(f.db.LeerDato("TalInf", "IterMaxAgujeroPartido", "Receta", Receta));
                }

                // P1
                NumPerf = 1;
                for (NumRoi = 1; NumRoi <= 5; NumRoi++)
                {
                    ParamBusqPoros paramTemp = new ParamBusqPoros();
                    CritRechPoros critTemp = new CritRechPoros();

                    switch (NumRoi)
                    {
                        default:
                            break;
                        case 1:
                            poros1_distUmbralFiltReflejos_ROIpared = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_Cota",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                        case 2:
                            break;
                        case 3:
                            break;
                        case 4:
                            poros1_margenMascTal_alto = Convert.ToInt32(f.db.LeerDato("ROIs", "margenMascTal_alto",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            poros1_margenMascTal_ancho = Convert.ToInt32(f.db.LeerDato("ROIs", "margenMascTal_ancho",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            poros1_distUmbralFiltReflejos_ROIgorro2 = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaRelativa",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                        case 5:
                            poros1_ancho_banda_ROItal = Convert.ToSingle(f.db.LeerDato("ROIs", "AnchoROICircular",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                    }

                    if (NumRoi != 5)
                    {
                        poros1_ROIs[NumRoi].X = (int)f.db.LeerDato("ROIs", "InicioROI",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                        poros1_ROIs[NumRoi].Width = (int)f.db.LeerDato("ROIs", "FinROI",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }) - poros1_ROIs[NumRoi].X;
                        paramTemp.Hampel_kSize = (int)f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.Hampel_nDevTip = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                        paramTemp.Bilat_sigmaValor = (int)f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.Bilat_sigmaEspacio = (int)f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.DimVentana = (int)f.db.LeerDato("ROIs", "BinCand_Ventana",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.bandaSuperior_superf = Convert.ToSingle(f.db.LeerDato("ROIs", "BinCand_TolSup",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                        paramTemp.bandaInferior_superf = Convert.ToSingle(f.db.LeerDato("ROIs", "BinCand_TolInf",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                        paramTemp.iterCierre = (int)f.db.LeerDato("ROIs", "MejBin_Cierre",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.iterApertura = (int)f.db.LeerDato("ROIs", "MejBin_Apert",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.DiamPxMin = (int)f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.UmbralTamano = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                    }

                    critTemp.numMax = (int)f.db.LeerDato("ROIs", "Rech_Num",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    critTemp.diamMax = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Diam",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));
                    critTemp.profMax = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Prof",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));
                    critTemp.fondoVis = (bool)f.db.LeerDato("ROIs", "Rech_Visible",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    critTemp.distMin = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Dist",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));

                    switch (NumRoi)
                    {
                        default:
                            break;
                        case 1:
                            cap1pared_param = paramTemp;
                            cap1pared_crit = critTemp;
                            break;
                        case 2:
                            cap1chaf_param = paramTemp;
                            cap1chaf_crit = critTemp;
                            break;
                        case 3:
                            cap1gorro1_param = paramTemp;
                            cap1gorro1_crit = critTemp;
                            break;
                        case 4:
                            cap1gorro2_param = paramTemp;
                            cap1gorro2_crit = critTemp;
                            break;
                        case 5:
                            cap1circ_crit = critTemp;
                            break;
                    }
                }

                // P2
                NumPerf = 2;
                for (int r = 1; r <= 6; r++)
                {
                    if (r <= 4)
                        NumRoi = r;
                    else
                        NumRoi = r - 4;
                    ParamBusqPoros paramTemp = new ParamBusqPoros();
                    CritRechPoros critTemp = new CritRechPoros();

                    switch (r)
                    {
                        default:
                            break;
                        case 1:
                            poros2_IterCierre = Convert.ToInt32(f.db.LeerDato("ROIs", "Mascara_Cierre",
                            new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                            new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));
                            poros2_IterDilat = Convert.ToInt32(f.db.LeerDato("ROIs", "Mascara_Dilat",
                            new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                            new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));
                            poros2_porcentajeFondoEliminarColventanas = Convert.ToSingle(f.db.LeerDato("ROIs", "EliminarVentanas_PorcentFondo",
                            new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                            new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));
                            break;
                        case 2:
                            break;
                        case 3:
                            break;
                        case 4:
                            break;
                    }


                    if (r <= 4)
                    {
                        poros2_ROIs[r].X = (int)f.db.LeerDato("ROIs", "InicioROI",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                        poros2_ROIs[r].Width = (int)f.db.LeerDato("ROIs", "FinROI",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }) - poros2_ROIs[r].X;
                    }

                    if (r != 3 && r != 4)
                    {
                        paramTemp.Hampel_kSize = (int)f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                            new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                            new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) });
                        paramTemp.Hampel_nDevTip = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));
                        paramTemp.Bilat_sigmaValor = (int)f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) });
                        paramTemp.Bilat_sigmaEspacio = (int)f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) });
                        paramTemp.DimVentana = (int)f.db.LeerDato("ROIs", "BinCand_Ventana",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) });
                        paramTemp.bandaSuperior_superf = Convert.ToSingle(f.db.LeerDato("ROIs", "BinCand_TolSup",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));
                        paramTemp.bandaInferior_superf = Convert.ToSingle(f.db.LeerDato("ROIs", "BinCand_TolInf",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));
                        paramTemp.iterCierre = (int)f.db.LeerDato("ROIs", "MejBin_Cierre",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) });
                        paramTemp.iterApertura = (int)f.db.LeerDato("ROIs", "MejBin_Apert",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) });
                        paramTemp.DiamPxMin = (int)f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) });
                        paramTemp.UmbralTamano = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));

                        if (r == 1)
                        {
                            critTemp.numMax = (int)f.db.LeerDato("ROIs", "Rech_Num",
                                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                    new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) });
                            critTemp.diamMax = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Diam",
                                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                    new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));
                            critTemp.profMax = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Prof",
                                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                    new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));
                            critTemp.fondoVis = (bool)f.db.LeerDato("ROIs", "Rech_Visible",
                                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                    new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) });
                            critTemp.distMin = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Dist",
                                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                    new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));
                        }

                        switch (r)
                        {
                            default:
                                break;
                            case 1:
                                cap2banda1_param = paramTemp;
                                cap2canto_crit = critTemp;
                                break;
                            case 2:
                                cap2banda2_param = paramTemp;
                                break;
                            case 5:
                                cap2Equilbanda1_param = paramTemp;
                                break;
                            case 6:
                                cap2Equilbanda2_param = paramTemp;
                                break;
                        }
                    }
                }

                // P3
                NumPerf = 3;
                for (NumRoi = 1; NumRoi <= 3; NumRoi++)
                {
                    ParamBusqPoros paramTemp = new ParamBusqPoros();
                    CritRechPoros critTemp = new CritRechPoros();


                    poros3_ROIs[NumRoi].X = (int)f.db.LeerDato("ROIs", "InicioROI",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { Receta, NumPerf, NumRoi });
                    poros3_ROIs[NumRoi].Width = (int)f.db.LeerDato("ROIs", "FinROI",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }) - poros3_ROIs[NumRoi].X;


                    paramTemp.Hampel_kSize = (int)f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.Hampel_nDevTip = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));
                    paramTemp.Bilat_sigmaValor = (int)f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.Bilat_sigmaEspacio = (int)f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.DimVentana = (int)f.db.LeerDato("ROIs", "BinCand_Ventana",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.bandaSuperior_superf = Convert.ToSingle(f.db.LeerDato("ROIs", "BinCand_TolSup",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));
                    paramTemp.bandaInferior_superf = Convert.ToSingle(f.db.LeerDato("ROIs", "BinCand_TolInf",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));
                    paramTemp.iterCierre = (int)f.db.LeerDato("ROIs", "MejBin_Cierre",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.iterApertura = (int)f.db.LeerDato("ROIs", "MejBin_Apert",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.DiamPxMin = (int)f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.UmbralTamano = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));

                    if (NumRoi != 2)
                    {
                        critTemp.numMax = (int)f.db.LeerDato("ROIs", "Rech_Num",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        critTemp.diamMax = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Diam",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                        critTemp.profMax = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Prof",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                        critTemp.fondoVis = (bool)f.db.LeerDato("ROIs", "Rech_Visible",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        critTemp.distMin = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Dist",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                    }

                    switch (NumRoi)
                    {
                        default:
                            break;
                        case 1:
                            cap3fren1_param = paramTemp;
                            cap3fren_crit = critTemp;
                            break;
                        case 2:
                            cap3fren2_param = paramTemp;
                            break;
                        case 3:
                            cap3anillo_param = paramTemp;
                            cap3anillo_crit = critTemp;
                            break;
                    }
                }

                // P4
                NumPerf = 4;
                for (NumRoi = 1; NumRoi <= 7; NumRoi++)
                {
                    ParamBusqPoros paramTemp = new ParamBusqPoros();
                    CritRechPoros critTemp = new CritRechPoros();

                    switch (NumRoi)
                    {
                        default:
                            break;
                        case 1:
                            break;
                        case 2:
                            poros4_distUmbralInfFiltReflejos_ROIpared2 = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaInf",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            poros4_distUmbralSupFiltReflejos_ROIpared2 = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaSup",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                        case 3:
                            poros4_distUmbralInfFiltReflejos_ROIcost = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaInf",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            poros4_distUmbralSupFiltReflejos_ROIcost = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaSup",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                        case 4:
                            poros4_margenMascTal_alto = Convert.ToInt32(f.db.LeerDato("ROIs", "margenMascTal_alto",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            poros4_margenMascTal_ancho = Convert.ToInt32(f.db.LeerDato("ROIs", "margenMascTal_ancho",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                        case 5:
                            break;
                        case 6:
                            poros4_ancho_banda_ROItal = Convert.ToSingle(f.db.LeerDato("ROIs", "AnchoROICircular",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                        case 7:
                            break;
                    }

                    if (NumRoi != 6)
                    {
                        poros4_ROIs[NumRoi].X = (int)f.db.LeerDato("ROIs", "InicioROI",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                        poros4_ROIs[NumRoi].Width = (int)f.db.LeerDato("ROIs", "FinROI",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }) - poros4_ROIs[NumRoi].X;
                        paramTemp.Hampel_kSize = (int)f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.Hampel_nDevTip = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                        paramTemp.Bilat_sigmaValor = (int)f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.Bilat_sigmaEspacio = (int)f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.DimVentana = (int)f.db.LeerDato("ROIs", "BinCand_Ventana",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.bandaSuperior_superf = Convert.ToSingle(f.db.LeerDato("ROIs", "BinCand_TolSup",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                        paramTemp.bandaInferior_superf = Convert.ToSingle(f.db.LeerDato("ROIs", "BinCand_TolInf",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                        paramTemp.iterCierre = (int)f.db.LeerDato("ROIs", "MejBin_Cierre",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.iterApertura = (int)f.db.LeerDato("ROIs", "MejBin_Apert",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.DiamPxMin = (int)f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        paramTemp.UmbralTamano = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                    }

                    if (NumRoi != 2 && NumRoi != 7)
                    {
                        critTemp.numMax = (int)f.db.LeerDato("ROIs", "Rech_Num",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        critTemp.diamMax = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Diam",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                        critTemp.profMax = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Prof",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                        critTemp.fondoVis = (bool)f.db.LeerDato("ROIs", "Rech_Visible",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi });
                        critTemp.distMin = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Dist",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                    }

                    switch (NumRoi)
                    {
                        default:
                            break;
                        case 1:
                            cap4prd1_param = paramTemp;
                            cap4prd_crit = critTemp;
                            break;
                        case 2:
                            cap4prd2_param = paramTemp;
                            break;
                        case 3:
                            cap4cost_param = paramTemp;
                            cap4cost_crit = critTemp;
                            break;
                        case 4:
                            cap4gorr_param = paramTemp;
                            cap4gorr_crit = critTemp;
                            break;
                        case 5:
                            cap4chaf_param = paramTemp;
                            cap4chaf_crit = critTemp;
                            break;
                        case 6:
                            cap4circ_crit = critTemp;
                            break;
                        case 7:
                            cap4extra_param = paramTemp;
                            break;
                    }
                }

                // P5
                NumPerf = 5;
                for (NumRoi = 1; NumRoi <= 3; NumRoi++)
                {
                    ParamBusqPoros paramTemp = new ParamBusqPoros();
                    CritRechPoros critTemp = new CritRechPoros();


                    poros5_ROIs[NumRoi].X = (int)f.db.LeerDato("ROIs", "InicioROI",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { Receta, NumPerf, NumRoi });
                    poros5_ROIs[NumRoi].Width = (int)f.db.LeerDato("ROIs", "FinROI",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }) - poros5_ROIs[NumRoi].X;


                    paramTemp.Hampel_kSize = (int)f.db.LeerDato("ROIs", "FiltHamp_Kernel",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.Hampel_nDevTip = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltHamp_NDevTip",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));
                    paramTemp.Bilat_sigmaValor = (int)f.db.LeerDato("ROIs", "FiltBilat_Fuerza",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.Bilat_sigmaEspacio = (int)f.db.LeerDato("ROIs", "FiltBilat_Tamano",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.DimVentana = (int)f.db.LeerDato("ROIs", "BinCand_Ventana",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.bandaSuperior_superf = Convert.ToSingle(f.db.LeerDato("ROIs", "BinCand_TolSup",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));
                    paramTemp.bandaInferior_superf = Convert.ToSingle(f.db.LeerDato("ROIs", "BinCand_TolInf",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));
                    paramTemp.iterCierre = (int)f.db.LeerDato("ROIs", "MejBin_Cierre",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.iterApertura = (int)f.db.LeerDato("ROIs", "MejBin_Apert",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.DiamPxMin = (int)f.db.LeerDato("ROIs", "FiltCand_DiamMin",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    paramTemp.UmbralTamano = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));


                    critTemp.numMax = (int)f.db.LeerDato("ROIs", "Rech_Num",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    critTemp.diamMax = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Diam",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));
                    critTemp.profMax = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Prof",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));
                    critTemp.fondoVis = (bool)f.db.LeerDato("ROIs", "Rech_Visible",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    critTemp.distMin = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Dist",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));

                    switch (NumRoi)
                    {
                        default:
                            break;
                        case 1:
                            cap5ext_param = paramTemp;
                            cap5ext_crit = critTemp;
                            break;
                        case 2:
                            cap5med_param = paramTemp;
                            cap5med_crit = critTemp;
                            break;
                        case 3:
                            cap5inc_param = paramTemp;
                            cap5inc_crit = critTemp;
                            break;
                    }
                }

                // Analisis Candidatos en Polares
                {
                    AnalisCandPol_Hampel_nDevTip = Convert.ToSingle(f.db.LeerDato("CandidatosPol", "FiltHampel_NDevTip", "Receta", Receta));
                    AnalisCandPol_Bilat_sigma = Convert.ToInt32(f.db.LeerDato("CandidatosPol", "FiltBilat", "Receta", Receta));
                    AnalisCandPol_umbralBin = Convert.ToSingle(f.db.LeerDato("CandidatosPol", "UmbralBin", "Receta", Receta));
                    rechazoCandidPol_minArea = Convert.ToSingle(f.db.LeerDato("CandidatosPol", "FiltDim_MinArea", "Receta", Receta));
                    rechazoCandidPol_minProf = Convert.ToSingle(f.db.LeerDato("CandidatosPol", "FiltDim_MinProf", "Receta", Receta));
                    rechazoCandidPol_relAreaRebaba = Convert.ToSingle(f.db.LeerDato("CandidatosPol", "FiltExceso_PorcentAreaMin", "Receta", Receta));
                    rechazoCandidPol_alturaRebaba = Convert.ToSingle(f.db.LeerDato("CandidatosPol", "FiltExceso_Min", "Receta", Receta));
                    rechazoCandidPol_MaxRelVol = Convert.ToSingle(f.db.LeerDato("CandidatosPol", "FiltExceso_RelVol", "Receta", Receta));
                }

                // Analisis Candidatos en Cartesianas
                {
                    AnalisCandCart_Hampel_nDevTip = Convert.ToSingle(f.db.LeerDato("CandidatosCart", "FiltHampel_NDevTip", "Receta", Receta));
                    AnalisCandCart_Bilat_sigma = Convert.ToInt32(f.db.LeerDato("CandidatosCart", "FiltBilat", "Receta", Receta));
                    AnalisCandCart_umbralBin = Convert.ToSingle(f.db.LeerDato("CandidatosCart", "UmbralBin", "Receta", Receta));
                    rechazoCandidCart_minArea = Convert.ToSingle(f.db.LeerDato("CandidatosCart", "FiltDim_MinArea", "Receta", Receta));
                    rechazoCandidCart_minProf = Convert.ToSingle(f.db.LeerDato("CandidatosCart", "FiltDim_MinProf", "Receta", Receta));
                    rechazoCandidCart_relAreaRebaba = Convert.ToSingle(f.db.LeerDato("CandidatosCart", "FiltExceso_PorcentAreaMin", "Receta", Receta));
                    rechazoCandidCart_alturaRebaba = Convert.ToSingle(f.db.LeerDato("CandidatosCart", "FiltExceso_Min", "Receta", Receta));
                    rechazoCandidCart_MaxRelVol = Convert.ToSingle(f.db.LeerDato("CandidatosCart", "FiltExceso_RelVol", "Receta", Receta));
                    rechazoCandidCart_proporcionLargoEquil = Convert.ToInt32(f.db.LeerDato("CandidatosCart", "FiltEquil_RelLargo", "Receta", Receta));
                    rechazoCandidCart_alturaMinEquil = Convert.ToSingle(f.db.LeerDato("CandidatosCart", "FiltEquil_ExcesoMin", "Receta", Receta));
                }

                // Tolerancias aceptación patrón
                {
                    patron_refNumTal = Convert.ToInt32(f.db.LeerDato("ToleranciasPatron", "refNumTal", "Receta", Receta));
                    patron_posXref_TalSup = Convert.ToInt32(f.db.LeerDato("ToleranciasPatron", "posXref_TalSup", "Receta", Receta));
                    patron_RefDistTalSupGrande = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDistTalSupGrande", "Receta", Receta));
                    patron_RefDistTalSupPeque = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDistTalSupPeque", "Receta", Receta));
                    patron_RefCirculTalSup = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefCirculTalSup", "Receta", Receta));
                    patron_RefDiamTalSup = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDiamTalSup", "Receta", Receta));
                    patron_posXref_TalInf = Convert.ToInt32(f.db.LeerDato("ToleranciasPatron", "posXref_TalInf", "Receta", Receta));
                    patron_RefDistTalInfGrande = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDistTalInfGrande", "Receta", Receta));
                    patron_RefDistTalInfPeque = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDistTalInfPeque", "Receta", Receta));
                    patron_RefCirculTalInf = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefCirculTalInf", "Receta", Receta));
                    patron_RefDiamTalInf_Grande = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDiamTalInf_Grande", "Receta", Receta));
                    patron_RefDiamTalInf_Peque = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDiamTalInf_Peque", "Receta", Receta));
                    patron_TolerDiamTalInf_Peque = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDiamTalInf_Peque", "Receta", Receta));

                    patron_ExcentMaxTalSup = Convert.ToInt32(f.db.LeerDato("ToleranciasPatron", "TolerExcentTalSup", "Receta", Receta));
                    patron_TolerDistTalSup = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDistTalSup", "Receta", Receta));
                    patron_TolerCirculTalSup = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerCirculTalSup", "Receta", Receta));
                    patron_TolerDiamTalSup = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDiamTalSup", "Receta", Receta));
                    patron_ExcentMaxTalInf = Convert.ToInt32(f.db.LeerDato("ToleranciasPatron", "TolerExcentTalInf", "Receta", Receta));
                    patron_TolerDistTalInf = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDistTalInf", "Receta", Receta));
                    patron_TolerCirculTalInf = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerCirculTalInf", "Receta", Receta));
                    patron_TolerDiamTalInf_Grande = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDiamTalInf_Grande", "Receta", Receta));
                    patron_RefDiamExt = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDiamExt", "Receta", Receta));
                    patron_TolerDiamExt = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDiamExt", "Receta", Receta));
                    patron_ExcentDiamExt = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "ExcentDiamExt", "Receta", Receta));
                    patron_RefDiamInt = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDiamInt", "Receta", Receta));
                    patron_TolerDiamInt = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDiamInt", "Receta", Receta));
                    patron_ExcentDiamInt = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "ExcentDiamInt", "Receta", Receta));
                }

                // Variables dimensionales
                {
                    angPerf_P1 = Convert.ToSingle(f.db.LeerDato("PosicionesPerfilometros", "P1_ang", "Receta", Receta));
                    dstXPerf_centDisc_P1 = Convert.ToSingle(f.db.LeerDato("PosicionesPerfilometros", "P1_dX", "Receta", Receta));
                    dstXPerf_centDisc_P2 = Convert.ToSingle(f.db.LeerDato("PosicionesPerfilometros", "P2_dX", "Receta", Receta));
                    dstXPerf_centDisc_P3 = Convert.ToSingle(f.db.LeerDato("PosicionesPerfilometros", "P3_dX", "Receta", Receta));
                    angPerf_P4 = Convert.ToSingle(f.db.LeerDato("PosicionesPerfilometros", "P4_ang", "Receta", Receta));
                    dstXPerf_centDisc_P4 = Convert.ToSingle(f.db.LeerDato("PosicionesPerfilometros", "P4_dX", "Receta", Receta));
                    dstXPerf_centDisc_P5 = Convert.ToSingle(f.db.LeerDato("PosicionesPerfilometros", "P5_dX", "Receta", Receta));
                    radioDisco = (float)Receta / 2;
                }

                // Ensayos a realizar
                {
                    object valor;
                    for (int i = 0; i < aux.Ensayos.Length; i++)
                    {
                        string nombre = "bOp" + (i + 1);
                        valor = f.db.LeerDato("Ensayos", nombre, "Receta", (int)Estados.Receta);
                        aux.Ensayos[i] = (bool)(valor == null || valor != DBNull.Value ? valor : true);
                    }
                }
            }
        }



        /// <summary>
        /// Función que recibe las capturas 1, 2 y 3 y las reenvia a los analisis correspondientes
        /// </summary>
        public static Thread Procesar_INS1(Mat cap1_orig, Mat cap2_orig, Mat cap3_orig, int ID, bool MostrarMensaje,
            bool EliminarResultadosAntesDeExportar, bool ExportarDatosCSV)
        {
            // comprobamos las capturas
            if (cap1_orig == null || cap1_orig.IsEmpty) throw new Exception("Captura 1 vacia");
            if (cap2_orig == null || cap2_orig.IsEmpty) throw new Exception("Captura 2 vacia");
            if (cap3_orig == null || cap3_orig.IsEmpty) throw new Exception("Captura 3 vacia");


            // variables de capturas
            Mat cap1 = cap1_orig.Clone();
            Mat cap2 = cap2_orig.Clone();
            Mat cap3 = cap3_orig.Clone();


            Thread hiloINS1 = new Thread(() =>
            {
                try
                {
                    Console.WriteLine("INS1 - Inicio");

                    // Forzamos la recolección de memoria no utilizada
                    GC.Collect();

                    // Variables del proceso
                    double[] DiametroInterior = new double[2];
                    double[] DiametroExterior = new double[2];
                    Rectangle[] Equilibrados = new Rectangle[0];
                    Mat mascZonasPlanasP2 = new Mat();
                    analisisTaladros tal = new analisisTaladros();
                    analisisDefectos[][][] defDetectados = new analisisDefectos[3][][];
                    resultadoPoros[][] resultPoros = new resultadoPoros[3][];
                    int NumAvellanados = 0;
                    float[,] grosoresCantos = new float[2, 2]; // [banda(0=izq/inf, 1=dch/sup), max/min(0=min, 1=max)]
                    resultadoCantos[] resultCantos = new resultadoCantos[2]; // [banda(0=izq/inf, 1=dch/sup)]
                    resultadoDisco resultDisco = resultadoDisco.OK;


                    // Guardamos las matrices
                    Mat cap1Clone = cap1.Clone();
                    Mat cap2Clone = cap2.Clone();
                    Mat cap3Clone = cap3.Clone();

                    // Variables para hilos
                    int NumOp = 4;
                    Thread[] ThreadOp = new Thread[NumOp];


                    // Establecemos la función que ejecutará cada hilo
                    ThreadOp[0] = new Thread(() => DiametroInterior = MideDiametroInterior(cap1.Clone()));
                    ThreadOp[1] = new Thread(() => DiametroExterior = MideDiametroExterior(cap2.Clone(), ref Equilibrados, ref mascZonasPlanasP2));
                    ThreadOp[2] = new Thread(() => tal = MideTaladrosINS1(cap1.Clone()));
                    ThreadOp[3] = new Thread(() => resultCantos = CompruebaCantos(cap2.Clone(), out grosoresCantos, ID));

                    // iniciamos las tareas
                    for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Start();
                    // Esperamos a que las tareas se ejecuten
                    for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Join();


                    


                    Console.WriteLine("INS1 - Tras primera zona"); 
                    // Forzamos la recolección de memoria no utilizada
                    GC.Collect();

                    // Sacamos desplazmaiento para alinear con patrón
                    int indexZero = 0;
                    int dplz = calcDplzTaladrosINS1(tal, ref indexZero);

                    NumOp = 6;
                    ThreadOp = new Thread[NumOp];
                    int filasCap1 = cap1.Rows;
                    int filasCap2 = cap2.Rows;
                    int filasCap3 = cap3.Rows;

                    ThreadOp[0] = new Thread(() => dplzTaladrosY(ref tal, dplz, filasCap1, indexZero));
                    ThreadOp[1] = new Thread(() => dplzCapturaY(ref cap1, dplz));
                    ThreadOp[2] = new Thread(() => dplzCapturaY(ref cap2, dplz * filasCap2 / filasCap1 + filasCap2 / 4));
                    ThreadOp[3] = new Thread(() => dplzCapturaY(ref mascZonasPlanasP2, dplz * filasCap2 / filasCap1 + filasCap2 / 4));
                    ThreadOp[4] = new Thread(() => dplzCapturaY(ref cap3, dplz * filasCap3 / filasCap1 + filasCap3 / 4));
                    ThreadOp[5] = new Thread(() => dplzEquilY(ref Equilibrados, dplz * filasCap2 / filasCap1 + filasCap2 / 4, filasCap2));

                    // iniciamos las tareas
                    for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Start();
                    // Esperamos a que las tareas se ejecuten
                    for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Join();

                    Console.WriteLine("INS1 - Tras segunda zona");
                    // Forzamos la recolección de memoria no utilizada
                    GC.Collect();

                    // Busca poros en capturas
                    NumOp = 5;
                    ThreadOp = new Thread[NumOp];


                    ThreadOp[0] = new Thread(() => PorosCaptura1(cap1.Clone(), 0, tal, ref resultPoros[0], ref defDetectados[0]));
                    //ThreadOp[1] = new Thread(() => PorosCaptura2(cap2.Clone(), 0, mascZonasPlanasP2, Equilibrados, ref resultPoros[1], ref defDetectados[1]));
                    //ThreadOp[2] = new Thread(() => PorosCaptura3(cap3.Clone(), 0, ref resultPoros[2], ref defDetectados[2]));
                    ThreadOp[3] = new Thread(() => NumAvellanados = BuscaAvellanadosINS1(cap1.Clone()));
                    ThreadOp[4] = new Thread(() => analizaTaladros_INS1(ref tal, filasCap1));

                    // iniciamos las tareas
                    for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Start();
                    // Esperamos a que las tareas se ejecuten
                    for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Join();


                    // Comparamos avellanados con objetivos
                    if (tal.result == resultTal.OK && NumAvellanados != Agujeros1_NumAvellanadosObjetivo) tal.result = resultTal.Avellanado_NOK;

                    // Analizamos resulatdos diametros
                    resultadoDiam ResultDiamExt = analizaDiam(DiametroExterior, patron_RefDiamExt, patron_TolerDiamExt, patron_ExcentDiamExt);
                    resultadoDiam ResultDiamInt = analizaDiam(DiametroInterior, patron_RefDiamInt, patron_TolerDiamInt, patron_ExcentDiamInt);


                    // Comprobamos los resultPoros y definimos el resultado del disco
                    //
                    // diametros
                    if (ResultDiamExt != resultadoDiam.OK) resultDisco = resultadoDisco.NOK;
                    if (ResultDiamInt != resultadoDiam.OK) resultDisco = resultadoDisco.NOK;
                    // taladros
                    if (tal.result != resultTal.OK) resultDisco = resultadoDisco.NOK;
                    // cantos
                    if (resultCantos[0] != resultadoCantos.OK) resultDisco = resultadoDisco.NOK;
                    if (resultCantos[1] != resultadoCantos.OK) resultDisco = resultadoDisco.NOK;
                    //poros
                    for (int i = 0; i < resultPoros.Length; i++)
                    {
                        for (int j = 0; resultPoros[i] != null && j < resultPoros[i].Length; j++)
                        {
                            if (resultPoros[i][j] != resultadoPoros.OK)
                            {
                                resultDisco = resultadoDisco.NOK;
                                break;
                            }
                        }
                    }

                    if (EliminarResultadosAntesDeExportar) result.Clear();
                    ActualizaResultados_INS1(ID, resultDisco, ResultDiamInt, DiametroInterior, ResultDiamExt, DiametroExterior,
                        tal, NumAvellanados, resultCantos, grosoresCantos, resultPoros, defDetectados);
                    if (ExportarDatosCSV) ExportaDatosDiscos(ID);

                    Console.WriteLine("INS1 - Tras tercera zona");

                    if (MostrarMensaje)
                    {
                        // Dibujamos defTemp en capturas
                        DibujaDefectos(cap1.Clone(), defDetectados[0], "defectosCap1", ID);
                        DibujaDefectos(cap2.Clone(), defDetectados[1], "defectosCap2", ID);
                        DibujaDefectos(cap3.Clone(), defDetectados[2], "defectosCap3", ID);

                        // Aislamos los defTemp en img independientes
                        SacaImgDefectos(cap1.Clone(), defDetectados[0], "defectosCap1", ID);
                        SacaImgDefectos(cap2.Clone(), defDetectados[1], "defectosCap2", ID);
                        SacaImgDefectos(cap3.Clone(), defDetectados[2], "defectosCap3", ID);

                        // Generamos texto para visualizar resultPoros
                        string textoInfo = "resultado taladros: " + tal.result + "\n" +
                            "Avellanados detectados = " + NumAvellanados + "\n" +
                            "Taladros detectados = " + tal.numTaladros + "\n";

                        // Concatenamos la información de taladros detectados
                        if (tal.numTaladros > 0)
                            textoInfo += "Nº\tCircul.\tPos(X)\tDiam.\n";
                        for (int i = 0; i < tal.numTaladros; i++)
                        {
                            textoInfo += i + 1 + "\t" +
                                tal.circul[i].ToString("N3") + "\t" +
                                tal.posX[i].ToString("N0") + "\t" +
                                tal.diam[i].ToString("N2") + "\n";
                        }

                        // Concatenamos la información de diametros
                        textoInfo += "resultado Diametro Interior: " + ResultDiamInt + "\n" +
                            "medida: " + DiametroInterior[0].ToString("N1") + "\n" +
                            "excent.: " + DiametroInterior[1].ToString("N1") + "\n" +
                            "resultado Diametro Exterior: " + ResultDiamExt + "\n" +
                            "medida: " + DiametroExterior[0].ToString("N1") + "\n" +
                            "excent.: " + DiametroExterior[1].ToString("N1") + "\n" +
                            "Equilibrado detectado = ";

                        if (Equilibrados.Length > 0) textoInfo += "SI\n";
                        else textoInfo += "NO\n";


                        // Concatenamos la información de medidas Cantos
                        textoInfo += "Resultado grosor canto inferior: " + resultCantos[0] + "\n" +
                            "min: " + grosoresCantos[0, 0].ToString("N2") +
                            ", max: " + grosoresCantos[0, 1].ToString("N2") + "\n" +
                            "Resultado grosor canto superior: " + resultCantos[1] + "\n" +
                            "min: " + grosoresCantos[1, 0].ToString("N2") +
                            ", max: " + grosoresCantos[1, 1].ToString("N2") + "\n";


                        // Concatenamos informacion de defTemp falta material
                        for (int i = 0; i < resultPoros.Length; i++)
                        {
                            textoInfo += "Res. def. cap" + (i + 1) + ": ";
                            for (int j = 0; resultPoros[i] != null && j < resultPoros[i].Length; j++)
                                textoInfo += resultPoros[i][j].ToString() + ", ";
                            textoInfo += "\n";
                            textoInfo += "Num. def. cap" + (i + 1) + ": ";
                            for (int j = 0; defDetectados[i] != null && j < defDetectados[i].Length; j++)
                                textoInfo += defDetectados[i][j].Length + ", ";
                            textoInfo += "\n";
                        }

                        // Mostramos los resultPoros obtenidos
                        MessageBox.Show(textoInfo,
                            "Medidas realizadas INS1",
                            MessageBoxButtons.OK, MessageBoxIcon.Information);

                        CvInvoke.WaitKey();
                    }

                    Console.WriteLine("INS1 - Fin");

                    // Forzamos la recolección de memoria no utilizada
                    GC.Collect();
                }
                catch (Exception e)
                {
                    aux.AnadirAlarma("Excepción procesando en offline en Estación 1: " + e.Message);
                }
            });

            hiloINS1.Start();

            return hiloINS1;
        }

        /// <summary>
        /// Función que recibe las capturas 4 y 5 y las reenvia a los analisis correspondientes
        /// </summary>
        public static Thread Procesar_INS2(Mat cap4_orig, Mat cap5_orig, int ID, bool MuestraMensaje,
            bool EliminarResultadosAntesDeExportar, bool ExportarDatosCSV)
        {
            // comprobamos las capturas
            if (cap4_orig == null || cap4_orig.IsEmpty) throw new Exception("Captura 4 vacia");
            if (cap5_orig == null || cap5_orig.IsEmpty) throw new Exception("Captura 5 vacia");

            // variables de capturas
            Mat cap4 = cap4_orig.Clone();
            Mat cap5 = cap5_orig.Clone();


            Thread hiloINS2 = new Thread(() =>
            {
                try
                {
                    Console.WriteLine("INS2 - Inicio");

                    // Forzamos la recolección de memoria no utilizada
                    GC.Collect();

                    // Variables del proceso
                    analisisTaladros tal = new analisisTaladros();
                    analisisDefectos[][][] defDetectados = new analisisDefectos[2][][];
                    resultadoPoros[][] resultPoros = new resultadoPoros[2][];
                    resultadoDisco resultDisco = resultadoDisco.OK;


                    // Guardamos las matrices
                    Mat cap4Clone = cap4.Clone();
                    Mat cap5Clone = cap5.Clone();


                    // Variables para hilos
                    int NumOp = 2;
                    Thread[] ThreadOp = new Thread[NumOp];

                    // Analiza los taladros del gorro
                    tal = MideTaladrosINS2(cap4.Clone());


                    // desplazamos capturas contador alinear con patrón
                    int indexZero = 0;
                    int dplz = calcDplzTaladrosINS2(tal, ref indexZero);

                    NumOp = 3;
                    ThreadOp = new Thread[NumOp];
                    int filasCap4 = cap4.Rows;
                    int filasCap5 = cap5.Rows;

                    ThreadOp[0] = new Thread(() => dplzTaladrosY(ref tal, dplz, filasCap4, indexZero));
                    ThreadOp[1] = new Thread(() => dplzCapturaY(ref cap4, dplz));
                    ThreadOp[2] = new Thread(() => dplzCapturaY(ref cap5, dplz * filasCap5 / filasCap4));
                    for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Start();
                    for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Join();

                    // Forzamos la recolección de memoria no utilizada
                    GC.Collect();

                    // Busca poros en capturas
                    NumOp = 3;
                    ThreadOp = new Thread[NumOp];

                    ThreadOp[0] = new Thread(() => PorosCaptura4(cap4.Clone(), 0, tal, ref resultPoros[0], ref defDetectados[0]));
                    ThreadOp[1] = new Thread(() => PorosCaptura5(cap5.Clone(), 0, ref resultPoros[1], ref defDetectados[1]));
                    ThreadOp[2] = new Thread(() => analizaTaladros_INS2(ref tal, filasCap4));

                    for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Start();
                    for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Join();

                    // Forzamos la recolección de memoria no utilizada
                    GC.Collect();

                    // Comprobamos los resultPoros y definimos el resultado del disco
                    //
                    // taladros
                    if (tal.result != resultTal.OK) resultDisco = resultadoDisco.NOK;
                    //poros
                    for (int i = 0; i < resultPoros.Length; i++)
                    {
                        for (int j = 0; resultPoros[i] != null && j < resultPoros[i].Length; j++)
                        {
                            if (resultPoros[i][j] != resultadoPoros.OK)
                            {
                                resultDisco = resultadoDisco.NOK;
                                break;
                            }
                        }
                    }

                    if (EliminarResultadosAntesDeExportar) result.Clear();
                    ActualizaResultados_INS2(ID, resultDisco, tal, resultPoros, defDetectados);
                    if (ExportarDatosCSV) ExportaDatosDiscos(ID);

                    if (MuestraMensaje)
                    {
                        // Dibujamos los defTemp en las caps
                        DibujaDefectos(cap4.Clone(), defDetectados[0], "defectosCap4", ID);
                        DibujaDefectos(cap5.Clone(), defDetectados[1], "defectosCap5", ID);

                        // Aislamos los defTemp en img independientes
                        SacaImgDefectos(cap4.Clone(), defDetectados[0], "defectosCap4", ID);
                        SacaImgDefectos(cap5.Clone(), defDetectados[1], "defectosCap5", ID);


                        // Generamos texto para visualizar resultPoros
                        string textoInfo = "resultado taladros: " + tal.result + "\n" +
                            "Taladros detectados = " + tal.numTaladros + "\n";

                        // Concatenamos la información de taladros detectados
                        if (tal.numTaladros > 0)
                            textoInfo += "Nº\tCircul.\tPos(X)\tDiam.\n";
                        for (int i = 0; i < tal.numTaladros; i++)
                        {
                            textoInfo += i + 1 + "\t" +
                                tal.circul[i].ToString("N3") + "\t" +
                                tal.posX[i].ToString("N0") + "\t" +
                                tal.diam[i].ToString("N2") + "\n";
                        }

                        // Concatenamos informacion de defTemp falta material
                        for (int i = 0; i < resultPoros.Length; i++)
                        {
                            textoInfo += "Res. def. cap" + (i + 4).ToString() + ": ";
                            for (int j = 0; resultPoros[i] != null && j < resultPoros[i].Length; j++)
                                textoInfo += resultPoros[i][j].ToString() + ", ";
                            textoInfo += "\n";
                            textoInfo += "Num. def. cap" + (i + 4).ToString() + ": ";
                            for (int j = 0; defDetectados[i] != null && j < defDetectados[i].Length; j++)
                                textoInfo += defDetectados[i][j].Length + ", ";
                            textoInfo += "\n";
                        }

                        // Mostramos los resultPoros obtenidos
                        MessageBox.Show(textoInfo,
                            "Medidas realizadas INS2",
                            MessageBoxButtons.OK, MessageBoxIcon.Information);
                    }

                    Console.WriteLine("INS2 - Fin");

                    //CvInvoke.WaitKey();

                    // Forzamos la recolección de memoria no utilizada
                    GC.Collect();
                }
                catch (Exception e)
                {
                    aux.AnadirAlarma("Excepción procesando en offline en Estación 2: " + e.Message);
                }

            });

            hiloINS2.Start();

            return hiloINS2;
        }


        public static byte Procesar_INS1_auto(Mat cap1, Mat cap2, Mat cap3, int ID)
        {
            // comprobamos las capturas
            if (cap1 == null || cap1.IsEmpty) throw new Exception("Captura 1 vacia");
            if (cap2 == null || cap2.IsEmpty) throw new Exception("Captura 2 vacia");
            if (cap3 == null || cap3.IsEmpty) throw new Exception("Captura 3 vacia");

            try
            {

                // Forzamos la recolección de memoria no utilizada
                GC.Collect();

                // Variables del proceso
                double[] DiametroInterior = new double[2];
                double[] DiametroExterior = new double[2];
                Rectangle[] Equilibrados = new Rectangle[0];
                Mat mascZonasPlanasP2 = new Mat();
                analisisTaladros tal = new analisisTaladros();
                analisisDefectos[][][] defDetectados = new analisisDefectos[3][][];
                resultadoPoros[][] resultPoros = new resultadoPoros[3][];
                int NumAvellanados = 0;
                float[,] grosoresCantos = new float[2, 2]; // [banda(0=izq/inf, 1=dch/sup), max/min(0=min, 1=max)]
                resultadoCantos[] resultCantos = new resultadoCantos[2]; // [banda(0=izq/inf, 1=dch/sup)]
                resultadoDisco resultDisco = resultadoDisco.OK;


                // Guardamos las matrices
                Mat cap1Clone = cap1.Clone();
                Mat cap2Clone = cap2.Clone();
                Mat cap3Clone = cap3.Clone();
                new Thread(() => {

                    // Guardamos las matrices
                    GuardarMatPos(CalculaMatrizPosiciones(cap1Clone, 1), DirectorioGuardado, ID, 1);
                    cap1Clone.Dispose();
                    GuardarMatPos(CalculaMatrizPosiciones(cap2Clone, 2), DirectorioGuardado, ID, 2);
                    cap2Clone.Dispose();
                    GuardarMatPos(CalculaMatrizPosiciones(cap3Clone, 3), DirectorioGuardado, ID, 3);
                    cap3Clone.Dispose();

                    // Marca de sincronismo
                    MarcaFinAnalisisINS1.WaitOne();

                    // Eliminamos si es necesario
                    if ((ModoGuardadoMatrices == 1 && resultDisco == resultadoDisco.NOK) || // Sólo discos OK y disco NOK
                        (ModoGuardadoMatrices == 2 && resultDisco == resultadoDisco.OK)) // Sólo discos NOK y disco OK
                    {
                        if (File.Exists(DirectorioGuardado + "\\" + ID.ToString() + "\\1.xml"))
                            File.Delete(DirectorioGuardado + "\\" + ID.ToString() + "\\1.xml");
                        if (File.Exists(DirectorioGuardado + "\\" + ID.ToString() + "\\2.xml"))
                            File.Delete(DirectorioGuardado + "\\" + ID.ToString() + "\\2.xml");
                        if (File.Exists(DirectorioGuardado + "\\" + ID.ToString() + "\\3.xml"))
                            File.Delete(DirectorioGuardado + "\\" + ID.ToString() + "\\3.xml");

                    }
                }
                ).Start();


                // Variables para hilos
                int NumOp = 4;
                Thread[] ThreadOp = new Thread[NumOp];


                // Establecemos la función que ejecutará cada hilo
                ThreadOp[0] = new Thread(() => DiametroInterior = MideDiametroInterior(cap1.Clone()));
                ThreadOp[1] = new Thread(() => DiametroExterior = MideDiametroExterior(cap2.Clone(), ref Equilibrados, ref mascZonasPlanasP2));
                ThreadOp[2] = new Thread(() => tal              = MideTaladrosINS1(cap1.Clone()));
                ThreadOp[3] = new Thread(() => resultCantos     = CompruebaCantos(cap2.Clone(), out grosoresCantos, ID));

                // iniciamos las tareas
                for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Start();
                // Esperamos a que las tareas se ejecuten
                for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Join();


                // Forzamos la recolección de memoria no utilizada
                GC.Collect();

                // Sacamos desplazmaiento para alinear con patrón
                int indexZero = 0;
                int dplz = calcDplzTaladrosINS1(tal, ref indexZero);

                NumOp = 6;
                ThreadOp = new Thread[NumOp];
                int filasCap1 = cap1.Rows;
                int filasCap2 = cap2.Rows;
                int filasCap3 = cap3.Rows;

                ThreadOp[0] = new Thread(() => dplzTaladrosY(ref tal, dplz, filasCap1, indexZero));
                ThreadOp[1] = new Thread(() => dplzCapturaY(ref cap1, dplz));
                ThreadOp[2] = new Thread(() => dplzCapturaY(ref cap2, dplz * filasCap2 / filasCap1 + filasCap2 / 4));
                ThreadOp[3] = new Thread(() => dplzCapturaY(ref mascZonasPlanasP2, dplz * filasCap2 / filasCap1 + filasCap2 / 4));
                ThreadOp[4] = new Thread(() => dplzCapturaY(ref cap3, dplz * filasCap3 / filasCap1 + filasCap3 / 4));
                ThreadOp[5] = new Thread(() => dplzEquilY(ref Equilibrados, dplz * filasCap2 / filasCap1 + filasCap2 / 4, filasCap2));

                

                // iniciamos las tareas
                for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Start();
                // Esperamos a que las tareas se ejecuten
                for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Join();



                // Forzamos la recolección de memoria no utilizada
                GC.Collect();

                // Busca poros en capturas
                tal.resultado = ResTal.SinResultado; //Inicializamos la variable de resultado antes del analisis

                NumOp = 5;
                ThreadOp = new Thread[NumOp];

                ThreadOp[0] = new Thread(() => PorosCaptura1(cap1, ID, tal, ref resultPoros[0], ref defDetectados[0]));
                ThreadOp[1] = new Thread(() => PorosCaptura2(cap2, ID, mascZonasPlanasP2, Equilibrados, ref resultPoros[1], ref defDetectados[1]));
                ThreadOp[2] = new Thread(() => PorosCaptura3(cap3, ID, ref resultPoros[2], ref defDetectados[2]));
                ThreadOp[3] = new Thread(() => NumAvellanados = BuscaAvellanadosINS1(cap1.Clone()));
                ThreadOp[4] = new Thread(() => analizaTaladros_INS1(ref tal, filasCap1));

                // iniciamos las tareas
                for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Start();
                // Esperamos a que las tareas se ejecuten
                for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Join();


                // Comparamos avellanados con objetivos
                if (!aux.Ensayos[25]) tal.resultado |= ResTal.Av_SinResultado; //Si no se realiza el analisis
                else if (NumAvellanados != Agujeros1_NumAvellanadosObjetivo)   //Si se realiza el analis y no coincide con el numero objetivo
                {
                    tal.result = resultTal.Avellanado_NOK;
                    tal.resultado |= ResTal.Avellanado_NOK;
                    tal.resultado &= ResTal.OK; // Quitamos el bit de taladros OK

                    resultDisco = resultadoDisco.NOK;
                }

                // Analizamos resulatdos diametros
                resultadoDiam ResultDiamExt = analizaDiam(DiametroExterior, patron_RefDiamExt, patron_TolerDiamExt, patron_ExcentDiamExt);
                resultadoDiam ResultDiamInt = analizaDiam(DiametroInterior, patron_RefDiamInt, patron_TolerDiamInt, patron_ExcentDiamInt);

                // Comprobamos los resultPoros y definimos el resultado del disco
                //
                // diametros
                if (aux.Ensayos[1] && ResultDiamExt != resultadoDiam.OK) resultDisco = resultadoDisco.NOK;
                if (aux.Ensayos[0] && ResultDiamInt != resultadoDiam.OK) resultDisco = resultadoDisco.NOK;
                // taladros
                if (aux.Ensayos[2] && tal.result != resultTal.OK) resultDisco = resultadoDisco.NOK;
                // cantos
                if (aux.Ensayos[4] && resultCantos[0] != resultadoCantos.OK) resultDisco = resultadoDisco.NOK;
                if (aux.Ensayos[4] && resultCantos[1] != resultadoCantos.OK) resultDisco = resultadoDisco.NOK;
                //poros
                for (int i = 0; i < resultPoros.Length; i++)
                {
                    for (int j = 0; resultPoros[i] != null && j < resultPoros[i].Length; j++)
                    {
                        if (resultPoros[i][j] != resultadoPoros.OK)
                        {
                            // Si está descativada esa ROI, hacemos un break 
                            switch ((i+1)*10 + (j+1))
                            {
                                case 11: if (aux.Ensayos[5]) resultDisco = resultadoDisco.NOK; break;
                                case 12: if (aux.Ensayos[6]) resultDisco = resultadoDisco.NOK; break;
                                case 13: if (aux.Ensayos[7]) resultDisco = resultadoDisco.NOK; break;
                                case 14: if (aux.Ensayos[8]) resultDisco = resultadoDisco.NOK; break;
                                case 15: if (aux.Ensayos[9]) resultDisco = resultadoDisco.NOK; break;
                                case 21: if (aux.Ensayos[10]) resultDisco = resultadoDisco.NOK; break;
                                case 22: if (aux.Ensayos[11]) resultDisco = resultadoDisco.NOK; break;
                                case 31: if (aux.Ensayos[12]) resultDisco = resultadoDisco.NOK; break;
                                case 32: if (aux.Ensayos[13]) resultDisco = resultadoDisco.NOK; break;
                                case 33: if (aux.Ensayos[14]) resultDisco = resultadoDisco.NOK; break;
                                default:
                                    break;
                            }
                        }
                    }
                }

                // Permitimos evaluar la eliminación de las matrices
                MarcaFinAnalisisINS1.Set();

                ActualizaResultados_INS1(ID, resultDisco, ResultDiamInt, DiametroInterior, ResultDiamExt, DiametroExterior,
                    tal, NumAvellanados, resultCantos, grosoresCantos, resultPoros, defDetectados);


                // Forzamos la recolección de memoria no utilizada
                GC.Collect();

                return (byte)resultDisco;
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción procesando en Estación 1: " + e.Message);

                return 2;
            }
        }
        public static byte Procesar_INS2_auto(Mat cap4, Mat cap5, int ID)
        {
            // comprobamos las capturas
            if (cap4 == null || cap4.IsEmpty) throw new Exception("Captura 4 vacia");
            if (cap5 == null || cap5.IsEmpty) throw new Exception("Captura 5 vacia");

            try
            {

                // Forzamos la recolección de memoria no utilizada
                GC.Collect();

                // Variables del proceso
                analisisTaladros tal = new analisisTaladros();
                analisisDefectos[][][] defectos = new analisisDefectos[2][][];
                resultadoPoros[][] resultados = new resultadoPoros[2][];
                resultadoDisco resultDisco = resultadoDisco.OK;


                // Guardamos las matrices
                Mat cap4Clone = cap4.Clone();
                Mat cap5Clone = cap5.Clone();
                new Thread(() => {

                    // Guardamos las matrices
                    GuardarMatPos(CalculaMatrizPosiciones(cap4Clone, 4), DirectorioGuardado, ID, 4);
                    cap4Clone.Dispose();
                    GuardarMatPos(CalculaMatrizPosiciones(cap5Clone, 5), DirectorioGuardado, ID, 5);
                    cap5Clone.Dispose();

                    // Marca de sincronismo
                    MarcaFinAnalisisINS2.WaitOne();

                    // Eliminamos matrices si es necesario
                    if ((ModoGuardadoMatrices == 1 && resultDisco == resultadoDisco.NOK) || // Sólo discos OK y disco NOK
                        (ModoGuardadoMatrices == 2 && resultDisco == resultadoDisco.OK)) // Sólo discos NOK y disco OK
                    {
                        if (File.Exists(DirectorioGuardado + "\\" + ID.ToString() + "\\4.xml"))
                            File.Delete(DirectorioGuardado + "\\" + ID.ToString() + "\\4.xml");
                        if (File.Exists(DirectorioGuardado + "\\" + ID.ToString() + "\\5.xml"))
                            File.Delete(DirectorioGuardado + "\\" + ID.ToString() + "\\5.xml");
                    }
                }).Start();


                // Variables para hilos
                int NumOp = 2;
                Thread[] ThreadOp = new Thread[NumOp];

                // Analiza los taladros del gorro
                tal = MideTaladrosINS2(cap4.Clone());


                // desplazamos capturas contador alinear con patrón
                int indexZero = 0;
                int dplz = calcDplzTaladrosINS2(tal, ref indexZero);

                NumOp = 4;
                ThreadOp = new Thread[NumOp];
                int filasCap4 = cap4.Rows;
                int filasCap5 = cap5.Rows;

                ThreadOp[0] = new Thread(() => dplzTaladrosY(ref tal, dplz, filasCap4, indexZero));
                ThreadOp[1] = new Thread(() => dplzCapturaY(ref cap4, dplz));
                ThreadOp[2] = new Thread(() => dplzCapturaY(ref cap5, dplz * filasCap5 / filasCap4));
                if (aux.Ensayos[3])  ThreadOp[3] = new Thread(() => analizaTaladros_INS2(ref tal, filasCap4));
                
                for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Start();
                for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Join();

                // Forzamos la recolección de memoria no utilizada
                GC.Collect();

                // Busca poros en capturas
                NumOp = 2;
                ThreadOp = new Thread[NumOp];

                if (aux.Ensayos[15] || aux.Ensayos[16] || aux.Ensayos[17] ||
                    aux.Ensayos[18] || aux.Ensayos[19] || aux.Ensayos[20] || aux.Ensayos[24])
                    ThreadOp[0] = new Thread(() => PorosCaptura4(cap4, ID, tal, ref resultados[0], ref defectos[0]));
                if (aux.Ensayos[21] || aux.Ensayos[22] || aux.Ensayos[23]) 
                    ThreadOp[1] = new Thread(() => PorosCaptura5(cap5, ID, ref resultados[1], ref defectos[1]));


                for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Start();
                for (int i = 0; i < NumOp; i++) ThreadOp[i]?.Join();

                // Forzamos la recolección de memoria no utilizada
                GC.Collect();

                // Comprobamos los resultPoros y definimos el resultado del disco
                // taladros
                if (aux.Ensayos[3] && tal.result != resultTal.OK) resultDisco = resultadoDisco.NOK;
                // poros
                for (int i = 0; i < resultados.Length; i++)
                {
                    for (int j = 0; resultados[i] != null && j < resultados[i].Length; j++)
                    {
                        if (resultados[i][j] != resultadoPoros.OK)
                        {
                            switch ((i + 4) * 10 + (j + 1))
                            {
                                case 41: if (aux.Ensayos[15]) resultDisco = resultadoDisco.NOK; break;
                                case 42: if (aux.Ensayos[16]) resultDisco = resultadoDisco.NOK; break;
                                case 43: if (aux.Ensayos[17]) resultDisco = resultadoDisco.NOK; break;
                                case 44: if (aux.Ensayos[18]) resultDisco = resultadoDisco.NOK; break;
                                case 45: if (aux.Ensayos[19]) resultDisco = resultadoDisco.NOK; break;
                                case 46: if (aux.Ensayos[20]) resultDisco = resultadoDisco.NOK; break;
                                case 47: if (aux.Ensayos[21]) resultDisco = resultadoDisco.NOK; break;
                                case 51: if (aux.Ensayos[22]) resultDisco = resultadoDisco.NOK; break;
                                case 52: if (aux.Ensayos[23]) resultDisco = resultadoDisco.NOK; break;
                                case 53: if (aux.Ensayos[24]) resultDisco = resultadoDisco.NOK; break;
                                default:
                                    break;
                            }
                        }
                    }
                }

                MarcaFinAnalisisINS2.Set();

                ActualizaResultados_INS2(ID, resultDisco, tal, resultados, defectos);


                // Forzamos la recolección de memoria no utilizada
                GC.Collect();

                return (byte)resultDisco;
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción procesando en Estación 2: " + e.Message);

                return 2;
            }
        }


        public static void ActualizaResultados_INS1(int ID, resultadoDisco DiscoRes, resultadoDiam DiamIntRes, double[] DiamIntData,
            resultadoDiam DiamExtRes, double[] DiamExtData, analisisTaladros talRes, int NumAvellanados, resultadoCantos[] CantRes, float[,] CantData,
            resultadoPoros[][] defRes, analisisDefectos[][][] def)
        {
            // buscamos si ya hay resultPoros
            int idx = result.Select(x => x.ID).ToList().IndexOf(ID);

            // Sacamos los resultPoros del analisis de poros
            resultadoPoros defResTemp = resultadoPoros.OK;
            for (int i = 0; defResTemp == resultadoPoros.OK && i < defRes.Length; i++)
                for (int j = 0; defResTemp == resultadoPoros.OK && defRes[i] != null && j < defRes[i].Length; j++)
                    if (defRes[i][j] != resultadoPoros.OK)
                        defResTemp = resultadoPoros.NOK;

            defecto[] defTemp = new defecto[0];
            for (int p = 0; p < def.Length; p++)
            {
                for (int r = 0; def[p] != null && r < def[p].Length; r++)
                {
                    for (int i = 0; def[p][r] != null && i < def[p][r].Length; i++)
                    {
                        defTemp = defTemp.Append(new defecto
                        {
                            Perfilometro = p + 1,
                            ROI = r + 1,
                            diam = (float)def[p][r][i].diammm,
                            prof = (float)def[p][r][i].prof,
                            Valido = def[p][r][i].defValido,
                        }).ToArray();
                    }
                }
            }


            semafResultados.Wait(2000);
            // modificamos resultPoros
            if (idx >= 0)
            {
                result[idx].fecha = DateTime.Now;
                if (result[idx].DiscoRes != resultadoDisco.OK || DiscoRes != resultadoDisco.OK) 
                    result[idx].DiscoRes = resultadoDisco.NOK;
                result[idx].DiamIntRes = DiamIntRes;
                result[idx].DiamIntData = new float[] { (float)DiamIntData[0], (float)DiamIntData[1] };
                result[idx].DiamExtRes = DiamExtRes;
                result[idx].DiamExtData = new float[] { (float)DiamExtData[0], (float)DiamExtData[1] };
                result[idx].TalSup = talRes;
                result[idx].NumAvellanados = NumAvellanados;
                result[idx].CantInfRes = CantRes[0];
                result[idx].CantSupRes = CantRes[1];
                result[idx].CantData = CantData;
                for (int i = 0; result[idx].PorosRes == resultadoPoros.OK && i < defRes.Length; i++)
                    for (int j = 0; result[idx].PorosRes == resultadoPoros.OK && defRes[i] != null && j < defRes[i].Length; j++)
                        if (defRes[i][j] != resultadoPoros.OK)
                            result[idx].PorosRes = resultadoPoros.NOK;


                for (int p = 0; p < def.Length; p++)
                {
                    for (int r = 0; def[p] != null && r < def[p].Length; r++)
                    {
                        for (int i = 0; def[p][r] != null && i < def[p][r].Length; i++)
                        {
                            result[idx].defectos = result[idx].defectos.Append(new defecto
                            {
                                Perfilometro = p + 1,
                                ROI = r + 1,
                                diam = (float)def[p][r][i].diammm,
                                prof = (float)def[p][r][i].prof,
                                Valido = def[p][r][i].defValido,
                            }).ToArray();
                        }
                    }
                }

#if !OFFLINE
                // Exportamos a CSV los datos del disco
                ExportaDatosDiscos(ID);
#endif

            }
            // creamos nuevo resultado
            else
            {
                result.Add(new Resultados
                {
                    ID = ID,
                    fecha = DateTime.Now,
                    DiscoRes = DiscoRes,
                    DiamIntRes = DiamIntRes,
                    DiamIntData = new float[] { (float)DiamIntData[0], (float)DiamIntData[1] },
                    DiamExtRes = DiamExtRes,
                    DiamExtData = new float[] { (float)DiamExtData[0], (float)DiamExtData[1] },
                    TalSup = talRes,
                    NumAvellanados = NumAvellanados,
                    CantInfRes = CantRes[0],
                    CantSupRes = CantRes[1],
                    CantData = CantData,
                    PorosRes = defResTemp,
                    defectos = defTemp
                });

#if !OFFLINE
                // Si está anulada la otra estación, exportamos datos a CSV
                if (Estados.BypassEstacion2) ExportaDatosDiscos(ID);
#endif

            }
            semafResultados.Release();
            

            // Comprobamos si existe en la BBDD
            FormMenuPrincipal f = Application.OpenForms["FormMenuPrincipal"] as FormMenuPrincipal;
            if (f.db.cox.State == ConnectionState.Open)
            {
                try
                {
                    SqlCommand cmd = new SqlCommand("SELECT Resultado, Poros_resultado, Poros FROM AnalisisActual WHERE Id = " + ID.ToString(), f.db.cox);
                    SqlDataReader reader = cmd.ExecuteReader();
                    // Si existe
                    if (reader.Read())
                    {
                        cmd = new SqlCommand("UPDATE AnalisisActual SET Fecha = @1, Resultado = @2, " +
                            "DiamInt_resultado = @3, DiamInt_medida = @4, DiamInt_excentricidad = @5, " +
                            "DiamExt_resultado = @6, DiamExt_medida = @7, DiamExt_excentricidad = @8, " +
                            "TalSup_resultado = @9, TalSup_numTaladros = @10, TalSup_numAvellanados = @11, " +
                            "TalSup_circularidad = @12, TalSup_diametro = @13, TalSup_posX = @14, " +
                            "TalSup_posY = @15, CantoInf_resultado = @16, CantoInf_min = @17, " +
                            "CantoInf_max = @18, CantoSup_resultado = @19, CantoSup_min = @20, " +
                            "CantoSup_max = @21, Poros_resultado = @22, Poros = @23 " +
                            "WHERE Id = " + ID.ToString(), f.db.cox);

                        cmd.Parameters.AddWithValue("@1", DateTime.Now);
                        if ((string)reader["Resultado"] != "OK" || DiscoRes != resultadoDisco.OK)
                            cmd.Parameters.AddWithValue("@2", resultadoDisco.NOK.ToString());
                        else
                            cmd.Parameters.AddWithValue("@2", resultadoDisco.OK.ToString());
                        cmd.Parameters.AddWithValue("@3", DiamIntRes.ToString());
                        cmd.Parameters.AddWithValue("@4", DiamIntData[0]);
                        cmd.Parameters.AddWithValue("@5", DiamIntData[1]);
                        cmd.Parameters.AddWithValue("@6", DiamExtRes.ToString());
                        cmd.Parameters.AddWithValue("@7", DiamExtData[0]);
                        cmd.Parameters.AddWithValue("@8", DiamExtData[1]);
                        cmd.Parameters.AddWithValue("@9", talRes.result.ToString());
                        cmd.Parameters.AddWithValue("@10", talRes.numTaladros);
                        cmd.Parameters.AddWithValue("@11", NumAvellanados);
                        cmd.Parameters.AddWithValue("@12", f.db.SerializarDatos(talRes.circul));
                        cmd.Parameters.AddWithValue("@13", f.db.SerializarDatos(talRes.diam));
                        cmd.Parameters.AddWithValue("@14", f.db.SerializarDatos(talRes.posX));
                        cmd.Parameters.AddWithValue("@15", f.db.SerializarDatos(talRes.posY));
                        cmd.Parameters.AddWithValue("@16", CantRes[0].ToString());
                        cmd.Parameters.AddWithValue("@17", CantData[0, 0]);
                        cmd.Parameters.AddWithValue("@18", CantData[0, 1]);
                        cmd.Parameters.AddWithValue("@19", CantRes[1].ToString());
                        cmd.Parameters.AddWithValue("@20", CantData[1, 0]);
                        cmd.Parameters.AddWithValue("@21", CantData[1, 1]);
                        if ((string)reader["Poros_resultado"] != "OK" || defResTemp != resultadoPoros.OK)
                            cmd.Parameters.AddWithValue("@22", resultadoPoros.NOK.ToString());
                        else
                            cmd.Parameters.AddWithValue("@22", resultadoPoros.OK.ToString());
                        defecto[] defActuales = f.db.DeserializarDefectos((string)reader["Poros"]);
                        foreach (defecto defTempAnterior in defTemp)
                            defActuales = defActuales.Append(defTempAnterior).ToArray();
                        cmd.Parameters.AddWithValue("@23", f.db.SerializarDefectos(defActuales));

                        cmd.ExecuteNonQuery();
                    }
                    // Si no existe
                    else
                    {
                        cmd = new SqlCommand("INSERT INTO AnalisisActual (Id, Fecha, Resultado, " +
                            "DiamInt_resultado, DiamInt_medida, DiamInt_excentricidad, DiamExt_resultado, DiamExt_medida, " +
                            "DiamExt_excentricidad, TalSup_resultado, TalSup_numTaladros, TalSup_numAvellanados, " +
                            "TalSup_circularidad, TalSup_diametro, TalSup_posX, TalSup_posY, CantoInf_resultado, CantoInf_min, " +
                            "CantoInf_max, CantoSup_resultado, CantoSup_min, CantoSup_max, Poros_resultado, Poros, " +
                            "RutaCarpetaDatos) VALUES (@1, @2, @3, @4, @5, @6, @7, @8, @9, @10, @11, @12, @13, @14, @15, @16, " +
                            "@17, @18, @19, @20, @21, @22, @23, @24, @25)", f.db.cox);

                        cmd.Parameters.AddWithValue("@1", ID);
                        cmd.Parameters.AddWithValue("@2", DateTime.Now);
                        cmd.Parameters.AddWithValue("@3", DiscoRes.ToString());
                        cmd.Parameters.AddWithValue("@4", DiamIntRes.ToString());
                        cmd.Parameters.AddWithValue("@5", DiamIntData[0]);
                        cmd.Parameters.AddWithValue("@6", DiamIntData[1]);
                        cmd.Parameters.AddWithValue("@7", DiamExtRes.ToString());
                        cmd.Parameters.AddWithValue("@8", DiamExtData[0]);
                        cmd.Parameters.AddWithValue("@9", DiamExtData[1]);
                        cmd.Parameters.AddWithValue("@10", talRes.result.ToString());
                        cmd.Parameters.AddWithValue("@11", talRes.numTaladros);
                        cmd.Parameters.AddWithValue("@12", NumAvellanados);
                        cmd.Parameters.AddWithValue("@13", f.db.SerializarDatos(talRes.circul));
                        cmd.Parameters.AddWithValue("@14", f.db.SerializarDatos(talRes.diam));
                        cmd.Parameters.AddWithValue("@15", f.db.SerializarDatos(talRes.posX));
                        cmd.Parameters.AddWithValue("@16", f.db.SerializarDatos(talRes.posY));
                        cmd.Parameters.AddWithValue("@17", CantRes[0].ToString());
                        cmd.Parameters.AddWithValue("@18", CantData[0, 0]);
                        cmd.Parameters.AddWithValue("@19", CantData[0, 1]);
                        cmd.Parameters.AddWithValue("@20", CantRes[1].ToString());
                        cmd.Parameters.AddWithValue("@21", CantData[1, 0]);
                        cmd.Parameters.AddWithValue("@22", CantData[1, 1]);
                        cmd.Parameters.AddWithValue("@23", defResTemp.ToString());
                        cmd.Parameters.AddWithValue("@24", f.db.SerializarDefectos(defTemp));
                        cmd.Parameters.AddWithValue("@25", DirectorioGuardado + "\\" + ID.ToString());

                        cmd.ExecuteNonQuery();
                    }

                }
                catch (SqlException ex)
                {
                    aux.AnadirAlarma("Ocurrió un problema actualizando resultados de análisis de E1 en la BBDD: " + ex.Message);
                }
                catch (InvalidOperationException ex)
                {
                    aux.AnadirAlarma("Ocurrió un problema actualizando resultados de análisis de E1 en la BBDD: " + ex.Message);
                }
            }
        }

        public static void ActualizaResultados_INS2(int ID, resultadoDisco DiscoRes, analisisTaladros talRes, 
            resultadoPoros[][] defRes, analisisDefectos[][][] def)
        {
            // buscamos si ya hay resultPoros
            int idx = result.Select(x => x.ID).ToList().IndexOf(ID);

            // Sacamos los resultPoros del analisis de poros
            resultadoPoros defResTemp = resultadoPoros.OK;
            for (int i = 0; defResTemp == resultadoPoros.OK && i < defRes.Length; i++)
                for (int j = 0; defResTemp == resultadoPoros.OK && defRes[i] != null && j < defRes[i].Length; j++)
                    if (defRes[i][j] != resultadoPoros.OK)
                        defResTemp = resultadoPoros.NOK;

            defecto[] defTemp = new defecto[0];
            for (int p = 0; p < def.Length; p++)
            {
                for (int r = 0; def[p] != null && r < def[p].Length; r++)
                {
                    for (int i = 0; def[p][r] != null && i < def[p][r].Length; i++)
                    {
                        defTemp = defTemp.Append(new defecto
                        {
                            Perfilometro = p + 4,
                            ROI = r + 1,
                            diam = (float)def[p][r][i].diammm,
                            prof = (float)def[p][r][i].prof,
                            Valido = def[p][r][i].defValido,
                        }).ToArray();
                    }
                }
            }

            semafResultados.Wait(2000);
            // modificamos resultPoros
            if (idx >= 0)
            {
                result[idx].fecha = DateTime.Now;
                if (result[idx].DiscoRes != resultadoDisco.OK || DiscoRes != resultadoDisco.OK) 
                    result[idx].DiscoRes = resultadoDisco.NOK;
                result[idx].TalInf = talRes;
                for (int i = 0; result[idx].PorosRes == resultadoPoros.OK && i < defRes.Length; i++)
                    for (int j = 0; result[idx].PorosRes == resultadoPoros.OK && defRes[i] != null && j < defRes[i].Length; j++)
                        if (defRes[i][j] != resultadoPoros.OK)
                            result[idx].PorosRes = resultadoPoros.NOK;
                for (int p = 0; p < def.Length; p++)
                {
                    for (int r = 0; def[p] != null && r < def[p].Length; r++)
                    {
                        for (int i = 0; def[p][r] != null && i < def[p][r].Length; i++)
                        {
                            result[idx].defectos = result[idx].defectos.Append(new defecto
                            {
                                Perfilometro = p + 4,
                                ROI = r + 1,
                                diam = (float)def[p][r][i].diammm,
                                prof = (float)def[p][r][i].prof,
                                Valido = def[p][r][i].defValido,
                            }).ToArray();
                            
                        }
                    }
                }
#if !OFFLINE
                // Exportamos a CSV los datos del disco
                ExportaDatosDiscos(ID);
#endif
            }
            // creamos nuevo resultado
            else
            {
                result.Add(new Resultados
                {
                    ID = ID,
                    fecha = DateTime.Now,
                    DiscoRes = DiscoRes,
                    TalInf = talRes,
                    PorosRes = defResTemp,
                    defectos = defTemp
                });

#if !OFFLINE
                // Si está anulada la otra estación, exportamos datos a CSV
                if (Estados.BypassEstacion1) ExportaDatosDiscos(ID);
#endif
            }
            semafResultados.Release();

            // Comprobamos si existe en la BBDD
            FormMenuPrincipal f = Application.OpenForms["FormMenuPrincipal"] as FormMenuPrincipal;
            if (f.db.cox.State == ConnectionState.Open)
            {
                try
                {
                    SqlCommand cmd = new SqlCommand("SELECT Resultado, Poros_resultado, Poros FROM AnalisisActual WHERE Id = " + ID.ToString(), f.db.cox);
                    SqlDataReader reader = cmd.ExecuteReader();
                    // Si existe
                    if (reader.Read())
                    {
                        cmd = new SqlCommand("UPDATE AnalisisActual SET Fecha = @1, Resultado = @2, " +
                            "TalInf_resultado = @3, TalInf_numTaladros = @4, TalInf_circularidad = @5, " +
                            "TalInf_diametro = @6, TalInf_posX = @7, TalInf_posY = @8, Poros_resultado = @9, " +
                            "Poros = @10 WHERE Id = " + ID.ToString(), f.db.cox);

                        cmd.Parameters.AddWithValue("@1", DateTime.Now);
                        if ((string)reader["Resultado"] != "OK" || DiscoRes != resultadoDisco.OK)
                            cmd.Parameters.AddWithValue("@2", resultadoDisco.NOK.ToString());
                        else
                            cmd.Parameters.AddWithValue("@2", resultadoDisco.OK.ToString());
                        cmd.Parameters.AddWithValue("@3", talRes.result.ToString());
                        cmd.Parameters.AddWithValue("@4", talRes.numTaladros);
                        cmd.Parameters.AddWithValue("@5", f.db.SerializarDatos(talRes.circul));
                        cmd.Parameters.AddWithValue("@6", f.db.SerializarDatos(talRes.diam));
                        cmd.Parameters.AddWithValue("@7", f.db.SerializarDatos(talRes.posX));
                        cmd.Parameters.AddWithValue("@8", f.db.SerializarDatos(talRes.posY));
                        if ((string)reader["Poros_resultado"] != "OK" || defResTemp != resultadoPoros.OK)
                            cmd.Parameters.AddWithValue("@9", resultadoPoros.NOK.ToString());
                        else
                            cmd.Parameters.AddWithValue("@9", resultadoPoros.OK.ToString());
                        defecto[] defActuales = f.db.DeserializarDefectos((string)reader["Poros"]);
                        foreach (defecto defTempAnterior in defTemp)
                            defActuales = defActuales.Append(defTempAnterior).ToArray();
                        cmd.Parameters.AddWithValue("@10", f.db.SerializarDefectos(defActuales));

                        cmd.ExecuteNonQuery();
                    }
                    // Si no existe
                    else
                    {
                        cmd = new SqlCommand("INSERT INTO AnalisisActual (Id, Fecha, Resultado, " +
                            "TalInf_resultado, TalInf_numTaladros, TalInf_circularidad, TalInf_diametro, " +
                            "TalInf_posX, TalInf_posY, Poros_resultado, Poros, RutaCarpetaDatos) VALUES " +
                            "(@1, @2, @3, @4, @5, @6, @7, @8, @9, @10, @11, @12)", f.db.cox);

                        cmd.Parameters.AddWithValue("@1", ID);
                        cmd.Parameters.AddWithValue("@2", DateTime.Now);
                        cmd.Parameters.AddWithValue("@3", DiscoRes.ToString());
                        cmd.Parameters.AddWithValue("@4", talRes.result.ToString());
                        cmd.Parameters.AddWithValue("@5", talRes.numTaladros);
                        cmd.Parameters.AddWithValue("@6", f.db.SerializarDatos(talRes.circul));
                        cmd.Parameters.AddWithValue("@7", f.db.SerializarDatos(talRes.diam));
                        cmd.Parameters.AddWithValue("@8", f.db.SerializarDatos(talRes.posX));
                        cmd.Parameters.AddWithValue("@9", f.db.SerializarDatos(talRes.posY));
                        cmd.Parameters.AddWithValue("@10", defResTemp.ToString());
                        cmd.Parameters.AddWithValue("@11", f.db.SerializarDefectos(defTemp));
                        cmd.Parameters.AddWithValue("@12", DirectorioGuardado + "\\" + ID.ToString());

                        cmd.ExecuteNonQuery();
                    }

                }
                catch (SqlException ex)
                {
                    aux.AnadirAlarma("Ocurrió un problema actualizando resultados de análisis de E2 en la BBDD: " + ex.Message);
                }
                catch (InvalidOperationException ex)
                {
                    aux.AnadirAlarma("Ocurrió un problema actualizando resultados de análisis de E2 en la BBDD: " + ex.Message);
                }
            }
        }

        public static void DibujaDefectos(Mat img, analisisDefectos[][] defDet, string nombre, int ID)
        {
            MCvScalar verde = new MCvScalar(0, ushort.MaxValue, 0);
            MCvScalar rojo = new MCvScalar(0, 0, ushort.MaxValue);

            int grosor = 4;

            Mat capColor = new Mat();
            CvInvoke.CvtColor(img, capColor, ColorConversion.Gray2Bgr);

            // Pintamos los defTemp
            for (int i = 0; defDet != null && i < defDet.Length; i++)
            {
                for (int j = 0; defDet[i] != null && j < defDet[i].Length; j++)
                {
                    MCvScalar color;
                    if (defDet[i][j].defValido) color = rojo;
                    else color = verde;

                    CvInvoke.Circle(capColor,
                        new Point(defDet[i][j].posXpx, defDet[i][j].posYpx),
                        defDet[i][j].diampx / 2,
                        color, grosor);

                    CvInvoke.PutText(capColor, i.ToString() + "-" + j.ToString(),
                        new Point(defDet[i][j].posXpx, defDet[i][j].posYpx - (defDet[i][j].diampx / 2)),
                        FontFace.HersheyPlain, grosor, color);
                }
            }

            CvInvoke.Rotate(capColor, capColor, RotateFlags.Rotate90CounterClockwise);
            string dir = aux.pathResultadosDebug + "\\" + ID.ToString();
            Directory.CreateDirectory(dir);
            capColor.Save(dir + "\\" + nombre + ".tif");
            capColor.Dispose();
        }

        public static void SacaImgDefectos(Mat img_orig, analisisDefectos[][] defectos, string nombre, int ID)
        {
            Mat img = img_orig.Clone();
            MCvScalar color = new MCvScalar(0);

            for (int i = 0; defectos != null && i < defectos.Length; i++)
            {
                for (int j = 0; defectos[i] != null && j < defectos[i].Length; j++)
                {
                    CvInvoke.Circle(img,
                        new Point(defectos[i][j].posXpx, defectos[i][j].posYpx),
                        defectos[i][j].diampx / 2 + 2,
                        color);

                    Rectangle Defecto = new Rectangle(0, defectos[i][j].posYpx - defectos[i][j].diampx,
                        img.Cols, defectos[i][j].diampx * 2);

                    if (Defecto.Y < 0) { Defecto.Height += Defecto.Y; Defecto.Y = 0; }
                    if (Defecto.Y + Defecto.Height > img.Rows) Defecto.Height = img.Rows - Defecto.Y;

                    string dir = aux.pathResultadosDebug + "\\" + ID.ToString() + "\\" + nombre;
                    Directory.CreateDirectory(dir);
                    new Mat(img, Defecto).Save(dir + "\\" + i.ToString() + "-" + j.ToString() + ".tif");
                }
            }
        }

        /// <summary>
        /// Función que lee tres capturas de INS2 y las alinea. Saca la media de la matriz de posiciones y la media
        /// de los datos de los taladros para guardarlos y que se carguen cuando sean necesarios
        /// </summary>
        /// <param name="path_pat"></param>
        public static void CalcularPatron_ins2(string path_pat)
        {
            Stopwatch sw = Stopwatch.StartNew();

            Mat[][] caps = new Mat[3][];
            string path_pat_cap;

            // Leemos las adquisiciones de una carpeta
            for (int i = 0; i < caps.Length;i++)
            {
                // modificamos el nombre del path_pat para acceder a carpeta de capturas
                path_pat_cap = path_pat + "\\" + (i + 1).ToString() + "\\1.tif";
                caps[i] = EXEN_Adquisicion.CapturarOffline(path_pat_cap);

                // eliminamos las captura de INS1
                caps[i][1].Dispose();
                caps[i][2].Dispose();
                caps[i][3].Dispose();
            }

            


            Console.WriteLine("T lectura adq: " + sw.ElapsedMilliseconds);

            // Alineamos las capturas haciendo uso de los agujeros de la cap4
            //
            // sacamos los datos de los taladros y el dplz necesario
            analisisTaladros[] taladros = new analisisTaladros[caps.Length];
            int[] dplz = new int[caps.Length];
            for (int i = 0; i < caps.Length; i++)
            {
                // sacamos datos taladros
                taladros[i] = MideTaladrosINS2(caps[i][4].Clone());

                // sacamos desplazamiento necesario
                int indexZero = 0;
                dplz[i] = calcDplzTaladrosINS2(taladros[i], ref indexZero);

                for (int j = 4; j < caps[i].Length; j++)
                {
                    int dplz_esc = (int)((float)dplz[i] * (float)caps[i][j].Rows / (float)caps[i][4].Rows);
                    dplzCapturaY(ref caps[i][j], dplz_esc);
                }

                // corregimos datos taladros
                dplzTaladrosY(ref taladros[i], dplz[i], caps[i][4].Rows, indexZero);

            }
        }

        /// <summary>
        /// Función que lee tres capturas de INS1 y las alinea. Saca la media de la matriz de posiciones 
        /// para guardarla y que se cargue cuando sea necesario
        /// </summary>
        /// <param name="path_pat"></param>
        public static void CalcularPatron_ins1(string path_pat)
        {
            Stopwatch sw = Stopwatch.StartNew();

            Mat[][] caps = new Mat[3][];
            string path_pat_cap;

            // Leemos las adquisiciones de una carpeta
            for (int i = 0; i < caps.Length; i++)
            {
                // modificamos el nombre del path_pat para acceder a carpeta de capturas
                path_pat_cap = path_pat + "\\" + (i + 1).ToString() + "\\1.tif";
                caps[i] = EXEN_Adquisicion.CapturarOffline(path_pat_cap);


                // eliminamos las captura de INS2
                caps[i][4].Dispose();
                caps[i][5].Dispose();
            }

            Console.WriteLine("T lectura adq: " + sw.ElapsedMilliseconds);

            // Alineamos las capturas haciendo uso de los agujeros de la cap1
            //
            // sacamos los datos de los taladros y el dplz necesario
            analisisTaladros[] taladros = new analisisTaladros[caps.Length];
            int[] dplz = new int[caps.Length];
            for (int i = 0; i < caps.Length; i++)
            {
                // sacamos datos taladros
                taladros[i] = MideTaladrosINS1(caps[i][1].Clone());

                // sacamos desplazamiento necesario
                int indexZero = 0;
                dplz[i] = calcDplzTaladrosINS1(taladros[i], ref indexZero);

                for (int j = 1; j < 4; j++)
                {
                    int dplz_esc = (int)((float)dplz[i] * (float)caps[i][j].Rows / (float)caps[i][1].Rows);
                    dplzCapturaY(ref caps[i][j], dplz_esc);
                }

                // corregimos datos taladros
                dplzTaladrosY(ref taladros[i], dplz[i], caps[i][1].Rows, indexZero);
            }

            // Recorremos las capturas para hacer una media de la forma del avellanado
            // para su búsqueda
            Mat media_ave = Mat.Zeros(Agujeros1_ROI_Avellanado.Height, Agujeros1_ROI_Avellanado.Width, DepthType.Cv32F, 1);
            int numCapturas = 0;

            for (int i = 0; i < caps.Length; i++)
            {
                if (caps[i][1] != null && caps[i][1].DataPointer != IntPtr.Zero)
                {
                    numCapturas++;
                    caps[i][1] = new Mat(caps[i][1], Agujeros1_ROI_Avellanado);
                    caps[i][1].ConvertTo(caps[i][1], DepthType.Cv32F);
                    media_ave += caps[i][1];
                    caps[i][1].Dispose();
                }
            }
            // Dividimos el valor por el numero de muestras
            if (numCapturas > 0)
                media_ave /= numCapturas;

            // Si el valor recogido es valido, corregimos los pixeles que tuvieron
            // algun valor de 0 en el calculo de la media
            if (media_ave != null && media_ave.DataPointer != IntPtr.Zero)
            {
                // Descargamos todos los datos a un vector
                float[] data = new float[media_ave.Height * media_ave.Width];
                media_ave.CopyTo(data);

                // calculamos la mediana
                float[] data_temp = data.Clone() as float[];
                Array.Sort(data_temp);
                float mediana = data_temp[(data_temp.Length - 1) / 2];

                // hacemos la busqueda y corrección por columnas
                for (int j = 0; j < media_ave.Cols; j++)
                {

                    // aislamos los datso de la columna
                    float[] data_col = new float[media_ave.Rows];
                    for (int k = 0; k < media_ave.Rows; k++)
                        data_col[k] = data[j + k * media_ave.Cols];

                    // definimos el umbralInferior como el percentil 90 
                    // de los valoresde la columna
                    Array.Sort(data_col);
                    float umbral = data_col[(int)((data_col.Length - 1) * 0.9)];

                    // los menores de umbralInferior/2, les multiplicamos por 3
                    // los menores de 5/6*umbralInferior, les multiplicamos por 1,5
                    for (int k = 0; k < media_ave.Rows; k++)
                    {

                        int idx = j + k * media_ave.Cols;
                        if (data[idx] > 0 && (data[idx] < umbral / 2))
                        {
                            data[idx] *= 3f;
                            if (data[idx] > mediana * 1.1) data[idx] = mediana;
                        }

                        if (data[idx] > 0 && (data[idx] < umbral * 5 / 6))
                        {
                            data[idx] *= 1.5f;
                            if (data[idx] > mediana * 1.1) data[idx] = mediana;
                        }

                    }
                }

                // Establecemos matriz a nuevos valores
                media_ave.SetTo(data);

                // Convertimos a tipo de datos original
                media_ave.ConvertTo(media_ave, DepthType.Cv16U);

                // pasamos filtro de hampel
                media_ave = filtroHampel(media_ave, 5, 1);

            }

            // Guardamos la captura media
            Directory.CreateDirectory(path_pat + "\\capMedia");
            media_ave.Save(path_pat + "\\capMedia\\avellanado.tif");
            ImgAvellanado = media_ave.Clone();
            media_ave.Dispose();

        }


        /// <summary>
        /// Analiza los datos de los taldros detectados para devolvernos el desplazamiento en Y necesario para 
        /// alinear los taladros con el patrón.
        /// </summary>
        /// <param name="tal"></param>
        /// <returns></returns>
        public static int calcDplzTaladrosINS1(analisisTaladros tal, ref int indexZero)
        {
            int dplz = 0;
            double max = 0;
            double min = double.MaxValue;
            double umb;

            // recorremos los taladros para hallar el valor
            // umbralInferior entre tal peq y grande.
            for (int i = 0; i < tal.numTaladros; i++)
            {
                if (tal.diam[i] > max) max = tal.diam[i];
                if (tal.diam[i] < min) min = tal.diam[i];
            }
            umb = (max + min) / 2;

            // buscamos el taladro que debería ir arriba del todo
            // Este taladro es uno pequeño con taladros pequeños contiguos
            for (int i = 0; i < tal.numTaladros; i++)
            {
                // que el tal sea de diam pequeño
                if (tal.diam[i] < umb)
                {
                    // que el tal anterior sea pequeño
                    if ((i == 0 && tal.diam[tal.numTaladros - 1] < umb) || (i != 0 && tal.diam[i - 1] < umb))
                    {
                        // que el tal siguiente sea pequeño
                        if ((i == tal.numTaladros - 1 && tal.diam[0] < umb) || (i != tal.numTaladros - 1 && tal.diam[i + 1] < umb))
                        {
                            dplz = AlinearIns1_posYprimerTal - (int)tal.posY[i];
                            indexZero = i;
                        }
                    }

                }
            }
            return dplz;
        }


        /// <summary>
        /// Analiza los datos de los taldros detectados para devolvernos el desplazamiento en Y necesario para 
        /// alinear los taladros con el patrón.
        /// </summary>
        /// <param name="tal"></param>
        /// <returns></returns>
        public static int calcDplzTaladrosINS2(analisisTaladros tal, ref int indexZero)
        {
            int dplz = 0;
            double max = 0;
            double min = double.MaxValue;
            double umb;

            // recorremos los taladros para hallar el valor
            // umbralInferior entre tal peq y grande.
            for (int i = 0; i < tal.numTaladros; i++)
            {
                if (tal.diam[i] > max) max = tal.diam[i];
                if (tal.diam[i] < min) min = tal.diam[i];
            }
            umb = (max + min) / 2;

            // buscamos el taladro que debería ir arriba del todo
            // Este taladro es uno grande con taladros grandes contiguos
            for (int i = 0; i < tal.numTaladros; i++)
            {
                // que el tal sea de diam grande
                if (tal.diam[i] > umb)
                {
                    // que el tal anterior sea grande
                    if((i == 0 && tal.diam[tal.numTaladros - 1] > umb) || (i != 0 && tal.diam[i - 1] > umb))
                    {
                        // que el tal siguiente sea grande
                        if ((i == tal.numTaladros - 1 && tal.diam[0] > umb) || (i != tal.numTaladros - 1 && tal.diam[i + 1] > umb))
                        {
                            dplz = AlinearIns2_posYprimerTal - (int)tal.posY[i];
                            indexZero = i;
                        }
                    }

                }
            }
            return dplz;
        }

        public static void dplzCapturaY(ref Mat cap, int dplz)
        {
            try
            {
                if (dplz > 0) // dplz hacia abajo
                {
                    Mat cap1 = new Mat(cap,
                        new Rectangle(0, 0, cap.Cols, cap.Rows - dplz));
                    Mat cap2 = new Mat(cap,
                        new Rectangle(0, cap.Rows - dplz, cap.Cols, dplz));
                    cap = new Mat();
                    CvInvoke.VConcat(cap2, cap1, cap);
                }
                else if (dplz < 0) // dplz hacia arriba
                {
                    dplz = -dplz;
                    Mat cap1 = new Mat(cap,
                        new Rectangle(0, 0, cap.Cols, dplz));
                    Mat cap2 = new Mat(cap,
                        new Rectangle(0, dplz, cap.Cols, cap.Rows - dplz));
                    cap = new Mat();
                    CvInvoke.VConcat(cap2, cap1, cap);
                }
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción desplazando captura: " + e.Message);
            }
        }

        public static void dplzTaladrosY(ref analisisTaladros tal, int dplz, int filasCap, int indexZero)
        {
            try
            {

                for (int i = 0; i < tal.numTaladros; i++)
                {
                    // desplzamos en Y lo calculado
                    tal.posY[i] += dplz;

                    // corregimos posicion en caso de que se saliera de los 
                    // limites de la imagen
                    if (tal.posY[i] < 0) tal.posY[i] += filasCap - 1;
                    else if (tal.posY[i] > filasCap - 1) tal.posY[i] -= filasCap - 1;
                }

                // corregimos orden de taladros
                analisisTaladros temp = new analisisTaladros();
                temp.numTaladros = tal.numTaladros;
                temp.posX = new double[temp.numTaladros];
                temp.posY = new double[temp.numTaladros];
                temp.circul = new double[temp.numTaladros];
                temp.diam = new double[temp.numTaladros];
                temp.alto = new double[temp.numTaladros];
                temp.ancho = new double[temp.numTaladros];

                for (int i = 0; i < tal.numTaladros; i++)
                {
                    int indexSrc = i + indexZero;
                    if (indexSrc > tal.numTaladros - 1) indexSrc -= tal.numTaladros;

                    temp.posX[i] = tal.posX[indexSrc];
                    temp.posY[i] = tal.posY[indexSrc];
                    temp.circul[i] = tal.circul[indexSrc];
                    temp.diam[i] = tal.diam[indexSrc];
                    temp.alto[i] = tal.alto[indexSrc];
                    temp.ancho[i] = tal.ancho[indexSrc];
                }
                tal = temp;
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción desplazando taladros: " + e.Message);
            }

        }

        public static void dplzEquilY(ref Rectangle[] Equils, int dplz, int filasCap)
        {
            try
            {

                // Desplazamos la posicion del rectangulo
                for (int i = 0; i < Equils.Length; i++)
                {
                    Equils[i].Y += dplz;
                    if (Equils[i].Y > filasCap) Equils[i].Y -= filasCap;
                    if (Equils[i].Y < 0) Equils[i].Y += filasCap;
                }

                // Comprobamos que todo el rectangulo se contenga en la captura, si no
                // dividimos el rectangulo en dos
                for (int i = 0; i < Equils.Length; i++)
                {
                    if (Equils[i].Bottom > filasCap)
                    {
                        int pxFuera = Equils[i].Bottom - filasCap;
                        Equils[i].Height -= pxFuera;
                        Equils = Equils.Append(new Rectangle(Equils[i].X, 0, Equils[i].Width, pxFuera)).ToArray();
                    }
                }


                // Los rectángulos que sean contigüos les transformamos en uno
                for (int i = 0; i < Equils.Length; i++)
                {
                    for (int j = 0; j < Equils.Length; j++)
                    {
                        if (i == j) continue;

                        if (Equils[i].Bottom == Equils[j].Y)
                        {
                            Equils[i].X = Math.Min(Equils[i].X, Equils[j].X);
                            int Right = Math.Max(Equils[i].Right, Equils[j].Right);
                            Equils[i].Width = Right - Equils[i].X;
                            Equils[i].Height += Equils[j].Height;

                            Equils = new Rectangle[] { Equils[i] };
                            break;
                        }
                    }
                }
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción desplazando equilibrado: " + e.Message);
            }
        }


        /// <summary>
        /// Guarda las capturas en el directorio indicado. Organizadas en carpetas de día y momento (H+min+seg)
        /// </summary>
        public static void GuardarINS1(SemaphoreSlim semaf, string DirectorioRaiz)
        {
            Task Guardar = new Task(() =>
            {
                // Recogemos la fecha actual
                DateTime fecha = DateTime.Now;


                // Creamos la ruta de la carpeta. 
                // Primero carpeta del día, luego carpeta del momento (H+min+seg)
                string NombreCarpeta = DirectorioRaiz + "\\" +
                    fecha.ToString("yyyyMMdd") + "\\" +
                    fecha.ToString("HHmmss");

                // Creamos la carpeta
                Directory.CreateDirectory(NombreCarpeta);

                semaf.Wait();
                // Guardamos las capturas en la carpeta del momento (H+min+seg)
                for (int i = 0; i < EXEN_Adquisicion.CapINS1.Length; i++)
                {
                    if (EXEN_Adquisicion.CapINS1[i] != null && !EXEN_Adquisicion.CapINS1[i].IsEmpty)
                    {
                        string NombreArchivo = NombreCarpeta + "\\" + (i).ToString() + ".tif";
                        EXEN_Adquisicion.CapINS1[i].Save(NombreArchivo);
                    }
                }
                semaf.Release();


                // Informamos al usuario
                MessageBox.Show("Adquisición de INS1 guardada", "", MessageBoxButtons.OK, MessageBoxIcon.Information);

            });

            Guardar.Start();
            
        }

        public static void GuardarINS1(SemaphoreSlim semaf, string DirectorioRaiz, int ID)
        {
                // Recogemos la fecha actual
                DateTime fecha = DateTime.Now;


                // Creamos la ruta de la carpeta. 
                // Primero carpeta del día, luego carpeta del momento (H+min+seg)
                string NombreCarpeta = DirectorioRaiz + "\\" +
                    ID.ToString();

                // Creamos la carpeta
                Directory.CreateDirectory(NombreCarpeta);

                semaf.Wait();
                // Guardamos las capturas en la carpeta del momento (H+min+seg)
                for (int i = 0; i < EXEN_Adquisicion.CapINS1.Length; i++)
                {
                    if (EXEN_Adquisicion.CapINS1[i] != null && !EXEN_Adquisicion.CapINS1[i].IsEmpty)
                    {
                        string NombreArchivo = NombreCarpeta + "\\" + (i).ToString() + ".tif";
                    EXEN_Adquisicion.CapINS1[i].Save(NombreArchivo);
                    }
                }
                semaf.Release();


        }


        /// <summary>
        /// Guarda las capturas en el directorio indicado. Organizadas en carpetas de día y momento (H+min+seg)
        /// </summary>
        public static void GuardarINS2(SemaphoreSlim semaf, string DirectorioRaiz)
        {
            Task Guardar = new Task(() =>
            {
                // Recogemos la fecha actual
                DateTime fecha = DateTime.Now;


                // Creamos la ruta de la carpeta. 
                // Primero carpeta del día, luego carpeta del momento (H+min+seg)
                string NombreCarpeta = DirectorioRaiz + "\\" +
                    fecha.ToString("yyyyMMdd") + "\\" +
                    fecha.ToString("HHmmss");

                // Creamos la carpeta
                Directory.CreateDirectory(NombreCarpeta);

                semaf.Wait();
                // Guardamos las capturas en la carpeta del momento (H+min+seg)
                for (int i = 0; i < EXEN_Adquisicion.CapINS2.Length; i++)
                {
                    if (EXEN_Adquisicion.CapINS2[i] != null && !EXEN_Adquisicion.CapINS2[i].IsEmpty)
                    {
                        string NombreArchivo = NombreCarpeta + "\\" + (i).ToString() + ".tif";
                        EXEN_Adquisicion.CapINS2[i].Save(NombreArchivo);
                    }
                }
                semaf.Release();


                // Informamos al usuario
                MessageBox.Show("Adquisición de INS2 guardada", "", MessageBoxButtons.OK, MessageBoxIcon.Information);

            });

            Guardar.Start();

        }

        public static void GuardarINS2(SemaphoreSlim semaf, string DirectorioRaiz, int ID)
        {
            // Recogemos la fecha actual
            DateTime fecha = DateTime.Now;


            // Creamos la ruta de la carpeta. 
            // Primero carpeta del día, luego carpeta de ID con imagenes
            string NombreCarpeta = DirectorioRaiz + "\\" +
                ID.ToString();

            // Creamos la carpeta
            Directory.CreateDirectory(NombreCarpeta);

            semaf.Wait();
            // Guardamos las capturas en la carpeta del momento (H+min+seg)
            for (int i = 0; i < EXEN_Adquisicion.CapINS2.Length; i++)
            {
                if (EXEN_Adquisicion.CapINS2[i] != null && !EXEN_Adquisicion.CapINS2[i].IsEmpty)
                {
                    string NombreArchivo = NombreCarpeta + "\\" + (i).ToString() + ".tif";
                    EXEN_Adquisicion.CapINS2[i].Save(NombreArchivo);
                }
            }
            semaf.Release();


        }

        /// <summary>
        /// Funcion para guardar la matriz de posiciones
        /// </summary>
        public static void GuardarMatPos(Mat pos, string DirectorioRaiz, int ID, int NumPerf)
        {
            // Bloqueamos el guardado según el modo
            if (ModoGuardadoMatrices != 3)
            {
                // Creamos la ruta del archivo
                string NombreCarpeta = DirectorioRaiz + "\\" + ID.ToString();
                string NombreArchivo = NombreCarpeta + "\\" + NumPerf.ToString() + ".xml";
                Directory.CreateDirectory(NombreCarpeta);

                // Iniciamos las variables para el archivo XML
                StringBuilder sb = new StringBuilder();
                XmlDocument xDoc = new XmlDocument();
                Matrix<float> temp = new Matrix<float>(pos.Rows, pos.Cols, pos.NumberOfChannels,
                    pos.DataPointer, pos.Step);

                // Generamos el archivo XML a partir de la matriz y lo guardamos
                new XmlSerializer(temp.GetType()).Serialize(new StringWriter(sb), temp);
                temp.Dispose();
                xDoc.LoadXml(sb.ToString());
                xDoc.Save(NombreArchivo);
                pos.Dispose();
            }
        }


        public static Mat CargarMatPos(string path)
        {
            Mat pos = new Mat();

            XmlDocument xDocR = new XmlDocument();
            xDocR.Load(path);
            (new XmlSerializer(typeof(Matrix<float>)).
                Deserialize(new XmlNodeReader(xDocR)) as Matrix<float>).Mat.CopyTo(pos);
            xDocR.RemoveAll();

            return pos;
        }

        /// <summary>
        /// Envoltorio auxiliar que muestra una imagen con un título, un escalado y una rotación determinadas
        /// </summary>
        /// <param name="img"> Imagen fuente para mostrar </param>
        /// <param name="Rotacion"> Rotación que se le quiere aplicar a la imagen, -1 para no rotar </param>
        /// <param name="fx"> Valor del escalado en el eje X </param>
        /// <param name="fy"> Valor del escalado en el eje Y </param>
        /// <param name="Titulo"> Títulon que se mostrará de la ventana </param>
        public static void MostrarImagenReducida(Mat img, int Rotacion, double fx, double fy, string Titulo)
        {
            // Variable interna
            Mat matrizVisible = new Mat();

            
            if (Rotacion >= 0)
            {
                // Rotamos la matriz
                CvInvoke.Rotate(img, matrizVisible, (Emgu.CV.CvEnum.RotateFlags)Rotacion);
                // Reescalamos la matriz
                CvInvoke.Resize(matrizVisible, matrizVisible, new System.Drawing.Size(), fx, fy);
            }
            else
            {
                // Reescalamos la matriz
                CvInvoke.Resize(img, matrizVisible, new System.Drawing.Size(), fx, fy);
            }


            // Mostramos la matriz transformada
            CvInvoke.Imshow(Titulo, matrizVisible);
            CvInvoke.WaitKey();
            //CvInvoke.DestroyAllWindows();
        }

        /// <summary>
        /// Función con la que filtrar una imagen con un filtro de la mediana con un kernel y unas iteracioens determinadas.
        /// </summary>
        /// <param name="kernel_mediana"> Índice del filtro de la mediana a emplear. Sólo números impares. </param>
        /// <returns> La imagen fuente (Img) filtrada. </returns>
        private static Mat FiltroMediana (Mat Img, int kernel_mediana, int iteraciones)
        {
            // Filtramos con un filtro de la mediana
            for (int i = 0; i < iteraciones; i++)
                CvInvoke.MedianBlur(Img, Img, kernel_mediana);

            return Img;
        }

        /// <summary>
        /// Calcula la distancia entre los bordes interiores de los chaflanes del gorro
        /// </summary>
        /// <param name="Captura"></param>
        /// <returns></returns>
        private static double[] MideDiametroInterior(Mat Captura)
        {
            try
            {

                string titulo;

                // Mostramos la imagen cargada
                titulo = "POR FUNCION " +
                    "escalada factorAncho=" +
                    factorAncho.ToString() +
                    " factorAlto=" + factorAlto.ToString();
                //MostrarImagenReducida(Captura, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


                // Filtramos la imagen con un filtro de la mediana
                Captura = FiltroMediana(Captura, DiametroInterior_KernelMediana, DiametroInterior_IterMediana);

                // La mostramos
                titulo = "FILTRADA CON KERNEL " + DiametroInterior_KernelMediana +
                    " Y " + DiametroInterior_IterMediana + " ITERACIONES.";
                //MostrarImagenReducida(Captura, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos las distancias de la imagen procesada
                Mat MatrizPosiciones = new Mat();
                CalculaMatrizPosiciones(Captura, 1).CopyTo(MatrizPosiciones);
                Captura.Dispose();
                Mat MatrizDistancias = new Mat(MatrizPosiciones.Rows, MatrizPosiciones.Cols, MatrizPosiciones.Depth, 1);
                CvInvoke.ExtractChannel(MatrizPosiciones, MatrizDistancias, 2);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


                // Analizamos los gradientes de la imagen con un filtro convolucional
                Mat CapturaGradientes = new Mat(MatrizDistancias.Rows, MatrizDistancias.Cols, DepthType.Cv32F, 1);
                float[] kernelData = { -1, 1 };
                Mat kernelGradientes = CvInvoke.GetStructuringElement(ElementShape.Rectangle,
                    new Size(kernelData.Length, 1),
                    new Point(0, 0));

                kernelGradientes.ConvertTo(kernelGradientes, DepthType.Cv32F);
                kernelGradientes.SetTo(kernelData);


                // Aplicar el filtro convolucional
                CvInvoke.Filter2D(MatrizDistancias, CapturaGradientes, kernelGradientes, new Point(0, 0));
                MatrizDistancias.Dispose();

                // La mostramos
                titulo = "GRADIENTES MATRIZ DISTANCIA CON KERNEL";
                //MostrarImagenReducida(CapturaGradientes, -1, factorAncho, factorAlto, titulo);


                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Binarizamos la imagen de gradientes para quedarnos con 
                // los gradientes más cercanos a 0
                Mat DistanciasBin = new Mat();
                CvInvoke.InRange(CapturaGradientes,
                    new ScalarArray(new MCvScalar(DiametroInterior_UmbralMinGrad)),
                    new ScalarArray(new MCvScalar(DiametroInterior_UmbralMaxGrad)),
                    DistanciasBin);
                CapturaGradientes.Dispose();
                DistanciasBin.ConvertTo(DistanciasBin, DepthType.Cv8U);

                // La mostramos
                titulo = "GRADIENTES BINARIZADOS";
                //MostrarImagenReducida(DistanciasBin, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Hacemos un cierre para definir mejor las formas

                // Definimos el kernel y as iteraciones para operacion
                Mat kernel = CvInvoke.GetStructuringElement(ElementShape.Rectangle,
                    new Size(3, 3),
                    new Point(-1, -1));

                // Hacemos las operaciones
                CvInvoke.Dilate(DistanciasBin, DistanciasBin, kernel,
                    new Point(-1, -1),
                    DiametroInterior_IterCierre,
                    BorderType.Default,
                    new MCvScalar(255));
                CvInvoke.Erode(DistanciasBin, DistanciasBin, kernel,
                    new Point(-1, -1),
                    DiametroInterior_IterCierre,
                    BorderType.Default,
                    new MCvScalar(255));

                titulo = "TRAS CIERRE";
                //MostrarImagenReducida(DistanciasBin, -1, factorAncho, factorAlto, titulo);
                //DistanciasBin.Save("aux.pathResultadosDebug + "\\CapGrad.tif");

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Hacemos una apertura para quitar ruido de reflejos

                CvInvoke.Erode(DistanciasBin, DistanciasBin, kernel,
                    new Point(-1, -1),
                    DiametroInterior_IterApertura,
                    BorderType.Default,
                    new MCvScalar(255));
                CvInvoke.Dilate(DistanciasBin, DistanciasBin, kernel,
                    new Point(-1, -1),
                    DiametroInterior_IterApertura,
                    BorderType.Default,
                    new MCvScalar(255));


                // La mostramos
                titulo = "TRAS APERTURA";
                //MostrarImagenReducida(DistanciasBin, -1, factorAncho, factorAlto, titulo);
                //DistanciasBin.Save(aux.pathResultadosDebug + "\\DistBinDiamInt.tif");


                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Buscamos las columnas de los pixeles más a la
                // izquierda de la imagen binarizada (borde interior)

                int[] ColumnasBordeInteriorGorro = new int[DistanciasBin.Rows];

                for (int i = 0; i < DistanciasBin.Rows; i++)
                {
                    Mat pixelesNoZero = new Mat();
                    int[] ultimaColumnaDetectada = new int[1];

                    // Encontramos de cada fila los valores que no sean 0
                    CvInvoke.FindNonZero(DistanciasBin.Row(i), pixelesNoZero);
                    // Si la fila está vacía, tomamos el valor anterior
                    if ((pixelesNoZero == null || pixelesNoZero.IsEmpty) && i != 0)
                    {
                        ColumnasBordeInteriorGorro[i] = ColumnasBordeInteriorGorro[i - 1];
                        continue;
                    }
                    else if ((pixelesNoZero == null || pixelesNoZero.IsEmpty) && i == 0)
                    {
                        ColumnasBordeInteriorGorro[i] = 0; // Sustituimos por valor para luego saltarnosla
                        continue;
                    }


                    // Nos quedamos con el valor de la columna del último pixel de la fila que no fue cero
                    pixelesNoZero.Row(pixelesNoZero.Rows - 1).Split()[0].CopyTo(ultimaColumnaDetectada);

                    // Lo guardamos en el vector general
                    ColumnasBordeInteriorGorro[i] = ultimaColumnaDetectada[0];

                }

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Conociendo las columnas de corte exterior e interior por cada fila,
                // calculamos la distancia entre esos dos puntos para cada fila
                double[] PosXDiamInt = new double[0];
                for (int i = 0; i < MatrizPosiciones.Rows; i++)
                {
                    // Pasamos si no se a ha recogido okey la columna
                    if (ColumnasBordeInteriorGorro[i] == 0) continue;

                    float[] ptoInterior = new float[3];
                    MatrizPosiciones.Row(i).Col(ColumnasBordeInteriorGorro[i]).CopyTo(ptoInterior);

                    // Pasamos si el valor no es valido
                    if (float.IsNaN(ptoInterior[2])) continue;
                    PosXDiamInt = PosXDiamInt.Append(ptoInterior[0]).ToArray();
                }

                // Devolvemos una medida sin sumar ni restar nada
                return new double[] { PosXDiamInt.Average() + correccionMedidaDiamInt, (PosXDiamInt.Max() - PosXDiamInt.Min()) * Math.Cos(angPerf_P1 / 180 * Math.PI) };
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción midiendo diametro interior: " + e.Message);

                return new double[] { 0, 0 };
            }
        }

        /// <summary>
        /// Calcula la distancia media a la que se encuentra el disco del perfilometro. 
        /// Al ser necesario buscar el equilibrado, también devuelve los equilibrados encontrados.
        /// </summary>
        private static double[] MideDiametroExterior(Mat Captura, ref Rectangle[] Equilibrados, ref Mat ZonasPlanas)
        {
            try
            {

                string titulo;

                // Mostramos la imagen cargada
                titulo = "POR FUNCION " +
                    "escalada factorAncho=" +
                    factorAncho.ToString() +
                    " factorAlto=" + factorAlto.ToString();
                //MostrarImagenReducida(Captura, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Hacemos un cierre para definir mejor el chaflán interior

                // Definimos el kernel y as iteraciones para operacion
                Mat kernel1 = CvInvoke.GetStructuringElement(ElementShape.Rectangle,
                    new Size(1, 61),
                    new Point(-1, -1));

                // Hacemos las operaciones
                CvInvoke.Dilate(Captura, Captura, kernel1,
                    new Point(-1, -1),
                    DiametroExterior_IterCierre,
                    BorderType.Default,
                    new MCvScalar(255));
                CvInvoke.Erode(Captura, Captura, kernel1,
                    new Point(-1, -1),
                    DiametroExterior_IterCierre,
                    BorderType.Default,
                    new MCvScalar(255));

                titulo = "TRAS CIERRE";
                //MostrarImagenReducida(Captura, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


                // Filtramos la imagen con un filtro de la mediana
                Captura = FiltroMediana(Captura, DiametroExterior_KernelMediana, DiametroExterior_IterMediana);

                // La mostramos
                titulo = "FILTRADA CON KERNEL " + DiametroExterior_KernelMediana +
                    " Y " + DiametroExterior_IterMediana + " ITERACIONES.";
                //MostrarImagenReducida(Captura, -1, factorAncho, factorAlto, titulo);

                //Captura.Save(aux.pathResultadosDebug + "\\Filtrada.tif");

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos las distancias de la imagen procesada
                Mat MatrizPosiciones = new Mat();
                CalculaMatrizPosiciones(Captura, 2).CopyTo(MatrizPosiciones);
                Mat MatrizDistancias = new Mat(MatrizPosiciones.Rows, MatrizPosiciones.Cols, MatrizPosiciones.Depth, 1);
                CvInvoke.ExtractChannel(MatrizPosiciones, MatrizDistancias, 2);
                MatrizPosiciones.Dispose();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los gradientes de la imagen con un filtro convolucional
                Mat CapturaGradientes = new Mat(MatrizDistancias.Rows, MatrizDistancias.Cols, DepthType.Cv32F, 1);
                float[] kernelData = { -1, -2, 0, 2, 1 };
                Mat kernelGradientes = CvInvoke.GetStructuringElement(ElementShape.Rectangle,
                    new System.Drawing.Size(kernelData.Length, 1),
                    new System.Drawing.Point(-1, -1));

                kernelGradientes.ConvertTo(kernelGradientes, DepthType.Cv32F);
                kernelGradientes.SetTo(kernelData);


                // Aplicar el filtro convolucional
                CvInvoke.Filter2D(MatrizDistancias, CapturaGradientes, kernelGradientes, new System.Drawing.Point(-1, -1));

                // La mostramos
                titulo = "GRADIENTES MATRIZ DISTANCIA CON KERNEL";
                //MostrarImagenReducida(CapturaGradientes, -1, factorAncho, factorAlto, titulo);
                // CapturaGradientes.Save(aux.pathResultadosDebug + "\\Gradientes.tif");

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Buscamos el equilibrado en el disco y lo eliminamos de la imagen y los gradientes
                Equilibrados = new Rectangle[0];
                int EquilibradosDetectados = BuscaEquilibrado(CapturaGradientes, ref Equilibrados);

                // Borramos los equilibrados detectados
                for (int i = 0; i < EquilibradosDetectados; i++)
                {
                    CvInvoke.Rectangle(Captura, Equilibrados[i], new MCvScalar(255), -1);
                    CvInvoke.Rectangle(CapturaGradientes, Equilibrados[i], new MCvScalar(255), -1);
                }

                // lo mostramos
                titulo = "EQUILIBRADOS DETECTADOS: " + EquilibradosDetectados;
                //MostrarImagenReducida(Captura, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Binarizamos la imagen de gradientes para quedarnos 
                // con los gradientes más planos

                CvInvoke.InRange(CapturaGradientes,
                    new ScalarArray(new MCvScalar(DiametroExterior_UmbralMinGrad)),
                    new ScalarArray(new MCvScalar(DiametroExterior_UmbralMaxGrad)),
                    CapturaGradientes);
                CapturaGradientes.ConvertTo(CapturaGradientes, DepthType.Cv8U);

                titulo = "GRADIENTES PEQUEÑOS";
                //MostrarImagenReducida(CapturaGradientes, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Seleccionamos los componentes de mayor area de la binarización de gradientes

                Mat CapturaConComponentes = new Mat();
                Mat Estadisticas = new Mat();
                // En las estadisticas, las filas son los componentes y las columnas las esatdisticas:
                // 0-> cv2.CC_STAT_LEFT The leftmost(x) coordinate which is the inclusive start of the bounding box in the horizontal direction.
                // 1-> cv2.CC_STAT_TOP The topmost(y) coordinate which is the inclusive start of the bounding box in the vertical direction.
                // 2-> cv2.CC_STAT_WIDTH The horizontal size of the bounding box
                // 3-> cv2.CC_STAT_HEIGHT The vertical size of the bounding box
                // 4-> cv2.CC_STAT_AREA The total area(in pixels) of the connected component

                int NumComponentes = CvInvoke.ConnectedComponentsWithStats(CapturaGradientes, CapturaConComponentes, Estadisticas, new Mat());
                ZonasPlanas = Mat.Zeros(CapturaGradientes.Rows, CapturaGradientes.Cols, CapturaGradientes.Depth, 1);

                for (int i = 1; i < NumComponentes; i++)
                {
                    int[] area = new int[1];

                    Estadisticas.Row(i).Col(4).CopyTo<int>(area);
                    if (area[0] >= (DiametroExterior_AreaMinComp * CapturaGradientes.Rows * CapturaGradientes.Cols))
                    {
                        Mat mascaraTemp = new Mat();

                        CvInvoke.InRange(CapturaConComponentes,
                           new ScalarArray(new MCvScalar(i)),
                           new ScalarArray(new MCvScalar(i)),
                           mascaraTemp);

                        CvInvoke.BitwiseOr(mascaraTemp, ZonasPlanas, ZonasPlanas);

                        mascaraTemp.Dispose();
                    }
                }
                Estadisticas.Dispose();
                CapturaConComponentes.Dispose();

                titulo = "MÁSCARA DE LAS ZONAS PLANAS GRANDES";
                //MostrarImagenReducida(ZonasPlanas, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Hayamos la media de las distancias de las zonas planas

                // Aplicamos la mascara de ZonasPlanas a la matriz de distancias
                Mat DistZonasPlanas = new Mat();
                AplicaMascara(MatrizDistancias, ZonasPlanas, ref DistZonasPlanas);
                MatrizDistancias.Dispose();

                double[] medDist = new double[0];
                double[] varDist = new double[0];
                for (int i = 0; i < DistZonasPlanas.Cols; i++)
                {
                    float[] data = new float[DistZonasPlanas.Rows];
                    DistZonasPlanas.Col(i).CopyTo(data);

                    if (data.Where(x => float.IsNaN(x)).Count() > 0) continue;

                    medDist = medDist.Append(data.Average()).ToArray();
                    varDist = varDist.Append(data.Max() - data.Min()).ToArray();
                }

                // Devolvemos la distancia media y la variacion como vector
#if OFFLINE
                    if (FormMenuPrincipal.Receta == 350)
#else
                    if (Estados.Receta == 350)
#endif
                        return new double[] { medDist.Average() + correccionMedidaDiamExt_350, varDist.Average() };
                    else
                        return new double[] { medDist.Average() + correccionMedidaDiamExt_320, varDist.Average() };
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción midiendo diametro exterior: " + e.Message);

                return new double[] { 0, 0 };
            }
        }


        /// <summary>
        /// Analiza el canto del disco en busca del equilibrado.
        /// Devuelve el número de equilibrados encontrados y en la variable Equilibrados[] sus posiciones en la imagen
        /// </summary>
        /// <param name="CapturaGradientes"></param>
        /// <param name="Equilibrados"></param>
        /// <returns></returns>
        private static int BuscaEquilibrado(Mat CapturaGradientes, ref Rectangle[] Equilibrados)
        {
            string titulo;

            // Binarizamos la imagen de gradientes para quedarnos 
            // con los gradientes que buscamos
            
            Mat CapturaGradientesPositivos = new Mat();
            Mat CapturaGradientesNegativos = new Mat();
            Mat CapturaGradientesMuesca = new Mat();

            CvInvoke.InRange(CapturaGradientes,
                new ScalarArray(new MCvScalar(BuscaEquil_UmbralMinGrad)),
                new ScalarArray(new MCvScalar(BuscaEquil_UmbralMaxGrad)),
                CapturaGradientesPositivos);
            CapturaGradientesPositivos.ConvertTo(CapturaGradientesPositivos, DepthType.Cv8U);
            CvInvoke.InRange(CapturaGradientes,
                new ScalarArray(new MCvScalar(-BuscaEquil_UmbralMaxGrad)),
                new ScalarArray(new MCvScalar(-BuscaEquil_UmbralMinGrad)),
                CapturaGradientesNegativos);
            CapturaGradientesNegativos.ConvertTo(CapturaGradientesNegativos, DepthType.Cv8U);

            CvInvoke.BitwiseOr(CapturaGradientesPositivos, CapturaGradientesNegativos, CapturaGradientesMuesca);
            CapturaGradientesPositivos.Dispose();
            CapturaGradientesNegativos.Dispose();



            // La mostramos
            titulo = "GRADIENTES BINARIZADOS";
            //MostrarImagenReducida(CapturaGradientesMuesca, -1, factorAncho, factorAlto, titulo);
            //CapturaGradientesMuesca.Save(aux.pathResultadosDebug + "\\GradientesMuesca_bin.tif");

            ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

            // Hacemos cierre para que se junten los trozos pequeños

            // Definimos el kernel y as iteraciones para operacion
            Mat kernel1 = CvInvoke.GetStructuringElement(ElementShape.Rectangle,
                new System.Drawing.Size(7, 7),
                new System.Drawing.Point(-1, -1));

            // Hacemos las operaciones
            CvInvoke.Dilate(CapturaGradientesMuesca, CapturaGradientesMuesca, kernel1,
                new System.Drawing.Point(-1, -1),
                BuscaEquil_IterCierre,
                BorderType.Default,
            new MCvScalar(255));
            CvInvoke.Erode(CapturaGradientesMuesca, CapturaGradientesMuesca, kernel1,
                new System.Drawing.Point(-1, -1),
                BuscaEquil_IterCierre,
                BorderType.Default,
                new MCvScalar(255));

            titulo = "TRAS CIERRE EN BUSCA EQUIL.";
            //MostrarImagenReducida(CapturaGradientesMuesca, -1, factorAncho, factorAlto, titulo);
            //CapturaGradientesMuesca.Save(aux.pathResultadosDebug + "\\GradientesMuesca_cerrado.tif");

            ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

            // Aplicamos una máscara tras el cierre para hacer la búsqueda de componentes sólo por las zonas de búsqueda

            Rectangle ROIequil1 = new Rectangle(poros2_ROIs[3].X, 0, poros2_ROIs[3].Width, CapturaGradientes.Rows);
            Rectangle ROIequil2 = new Rectangle(poros2_ROIs[4].X, 0, poros2_ROIs[4].Width, CapturaGradientes.Rows);

            Mat mascara = new Mat(CapturaGradientes.Rows, CapturaGradientes.Cols, DepthType.Cv8U, 1);
            CvInvoke.Rectangle(mascara, ROIequil1, new MCvScalar(255), -1);
            CvInvoke.Rectangle(mascara, ROIequil2, new MCvScalar(255), -1);

            titulo = "MASCARA PARA BUSQUEDA EQUILIBRADO";
            //MostrarImagenReducida(mascara, -1, factorAncho, factorAlto, titulo);
            //mascara.Save(aux.pathResultadosDebug + "\\" + titulo + ".tif");

            CvInvoke.BitwiseAnd(CapturaGradientesMuesca, mascara, CapturaGradientesMuesca);

            titulo = "GRADIENTES BIN. EN MASCARA";
            //MostrarImagenReducida(CapturaGradientesMuesca, -1, factorAncho, factorAlto, titulo);
            //CapturaGradientesMuesca.Save(aux.pathResultadosDebug + "\\" + titulo + ".tif");

            ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

            // Buscamos los componentes de la imagen y nos quedamos con los que tengan un ancho comprendido entre umbrales

            Mat CapturaConComponentes = new Mat();
            Mat Estadisticas = new Mat();
            // En las estadisticas, las filas son los componentes y las columnas las esatdisticas:
            // 0-> cv2.CC_STAT_LEFT The leftmost(x) coordinate which is the inclusive start of the bounding box in the horizontal direction.
            // 1-> cv2.CC_STAT_TOP The topmost(y) coordinate which is the inclusive start of the bounding box in the vertical direction.
            // 2-> cv2.CC_STAT_WIDTH The horizontal size of the bounding box
            // 3-> cv2.CC_STAT_HEIGHT The vertical size of the bounding box
            // 4-> cv2.CC_STAT_AREA The total area(in pixels) of the connected component
            
            int NumComponentes = CvInvoke.ConnectedComponentsWithStats(CapturaGradientesMuesca, CapturaConComponentes, Estadisticas, new Mat());
            CapturaGradientesMuesca.Dispose();

            int[] CompValidos = new int[0];

            for (int i = 1; i < NumComponentes; i++)
            {
                int[] ancho = new int[1];
                int[] altura = new int[1];

                Estadisticas.Row(i).Col(2).CopyTo<int>(ancho);
                Estadisticas.Row(i).Col(3).CopyTo<int>(altura);
                if (ancho[0] <= BuscaEquil_AnchoMaxComp * CapturaConComponentes.Cols)
                {
                    CompValidos = CompValidos.Append(i).ToArray();
                }
            }

            ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

            // De los componentes que queden, nos quedamos con los pares de lineas que tengan una distancia entre ellas determinada
            // y que estén alineadas
            Equilibrados = new Rectangle[0];

            for(int i = 0; i < CompValidos.Length; i++)
            {
                // Sacamos la esquina superior izq del primer componente a comparar
                int[] posX1 = new int[1];
                int[] posY1 = new int[1];
                Estadisticas.Row(CompValidos[i]).Col(0).CopyTo<int>(posX1);
                Estadisticas.Row(CompValidos[i]).Col(1).CopyTo<int>(posY1);

                for (int j = i + 1;  j < CompValidos.Length; j++)
                {
                    // Sacamos la esquina superior izq del segundo componente a comparar
                    int[] posX2 = new int[1];
                    int[] posY2 = new int[1];
                    Estadisticas.Row(CompValidos[j]).Col(0).CopyTo<int>(posX2);
                    Estadisticas.Row(CompValidos[j]).Col(1).CopyTo<int>(posY2);

                    // Sacamos la distancia entre ambas
                    int DistX = Math.Abs(Math.Abs(posX1[0]) - Math.Abs(posX2[0]));
                    int DistY = Math.Abs(Math.Abs(posY1[0]) - Math.Abs(posY2[0]));

                    // Si esán en el rango que buscamos
                    if (DistX >= BuscaEquil_DistXMin && DistX <= BuscaEquil_DistXMax && DistY <= BuscaEquil_DistYMax)
                    {
                        // Aislamos los dos componentes en una imagen
                        Mat Comp1 = new Mat();
                        Mat Comp2 = new Mat();
                        CvInvoke.InRange(CapturaConComponentes,
                            new ScalarArray(new MCvScalar(CompValidos[i])),
                            new ScalarArray(new MCvScalar(CompValidos[i])),
                            Comp1);
                        CvInvoke.InRange(CapturaConComponentes,
                            new ScalarArray(new MCvScalar(CompValidos[j])),
                            new ScalarArray(new MCvScalar(CompValidos[j])),
                            Comp2);
                        //CvInvoke.WaitKey();
                        CvInvoke.BitwiseOr(Comp1, Comp2, Comp1);
                        Comp2.Dispose();

                        // Hallamos el rectángulo que las contiene
                        Rectangle temp = CvInvoke.BoundingRectangle(Comp1);
                        Comp1.Dispose();

                        Equilibrados = Equilibrados.Append(temp).ToArray();

                    }

                }
            }

            // Filtramos los rectángulos detectados
            if (Equilibrados.Length == 1)
            {
                // Si sólo es uno y pequeño, lo consideramos ruido
                if (Equilibrados[0].Height < BuscaEquil_AltoMinComp * CapturaConComponentes.Rows)
                    Equilibrados = new Rectangle[0];
                else
                // Si no, lo alargamos
                Equilibrados[0].Inflate(BuscaEquil_ensanchar, BuscaEquil_alargar);
            }
            else if (Equilibrados.Length > 0)
            {
                // Comprobamnos is está partido el Equil en la imagen
                bool EquilPartido = false;
                int EquilSuperior = 0;
                int EquilInferior = 0;
                for (int i = 0; i < Equilibrados.Length; i++)
                {
                    if (Equilibrados[i].Y == 0)
                    {
                        EquilSuperior = i;
                        for (int j = 0; j < Equilibrados.Length; j++)
                        {
                            if (i == j) continue;

                            if (Equilibrados[j].Bottom == CapturaConComponentes.Rows)
                            {
                                EquilInferior = j;
                                EquilPartido = true;
                                break;
                            }
                        }
                    }
                    if (EquilPartido) break;
                }

                // Si lo está, asilamos solo los componentes correspondientes
                if(EquilPartido)
                {
                    // El de arriba lo alargamso l mitad hacia abajo
                    Equilibrados[EquilSuperior].Inflate(BuscaEquil_ensanchar, 0);
                    Equilibrados[EquilSuperior].Height += BuscaEquil_alargar / 2;

                    // El de abajo lo alargamos la mitad hacia arriba
                    Equilibrados[EquilInferior].Inflate(BuscaEquil_ensanchar, 0);
                    Equilibrados[EquilInferior].Height += BuscaEquil_alargar / 2;
                    Equilibrados[EquilInferior].Y -= BuscaEquil_alargar / 2;

                    Equilibrados = new Rectangle[] { Equilibrados[EquilSuperior], Equilibrados[EquilInferior] };
                }
                // Si no lo está, nos quedamos con el más grande si supera el umbralInferior
                else
                {
                    int HeightMax = Equilibrados.Max(x => x.Height);
                    if (HeightMax >= BuscaEquil_AltoMinComp * CapturaConComponentes.Rows)
                    {
                        Equilibrados = Equilibrados.Where(x => x.Height == HeightMax).ToArray();
                        Equilibrados[0].Inflate(BuscaEquil_ensanchar, BuscaEquil_alargar);
                    }
                    else
                        Equilibrados = new Rectangle[0];
                }
            }

            // Si nos quedamos con alguno, lo alargamos
            if (Equilibrados.Length > 0)
                Equilibrados[0].Inflate(BuscaEquil_ensanchar, BuscaEquil_alargar);

            return Equilibrados.Length;

        }


        private static resultadoCantos[] CompruebaCantos(Mat cap, out float[,] medidasCantos, int ID)
        {
            try
            {

                // [banda(0=izq/inf, 1=dch/sup), max/min(0=min, 1=max)]
                medidasCantos = new float[2, 2];
                int[,] colCantos = new int[2, 2];
                resultadoCantos[] resultados = new resultadoCantos[2];

                // Buscamos col minimo en izquierda
                for (int i = cap.Cols / 2; i >= 0; i--)
                {
                    ushort[] data = new ushort[cap.Rows];
                    cap.Col(i).CopyTo(data);
                    if ((float)data.Where(x => x == 0).Count() / cap.Rows < CompCantos_porcentajeFondo_DetectMinCanto)
                    {
                        colCantos[0, 0] = i;
                        break;
                    }
                }

                // buscamos col maximo en izquierda
                for (int i = colCantos[0, 0]; i <= cap.Cols / 2; i++)
                {
                    ushort[] data = new ushort[cap.Rows];
                    cap.Col(i).CopyTo(data);
                    if ((float)data.Where(x => x == 0).Count() / cap.Rows > CompCantos_porcentajeFondo_DetectMaxCanto)
                    {
                        colCantos[0, 1] = i;
                        break;
                    }
                }

                // Buscamos col minimo en derecha
                for (int i = cap.Cols / 2; i < cap.Cols; i++)
                {
                    ushort[] data = new ushort[cap.Rows];
                    cap.Col(i).CopyTo(data);
                    if ((float)data.Where(x => x == 0).Count() / cap.Rows < CompCantos_porcentajeFondo_DetectMinCanto)
                    {
                        colCantos[1, 0] = i;
                        break;
                    }
                }

                // buscamos col maximo en derecha
                for (int i = colCantos[1, 0]; i >= cap.Cols / 2; i--)
                {
                    ushort[] data = new ushort[cap.Rows];
                    cap.Col(i).CopyTo(data);
                    if ((float)data.Where(x => x == 0).Count() / cap.Rows > CompCantos_porcentajeFondo_DetectMaxCanto)
                    {
                        colCantos[1, 1] = i;
                        break;
                    }
                }

                // sacamos matriz posiciones y ponemos las X con respecto al canto izq
                Mat pos = new Mat();
                CalculaMatrizPosiciones(cap, 2).CopyTo(pos);
                TransfGeomCap(ref pos, 2, false, 0);

                // transformamos las columas en mm (absoluto con repecto al borde izq/inf)
                for (int i = 0; i < colCantos.Length; i++)
                {
                    int col = colCantos[i / 2, i % 2];
                    float[] dataX = new float[cap.Rows];
                    float[] dataZ = new float[cap.Rows];
                    pos.Col(col).Split()[0].CopyTo(dataX);
                    pos.Col(col).Split()[2].CopyTo(dataZ);
                    // Hacemos que los datos en X cuya Z es NaN también sean NaN
                    dataZ = dataZ.Select(x => x * 0).ToArray();
                    dataX = dataX.Zip(dataZ, (x, y) => x + y).Where(x => !float.IsNaN(x)).ToArray();
                    // La medida será la mediana de los valores
                    Array.Sort(dataX);
                    medidasCantos[i / 2, i % 2] = dataX[dataX.Length / 2];
                }

                // transformamos los mm a del lado dch a relativos al canto dch
                medidasCantos[1, 0] = CompCantos_anchoCantoDisco - medidasCantos[1, 0];
                medidasCantos[1, 1] = CompCantos_anchoCantoDisco - medidasCantos[1, 1];


                // Comprobamos las medias
                if (medidasCantos[0, 0] < CompCantos_anchoBandaInf - CompCantos_TolBandaInf) resultados[0] = resultadoCantos.Defecto_Material;
                else if (medidasCantos[0, 1] > CompCantos_anchoBandaInf + CompCantos_TolBandaInf) resultados[0] = resultadoCantos.Exceso_Material;
                else resultados[0] = resultadoCantos.OK;

                if (medidasCantos[1, 0] < CompCantos_anchoBandaSup - CompCantos_TolBandaSup) resultados[1] = resultadoCantos.Defecto_Material;
                else if (medidasCantos[1, 1] > CompCantos_anchoBandaSup + CompCantos_TolBandaSup) resultados[1] = resultadoCantos.Exceso_Material;
                else resultados[1] = resultadoCantos.OK;

                /*
                // Dibujamos los límites de tolerancia
                CvInvoke.CvtColor(cap.Clone(), cap, ColorConversion.Gray2Bgr);

                CvInvoke.Line(cap, new Point(880, 0), new Point(880, cap.Height), new MCvScalar(0, ushort.MaxValue, 0));
                CvInvoke.Line(cap, new Point(900, 0), new Point(900, cap.Height), new MCvScalar(ushort.MaxValue, 0, 0));
                CvInvoke.Line(cap, new Point(917, 0), new Point(917, cap.Height), new MCvScalar(0, 0, ushort.MaxValue));

                CvInvoke.Line(cap, new Point(1134, 0), new Point(1134, cap.Height), new MCvScalar(0, 0, ushort.MaxValue));
                CvInvoke.Line(cap, new Point(1152, 0), new Point(1152, cap.Height), new MCvScalar(ushort.MaxValue, 0, 0));
                CvInvoke.Line(cap, new Point(1171, 0), new Point(1171, cap.Height), new MCvScalar(0, ushort.MaxValue, 0));


                // Dibujamos las medidas detectadas
                CvInvoke.Line(cap, new Point(colCantos[0, 0], 0), new Point(colCantos[0, 0], cap.Height), new MCvScalar(ushort.MaxValue, ushort.MaxValue, 0));
                CvInvoke.Line(cap, new Point(colCantos[0, 1], 0), new Point(colCantos[0, 1], cap.Height), new MCvScalar(ushort.MaxValue, 0, ushort.MaxValue));

                CvInvoke.Line(cap, new Point(colCantos[1, 0], 0), new Point(colCantos[1, 0], cap.Height), new MCvScalar(ushort.MaxValue, ushort.MaxValue, 0));
                CvInvoke.Line(cap, new Point(colCantos[1, 1], 0), new Point(colCantos[1, 1], cap.Height), new MCvScalar(ushort.MaxValue, 0, ushort.MaxValue));

                cap.Save("C:\\Users\\EXEN\\Desktop\\prueba\\" + ID.ToString() + ".tif");
                */


                return resultados;
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción comprobando cantos: " + e.Message);

                medidasCantos = new float[0,0];
                return new resultadoCantos[2];
            }
        }

        /// <summary>
        /// Con la imagen del perfilometro 50U1 saca el centro de los taladros para 
        /// alinear las capturas y generar una máscara para los agujeros
        /// </summary>
        public static analisisTaladros MideTaladrosINS1(Mat captura)
        {
            try
            {
                string titulo;
                int AltoCap = captura.Height;
                int AnchoCap = captura.Width;
                analisisTaladros analisis = new analisisTaladros();
                analisis.numTaladros = 0;
                analisis.diam = new double[0];
                analisis.alto = new double[0];
                analisis.ancho = new double[0];
                analisis.circul = new double[0];
                analisis.posX = new double[0];
                analisis.posY = new double[0];

                // Mostramos la imagen cargada
                titulo = "POR FUNCION " +
                    "escalada factorAncho=" +
                    factorAncho.ToString() +
                    " factorAlto=" + factorAlto.ToString();
                //MostrarImagenReducida(captura, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos la ImgROI de agujeros
                Agujeros1_ROI_Busqueda.Height = captura.Rows;
                Mat zonaAgujeros = new Mat(captura, Agujeros1_ROI_Busqueda);
                //captura.Dispose();


                // La mostramos
                titulo = "ROI AGUJEROS";
                //MostrarImagenReducida(zonaAgujeros, -1, factorAncho * 2, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos la moda en X y Z de cada columna de la ROI
                float[] Xcol = new float[AnchoCap];
                float[] Zcol = new float[AnchoCap];

                Mat pos = CalculaMatrizPosiciones(captura, 1);
                Mat posX = pos.Split()[0];
                Mat posZ = pos.Split()[2];
                pos.Dispose();

                for (int i = 0; i < AnchoCap; i ++)
                {
                    float[] dataColX = new float[AltoCap];
                    float[] dataColZ = new float[AltoCap];

                    posX.Col(i).CopyTo(dataColX);
                    posZ.Col(i).CopyTo(dataColZ);

                    Array.Sort(dataColX);
                    Array.Sort(dataColZ);

                    Xcol[i] = dataColX[dataColX.Length / 2];
                    Zcol[i] = dataColZ[dataColZ.Length / 2];
                }


                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos gradientes de la imagen y binarizamos para un rango determinado

                // Analizamos los gradientes de la imagen con un filtro convolucional
                Mat gradAgujeros = new Mat(zonaAgujeros.Rows, zonaAgujeros.Cols, DepthType.Cv32F, 1);
                float[] kernelData = { -1, -1, 0, 1, 1 };
                Mat kernelGradientes = CvInvoke.GetStructuringElement(ElementShape.Rectangle,
                    new System.Drawing.Size(kernelData.Length, 1),
                    new System.Drawing.Point(-1, -1));


                kernelGradientes.ConvertTo(kernelGradientes, DepthType.Cv32F);
                kernelGradientes.SetTo(kernelData);

                // Aplicar el filtro convolucional
                CvInvoke.Filter2D(zonaAgujeros, gradAgujeros, kernelGradientes, new System.Drawing.Point(-1, -1));
                //zonaAgujeros.Dispose();

                // La mostramos
                titulo = "GRAD";
                //MostrarImagenReducida(gradAgujeros, -1, factorAncho * 2, factorAlto, titulo);




                // Nos quedamos con un rango de valores y binarizamos
                Mat gradAgujerosBin = new Mat();
                CvInvoke.InRange(gradAgujeros,
                    new ScalarArray(new MCvScalar(Agujeros1_GradMin)),
                    new ScalarArray(new MCvScalar(Agujeros1_GradMax)),
                    gradAgujerosBin);
                gradAgujeros.Dispose();

                // La mostramos
                titulo = "BIN GRAD TENDENCIA";
                //MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Invertimos la imagen para capturar mejor la información de los agujeros
                CvInvoke.BitwiseNot(gradAgujerosBin, gradAgujerosBin);

                // La mostramos
                titulo = "GRAD AGUJEROS INVERT.";
                //MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);


                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Apertura y cierre con kernel circular para homogeneidad
                Mat kernel1 = CvInvoke.GetStructuringElement(ElementShape.Ellipse,
                    new System.Drawing.Size(7, 7),
                    new System.Drawing.Point(-1, -1));

                CvInvoke.Erode(gradAgujerosBin, gradAgujerosBin, kernel1,
                    new System.Drawing.Point(-1, -1),
                    Agujeros1_IterAperturaCierre,
                    BorderType.Default,
                    new MCvScalar(255));
                CvInvoke.Dilate(gradAgujerosBin, gradAgujerosBin, kernel1,
                    new System.Drawing.Point(-1, -1),
                    Agujeros1_IterAperturaCierre,
                    BorderType.Default,
                    new MCvScalar(255));

                // La mostramos
                titulo = "TRAS APERTURA";
                //MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);


                CvInvoke.Dilate(gradAgujerosBin, gradAgujerosBin, kernel1,
                    new System.Drawing.Point(-1, -1),
                    Agujeros1_IterAperturaCierre,
                    BorderType.Default,
                    new MCvScalar(255));
                CvInvoke.Erode(gradAgujerosBin, gradAgujerosBin, kernel1,
                    new System.Drawing.Point(-1, -1),
                    Agujeros1_IterAperturaCierre,
                    BorderType.Default,
                    new MCvScalar(255));


                // La mostramos
                titulo = "TRAS CIERRE";
                //MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los circulos de la imagen

                // Sacamos las estadisticas de sus componentes
                Mat componentes = new Mat();
                Mat marcos = new Mat();
                Mat centros = new Mat();

                // En las estadisticas, las filas son los componentes y las columnas las estadisticas:
                // 0-> cv2.CC_STAT_LEFT The leftmost(x) coordinate which is the inclusive start of the bounding box in the horizontal direction.
                // 1-> cv2.CC_STAT_TOP The topmost(y) coordinate which is the inclusive start of the bounding box in the vertical direction.
                // 2-> cv2.CC_STAT_WIDTH The horizontal size of the bounding box
                // 3-> cv2.CC_STAT_HEIGHT The vertical size of the bounding box
                // 4-> cv2.CC_STAT_AREA The total area(in pixels) of the connected component
                //CvInvoke.ConnectedComponentsWithStats(gradAgujerosBin, componentes, marcos, centros);

                bool AgujeroPartido = false;
                int framesDesplz = 0;
                int iter = 0;
                do
                {
                    // Evaluamos las iteraciones que llevamos para no entrar en bucle infinito
                    iter++;
                    if (iter > Agujeros1_IterMaxAgujeroPartido)
                        throw new Exception("Iteraciones excedidas corrigiendo Agujero Partido");

                    // Sacamos los componentes de la imagen
                    CvInvoke.ConnectedComponentsWithStats(gradAgujerosBin, componentes, marcos, centros);

                    // Suponemos que no hay agujero partido
                    AgujeroPartido = false;

                    // Recorremos los componentes para buscar AgujeroPartido
                    for (int i = 0; i < marcos.Rows; i++)
                    {
                        // sacamos los datos de análisis del componente
                        int[] area = new int[1];
                        int[] alto = new int[1];
                        double[] centroY = new double[1];

                        marcos.Row(i).Col(4).CopyTo<int>(area);
                        marcos.Row(i).Col(3).CopyTo<int>(alto);
                        centros.Row(i).Col(1).CopyTo<double>(centroY);

                        if (area[0] >= (Agujeros1_AreaMinComp * AltoCap * AnchoCap) &&
                           area[0] <= (Agujeros1_AreaMaxComp * AltoCap * AnchoCap) &&    // discriminamos sólo agujeros
                            (centroY[0] <= alto[0] ||         // el pirimer agujero no es continuo
                            centroY[0] >= AltoCap - alto[0])) // el ultimo agujero no es continuo
                        {
                            // Subimos la bandera de repetir el proceso
                            AgujeroPartido = true;

                            // desplazamos los frames hacia abajo (subiendo los ultimos) lo suficiente
                            // para que no se vuelva a cumplir la condición con este agujero

                            // Sacamos el nº de frames a desplazar
                            int dplz_temp = 0;
                            if (centroY[0] <= alto[0]) dplz_temp = alto[0] - (int)centroY[0];
                            else dplz_temp = alto[0];

                            framesDesplz += dplz_temp;

                            // Dividimos la imagen en dos
                            Mat img1 = new Mat(gradAgujerosBin,
                                new Rectangle(0, 0, gradAgujerosBin.Cols, gradAgujerosBin.Rows - dplz_temp));
                            Mat img2 = new Mat(gradAgujerosBin,
                                new Rectangle(0, gradAgujerosBin.Rows - dplz_temp, gradAgujerosBin.Cols, dplz_temp));

                            // Las concatenamos
                            gradAgujerosBin = new Mat();
                            CvInvoke.VConcat(img2, img1, gradAgujerosBin);
                            img1.Dispose();
                            img2.Dispose();

                        }
                    }
                } while (AgujeroPartido);

                // La mostramos
                titulo = "IMAGEN SIN AGUJERO PARTIDO";
                //MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);


                // Inicializamos el número de taladros detectados
                analisis.numTaladros = 0;

                // Analizamos componentes individualmente
                for (int i = 1; i < marcos.Rows; i++)
                {
                    // sacamos el area del componente
                    int[] area = new int[1];
                    int[] ancho = new int[1];

                    marcos.Row(i).Col(2).CopyTo(ancho);

                    marcos.Row(i).Col(4).CopyTo<int>(area);

                    // Si su area está dentro de los límites
                    if (area[0] >= (Agujeros1_AreaMinComp * AltoCap * AnchoCap) &&
                        area[0] <= (Agujeros1_AreaMaxComp * AltoCap * AnchoCap) &&
                        ancho[0] < Agujeros1_ROI_Busqueda.Width)
                    {
                        // Cargamos el ancho ya calculado
                        analisis.ancho = analisis.ancho.Append(ancho[0]).ToArray();

                        // Generamos una imagen del componente aislado
                        Mat Img_temp = new Mat();
                        CvInvoke.InRange(componentes,
                            new ScalarArray(new MCvScalar(i)),
                            new ScalarArray(new MCvScalar(i)),
                            Img_temp);


                        // Analizamos los contornos del componente aislado
                        VectorOfVectorOfPoint contornos = new VectorOfVectorOfPoint();
                        CvInvoke.FindContours(Img_temp.Clone(), contornos, new Mat(),
                            RetrType.Tree, ChainApproxMethod.ChainApproxNone);

                        // Analizamos los contornos detectados para quedarnos con el de mayor tamaño
                        double perimMasGrande = 0;
                        int indiceCont = 0;
                        // Buscamos el indice del más grande
                        for (int k = 0; k < contornos.Size; k++)
                        {

                            ////////////////////////////////////////
                            /*
                            // Les dibujamos
                            Mat imgcolor = new Mat();
                            Mat imgcolor2 = new Mat();
                            CvInvoke.CvtColor(gradAgujerosBin, imgcolor, ColorConversion.Gray2Bgr);
                            CvInvoke.CvtColor(gradAgujerosBin, imgcolor2, ColorConversion.Gray2Bgr);
                            CvInvoke.DrawContours(imgcolor, contornos, k, new MCvScalar(0, 0, 255), 20);
                            int[] marco = new int[4];
                            marcos.Row(i).CopyTo(marco);
                            CvInvoke.Rectangle(imgcolor2,
                                new Rectangle(marco[0], marco[1], marco[2], marco[3]),
                                new MCvScalar(255, 0, 0), 10);

                            //MostrarImagenReducida(imgcolor, -1, factorAncho * 2, factorAlto, "Contorno detectado");
                            //MostrarImagenReducida(imgcolor2, -1, factorAncho * 2, factorAlto, "Rectangulo detectado");
                            CvInvoke.WaitKey();
                            */
                            ////////////////////////////////////////


                            double perim = CvInvoke.ArcLength(contornos[k], true);
                            if (perim > perimMasGrande)
                            {
                                perimMasGrande = perim;
                                indiceCont = k;
                            }
                        }

                        // Sacamos circularidad
                        double areaCont = CvInvoke.ContourArea(contornos[indiceCont]);
                        analisis.circul = analisis.circul.Append((4 * Math.PI * areaCont) / Math.Pow(perimMasGrande, 2)).ToArray();

                        // Sacamos posicion del centro del componente
                        double[] posX_temp = new double[1];
                        double[] posY_temp = new double[1];

                        centros.Row(i).Col(0).CopyTo(posX_temp);
                        centros.Row(i).Col(1).CopyTo(posY_temp);

                        analisis.posX = analisis.posX.Append(posX_temp[0] + Agujeros1_ROI_Busqueda.X).ToArray();
                        analisis.posY = analisis.posY.Append(posY_temp[0] - framesDesplz).ToArray();

                        // Sacamos diámetro a partir del rectángulo que
                        // contiene el componente
                        int[] alto = new int[1];
                        marcos.Row(i).Col(3).CopyTo(alto);
                        analisis.alto = analisis.alto.Append(alto[0]).ToArray();

                        int colInicio = (int)(analisis.posX[analisis.numTaladros] - ancho[0] / 2);
                        int colFin = (int)(analisis.posX[analisis.numTaladros] + ancho[0] / 2);
                        PointF p1 = new PointF(Xcol[colInicio], Zcol[colInicio]);
                        PointF p2 = new PointF(Xcol[colFin], Zcol[colFin]);
                        analisis.diam = analisis.diam.Append(dstPtos2D_Cart(p1, p2)).ToArray();

                        // Incrementamos el numero de taladros detectados
                        analisis.numTaladros++;
                    }
                }

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                return analisis;
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción midiendo taladros Estación 1: " + e.Message);

                return new analisisTaladros();
            }
            
            
        }

        private static int BuscaAvellanadosINS1(Mat captura)
        {
            try
            {
                // Si la img del avellanado no está cargada, la cargamos
                if (ImgAvellanado == null || ImgAvellanado.DataPointer == IntPtr.Zero)
                {
                    ImgAvellanado = CvInvoke.Imread(path_pat + "\\capMedia\\avellanado.tif", ImreadModes.AnyDepth);
                }

                // Transformamos la captura para poder utilzar la funcion
                if (ImgAvellanado.Depth != DepthType.Cv32F) ImgAvellanado.ConvertTo(ImgAvellanado, DepthType.Cv32F);
                captura.ConvertTo(captura, DepthType.Cv32F);

                int NumAvellanados = 0;
                double[] maxVal;
                do
                {
                    // Buscamos el avelllanado en la captura
                    Mat result = new Mat();
                    CvInvoke.MatchTemplate(captura, ImgAvellanado, result, TemplateMatchingType.CcoeffNormed);

                    // Analizamos que la coincidencia sea superior al umbralInferior
                    result.MinMax(out _, out maxVal, out _, out Point[] maxPos);
                    if (maxVal[0] < Agujeros1_PorcentajeCoincidenciaAvell) break;

                    // Si pasa el umbralInferior, incrementamos el contaje
                    NumAvellanados++;

                    // Elminamos esa coincidencia
                    CvInvoke.Rectangle(captura, new Rectangle(maxPos[0], Agujeros1_ROI_Avellanado.Size), new MCvScalar(0), -1);

                } while (maxVal[0] >= Agujeros1_PorcentajeCoincidenciaAvell);


                return NumAvellanados;

            }
            catch (Exception ex)
            {
                aux.AnadirAlarma("Excepción buscando avellanados: " + ex.Message);

                return 0;
            }
        }
        
        private static int BuscaAvellanadosINS1_old(Mat captura)
        {
            try
            {
                
                // Si la img del avellanado no está cargada, la cargamos
                if (ImgAvellanado == null || ImgAvellanado.DataPointer == IntPtr.Zero)
                {
                    ImgAvellanado = CvInvoke.Imread(path_pat + "\\capMedia\\avellanado.tif", ImreadModes.AnyDepth);
                }

                // Transformamos la captura para poder utilzar la funcion
                if (ImgAvellanado.Depth != DepthType.Cv32F) ImgAvellanado.ConvertTo(ImgAvellanado, DepthType.Cv32F);
                captura.ConvertTo(captura, DepthType.Cv32F);

                // Buscamos el avelllanado en la captura
                Mat result = new Mat();
                CvInvoke.MatchTemplate(captura, ImgAvellanado, result, TemplateMatchingType.CcoeffNormed);

                // Analizamos que la coincidencia sea superior al umbralInferior
                result.MinMax(out _, out double[] maxVal, out _, out Point[] maxPos);
                if (maxVal[0] < Agujeros1_PorcentajeCoincidenciaAvell) return 0;

                // Si pasa el umbralInferior, elminamos esa coincidencia y repetimos
                CvInvoke.Rectangle(captura, new Rectangle(maxPos[0], Agujeros1_ROI_Avellanado.Size), new MCvScalar(0), -1);
                CvInvoke.MatchTemplate(captura, ImgAvellanado, result, TemplateMatchingType.CcoeffNormed);
                result.MinMax(out _, out maxVal, out _, out _);

                if (maxVal[0] < Agujeros1_PorcentajeCoincidenciaAvell) return 1;
                else return 2;

            }
            catch (Exception ex)
            {
                aux.AnadirAlarma("Excepción buscando avellanados: " + ex.Message);

                return 0;
            }
        }

        /// <summary>
        /// Con la imagen del perfilometro 60U1 analiza los taladros del disco
        /// </summary>
        private static analisisTaladros MideTaladrosINS2(Mat captura)
        {
            try
            {

                string titulo;
                int AltoCap = captura.Height;
                int AnchoCap = captura.Width;
                analisisTaladros analisis = new analisisTaladros();
                analisis.numTaladros = 0;
                analisis.diam = new double[0];
                analisis.alto = new double[0];
                analisis.ancho = new double[0];
                analisis.circul = new double[0];
                analisis.posX = new double[0];
                analisis.posY = new double[0];

                // Mostramos la imagen cargada
                titulo = "POR FUNCION " +
                    "escalada factorAncho=" +
                    factorAncho.ToString() +
                    " factorAlto=" + factorAlto.ToString();
                //MostrarImagenReducida(captura, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Filtrar para suavizar zonas de agujeros
                captura = FiltroMediana(captura, Agujeros2_KernelMediana, Agujeros2_IterMediana);


                // La mostramos
                titulo = "FILTRADA CON KERNEL " + Agujeros2_KernelMediana +
                    " Y " + Agujeros2_IterMediana + " ITERACIONES.";
                //MostrarImagenReducida(captura, -1, factorAncho, factorAlto, titulo);
                //captura.Save(aux.pathResultadosDebug + "\\filtrada.tif");

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos la ImgROI de agujeros
                Agujeros2_ROI_Busqueda.Height = captura.Rows;
                Mat zonaAgujeros = new Mat(captura, Agujeros2_ROI_Busqueda);
                //captura.Dispose();

                // La mostramos
                titulo = "ROI AGUJEROS";
                //MostrarImagenReducida(zonaAgujeros, -1, factorAncho * 2, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


                // Sacamos la moda en X y Z de cada columna de la ROI
                float[] Xcol = new float[AnchoCap];
                float[] Zcol = new float[AnchoCap];

                Mat pos = CalculaMatrizPosiciones(captura, 1);
                Mat posX = pos.Split()[0];
                Mat posZ = pos.Split()[2];
                pos.Dispose();

                for (int i = 0; i < AnchoCap; i++)
                {
                    float[] dataColX = new float[AltoCap];
                    float[] dataColZ = new float[AltoCap];

                    posX.Col(i).CopyTo(dataColX);
                    posZ.Col(i).CopyTo(dataColZ);

                    Array.Sort(dataColX);
                    Array.Sort(dataColZ);

                    Xcol[i] = dataColX[dataColX.Length / 2];
                    Zcol[i] = dataColZ[dataColZ.Length / 2];
                }

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Hallamos la media de la primera columna y eliminamos todos los valores inferiores
                // Para eliminar las garras


                Mat primeraCol_Mat = new Mat();
                int[] primeraCol = new int[zonaAgujeros.Rows];
                int valorMin;

                // Cargamos la primera columna en matriz auxiliar
                zonaAgujeros.Col(0).CopyTo(primeraCol_Mat);
                // Hacemos de tipo int la variable aux
                primeraCol_Mat.ConvertTo(primeraCol_Mat, DepthType.Cv32S);
                // Volcamos datos en vector
                primeraCol_Mat.CopyTo(primeraCol);
                // Liberamos memoria
                primeraCol_Mat.Dispose();
                // Hallamos minimo
                valorMin = primeraCol.Min();

                // Ponemos a 0 los valores inferiores al minimo
                CvInvoke.Threshold(zonaAgujeros, zonaAgujeros, valorMin, 0, ThresholdType.ToZero);


                // La mostramos
                titulo = "QUITANDO MINIMOS ";
                //MostrarImagenReducida(zonaAgujeros, -1, factorAncho * 2, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos gradientes de la imagen y sólo nos quedamos con los positivos de cierto rango (las zonas planas)

                // Analizamos los gradientes de la imagen con un filtro convolucional
                Mat gradAgujeros = new Mat(zonaAgujeros.Rows, zonaAgujeros.Cols, DepthType.Cv16U, 1);
                float[] kernelData = { -1, -1, 0, 1, 1 };
                Mat kernelGradientes = CvInvoke.GetStructuringElement(ElementShape.Rectangle,
                    new System.Drawing.Size(kernelData.Length, 1),
                    new System.Drawing.Point(-1, -1));


                kernelGradientes.ConvertTo(kernelGradientes, DepthType.Cv32F);
                kernelGradientes.SetTo(kernelData);


                // Aplicar el filtro convolucional
                CvInvoke.Filter2D(zonaAgujeros, gradAgujeros, kernelGradientes, new System.Drawing.Point(-1, -1));
                zonaAgujeros.Dispose();



                // Nos quedamos con un rango de valores y binarizamos
                Mat gradAgujerosBin = new Mat();
                CvInvoke.InRange(gradAgujeros,
                    new ScalarArray(new MCvScalar(Agujeros2_GradMin)),
                    new ScalarArray(new MCvScalar(Agujeros2_GradMax)),
                    gradAgujerosBin);
                gradAgujeros.Dispose();

                // La mostramos
                titulo = "BIN GRAD TENDENCIA";
                //MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Invertimos la imagen para capturar mejor la información de los agujeros
                CvInvoke.BitwiseNot(gradAgujerosBin, gradAgujerosBin);

                // La mostramos
                titulo = "GRAD AGUJEROS INVERT.";
                //MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);


                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Apertura con kernel circular para homogeneidad
                Mat kernel1 = CvInvoke.GetStructuringElement(ElementShape.Ellipse,
                    new System.Drawing.Size(7, 7),
                    new System.Drawing.Point(-1, -1));

                CvInvoke.Erode(gradAgujerosBin, gradAgujerosBin, kernel1,
                    new System.Drawing.Point(-1, -1),
                    Agujeros2_IterAperturaCierre,
                    BorderType.Default,
                    new MCvScalar(255));
                CvInvoke.Dilate(gradAgujerosBin, gradAgujerosBin, kernel1,
                    new System.Drawing.Point(-1, -1),
                    Agujeros2_IterAperturaCierre,
                    BorderType.Default,
                    new MCvScalar(255));

                // La mostramos
                titulo = "TRAS APERTURA";
                //MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);


                CvInvoke.Dilate(gradAgujerosBin, gradAgujerosBin, kernel1,
                    new System.Drawing.Point(-1, -1),
                    Agujeros2_IterAperturaCierre,
                    BorderType.Default,
                    new MCvScalar(255));
                CvInvoke.Erode(gradAgujerosBin, gradAgujerosBin, kernel1,
                    new System.Drawing.Point(-1, -1),
                    Agujeros2_IterAperturaCierre,
                    BorderType.Default,
                    new MCvScalar(255));


                // La mostramos
                titulo = "TRAS CIERRE";
                //MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los circulos de la imagen

                // Sacamos las estadisticas de sus componentes
                Mat componentes = new Mat();
                Mat marcos = new Mat();
                Mat centros = new Mat();

                // En las estadisticas, las filas son los componentes y las columnas las estadisticas:
                // 0-> cv2.CC_STAT_LEFT The leftmost(x) coordinate which is the inclusive start of the bounding box in the horizontal direction.
                // 1-> cv2.CC_STAT_TOP The topmost(y) coordinate which is the inclusive start of the bounding box in the vertical direction.
                // 2-> cv2.CC_STAT_WIDTH The horizontal size of the bounding box
                // 3-> cv2.CC_STAT_HEIGHT The vertical size of the bounding box
                // 4-> cv2.CC_STAT_AREA The total area(in pixels) of the connected component
                //CvInvoke.ConnectedComponentsWithStats(gradAgujerosBin, componentes, marcos, centros);

                bool AgujeroPartido = false;
                int framesDesplz = 0;
                int iter = 0;
                do
                {
                    // Evaluamos las iteraciones que llevamos para no entrar en bucle infinito
                    iter++;
                    if (iter > Agujeros2_IterMaxAgujeroPartido)
                        throw new Exception("Iteraciones excedidas corrigiendo Agujero Partido");

                    // Sacamos los componentes de la imagen
                    CvInvoke.ConnectedComponentsWithStats(gradAgujerosBin, componentes, marcos, centros);

                    // Suponemos que no hay agujero partido
                    AgujeroPartido = false;

                    // Recorremos los componentes para buscar AgujeroPartido
                    for (int i = 0; i < marcos.Rows; i++)
                    {
                        // sacamos los datos de análisis del componente
                        int[] area = new int[1];
                        int[] alto = new int[1];
                        double[] centroY = new double[1];

                        marcos.Row(i).Col(4).CopyTo<int>(area);
                        marcos.Row(i).Col(3).CopyTo<int>(alto);
                        centros.Row(i).Col(1).CopyTo<double>(centroY);

                        if (area[0] >= (Agujeros2_AreaMinComp * AltoCap * AnchoCap) &&
                           area[0] <= (Agujeros2_AreaMaxComp * AltoCap * AnchoCap) &&    // discriminamos sólo agujeros
                            (centroY[0] <= alto[0] ||         // el primer agujero no es continuo
                            centroY[0] >= AltoCap - alto[0])) // el ultimo agujero no es continuo
                        {
                            // Subimos la bandera de repetir el proceso
                            AgujeroPartido = true;

                            // desplazamos los frames hacia abajo (subiendo los ultimos) lo suficiente
                            // para que no se vuelva a cumplir la condición con este agujero

                            // Sacamos el nº de frames a desplazar
                            int dplz_temp = 0;
                            if (centroY[0] <= alto[0]) dplz_temp = alto[0] - (int)centroY[0];
                            else dplz_temp = alto[0]; // lo evaluamos así para asegurar que el agujero sea continuo

                            framesDesplz += dplz_temp;

                            // Dividimos la imagen en dos
                            Mat img1 = new Mat(gradAgujerosBin,
                                new Rectangle(0, 0, gradAgujerosBin.Cols, gradAgujerosBin.Rows - dplz_temp));
                            Mat img2 = new Mat(gradAgujerosBin,
                                new Rectangle(0, gradAgujerosBin.Rows - dplz_temp, gradAgujerosBin.Cols, dplz_temp));

                            // Las concatenamos
                            gradAgujerosBin = new Mat();
                            CvInvoke.VConcat(img2, img1, gradAgujerosBin);
                            img1.Dispose();
                            img2.Dispose();

                        }
                    }
                } while (AgujeroPartido);

                // La mostramos
                titulo = "IMAGEN SIN AGUJERO PARTIDO";
                //MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);


                // Inicializamos el número de taladros detectados
                analisis.numTaladros = 0;

                // Analizamos componentes individualmente
                for (int i = 1; i < marcos.Rows; i++)
                {
                    // sacamos el area del componente
                    int[] area = new int[1];
                    int[] ancho = new int[1];
                    marcos.Row(i).Col(2).CopyTo(ancho);
                    marcos.Row(i).Col(4).CopyTo<int>(area);

                    // Si su area está dentro de los límites
                    if (area[0] >= (Agujeros2_AreaMinComp * AltoCap * AnchoCap) &&
                        area[0] <= (Agujeros2_AreaMaxComp * AltoCap * AnchoCap) &&
                        ancho[0] < Agujeros2_ROI_Busqueda.Width)
                    {
                        // Cargamso el ancho ya calcualdo
                        analisis.ancho = analisis.ancho.Append(ancho[0]).ToArray();

                        // Generamos una imagen del componente aislado
                        Mat Img_temp = new Mat();
                        CvInvoke.InRange(componentes,
                            new ScalarArray(new MCvScalar(i)),
                            new ScalarArray(new MCvScalar(i)),
                            Img_temp);


                        // Analizamos los contornos del componente aislado
                        VectorOfVectorOfPoint contornos = new VectorOfVectorOfPoint();
                        CvInvoke.FindContours(Img_temp.Clone(), contornos, new Mat(),
                            RetrType.Tree, ChainApproxMethod.ChainApproxNone);

                        // Analizamos los contornos detectados para quedarnos con el de mayor tamaño
                        double perimMasGrande = 0;
                        int indiceCont = 0;
                        // Buscamos el indice del más grande
                        for (int k = 0; k < contornos.Size; k++)
                        {

                            ////////////////////////////////////////
                            /*
                            // Les dibujamos
                            Mat imgcolor = new Mat();
                            Mat imgcolor2 = new Mat();
                            CvInvoke.CvtColor(gradAgujerosBin, imgcolor, ColorConversion.Gray2Bgr);
                            CvInvoke.CvtColor(gradAgujerosBin, imgcolor2, ColorConversion.Gray2Bgr);
                            CvInvoke.DrawContours(imgcolor, contornos, k, new MCvScalar(0, 0, 255), 20);
                            int[] marco = new int[4];
                            marcos.Row(i).CopyTo(marco);
                            CvInvoke.Rectangle(imgcolor2,
                                new Rectangle(marco[0], marco[1], marco[2], marco[3]),
                                new MCvScalar(255, 0, 0), 10);

                            //MostrarImagenReducida(imgcolor, -1, factorAncho * 2, factorAlto, "Contorno detectado");
                            //MostrarImagenReducida(imgcolor2, -1, factorAncho * 2, factorAlto, "Rectangulo detectado");
                            CvInvoke.WaitKey();
                            */
                            ////////////////////////////////////////


                            double perim = CvInvoke.ArcLength(contornos[k], true);
                            if (perim > perimMasGrande)
                            {
                                perimMasGrande = perim;
                                indiceCont = k;
                            }
                        }

                        // Sacamos circularidad
                        double areaCont = CvInvoke.ContourArea(contornos[indiceCont]);
                        analisis.circul = analisis.circul.Append((4 * Math.PI * areaCont) / Math.Pow(perimMasGrande, 2)).ToArray();

                        // Sacamos posicion del centro del componente
                        double[] posX_temp = new double[1];
                        double[] posY_temp = new double[1];

                        centros.Row(i).Col(0).CopyTo(posX_temp);
                        centros.Row(i).Col(1).CopyTo(posY_temp);

                        analisis.posX = analisis.posX.Append(posX_temp[0] + Agujeros2_ROI_Busqueda.X).ToArray();
                        analisis.posY = analisis.posY.Append(posY_temp[0] - framesDesplz).ToArray();

                        // Sacamos diámetro a partir del rectángulo que
                        // contiene el componente
                        int[] alto = new int[1];
                        marcos.Row(i).Col(3).CopyTo(alto);
                        analisis.alto = analisis.alto.Append(alto[0]).ToArray();

                        int colInicio = (int)(analisis.posX[analisis.numTaladros] - ancho[0] / 2);
                        int colFin = (int)(analisis.posX[analisis.numTaladros] + ancho[0] / 2);

                        PointF p1 = new PointF(Xcol[colInicio], Zcol[colInicio]);
                        PointF p2 = new PointF(Xcol[colFin], Zcol[colFin]);
                        analisis.diam = analisis.diam.Append(dstPtos2D_Cart(p1, p2)).ToArray();
                        
                        // Incrementamos el numero de taladros detectados
                        analisis.numTaladros++;
                    }
                }

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                return analisis;
            }
            catch (Exception e)
            { 
                throw new Exception("Excepción capturada midiendo taladros INS2:\n" + e.Message);
            }
        }

        private static void analizaTaladros_INS1(ref analisisTaladros tal, int filasCap)
        {
            try
            {
                // TRATAMIENTO RESULTADO TALADROS SOBREESCRITURA

                // Comparamos resultPoros con patrón para saber si okey
                tal.result = resultTal.OK;

                if (patron_refNumTal != tal.numTaladros) tal.result = resultTal.Numero_NOK;
                for (int i = 0; tal.result == resultTal.OK && i < tal.numTaladros; i++)
                {
                    // Ignoramos los avellanados
                    if (i == 2 || i == 5) continue;

                    if (Math.Abs(tal.posX[i] - patron_posXref_TalSup) > patron_ExcentMaxTalSup) tal.result = resultTal.Excentricidad_NOK;

                    float dist;
                    if (i != tal.numTaladros - 1)
                        dist = (float)(tal.posY[i + 1] - tal.posY[i]) / filasCap * 360f;
                    else
                        dist = (float)(tal.posY[0] + (filasCap - tal.posY[i])) / filasCap * 360f;
                    if ((i == 0 || i == 3 || i == 6)
                        && Math.Abs(dist - patron_RefDistTalSupGrande) > patron_TolerDistTalSup)
                        tal.result = resultTal.Distancia_NOK;
                    if ((i == 1 || i == 4)
                        && Math.Abs(dist - patron_RefDistTalSupPeque) > patron_TolerDistTalSup)
                        tal.result = resultTal.Distancia_NOK;

                    if (Math.Abs(tal.circul[i] - patron_RefCirculTalSup) > patron_TolerCirculTalSup)
                        tal.result = resultTal.Circularidad_NOK;

                    if (Math.Abs(tal.diam[i] - patron_RefDiamTalSup) > patron_TolerDiamTalSup)
                        tal.result = resultTal.Diametro_NOK;
                }

                // TRATAMIENTO RESULTADO TALADROS SIN SOBREESCRITURA
                 
                tal.resultado = ResTal.SinResultado;
                if (patron_refNumTal != tal.numTaladros) tal.resultado |= ResTal.Numero_NOK;
                for (int i = 0; i < tal.numTaladros; i++)
                {
                    // Ignoramos los avellanados
                    if (i == 2 || i == 5) continue;

                    if (Math.Abs(tal.posX[i] - patron_posXref_TalSup) > patron_ExcentMaxTalSup) tal.resultado |= ResTal.Excentricidad_NOK;

                    float dist;
                    if (i != tal.numTaladros - 1)
                        dist = (float)(tal.posY[i + 1] - tal.posY[i]) / filasCap * 360f;
                    else
                        dist = (float)(tal.posY[0] + (filasCap - tal.posY[i])) / filasCap * 360f;
                    if ((i == 0 || i == 3 || i == 6)
                        && Math.Abs(dist - patron_RefDistTalSupGrande) > patron_TolerDistTalSup)
                        tal.resultado |= ResTal.Distancia_NOK;
                    if ((i == 1 || i == 4)
                        && Math.Abs(dist - patron_RefDistTalSupPeque) > patron_TolerDistTalSup)
                        tal.resultado |= ResTal.Distancia_NOK;

                    if (Math.Abs(tal.circul[i] - patron_RefCirculTalSup) > patron_TolerCirculTalSup)
                        tal.resultado |= ResTal.Circularidad_NOK;

                    if (Math.Abs(tal.diam[i] - patron_RefDiamTalSup) > patron_TolerDiamTalSup)
                        tal.resultado |= ResTal.Diametro_NOK;
                }

                //Si llego al final sin tener ningún NOK, el disco es OK
                if (tal.resultado == 0) tal.resultado = ResTal.OK;
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción analizando taladros Estación 1: " + e.Message);
            }

        }

        private static void analizaTaladros_INS2(ref analisisTaladros tal, int filasCap)
        {
            try
            {
                // Comparamos resultPoros con patrón para saber si okey
                tal.result = resultTal.OK;

                if (patron_refNumTal != tal.numTaladros) tal.result = resultTal.Numero_NOK;
                else
                {
                    for (int i = 0; i < tal.numTaladros; i++)
                    {
                        if (Math.Abs(tal.posX[i] - patron_posXref_TalInf) > patron_ExcentMaxTalInf)
                            tal.result = resultTal.Excentricidad_NOK;

                        float dist;
                        if (i != tal.numTaladros - 1)
                            dist = (float)(tal.posY[i + 1] - tal.posY[i]) / filasCap * 360f;
                        else
                            dist = (float)(tal.posY[0] + (filasCap - tal.posY[i])) / filasCap * 360f;
                        if ((i == 0 || i == 3 || i == 6) &&
                            Math.Abs(dist - patron_RefDistTalInfGrande) > patron_TolerDistTalInf)
                            tal.result = resultTal.Distancia_NOK;
                        if ((i == 1 || i == 2 || i == 4 || i == 5) &&
                            Math.Abs(dist - patron_RefDistTalInfPeque) > patron_TolerDistTalInf)
                            tal.result = resultTal.Distancia_NOK;

                        if (Math.Abs(tal.circul[i] - patron_RefCirculTalInf) > patron_TolerCirculTalInf)
                            tal.result = resultTal.Circularidad_NOK;




                        if ((i == 2 || i == 5) &&
                            Math.Abs(tal.diam[i] - patron_RefDiamTalInf_Peque) > patron_TolerDiamTalInf_Peque)
                            tal.result = resultTal.Diametro_NOK;
                        if ((i != 2 && i != 5) &&
                            Math.Abs(tal.diam[i] - patron_RefDiamTalInf_Grande) > patron_TolerDiamTalInf_Grande)
                            tal.result = resultTal.Diametro_NOK;
                    }
                }
            }
            catch (Exception ex)
            {
                throw new Exception("Excepción capturada analizando taladros INS2:\n" + ex.Message);
            }
        }

        private static resultadoDiam analizaDiam(double[] datos, double diam, double TolDiam, double ExcentMax)
        {
            bool diamNOK = false;
            bool excentNOK = false;
            if (Math.Abs(datos[0] - diam) > TolDiam) diamNOK = true;
            if (datos[1] > ExcentMax) excentNOK = true;

            if (diamNOK && !excentNOK) return resultadoDiam.DiamNOK;
            if (!diamNOK && excentNOK) return resultadoDiam.Excentrico;
            if (diamNOK && excentNOK) return resultadoDiam.DiamNOK_y_Excent;
            return resultadoDiam.OK;
        }

        /// <summary>
        /// SÓLO VALIDO PARA LA IMAGEN DE RANGOS.
        /// Función que emplea un identificador hampel para sustituir
        /// valores atípicos por la mediana de la zona de cálculo.
        /// </summary>
        public static Mat filtroHampel(Mat src, int kSize = 3, double nDevTip = 3)
        {
            //Comprobamos que kSize es 3 o 5
            if (!(kSize == 3 || kSize == 5)) throw new Exception("kSize debe ser 3 o 5.");

            // Generamos la matriz de salida con la forma de la de entrada
            DepthType src_DT = src.Depth;
            Mat dst = new Mat(src.Rows, src.Cols, DepthType.Cv32F, 1);

            // Modificamos la entrada para que contenga todos los datos posibles sin saturar
            src.ConvertTo(src, DepthType.Cv32F);

            // Calculamos la mediana de la ventana
            Mat mediana = new Mat();
            CvInvoke.MedianBlur(src, mediana, kSize);

            // Calculamos la desviacion típica
            Mat devTip = new Mat();
            Mat media = new Mat();
            Mat srcAlCuad = new Mat();
            Mat media2 = new Mat();
            Mat mediaAlCuad = new Mat();
            CvInvoke.Blur(src, media, new Size(kSize, kSize), new Point(-1, -1));
            CvInvoke.Multiply(src, src, srcAlCuad);
            CvInvoke.Blur(srcAlCuad, media2, new Size(kSize, kSize), new Point(-1, -1));
            srcAlCuad.Dispose();
            CvInvoke.Multiply(media, media, mediaAlCuad);
            media.Dispose();
            CvInvoke.Sqrt(media2 - mediaAlCuad, devTip);
            media2.Dispose();
            mediaAlCuad.Dispose();


            // Calculamos la diferencia entre el valor del pixel y la mediana
            Mat dif = new Mat();
            CvInvoke.AbsDiff(src, mediana, dif);

            // Evaluamos si el valor de cada pixel excede nDevTip veces la devTip
            // y los cambiamos por la mediana si es así.
            float[] devTip_data = new float[devTip.Rows * devTip.Cols];
            float[] dif_data = new float[dif.Rows * dif.Cols];
            float[] dst_data = new float[src.Rows * src.Cols];
            float[] mediana_data = new float[mediana.Rows * mediana.Cols];
            devTip.CopyTo(devTip_data);
            devTip.Dispose();
            dif.CopyTo(dif_data);
            dif.Dispose();
            src.CopyTo(dst_data);
            src.Dispose();
            mediana.CopyTo(mediana_data);
            mediana.Dispose();
            for (int i = 0; i < dif_data.Length; i++)
            {
                if (dif_data[i] > nDevTip * devTip_data[i])
                    dst_data[i] = mediana_data[i];
            }

            // Cargamos los datos filtrados en la matriz de salida y convertimos 
            // al tipo de dato de entrada
            dst.SetTo(dst_data);
            dst.ConvertTo(dst, src_DT);

            return dst;
        }


        /// <summary>
        /// Función que segmenta la captura 1 y manda los ROIs a analizar en búsqueda de faltas de material.
        /// </summary>
        private static void PorosCaptura1(Mat cap1, int ID, analisisTaladros tal,
            ref resultadoPoros[] resultados, ref analisisDefectos[][] defDetect)
        {
            try
            {
                string titulo;

                titulo = "CAPTURA";
                //MostrarImagenReducida(cap3, -1, factorAncho, factorAlto, titulo);

                //Mat cap1color = cap1.Clone();

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos1 = new Mat();
                CalculaMatrizPosiciones(cap1, 1).CopyTo(pos1);
                int cap1_Cols = cap1.Cols;
                int cap1_Rows = cap1.Rows;
                if (!pos1.IsEmpty) cap1.Dispose();
                // La guardamos
                //Mat pos1Clone = pos1.Clone();
                //new Thread(() => GuardarMatPos(pos1Clone, DirectorioGuardado, ID, 1)).Start();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos las ImgROI a partir de los datos de ajuste

                // El ImgROI de la pared exterior del gorro (sin zona de reflejos). Total es x = 430, ancho = 122
                poros1_ROIs[1].Height = pos1.Rows;

                // El ImgROI del chaflan del gorro
                poros1_ROIs[2].Height = pos1.Rows;

                // El ImgROI de la costura entre gorro y pared
                poros1_ROIs[3].Height = pos1.Rows;

                // El ImgROI de la parte alta del gorro (tornillos)
                poros1_ROIs[4].Height = pos1.Rows;
                // Creamos la mascara para los agujeros
                OpenCvSharp.Mat mascAguj_temp = OpenCvSharp.Mat.Zeros(new OpenCvSharp.Size(pos1.Cols, pos1.Rows), OpenCvSharp.MatType.CV_8U);
                for (int i = 0; i < tal.numTaladros; i++)
                {
                    OpenCvSharp.Cv2.Ellipse(mascAguj_temp,
                    new OpenCvSharp.Point((int)tal.posX[i], (int)tal.posY[i]),
                        new OpenCvSharp.Size((int)tal.ancho[i] / 2 + poros1_margenMascTal_ancho,
                        (int)tal.alto[i] / 2 + poros1_margenMascTal_alto),
                        0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                }
                Mat mascAguj = new Mat(pos1.Rows, pos1.Cols, DepthType.Cv8U, 1);
                CvInvoke.Imdecode(mascAguj_temp.ToBytes(), ImreadModes.AnyColor, mascAguj);
                mascAguj_temp.Dispose();
                CvInvoke.BitwiseNot(mascAguj, mascAguj);
                /*
                Mat mascAguj_16U = mascAguj.Clone();
                mascAguj_16U.ConvertTo(mascAguj_16U, DepthType.Cv16U);
                mascAguj_16U /= byte.MaxValue;
                mascAguj_16U *= ushort.MaxValue;
                CvInvoke.BitwiseNot(mascAguj_16U, mascAguj_16U);

                MostrarImagenReducida(cap1, -1, factorAncho, factorAlto, "mascAguj");
                CvInvoke.WaitKey();

                Mat cap1_sinAguj = new Mat();
                CvInvoke.BitwiseAnd(cap1, mascAguj_16U, cap1_sinAguj);
                MostrarImagenReducida(cap1_sinAguj, -1, factorAncho, factorAlto, "mascAguj");
                cap1_sinAguj.Save(aux.pathResultadosDebug + "\\Cap1sinAguj.tif");
                CvInvoke.WaitKey();
                CvInvoke.DestroyAllWindows();
                */

                // Sacamos las ImgROI's de las matrices de posiciones en diferentes tareas
                Mat pos1ROIpared = new Mat(pos1, poros1_ROIs[1]);
                Mat pos1ROIchaf = new Mat(pos1, poros1_ROIs[2]);
                Mat pos1ROIgorro1 = new Mat(pos1, poros1_ROIs[3]);
                Mat pos1ROIgorro2 = SacaROI(pos1, mascAguj, poros1_ROIs[4]);
                if (!pos1.IsEmpty && cap1 != null) cap1.Dispose();
                pos1.Dispose();
                mascAguj.Dispose();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Filtramos reflejos de pared del gorro

                /*
                // Inicializamos el visualizador 3D
                string id = "Nube puntos";
                Viz3d viz = new Viz3d(id);
                viz.SetBackgroundMeshLab();
                viz.ShowWidget(id + "_cs", new WCoordinateSystem(10.0));
                Rgb color = new Rgb(System.Drawing.Color.White);
                //          para mostrar:
                viz.ShowWidget(id, new WCloud(pos1ROIgorro2, color.MCvScalar));
                viz.Spin();
                */

                pos1ROIpared = filtraReflejos_absoluto(pos1ROIpared, poros1_distUmbralFiltReflejos_ROIpared);
                pos1ROIgorro2 = filtraReflejos_relativo(pos1ROIgorro2, poros1_distUmbralFiltReflejos_ROIgorro2);

                /*
                viz.ShowWidget(id, new WCloud(pos1ROIgorro2, color.MCvScalar));
                viz.Spin();

                viz.Dispose();
                */
                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                /*
                // Dibujamos los rectangulos de ImgROI en la captura y guardamos esa captura.
                CvInvoke.Rectangle(cap1color, poros1_ROI1, new MCvScalar(ushort.MaxValue), 1);
                CvInvoke.Rectangle(cap1color, poros1_ROI2, new MCvScalar(ushort.MaxValue), 1);
                CvInvoke.Rectangle(cap1color, poros1_ROI3, new MCvScalar(ushort.MaxValue), 1);
                CvInvoke.Rectangle(cap1color, poros1_ROI4, new MCvScalar(ushort.MaxValue), 1);
                cap1color.Save(aux.pathResultadosDebug + "\\ROIs_Cap1.tif");
                */

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Variables para recoger datos de poros.
                // primer indice: ImgROI, segundo indice: Nºporo.
                analisisDefectos[][] defDetect_temp = new analisisDefectos[5][];

                Thread[] ThROIs = new Thread[4];

                ThROIs[0] = new Thread(() => defDetect_temp[0] = BuscaPoros(pos1ROIpared, poros1_ROIs[1], 1, false, 0, cap1pared_param));
                ThROIs[1] = new Thread(() => defDetect_temp[1] = BuscaPoros(pos1ROIchaf, poros1_ROIs[2], 1, false, 0, cap1chaf_param));
                ThROIs[2] = new Thread(() => defDetect_temp[2] = BuscaPoros(pos1ROIgorro1, poros1_ROIs[3], 1, false, 0, cap1gorro1_param));
                ThROIs[3] = new Thread(() => defDetect_temp[3] = BuscaPoros(pos1ROIgorro2, poros1_ROIs[4], 1, false, 0, cap1gorro2_param));
                defDetect_temp[4] = new analisisDefectos[0];

                defDetect_temp[0] = new analisisDefectos[0];
                defDetect_temp[1] = new analisisDefectos[0];
                defDetect_temp[2] = new analisisDefectos[0];
                defDetect_temp[3] = new analisisDefectos[0];

                GC.Collect();
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Start(); }
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Join(); }
                pos1ROIpared.Dispose();
                pos1ROIchaf.Dispose();
                pos1ROIgorro1.Dispose();
                pos1ROIgorro2.Dispose();
                defDetect = defDetect_temp;
                defDetect_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Los defTemp del gorro los separamos en función de si 
                // están en la banda al rededor del agujero o no.
                // Se separan pq son zonas de inspección diferentes

                int px_X = (int)(poros1_ancho_banda_ROItal / mmPx_X);
                int px_Y = (int)(poros1_ancho_banda_ROItal /
                    dstPtos2D_Polar(new PointF((float)radioCentTornillos, 0),
                    new PointF((float)radioCentTornillos, (float)(2 * Math.PI / cap1_Rows))));

                // Creamos una imagen con el area que ocuparian los agujeros
                // más el ancho de la banda de búsqueda
                OpenCvSharp.Mat ROIcirc_temp = OpenCvSharp.Mat.Zeros(new OpenCvSharp.Size(cap1_Cols, cap1_Rows), OpenCvSharp.MatType.CV_8U);
                for (int i = 0; i < tal.numTaladros; i++)
                {

                    OpenCvSharp.Cv2.Ellipse(ROIcirc_temp,
                        new OpenCvSharp.Point((int)tal.posX[i], (int)tal.posY[i]),
                        new OpenCvSharp.Size((int)(tal.ancho[i] / 2) + px_X, (int)(tal.alto[i] / 2) + px_Y),
                        0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                }
                Mat ROIcirc = new Mat(cap1_Rows, cap1_Cols, DepthType.Cv8U, 1);
                CvInvoke.Imdecode(ROIcirc_temp.ToBytes(), ImreadModes.AnyColor, ROIcirc);
                ROIcirc_temp.Dispose();

                // Hallamos los contornos de estas zonas
                VectorOfVectorOfPoint cont = new VectorOfVectorOfPoint();
                CvInvoke.FindContours(ROIcirc, cont, new Mat(), RetrType.Tree, ChainApproxMethod.ChainApproxNone);
                ROIcirc.Dispose();

                // por cada contorno, evaluamos si hay defTemp dentro de él
                int[] idx_DefDetectCirc = new int[0];
                for (int i = 0; i < cont.Size; i++)
                {
                    for (int j = 0; j < defDetect[3].Length; j++)
                    {
                        PointF centDef = new PointF(defDetect[3][j].posXpx, defDetect[3][j].posYpx);
                        if (CvInvoke.PointPolygonTest(cont[i], centDef, false) > 0)
                            idx_DefDetectCirc = idx_DefDetectCirc.Append(j).ToArray();
                    }
                }
                cont.Dispose();

                // Los poros detectados los pasamos a ImgROI de circulos
                List<analisisDefectos> defDetect3_temp = defDetect[3].ToList();
                for (int i = idx_DefDetectCirc.Length - 1; i >= 0; i--)
                {
                    defDetect[4] = defDetect[4].Append(defDetect[3][idx_DefDetectCirc[i]]).ToArray();
                    defDetect3_temp.RemoveAt(idx_DefDetectCirc[i]);
                }
                defDetect[3] = defDetect3_temp.ToArray();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[5];

                resultados[0] = AnalizaPoros_Polar(ref defDetect[0], cap1pared_crit);
                resultados[1] = AnalizaPoros_Polar(ref defDetect[1], cap1chaf_crit);
                resultados[2] = AnalizaPoros_Polar(ref defDetect[2], cap1gorro1_crit);
                resultados[3] = AnalizaPoros_Polar(ref defDetect[3], cap1gorro2_crit);
                resultados[4] = AnalizaPoros_Polar(ref defDetect[4], cap1circ_crit);


            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción analizando poros captura 1: " + e.Message);
            }
        }


        /// <summary>
        /// Función que segmenta la captura 2 y manda los ROIs a analizar en búsqueda de faltas de material.
        /// </summary>
        private static void PorosCaptura2(Mat cap2, int ID, Mat mascZonasPlanas, Rectangle[] Equil,
            ref resultadoPoros[] resultados, ref analisisDefectos[][] defectos)
        {
            try
            {

                string titulo;


                titulo = "CAPTURA";
                //MostrarImagenReducida(cap2, -1, factorAncho, factorAlto, titulo);

                //Mat cap2color = cap2.Clone();

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Aislamos las zonas planas modificando ligeramente la mascara enviada

                // Primero un cierre para no eliminar las faltas de material gruesas de los cantos
                Mat kernel = CvInvoke.GetStructuringElement(ElementShape.Ellipse,
                    new Size(5, 5),
                    new Point(-1, -1));

                // Hacemos las operaciones
                CvInvoke.Dilate(mascZonasPlanas, mascZonasPlanas, kernel,
                    new Point(-1, -1),
                    poros2_IterCierre,
                    BorderType.Default,
                    new MCvScalar(255));
                CvInvoke.Erode(mascZonasPlanas, mascZonasPlanas, kernel,
                    new Point(-1, -1),
                    poros2_IterCierre,
                    BorderType.Default,
                    new MCvScalar(255));

                // Aislamos el componente que eliminará las ventanas de ventilación
                // y lo dilatamos

                Mat mascZonaVent = new Mat();
                // invertimos
                CvInvoke.BitwiseNot(mascZonasPlanas, mascZonaVent);
                // nos quedamos con el componente más pequeño
                Mat comp = new Mat();
                Mat marcos = new Mat();
                CvInvoke.ConnectedComponentsWithStats(mascZonaVent, comp, marcos, new Mat());
                int minArea = mascZonaVent.Rows * mascZonaVent.Cols;
                int minAreaComp = 0;
                for (int i = 1; i < marcos.Rows; i++)
                {
                    int[] area = new int[1];
                    int[] alto = new int[1];
                    marcos.Row(i).Col(4).CopyTo(area);
                    marcos.Row(i).Col(3).CopyTo(alto);
                    if (alto[0] == mascZonaVent.Rows && area[0] < minArea)
                    {
                        minArea = area[0];
                        minAreaComp = i;
                    }
                }
                marcos.Dispose();
                CvInvoke.InRange(comp, new ScalarArray(minAreaComp), new ScalarArray(minAreaComp), mascZonaVent);
                comp.Dispose();
                // Dilatamos
                kernel = CvInvoke.GetStructuringElement(ElementShape.Rectangle,
                    new Size(3, 3),
                    new Point(-1, -1));
                CvInvoke.Dilate(mascZonaVent, mascZonaVent, kernel,
                    new Point(-1, -1),
                    poros2_IterDilat,
                    BorderType.Default,
                    new MCvScalar(255));
                kernel.Dispose();
                // Volvemos a invertir
                CvInvoke.BitwiseNot(mascZonaVent, mascZonaVent);
                // Combinamos las dos mascaras
                CvInvoke.BitwiseAnd(mascZonaVent, mascZonasPlanas, mascZonasPlanas);
                mascZonaVent.Dispose();

                // Volvemos a dibujar los rectangulos del Equilibrado 
                // para compensar las modificaciones que ha sufrido al dilatar la zona de ventilacion
                for (int i = 0; i < Equil.Length; i++)
                    CvInvoke.Rectangle(mascZonasPlanas, Equil[i], new MCvScalar(0), -1);

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Aislamos la captura del equilibrado
                Mat capEquil = new Mat();
                int X = 0;
                int Right = 0;
                int Height = 0;
                if (Equil.Length == 1)
                {
                    X = Equil[0].X;
                    Height = Equil[0].Height;
                    Right = Equil[0].Right;

                    // Aislamos solo el equilibrado pero con todas las columnas
                    // En negro lo que no es equilibrado
                    Mat capEquil1 = new Mat(cap2, Equil[0]);
                    Mat vacio = Mat.Zeros(Equil[0].Height, X, DepthType.Cv16U, 1);
                    Mat capEquil2 = new Mat();
                    CvInvoke.HConcat(vacio, capEquil1, capEquil2);
                    capEquil1.Dispose();
                    vacio = Mat.Zeros(Equil[0].Height, cap2.Cols - Right, DepthType.Cv16U, 1);
                    CvInvoke.HConcat(capEquil2, vacio, capEquil);
                    capEquil2.Dispose();
                    vacio.Dispose();

                }
                else if (Equil.Length == 2)
                {
                    // Juntamos las dos capturas seguidas
                    Mat capEquil1 = new Mat(cap2, new Rectangle(0, Equil[0].Y, cap2.Width, Equil[0].Height));
                    Mat capEquil2 = new Mat(cap2, new Rectangle(0, Equil[1].Y, cap2.Width, Equil[1].Height));
                    Mat capEquil3 = new Mat();
                    if (Equil[0].Y > Equil[1].Y)
                        CvInvoke.VConcat(capEquil1, capEquil2, capEquil3);
                    else
                        CvInvoke.VConcat(capEquil2, capEquil1, capEquil3);
                    capEquil1.Dispose();
                    capEquil2.Dispose();

                    X = Math.Min(Equil[0].X, Equil[1].X);
                    Height = Equil[0].Height + Equil[1].Height;
                    Right = Math.Max(Equil[0].Right, Equil[1].Right);

                    // Dibujamos en negro lo que no es equilibrado
                    capEquil1 = new Mat(capEquil3, new Rectangle(X, 0, Right - X, capEquil3.Height));
                    Mat vacio = Mat.Zeros(Height, X, DepthType.Cv16U, 1);
                    capEquil2 = new Mat();
                    CvInvoke.HConcat(vacio, capEquil1, capEquil2);
                    capEquil1.Dispose();
                    vacio = Mat.Zeros(Height, capEquil3.Cols - Right, DepthType.Cv16U, 1);
                    capEquil = new Mat();
                    CvInvoke.HConcat(capEquil2, vacio, capEquil);
                    capEquil2.Dispose();
                    vacio.Dispose();
                }

                //if (!capEquil.IsEmpty) capEquil.Save(aux.pathResultadosDebug + "\\capEquil.tif");


                // Quitamos las ventanas del medio
                bool ColAntElim = false;
                for (int i = X; i < Right; i++)
                {
                    short[] data = new short[Height];
                    capEquil.Col(i).CopyTo(data);
                    int pxZero = data.Where(x => x == 0).Count();
                    if ((float)pxZero / (float)Height > poros2_porcentajeFondoEliminarColventanas)
                    {
                        Mat.Zeros(Height, 1, DepthType.Cv16U, 1).CopyTo(data);
                        capEquil.Col(i).SetTo(data);
                        ColAntElim = true;
                    }
                    else if (ColAntElim && X < capEquil.Cols) ColAntElim = false;
                    else if (ColAntElim && X >= capEquil.Cols) break;
                }
                //if (!capEquil.IsEmpty) capEquil.Save(aux.pathResultadosDebug + "\\capEquil_sinVent.tif");


                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Aplicamos la mascara al disco
                // Quitamos los nervios de ventilacion de cap2
                mascZonasPlanas.ConvertTo(mascZonasPlanas, DepthType.Cv16U);
                mascZonasPlanas *= ushort.MaxValue / byte.MaxValue;
                CvInvoke.BitwiseAnd(cap2, mascZonasPlanas, cap2);
                mascZonasPlanas.Dispose();

                //MostrarImagenReducida(cap2, -1, factorAncho, factorAlto, "cap2");
                //cap2.Save(aux.pathResultadosDebug + "\\cap2SinBordes.tif");
                //CvInvoke.WaitKey();
                //CvInvoke.DestroyAllWindows();

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos2 = new Mat();
                CalculaMatrizPosiciones(cap2, 2).CopyTo(pos2);

                // La guardamos
                //Mat pos2Clone = pos2.Clone();
                //new Thread(() => GuardarMatPos(pos2Clone, DirectorioGuardado, ID, 2)).Start();


                Mat posEquil = new Mat();
                if (!capEquil.IsEmpty)
                    CalculaMatrizPosiciones(capEquil, 2).CopyTo(posEquil);
                capEquil.Dispose();
                if (!pos2.IsEmpty && cap2 != null) cap2.Dispose();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos las ImgROI a partir de los datos de ajuste

                // El ImgROI de la parte alta de la pared del gorro
                poros2_ROIs[1].Height = pos2.Height;
                Rectangle ROIbanda1 = poros2_ROIs[1];

                // El ImgROI de la parte baja de la pared del gorro
                poros2_ROIs[2].Height = pos2.Height;
                Rectangle ROIbanda2 = poros2_ROIs[2];

                Rectangle ROIEquilBanda1 = new Rectangle();
                Rectangle ROIEquilBanda2 = new Rectangle();
                if (!posEquil.IsEmpty)
                {
                    ROIEquilBanda1 = new Rectangle(X, 0, ROIbanda1.Right - X, Height);
                    ROIEquilBanda2 = new Rectangle(ROIbanda2.X, 0, Right - ROIbanda2.X, Height);
                }

                // Sacamos las ImgROI's de las matrices de posiciones
                Mat pos2banda1 = new Mat(pos2, ROIbanda1);
                Mat pos2banda2 = new Mat(pos2, ROIbanda2);
                int pos2_Rows = pos2.Rows;
                pos2.Dispose();
                Mat posEquilbanda1 = new Mat();
                Mat posEquilbanda2 = new Mat();
                if (!posEquil.IsEmpty)
                {
                    posEquilbanda1 = new Mat(posEquil, ROIEquilBanda1);
                    posEquilbanda2 = new Mat(posEquil, ROIEquilBanda2);
                }

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                /*
                // Dibujamos los rectangulos de ImgROI en la captura y guardamos esa captura.
                CvInvoke.Rectangle(cap2color, ROIbanda1, new MCvScalar(ushort.MaxValue), 1);
                CvInvoke.Rectangle(cap2color, ROIbanda2, new MCvScalar(ushort.MaxValue), 1);
                cap2color.Save(aux.pathResultadosDebug + "\\ROIs_Cap2.tif");
                */

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Variables para recoger datos de poros.
                // primer indice: ImgROI, segundo indice: Nºporo.
                analisisDefectos[][] defectos_temp = new analisisDefectos[4][];

                Thread[] ThROIs = new Thread[4];

                ThROIs[0] = new Thread(() => defectos_temp[0] = BuscaPoros(pos2banda1, ROIbanda1, 2, false, 0, cap2banda1_param));
                ThROIs[1] = new Thread(() => defectos_temp[1] = BuscaPoros(pos2banda2, ROIbanda2, 2, false, 0, cap2banda2_param));
                if (!posEquil.IsEmpty)
                {
                    ThROIs[2] = new Thread(() => defectos_temp[2] = BuscaPoros(posEquilbanda1, ROIEquilBanda1, 2, true, pos2banda2.Rows, cap2Equilbanda1_param));
                    ThROIs[3] = new Thread(() => defectos_temp[3] = BuscaPoros(posEquilbanda2, ROIEquilBanda2, 2, true, pos2banda2.Rows, cap2Equilbanda2_param));
                }
                posEquil.Dispose();

                defectos_temp[0] = new analisisDefectos[0];
                defectos_temp[1] = new analisisDefectos[0];
                defectos_temp[2] = new analisisDefectos[0];
                defectos_temp[3] = new analisisDefectos[0];

                GC.Collect();
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Start(); }
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Join(); }
                pos2banda1.Dispose();
                pos2banda2.Dispose();
                posEquilbanda1.Dispose();
                posEquilbanda2.Dispose();
                defectos = defectos_temp;
                defectos_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Eliminamos los defectos de exceso de material con un exceso mayor al umbral

                for (int j = 0; j < defectos[0].Length; j++)
                {
                    if (defectos[0][j].prof < 0 && (Math.Abs(defectos[0][j].prof) < cap2banda1_param.bandaInferior_superf))
                    {
                        List<analisisDefectos> temp = new List<analisisDefectos>();
                        temp = defectos[0].ToList();
                        temp.RemoveAt(j);
                        defectos[0] = temp.ToArray();
                    }
                }

                for (int j = 0; j < defectos[1].Length; j++)
                {
                    if (defectos[1][j].prof < 0 && (Math.Abs(defectos[1][j].prof) < cap2banda2_param.bandaInferior_superf))
                    {
                        List<analisisDefectos> temp = new List<analisisDefectos>();
                        temp = defectos[1].ToList();
                        temp.RemoveAt(j);
                        defectos[1] = temp.ToArray();
                    }
                }

                for (int j = 0; j < defectos[2].Length; j++)
                {
                    if (defectos[2][j].prof < 0 && (Math.Abs(defectos[2][j].prof) < cap2Equilbanda1_param.bandaInferior_superf))
                    {
                        List<analisisDefectos> temp = new List<analisisDefectos>();
                        temp = defectos[2].ToList();
                        temp.RemoveAt(j);
                        defectos[2] = temp.ToArray();
                    }
                }

                for (int j = 0; j < defectos[3].Length; j++)
                {
                    if (defectos[3][j].prof < 0 && (Math.Abs(defectos[3][j].prof) < cap2Equilbanda2_param.bandaInferior_superf))
                    {
                        List<analisisDefectos> temp = new List<analisisDefectos>();
                        temp = defectos[3].ToList();
                        temp.RemoveAt(j);
                        defectos[3] = temp.ToArray();
                    }
                }


                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Inlcuimos los poros detectados en el equilibrado en la ImgROI correspondiente
                // para su analisis
                float distEntreFrames = (float)dstPtos2D_Polar(new PointF((float)radioDisco, 0),
                            new PointF((float)radioDisco, (float)(2 * Math.PI / pos2_Rows)));

                if (Equil.Length == 1)
                {
                    // para la banda 1
                    for (int i = 0; i < defectos[2].Length; i++)
                    {
                        defectos[2][i].posYpx += Equil[0].Y;
                        defectos[2][i].marco.Y += Equil[0].Y;
                        defectos[2][i].posYmm = defectos[2][i].posYpx * distEntreFrames;

                        defectos[0] = defectos[0].Append(defectos[2][i]).ToArray();
                    }

                    // para la banda 2
                    for (int i = 0; i < defectos[3].Length; i++)
                    {
                        defectos[3][i].posYpx += Equil[0].Y;
                        defectos[3][i].marco.Y += Equil[0].Y;
                        defectos[3][i].posYmm = defectos[3][i].posYpx * distEntreFrames;

                        defectos[1] = defectos[1].Append(defectos[3][i]).ToArray();
                    }

                }
                else if (Equil.Length == 2)
                {
                    // para la banda 1
                    for (int i = 0; i < defectos[2].Length; i++)
                    {
                        if (defectos[2][i].posYpx <= Equil[1].Height)
                        {
                            defectos[2][i].posYpx += Equil[1].Y;
                            defectos[2][i].marco.Y += Equil[1].Y;
                            defectos[2][i].posYmm = defectos[2][i].posYpx * distEntreFrames;

                            defectos[0] = defectos[0].Append(defectos[2][i]).ToArray();
                        }
                        else
                        {
                            defectos[2][i].posYpx -= Equil[1].Height;
                            defectos[2][i].marco.Y -= Equil[1].Height;
                            defectos[2][i].posYmm = defectos[2][i].posYpx * distEntreFrames;

                            defectos[0] = defectos[0].Append(defectos[2][i]).ToArray();
                        }
                    }

                    // para la banda 2
                    for (int i = 0; i < defectos[3].Length; i++)
                    {
                        if (defectos[3][i].posYpx <= Equil[1].Height)
                        {
                            defectos[3][i].posYpx += Equil[1].Y;
                            defectos[3][i].marco.Y += Equil[1].Y;
                            defectos[3][i].posYmm = defectos[3][i].posYpx * distEntreFrames;

                            defectos[1] = defectos[1].Append(defectos[3][i]).ToArray();
                        }
                        else
                        {
                            defectos[3][i].posYpx -= Equil[1].Height;
                            defectos[3][i].marco.Y -= Equil[1].Height;
                            defectos[3][i].posYmm = defectos[3][i].posYpx * distEntreFrames;

                            defectos[1] = defectos[1].Append(defectos[3][i]).ToArray();
                        }
                    }

                }

                // eliminamos los analisis del equilibrado (se han duplicado antes)
                defectos = new analisisDefectos[][] { defectos[0], defectos[1] };

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[2];

                resultados[0] = AnalizaPoros_Cart(ref defectos[0], cap2canto_crit);
                resultados[1] = AnalizaPoros_Cart(ref defectos[1], cap2canto_crit);

            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción analizando poros captura 2: " + e.Message);
            }

        }


        /// <summary>
        /// Función que segmenta la captura 3 y manda los ROIs a analizar en búsqueda de faltas de material.
        /// </summary>
        private static void PorosCaptura3(Mat cap3, int ID,
            ref resultadoPoros[] resultados, ref analisisDefectos[][] defectos)
        {
            try
            {

                string titulo;


                titulo = "CAPTURA";
                //MostrarImagenReducida(cap3, -1, factorAncho, factorAlto, titulo);


                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Eliminamos la zona del canto exterior para que no interfiera con 
                // el suavizado
                Rectangle ROIchafExt = new Rectangle(100, 0, 125, cap3.Rows);
                CvInvoke.Rectangle(cap3, ROIchafExt, new MCvScalar(0), -1);

                //Mat cap3color = cap3.Clone();

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos3 = new Mat();
                CalculaMatrizPosiciones(cap3, 3).CopyTo(pos3);
                if(!pos3.IsEmpty)cap3.Dispose();
                // La guardamos
                //Mat pos3Clone = pos3.Clone();
                //new Thread(() => GuardarMatPos(pos3Clone, DirectorioGuardado, ID, 3)).Start();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos las ImgROI a partir de los datos de ajuste

                // El ImgROI de la parte alta de la pared del gorro
                poros3_ROIs[1].Height = pos3.Rows;
                Rectangle ROIfren1 = poros3_ROIs[1];

                // El ImgROI de la parte baja de la pared del gorro
                poros3_ROIs[2].Height = pos3.Rows;
                Rectangle ROIfren2 = poros3_ROIs[2];

                // El ImgROI de la costura entre gorro y pared
                poros3_ROIs[3].Height = pos3.Rows;
                Rectangle ROIanillo = poros3_ROIs[3];


                // Sacamos las ImgROI's de las matrices de posiciones en diferentes tareas
                Mat pos3ROIfren1 = new Mat(pos3, ROIfren1);
                Mat pos3ROIfren2 = new Mat(pos3, ROIfren2);
                Mat pos3ROIanillo = new Mat(pos3, ROIanillo);
                if (!pos3.IsEmpty && cap3 != null) cap3.Dispose();
                pos3.Dispose();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                /*
                // Dibujamos los rectangulos de ImgROI en la captura y guardamos esa captura.
                CvInvoke.Rectangle(cap3color, ROIfren1, new MCvScalar(ushort.MaxValue), 1);
                CvInvoke.Rectangle(cap3color, ROIfren2, new MCvScalar(ushort.MaxValue), 1);
                CvInvoke.Rectangle(cap3color, ROIanillo, new MCvScalar(ushort.MaxValue), 1);
                cap3color.Save(aux.pathResultadosDebug + "\\ROIs_Cap3.tif");
                */

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Variables para recoger datos de poros.
                // primer indice: ImgROI, segundo indice: Nºporo.
                analisisDefectos[][]defectos_temp = new analisisDefectos[3][];

                Thread[] ThROI = new Thread[3];

                ThROI[0] = new Thread(() => defectos_temp[0] = BuscaPoros(pos3ROIfren1, ROIfren1, 3, false, 0, cap3fren1_param));
                ThROI[1] = new Thread(() => defectos_temp[1] = BuscaPoros(pos3ROIfren2, ROIfren2, 3, false, 0, cap3fren2_param));
                ThROI[2] = new Thread(() => defectos_temp[2] = BuscaPoros(pos3ROIanillo, ROIanillo, 3, false, 0, cap3anillo_param));

                defectos_temp[0] = new analisisDefectos[0];
                defectos_temp[1] = new analisisDefectos[0];
                defectos_temp[2] = new analisisDefectos[0];

                GC.Collect();
                for (int i = 0; i < ThROI.Length; i++) { ThROI[i]?.Start(); }
                for (int i = 0; i < ThROI.Length; i++) { ThROI[i]?.Join(); }
                pos3ROIfren1.Dispose();
                pos3ROIfren2.Dispose();
                pos3ROIanillo.Dispose();
                defectos = defectos_temp;
                defectos_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[3];

                resultados[0] = AnalizaPoros_Polar(ref defectos[0], cap3fren_crit);
                resultados[1] = AnalizaPoros_Polar(ref defectos[1], cap3fren_crit);
                resultados[2] = AnalizaPoros_Polar(ref defectos[2], cap3anillo_crit);

            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción analizando poros captura 3: " + e.Message);
            }
        }


        /// <summary>
        /// Función que segmenta la captura 4 y manda los ROIs a analizar en búsqueda de faltas de material.
        /// </summary>
        private static void PorosCaptura4(Mat cap4, int ID, analisisTaladros tal,
            ref resultadoPoros[] resultados, ref analisisDefectos[][] defectos)
        {
            try
            {

                // En esta captura se analizan las zonas 6.1, 6.2, 6.4 y 6.5. 
                string titulo;


                titulo = "CAPTURA";
                //MostrarImagenReducida(cap4, -1, factorAncho, factorAlto, titulo);

                //Mat cap4color = cap4.Clone();

                // Busqueda de ROIs automáticamente

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos4 = new Mat();
                Mat dist4 = new Mat();
                CalculaMatrizPosiciones(cap4, 4).CopyTo(pos4);
                CvInvoke.ExtractChannel(pos4, dist4, 2);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos las ImgROI a partir de los datos de ajuste

                // El ImgROI de la parte alta de la pared del gorro
                poros4_ROIs[1].Height = pos4.Rows;
                Rectangle ROIprd1 = poros4_ROIs[1];

                // El ImgROI de la parte baja de la pared del gorro
                poros4_ROIs[2].Height = pos4.Rows;
                Rectangle ROIprd2 = poros4_ROIs[2];

                // El ImgROI de la costura entre gorro y pared
                poros4_ROIs[3].Height = pos4.Rows;
                Rectangle ROIcost = poros4_ROIs[3];

                // El ImgROI del gorro
                poros4_ROIs[4].Height = pos4.Rows;
                Rectangle ROIgorr = poros4_ROIs[4];
                // Creamos la mascara para los agujeros
                OpenCvSharp.Mat mascAguj_temp = OpenCvSharp.Mat.Zeros(new OpenCvSharp.Size(pos4.Cols, pos4.Rows), OpenCvSharp.MatType.CV_8U);
                for (int i = 0; i < tal.numTaladros; i++)
                {
                    OpenCvSharp.Cv2.Ellipse(mascAguj_temp,
                        new OpenCvSharp.Point((int)tal.posX[i], (int)tal.posY[i]),
                        new OpenCvSharp.Size((int)tal.ancho[i] / 2 + poros4_margenMascTal_ancho,
                        (int)tal.alto[i] / 2 + poros4_margenMascTal_alto),
                        0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                }
                Mat mascAguj = new Mat(pos4.Rows, pos4.Cols, DepthType.Cv8U, 1);
                CvInvoke.Imdecode(mascAguj_temp.ToBytes(), ImreadModes.AnyColor, mascAguj);
                mascAguj_temp.Dispose();
                CvInvoke.BitwiseNot(mascAguj, mascAguj);

                /*
                Mat mascAguj_16U = mascAguj.Clone();
                mascAguj_16U.ConvertTo(mascAguj_16U, DepthType.Cv16U);
                mascAguj_16U /= byte.MaxValue;
                mascAguj_16U *= ushort.MaxValue;
                CvInvoke.BitwiseNot(mascAguj_16U, mascAguj_16U);
                MostrarImagenReducida(cap4, -1, factorAncho, factorAlto, "mascAguj");
                CvInvoke.WaitKey();

                Mat cap4_sinAguj = new Mat();
                CvInvoke.BitwiseAnd(cap4, mascAguj_16U, cap4_sinAguj);
                MostrarImagenReducida(cap4_sinAguj, -1, factorAncho, factorAlto, "mascAguj");
                cap4_sinAguj.Save(aux.pathResultadosDebug + "\\Cap4_sinAguj.tif");
                CvInvoke.WaitKey();
                CvInvoke.DestroyAllWindows();
                */

                
                if (!pos4.IsEmpty && cap4 != null) cap4.Dispose();

                // El ImgROI del chaflan
                poros4_ROIs[5].Height = pos4.Rows;
                Rectangle ROIchaf = poros4_ROIs[5];

                // El ImgROI extra 
                poros4_ROIs[7].Height = pos4.Rows;
                Rectangle ROIextra = poros4_ROIs[7];


                // Sacamos las ImgROI's de las matrices de posiciones en diferentes tareas
                Mat pos4ROIprd1 = new Mat(pos4.Clone(), ROIprd1);
                Mat pos4ROIprd2 = new Mat(pos4.Clone(), ROIprd2);
                Mat pos4ROIcost = new Mat(pos4.Clone(), ROIcost);
                Mat pos4ROIgorr = SacaROI(pos4.Clone(), mascAguj, ROIgorr);
                Mat pos4ROIchaf = new Mat(pos4.Clone(), ROIchaf);
                Mat pos4ROIextra = new Mat(pos4.Clone(), ROIextra);

                mascAguj.Dispose();
                int pos4_Rows = pos4.Rows;
                int pos4_Cols = pos4.Cols;
                pos4.Dispose();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Filtrasmo reflejos de la pared cercana al gorro y la costura

                /*
                // Inicializamos el visualizador 3D
                string id = "Nube puntos";
                Viz3d viz = new Viz3d(id);
                viz.SetBackgroundMeshLab();
                viz.ShowWidget(id + "_cs", new WCoordinateSystem(10.0));
                Rgb color = new Rgb(Color.White);
                //          para mostrar:
                viz.ShowWidget(id, new WCloud(pos4ROIprd2, color.MCvScalar));
                viz.Spin();
                */

                pos4ROIprd2 = filtraReflejos_absoluto(pos4ROIprd2, poros4_distUmbralInfFiltReflejos_ROIpared2,
                    poros4_distUmbralInfFiltReflejos_ROIpared2);

                pos4ROIcost = filtraReflejos_absoluto(pos4ROIcost, poros4_distUmbralInfFiltReflejos_ROIcost, 
                    poros4_distUmbralSupFiltReflejos_ROIcost);

                /*
                viz.ShowWidget(id, new WCloud(pos4ROIprd2, color.MCvScalar));
                viz.Spin();

                viz.Dispose();
                */
                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                /*
                // Dibujamos los rectangulos de ImgROI en la captura y guardamos esa captura.
                //CvInvoke.CvtColor(cap4color, capBGR, ColorConversion.Gray2Bgr);
                //cap4color.Dispose();
                CvInvoke.Rectangle(cap4color, ROIprd1, new MCvScalar(ushort.MaxValue), 1);
                CvInvoke.Rectangle(cap4color, ROIprd2, new MCvScalar(ushort.MaxValue), 1);
                CvInvoke.Rectangle(cap4color, ROIcost, new MCvScalar(ushort.MaxValue), 1);
                CvInvoke.Rectangle(cap4color, ROIgorr, new MCvScalar(ushort.MaxValue), 1);
                CvInvoke.Rectangle(cap4color, poros1_ROI2, new MCvScalar(ushort.MaxValue), 1);
                cap4color.Save(aux.pathResultadosDebug + "\\ROIs_Cap4.tif");
                */

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Variables para recoger datos de poros.
                // primer indice: ImgROI, segundo indice: Nºporo.
                analisisDefectos[][] defectos_temp = new analisisDefectos[7][];

                Thread[] ThROIs = new Thread[7];

                ThROIs[0] = new Thread(() => defectos_temp[0] = BuscaPoros(pos4ROIprd1, ROIprd1, 4, false, 0, cap4prd1_param));
                ThROIs[1] = new Thread(() => defectos_temp[1] = BuscaPoros(pos4ROIprd2, ROIprd2, 4, false, 0, cap4prd2_param));
                ThROIs[2] = new Thread(() => defectos_temp[2] = BuscaPoros(pos4ROIcost, ROIcost, 4, false, 0, cap4cost_param));
                ThROIs[3] = new Thread(() => defectos_temp[3] = BuscaPoros(pos4ROIgorr, ROIgorr, 4, false, 0, cap4gorr_param));
                ThROIs[4] = new Thread(() => defectos_temp[4] = BuscaPoros(pos4ROIchaf, ROIchaf, 4, false, 0, cap4chaf_param));
                defectos_temp[5] = new analisisDefectos[0];
                ThROIs[6] = new Thread(() => defectos_temp[6] = BuscaPoros(pos4ROIextra, ROIextra, 4, false, 0, cap4extra_param));

                defectos_temp[0] = new analisisDefectos[0];
                defectos_temp[1] = new analisisDefectos[0];
                defectos_temp[2] = new analisisDefectos[0];
                defectos_temp[3] = new analisisDefectos[0];
                defectos_temp[4] = new analisisDefectos[0];
                defectos_temp[6] = new analisisDefectos[0];

                GC.Collect();
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Start(); }
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Join(); }
                pos4ROIprd1.Dispose();
                pos4ROIprd2.Dispose();
                pos4ROIcost.Dispose();
                pos4ROIgorr.Dispose();
                pos4ROIchaf.Dispose();
                pos4ROIextra.Dispose();
                defectos = defectos_temp;
                defectos_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Los defTemp del gorro los separamos en función de si 
                // están en la banda al rededor del agujero o no.
                // Se separan pq son zonas de inspección diferentes

                int px_X = (int)(poros4_ancho_banda_ROItal / mmPx_X);
                int px_Y = (int)(poros4_ancho_banda_ROItal /
                    dstPtos2D_Polar(new PointF((float)radioCentTornillos, 0),
                    new PointF((float)radioCentTornillos, (float)(2 * Math.PI / pos4_Rows))));

                // Creamos una imagen con el area que ocuparian los agujeros
                // más el ancho de la banda de búsqueda
                OpenCvSharp.Mat ROIcirc_temp = OpenCvSharp.Mat.Zeros(new OpenCvSharp.Size(pos4_Cols, pos4_Rows), OpenCvSharp.MatType.CV_8U);
                for (int i = 0; i < tal.numTaladros; i++)
                {

                    OpenCvSharp.Cv2.Ellipse(ROIcirc_temp,
                        new OpenCvSharp.Point((int)tal.posX[i], (int)tal.posY[i]),
                        new OpenCvSharp.Size((int)(tal.ancho[i] / 2) + px_X, (int)(tal.alto[i] / 2) + px_Y),
                        0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                }
                Mat ROIcirc = new Mat(pos4_Rows, pos4_Cols, DepthType.Cv8U, 1);
                CvInvoke.Imdecode(ROIcirc_temp.ToBytes(), ImreadModes.AnyColor, ROIcirc);
                ROIcirc_temp.Dispose();

                // Hallamos los contornos de estas zonas
                VectorOfVectorOfPoint cont = new VectorOfVectorOfPoint();
                CvInvoke.FindContours(ROIcirc, cont, new Mat(), RetrType.Tree, ChainApproxMethod.ChainApproxNone);
                ROIcirc.Dispose();

                // por cada contorno, evaluamos si hay defTemp dentro de él
                int[] idx_DefDetectCirc = new int[0];
                for (int i = 0; i < cont.Size; i++)
                {
                    for (int j = 0; j < defectos[3].Length; j++)
                    {
                        PointF centDef = new PointF(defectos[3][j].posXpx, defectos[3][j].posYpx);
                        if (CvInvoke.PointPolygonTest(cont[i], centDef, false) > 0)
                            idx_DefDetectCirc = idx_DefDetectCirc.Append(j).ToArray();
                    }
                }
                cont.Dispose();

                // Los poros detectados los pasamos a ImgROI de circulos
                List<analisisDefectos> defDetect3_temp = defectos[3].ToList();
                for (int i = idx_DefDetectCirc.Length - 1; i >= 0; i--)
                {
                    defectos[5] = defectos[5].Append(defectos[3][idx_DefDetectCirc[i]]).ToArray();
                    defDetect3_temp.RemoveAt(idx_DefDetectCirc[i]);
                }
                defectos[3] = defDetect3_temp.ToArray();
                defDetect3_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[7];

                resultados[0] = AnalizaPoros_Polar(ref defectos[0], cap4prd_crit);
                resultados[1] = AnalizaPoros_Polar(ref defectos[1], cap4prd_crit);
                resultados[2] = AnalizaPoros_Polar(ref defectos[2], cap4cost_crit);
                resultados[3] = AnalizaPoros_Polar(ref defectos[3], cap4gorr_crit);
                resultados[4] = AnalizaPoros_Polar(ref defectos[4], cap4chaf_crit);
                resultados[5] = AnalizaPoros_Polar(ref defectos[5], cap4circ_crit);
                resultados[6] = AnalizaPoros_Polar(ref defectos[6], cap5med_crit);

            }
            catch (Exception ex)
            {
                aux.AnadirAlarma("Excepción analizando poros cap4: " + ex.Message);
            }
        }



        /// <summary>
        /// Función que segmenta la captura 5 y manda los ROIs a analizar en búsqueda de faltas de material.
        /// </summary>
        private static void PorosCaptura5(Mat cap5, int ID,
            ref resultadoPoros[] resultados, ref analisisDefectos[][] defectos)
        {
            try
            {
                // En esta captura se analizan las zonas 6.7 y 6.4. La 6.4 serían dos
                // por haber un cambio de peniendiente.
                string titulo;

                titulo = "CAPTURA";
                //MostrarImagenReducida(cap5, -1, 1, 1, titulo);

                // Busqueda de ROIs automáticamente


                //Mat cap5color = cap5.Clone();

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos5 = new Mat();
                CalculaMatrizPosiciones(cap5, 5).CopyTo(pos5);

                // La guardamos
                //Mat pos5Clone = pos5.Clone();
                //new Thread(() => GuardarMatPos(pos5Clone, DirectorioGuardado, ID, 5)).Start();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Con los datos de los componentes, se definen las ImgROI

                // El ImgROI exterior es el primer componente detectado
                poros5_ROIs[1].Height = pos5.Rows;
                Rectangle ROIext = poros5_ROIs[1];

                // El ImgROI del medio empieza en el fin del cuarto componente
                // y termina en el inicio del tercer componente
                poros5_ROIs[2].Height = pos5.Rows;
                Rectangle ROImed = poros5_ROIs[2];

                // El ImgROI de zona inclinada es el tercer componente
                poros5_ROIs[3].Height = pos5.Rows;
                Rectangle ROIincl = poros5_ROIs[3];

                // Sacamos las ImgROI's de las matrices de posiciones
                Mat pos5ROIext = new Mat(pos5, ROIext);
                Mat pos5ROImed = new Mat(pos5, ROImed);
                Mat pos5ROIincl = new Mat(pos5, ROIincl);
                if (!pos5.IsEmpty && cap5 != null) cap5.Dispose();
                pos5.Dispose();

                titulo = "pos5ROIext";
                //MostrarImagenReducida(pos5ROIext, -1, factorAncho, factorAlto, titulo);
                titulo = "pos5ROImed";
                //MostrarImagenReducida(pos5ROImed, -1, factorAncho, factorAlto, titulo);
                titulo = "pos5ROIincl";
                //MostrarImagenReducida(pos5ROIincl, -1, factorAncho, factorAlto, titulo);



                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                /*
                // Dibujamos los rectangulos de ImgROI en la captura y guardamos esa captura.
                Mat capBGR = new Mat();
                //CvInvoke.CvtColor(cap5color, capBGR, ColorConversion.Gray2Bgr);
                //cap5color.Dispose();
                CvInvoke.Rectangle(cap5color, ROIext, new MCvScalar(ushort.MaxValue), 1);
                CvInvoke.Rectangle(cap5color, ROImed, new MCvScalar(ushort.MaxValue), 1);
                CvInvoke.Rectangle(cap5color, ROIincl, new MCvScalar(ushort.MaxValue), 1);
                cap5color.Save(aux.pathResultadosDebug + "\\ROIs_Cap5.tif");
                */

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Variables para recoger datos de poros.
                // primer indice: ImgROI, segundo indice: Nºporo.
                analisisDefectos[][] defectos_temp = new analisisDefectos[3][];
                Thread[] ThROIs = new Thread[3];

                ThROIs[0] = new Thread(() => defectos_temp[0] = BuscaPoros(pos5ROIext, ROIext, 5, false, 0, cap5ext_param));
                ThROIs[1] = new Thread(() => defectos_temp[1] = BuscaPoros(pos5ROImed, ROImed, 5, false, 0, cap5med_param));
                ThROIs[2] = new Thread(() => defectos_temp[2] = BuscaPoros(pos5ROIincl, ROIincl, 5, false, 0, cap5inc_param));

                defectos_temp[0] = new analisisDefectos[0];
                defectos_temp[1] = new analisisDefectos[0];
                defectos_temp[2] = new analisisDefectos[0];

                GC.Collect();
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Start(); }
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Join(); }
                pos5ROIext.Dispose();
                pos5ROImed.Dispose();
                pos5ROIincl.Dispose();
                defectos = defectos_temp;
                defectos_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[3];

                resultados[0] = AnalizaPoros_Polar(ref defectos[0], cap5ext_crit);
                resultados[1] = AnalizaPoros_Polar(ref defectos[1], cap5med_crit);
                resultados[2] = AnalizaPoros_Polar(ref defectos[2], cap5inc_crit);
            }
            catch (Exception ex)
            {
                aux.AnadirAlarma("Excepción analizando poros captura 5: " + ex.Message);
            }
        }

        private static Mat filtraReflejos_relativo(Mat src, float umbralInferior)
        {
            /*
            float[] medias = new float[src.Width];
            float[] colTemp;
            float[] srcZ = new float[src.Width * src.Height];
            src.Split()[2].T().CopyTo(srcZ);
            float[] data = new float[src.Width * src.Height * src.NumberOfChannels];
            src.CopyTo(data);
            for (int i = 0; i < medias.Length; i++)
            {
                colTemp = srcZ.Skip(src.Height * i).Take(src.Height).Where(x => !float.IsNaN(x)).ToArray();

                if (colTemp.Count() != 0)
                {
                    Array.Sort(colTemp);
                    medias[i] = colTemp.ElementAt((int)(colTemp.Count() - 1f) / 2);
                }
                else
                    medias[i] = float.NaN;

            }
            srcZ = null;
            */

            float[] data = new float[src.Width * src.Height * src.NumberOfChannels];
            src.CopyTo(data);


            float[] modaCol = new float[src.Width];
            float[] srcZ = new float[src.Width * src.Height];
            src.Split()[2].T().CopyTo(srcZ);

            Parallel.For(0, modaCol.Length, i =>
            {
                // Calcular el índice inicial y la longitud de la columna en una sola operación
                int startIdx = src.Height * i;
                float[] colTemp = new float[src.Height];
                int count = 0;

                // Copiar valores no NaN directamente a colTemp
                for (int j = 0; j < src.Height; j++)
                {
                    float value = srcZ[startIdx + j];
                    if (!float.IsNaN(value))
                    {
                        colTemp[count++] = value;
                    }
                }

                if (count > 0)
                {
                    Array.Sort(colTemp, 0, count);
                    modaCol[i] = colTemp[(count - 1) / 2];
                }
                else
                {
                    modaCol[i] = float.NaN;
                }
            });







            for (int i = 2; i < data.Length; i += 3)
            {
                if (modaCol[(i - 2) / src.NumberOfChannels % src.Cols] - data[i] > umbralInferior)
                    data[i] = float.NaN;
            }
            src.SetTo(data);
            

            return src;
        }

        private static Mat filtraReflejos_absoluto(Mat src, float umbralInferior)
        {

            float[] data = new float[src.Rows * src.Cols * src.NumberOfChannels];
            src.CopyTo(data);
            for (int i = 2; i < data.Length; i += 3) if (data[i] < umbralInferior) data[i] = float.NaN;
            src.SetTo(data);
            

            return src;
        }

        private static Mat filtraReflejos_absoluto(Mat src, float umbralInferior, float umbralSuperior)
        {

            float[] data = new float[src.Rows * src.Cols * src.NumberOfChannels];
            src.CopyTo(data);
            for (int i = 2; i < data.Length; i += 3)
            {
                if (data[i] < umbralInferior) data[i] = float.NaN;
                else if (data[i] > umbralSuperior) data[i] = float.NaN;
            }
            src.SetTo(data);


            return src;
        }


        private static analisisDefectos[] filtraDefectos(analisisDefectos[] def, double umbralTamano)
        {
            // vector para recoger los índices de los poros a eliminar del vector
            int[] indexPorosMal = new int[0];

            // Si hay datos de poros
            if (def != null && def.Length > 0)
            {
                // buscamos los indices de los poros que no cumplen criterio o sean NaN
                for (int i = 0; i < def.Length; i++)
                    if (Math.Abs(def[i].prof) <= umbralTamano ||
                    def[i].diammm <= 0 ||
                    double.IsNaN(def[i].posRmm) ||
                    double.IsNaN(def[i].posArad) ||
                    double.IsNaN(def[i].posXmm) ||
                    double.IsNaN(def[i].posYmm) ||
                    double.IsNaN(def[i].diammm) ||
                    double.IsNaN(def[i].prof))
                        indexPorosMal = indexPorosMal.Append(i).ToArray();

                // si se ha detectado algún poro mal
                if (indexPorosMal.Length > 0)
                {
                    // Lista temporal para ir eliminando los poros no validos
                    List<analisisDefectos> temp = def.ToList();

                    // recorremos el vector de indexPorosMal al revés para que
                    // según eliminemos, no se alteren las posiciones de los poros que queremos eliminar
                    for (int i = indexPorosMal.Length - 1; i >= 0; i--)
                        temp.RemoveAt(indexPorosMal[i]);

                    // volvemos a pasar la lista a vector
                    def = temp.ToArray();
                }
            }

            return def;
        }

        private static resultadoPoros AnalizaPoros_Polar(ref analisisDefectos[] defectos, CritRechPoros crit)
        {
            List<analisisDefectos> defVal = new List<analisisDefectos>();
            
            // Sacamos los poros que exceden dimensiones maximas o fondo visible
            for (int i = 0; i < defectos.Length; i++)
            {
                if (defectos[i].diammm > crit.diamMax ||
                    defectos[i].prof > crit.profMax ||
                    (crit.fondoVis && defectos[i].prof > defectos[i].diammm))
                {
                    defVal.Add(defectos[i]);
                    defectos[i].defValido = true;
                }
            }
            // Si el numero de defTemp supera el maximo, rechazamos disco
            if (defVal.Count > crit.numMax){ return resultadoPoros.NumDefectosExcedido; }

            // Si no superan el maximo, calculamos distancias entre defTemp
            // y si es menor que la minima, rechazamos disco
            for (int i = 0; i < defVal.Count; i++)
            {
                for (int j = i + 1; j < defVal.Count; j++)
                {
                    double dist = dstPtos2D_Polar(
                        new PointF((float)defVal[i].posRmm, (float)defVal[i].posArad),
                        new PointF((float)defVal[j].posRmm, (float)defVal[j].posArad));

                    if (dist < crit.distMin) { return resultadoPoros.DefectosCerca; }
                }
            }

            // Si no ha habido rechazo
            return resultadoPoros.OK;
        }

        private static resultadoPoros AnalizaPoros_Cart(ref analisisDefectos[] defectos, CritRechPoros crit)
        {
            List<analisisDefectos> def = new List<analisisDefectos>();

            // Sacamos los poros que exceden dimensiones maximas o fondo visible
            for (int i = 0; i < defectos.Length; i++)
            {
                if (defectos[i].diammm > crit.diamMax ||
                    defectos[i].prof > crit.profMax ||
                    (crit.fondoVis && defectos[i].prof > defectos[i].diammm))
                {
                    def.Add(defectos[i]);
                    defectos[i].defValido = true;
                }
            }

            // Si el numero de defTemp supera el maximo, rechazamos disco
            if (def.Count > crit.numMax) { return resultadoPoros.NumDefectosExcedido; }

            // Si no superan el maximo, calculamos distancias entre defTemp
            // y si es menor que la minima, rechazamos disco
            for (int i = 0; i < def.Count; i++)
            {
                for (int j = i + 1; j < def.Count; j++)
                {
                    double dist = dstPtos2D_Cart(
                        new PointF((float)def[i].posXmm, (float)def[i].posYmm),
                        new PointF((float)def[j].posXmm, (float)def[j].posYmm));

                    if (dist < crit.distMin) { return resultadoPoros.DefectosCerca; }
                }
            }

            // Si no ha habido rechazo
            return resultadoPoros.OK;
        }


        private static Mat SacaROI(Mat pos_orig, Mat mascara_orig, Rectangle marco)
        {

            // hacemos que la máscara tenga los mismos canales que la posicion
            Mat mascara = new Mat(mascara_orig.Size, mascara_orig.Depth, pos_orig.NumberOfChannels);
            for(int i = 0; i < pos_orig.NumberOfChannels; i++)
                CvInvoke.InsertChannel(mascara_orig, mascara, i);

            // Aplicamos la mascara
            Mat posOut = new Mat();
            AplicaMascara(pos_orig, mascara, ref posOut);

            // Recortamos las posiciones filtradas segun marco
            return new Mat(posOut, marco);

        }


        private static analisisDefectos[] BuscaPoros(Mat posROI_crudo, Rectangle ROI, int NumPerfilometro, 
            bool EsEquilibrado, int NumFilasCapOrig, ParamBusqPoros param)
        {
            try
            {
                string titulo;

                // Aislamos las distancias en una matriz
                Mat dst = new Mat();
                CvInvoke.ExtractChannel(posROI_crudo, dst, 2);

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Convertimos la ImgROI en un plano recto

                /*
                // Inicializamos el visualizador 3D
                string id = "Nube puntos";
                Viz3d viz = new Viz3d(id);
                viz.SetBackgroundMeshLab();
                viz.ShowWidget(id + "_cs", new WCoordinateSystem(10.0));
                Rgb color = new Rgb(System.Drawing.Color.White);
                //          para mostrar:
                viz.ShowWidget(id, new WCloud(posROI_crudo, color.MCvScalar));
                viz.Spin();
                */


                // Si no es equilibrado, alineamos por columnas
                // si e sequilibardo, alineamos por filas
                Mat posModif = new Mat();
                Mat posROI_rect = new Mat();
                float[] medias = new float[0];
                float refMedias = 0;

                if (!EsEquilibrado)
                {

                    // Sacamos la media de cada columna
                    
                    medias = new float[posROI_crudo.Cols];
                    for (int i = 0; i < posROI_crudo.Cols; i++)
                    {
                        float[] col = new float[posROI_crudo.Rows];
                        dst.Col(i).CopyTo(col);

                        col = col.Where(x => !float.IsNaN(x)).ToArray();

                        if (col.Length == 0) medias[i] = float.NaN;
                        else medias[i] = col.Average();
                    }

                    
                    /*
                    medias = new float[posROI_crudo.Cols];
                    float[] srcZ = new float[posROI_crudo.Width * posROI_crudo.Height];
                    posROI_crudo.Split()[2].T().CopyTo(srcZ);

                    Parallel.For(0, medias.Length, i =>
                    {
                        // Calcular el índice inicial y la longitud de la columna en una sola operación
                        int startIdx = posROI_crudo.Height * i;
                        float[] colTemp = new float[posROI_crudo.Height];
                        int count = 0;

                        // Copiar valores no NaN directamente a colTemp
                        for (int j = 0; j < posROI_crudo.Height; j++)
                        {
                            float value = srcZ[startIdx + j];
                            if (!float.IsNaN(value))
                            {
                                colTemp[count++] = value;
                            }
                        }

                        if (count > 0)
                        {
                            Array.Sort(colTemp, 0, count);
                            medias[i] = colTemp[(count - 1) / 2];
                        }
                        else
                        {
                            medias[i] = float.NaN;
                        }
                    });
                    */

                    // Sacamos el valor de referencia para el factor de escalado
                    // Es el más cercano a 0
                    refMedias = medias.Max();

                    // Calculamos el factor de escalado para cada columna
                    float[] dstColARef = medias.Select(x => refMedias - x).ToArray();

                    // Sumamos a todas las columnas su factor para ponerlas en un plano a la misma altura
                    
                    for (int i = 0; i < dst.Cols; i++)
                    {
                        float[] col = new float[dst.Rows];
                        dst.Col(i).CopyTo(col);
                        col = col.Select(x => x + dstColARef[i]).ToArray();
                        dst.Col(i).SetTo(col);
                    }
                    

                    /*
                    Parallel.For(0, dst.Cols, i =>
                    {
                        float[] col = new float[dst.Rows];
                        dst.Col(i).CopyTo(col);
                        col = col.Select(x => x + dstColARef[i]).ToArray();
                        dst.Col(i).SetTo(col);
                    });
                    */

                    posModif = posROI_crudo.Clone();
                    CvInvoke.InsertChannel(dst, posModif, 2);
                    posROI_rect = posModif.Clone();

                }
                else
                {

                    // Sacamos la mediana de cada fila 
                    
                    medias = new float[posROI_crudo.Rows];
                    for (int i = 0; i < posROI_crudo.Rows; i++)
                    {
                        float[] fila = new float[posROI_crudo.Cols];
                        dst.Row(i).CopyTo(fila);

                        fila = fila.Where(x => !float.IsNaN(x)).ToArray();

                        if (fila.Length == 0) medias[i] = float.NaN;
                        else
                        {
                            Array.Sort(fila);
                            medias[i] = fila[(fila.Length - 1) / 2];
                        }
                    }

                    // Sacamos el valor de referencia para el factor de escalado
                    // Es el más cercano a 0
                    refMedias = medias.Max();

                    // Calculamos el factor de escalado para cada columna
                    float[] dstFilaARef = medias.Select(x => refMedias - x).ToArray();

                    // Sumamos a todas las columnas su valor para ponerlas en un plano a la misma altura
                    for (int i = 0; i < dst.Rows; i++)
                    {
                        float[] fila = new float[dst.Cols];
                        dst.Row(i).CopyTo(fila);
                        fila = fila.Select(x => x + dstFilaARef[i]).ToArray();
                        dst.Row(i).SetTo(fila);
                    }

                    posModif = posROI_crudo.Clone();
                    CvInvoke.InsertChannel(dst, posModif, 2);
                    posROI_rect = posModif.Clone();

                }

                
                //viz.ShowWidget(id, new WCloud(posModif, color.MCvScalar));
                //viz.Spin();

                //////////////////////////////////////////////////////////////////////////////////////////////////////////



                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Aplicamos filtro Hampel y bilateral


#if !OFFLINE
                posModif = TransformaMatrizPosiciones(posModif, refMedias);

                CvInvoke.ExtractChannel(posModif, dst, 2);
                dst = filtroHampel(dst, param.Hampel_kSize, param.Hampel_nDevTip);

                dst.ConvertTo(dst, DepthType.Cv32F);
                CvInvoke.BilateralFilter(dst.Clone(), dst, -1, param.Bilat_sigmaValor, param.Bilat_sigmaEspacio);
#else
                // Proceso para Offline

                posModif = TransformaMatrizPosiciones(posModif, refMedias);

                //posModif.ConvertTo(posModif, DepthType.Cv32F);
                //viz.ShowWidget(id, new WCloud(posModif, color.MCvScalar));
                //viz.ShowWidget(id + "_cs", new WCoordinateSystem(1000.0));
                //viz.Spin();
                //posModif.ConvertTo(posModif, DepthType.Cv32S);

                CvInvoke.ExtractChannel(posModif, dst, 2);
                dst = filtroHampel(dst, param.Hampel_kSize, param.Hampel_nDevTip);

                //CvInvoke.InsertChannel(dst, posModif, 2);
                //posModif.ConvertTo(posModif, DepthType.Cv32F);
                //viz.ShowWidget(id, new WCloud(posModif, color.MCvScalar));
                //viz.Spin();
                //CvInvoke.ExtractChannel(posModif, dst, 2);

                dst.ConvertTo(dst, DepthType.Cv32F);
                CvInvoke.BilateralFilter(dst.Clone(), dst, -1, param.Bilat_sigmaValor, param.Bilat_sigmaEspacio);

                //CvInvoke.InsertChannel(dst, posModif, 2);
                //viz.ShowWidget(id, new WCloud(posModif, color.MCvScalar));
                //viz.Spin();
                //viz.Dispose();
#endif

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos las filas del ImgROI para sacar su moda y binarizamos 
                // lo que se salga de la moda +- una banda

                int filasIter = (int)Math.Ceiling((double)dst.Rows / param.DimVentana);
                int colIter = (int)Math.Ceiling((double)dst.Cols / param.DimVentana);

                Mat[][] ventanasBin = new Mat[filasIter][];
                
                for (int f = 0; f < filasIter; f++)
                {
                    ventanasBin[f] = new Mat[colIter];
                    for (int c = 0; c < colIter; c++)
                    {
                        // posicion y dimensiones de la ventana
                        Rectangle ventana = new Rectangle(c * param.DimVentana, f * param.DimVentana,
                            param.DimVentana, param.DimVentana);
                        if (c == colIter - 1) ventana.Width = dst.Cols - ventana.X;
                        if (f == filasIter - 1) ventana.Height = dst.Rows - ventana.Y;

                        // aislamos los datos de la ventana
                        Mat zona = new Mat(dst, ventana);
                        float[] zona_data = new float[zona.Rows * zona.Cols];
                        zona.CopyTo(zona_data);
                        zona_data = zona_data.Where(x => !float.IsNaN(x)).ToArray();

                        // Si todos los datos son NaN, dibujamos la zona en negro y pasamos a siguiente iter 
                        if (zona_data.Length == 0)
                        {
                            zona = Mat.Zeros(zona.Rows, zona.Cols, DepthType.Cv8U, 1);
                            ventanasBin[f][c] = zona.Clone();
                            continue;
                        }

                        // Sacamos los datos de la normal y la moda
                        float[][] dataNorm = CalculaNormal(zona_data, 0);
                        float moda = dataNorm.Where(x => x[1] == dataNorm.Max(y => y[1])).ToArray()[0][0];

                        // Calculamos las distancias de cada punto a la superficie
                        // aplicando factor de escalado
                        zona -= moda;

                        Mat binMax = new Mat();
                        Mat binMin = new Mat();
                        CvInvoke.Threshold(zona, binMin, -param.bandaInferior_superf * 1000, 255, ThresholdType.BinaryInv);
                        CvInvoke.Threshold(zona, binMax, param.bandaSuperior_superf * 1000, 255, ThresholdType.Binary);
                        CvInvoke.BitwiseOr(binMin, binMax, zona);
                        zona.ConvertTo(zona, DepthType.Cv8U);
                        //CvInvoke.BitwiseNot(f_mat, f_mat);


                        // Guardamos la ventana binarizada
                        ventanasBin[f][c] = zona.Clone();
                    }

                }
                
                
                /*
                Parallel.For(0, filasIter, f =>
                {
                    ventanasBin[f] = new Mat[colIter];
                    Parallel.For(0, colIter, c =>
                    {
                        // posicion y dimensiones de la ventana
                        Rectangle ventana = new Rectangle(c * param.DimVentana, f * param.DimVentana,
                            param.DimVentana, param.DimVentana);
                        if (c == colIter - 1) ventana.Width = dst.Cols - ventana.X;
                        if (f == filasIter - 1) ventana.Height = dst.Rows - ventana.Y;

                        // aislamos los datos de la ventana
                        Mat zona = new Mat(dst, ventana);
                        float[] zona_data = new float[zona.Rows * zona.Cols];
                        zona.CopyTo(zona_data);
                        zona_data = zona_data.Where(x => !float.IsNaN(x)).ToArray();

                        // Si todos los datos son NaN, dibujamos la zona en negro y pasamos a siguiente iter 
                        if (zona_data.Length == 0)
                        {
                            zona = Mat.Zeros(zona.Rows, zona.Cols, DepthType.Cv8U, 1);
                            ventanasBin[f][c] = zona.Clone();
                            return;
                        }

                        // Sacamos los datos de la normal y la moda
                        float[][] dataNorm = CalculaNormal(zona_data, 0);
                        float moda = dataNorm.Where(x => x[1] == dataNorm.Max(y => y[1])).ToArray()[0][0];

                        // Calculamos las distancias de cada punto a la superficie
                        // aplicando factor de escalado
                        zona = moda - zona;

                        Mat binMax = new Mat();
                        Mat binMin = new Mat();
                        CvInvoke.Threshold(zona, binMin, -param.bandaInferior_superf * 1000, 255, ThresholdType.BinaryInv);
                        CvInvoke.Threshold(zona, binMax, param.bandaSuperior_superf * 1000, 255, ThresholdType.Binary);
                        CvInvoke.BitwiseOr(binMin, binMax, zona);
                        zona.ConvertTo(zona, DepthType.Cv8U);
                        //CvInvoke.BitwiseNot(f_mat, f_mat);


                        // Guardamos la ventana binarizada
                        ventanasBin[f][c] = zona.Clone();

                    });
                });
                */

                GC.Collect();
                dst.Dispose();

                // concatenamos las ventanas para crear una imagen binarizada de los defTemp
                Mat[] masc_filas = new Mat[filasIter];
                
                for (int i = 0; i < masc_filas.Length; i++)
                {
                    masc_filas[i] = new Mat();
                    CvInvoke.HConcat(ventanasBin[i], masc_filas[i]);
                    foreach (Mat mat in ventanasBin[i])
                        mat.Dispose();
                }
                
                /*
                Parallel.For(0, masc_filas.Length, i =>
                {
                    masc_filas[i] = new Mat();
                    CvInvoke.HConcat(ventanasBin[i], masc_filas[i]);
                    foreach (Mat mat in ventanasBin[i])
                        mat.Dispose();
                });
                */

                Mat dstBin = new Mat();
                CvInvoke.VConcat(masc_filas, dstBin);
                foreach (Mat mat in masc_filas)
                    mat.Dispose();


                //MostrarImagenReducida(dstBin, -1, factorAncho, factorAlto, "dstBin");
                //dstBin.Save(aux.pathResultadosDebug + "\\dstBin.tif");
                //CvInvoke.WaitKey();



                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Hacemos un cierre para juntar partes del mismo poro

                // Definimos el kernel e iteraciones para operacion
                Mat kernel = CvInvoke.GetStructuringElement(ElementShape.Rectangle,
                    new Size(3, 3),
                    new Point(-1, -1));

                // Hacemos las operaciones
                CvInvoke.Dilate(dstBin, dstBin, kernel,
                    new Point(-1, -1),
                    param.iterCierre,
                    BorderType.Default,
                    new MCvScalar(255));
                CvInvoke.Erode(dstBin, dstBin, kernel,
                    new Point(-1, -1),
                    param.iterCierre,
                    BorderType.Default,
                    new MCvScalar(255));
                kernel.Dispose();


                // La guardamos
                //MostrarImagenReducida(dstBin, -1, factorAncho, factorAlto, "dstBin");
                //dstBin.Save(aux.pathResultadosDebug + "\\dstBinCerrado.tif");
                //CvInvoke.WaitKey();



                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Hacemos una apertura para eliminar puntos atípicos dispersos

                // Definimos el kernel e iteraciones para operacion
                kernel = CvInvoke.GetStructuringElement(ElementShape.Rectangle,
                    new Size(3, 3),
                    new Point(-1, -1));

                // Hacemos las operaciones
                CvInvoke.Erode(dstBin, dstBin, kernel,
                    new Point(-1, -1),
                    param.iterApertura,
                    BorderType.Default,
                    new MCvScalar(255));
                CvInvoke.Dilate(dstBin, dstBin, kernel,
                    new Point(-1, -1),
                    param.iterApertura,
                    BorderType.Default,
                    new MCvScalar(255));
                kernel.Dispose();


                //// La guardamos
                //MostrarImagenReducida(dstBin, -1, factorAncho, factorAlto, "dstBin");
                //dstBin.Save(aux.pathResultadosDebug + "\\dstBinAbierto.tif");
                //CvInvoke.WaitKey();
                //CvInvoke.DestroyAllWindows();



                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Hacemos búsqueda de contornos para sacar datos morfológicos de posibles poros

                VectorOfVectorOfPoint cont = new VectorOfVectorOfPoint();
                CvInvoke.FindContours(dstBin, cont, new Mat(), RetrType.Tree, ChainApproxMethod.ChainApproxNone);
                dstBin.Dispose();

                // Añadimos los marcos de contorno que superen medidas mínimas y no esté contenido por
                // otro rectangulo
                Rectangle[] marcos_px = new Rectangle[0];
                for (int i = 0; i < cont.Size; i++)
                {
                    Rectangle temp = CvInvoke.BoundingRectangle(cont[i]);
                    if (temp.Size.Width >= param.DiamPxMin && temp.Size.Height >= param.DiamPxMin)
                    {
                        bool rectContenido = false;
                        for (int j = 0; j < marcos_px.Length; j++)
                            if (marcos_px[j].Contains(temp))
                                rectContenido = true;

                        if (!rectContenido)
                            marcos_px = marcos_px.Append(temp).ToArray();
                    }

                }
                cont.Dispose();

                GC.Collect();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Conseguimos los datos morfológicos de los defTemp detectados
                analisisDefectos[] datos;
                if (NumPerfilometro == 2) datos = AnalisisCandidatos_Cart(marcos_px, posROI_crudo, posROI_rect, medias, refMedias, ROI, NumPerfilometro, EsEquilibrado, NumFilasCapOrig);
                else datos = AnalisisCandidatos_Polar(marcos_px, posROI_crudo, posROI_rect, medias, refMedias, ROI, NumPerfilometro);

                GC.Collect();
                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Filtramos los poros con valores NaN o con prof. inferior a umbralTamano
                datos = filtraDefectos(datos, param.UmbralTamano);

                return datos;
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción buscando poros en candidatos: " + e.Message);

                return new analisisDefectos[0];
            }

        }

        public static float[][] CalculaNormal(float[] valores, int decimales)
        {
            // Filtramos valores
            valores = valores.Select(x => (float)Math.Round(x, decimales)).ToArray();


            // Si todos los valores son NaN, devolvemos vacio el vector
            if (valores.Length == 0) return new float[0][];

            // Ordenamos
            Array.Sort(valores);

            // Sacamos valores de la normal
            // [x][0] = valor
            // [x][1] = Nº apariciones
            float[][] data_norm = new float[valores.Distinct().Count()][];
            float[] valDistint = valores.Distinct().ToArray();
            for (int i = 0; i < data_norm.Length; i++)
            {
                data_norm[i] = new float[2];

                data_norm[i][0] = valDistint[i];

                int len_orig = valores.Length;
                valores = valores.Where(x => x != data_norm[i][0]).ToArray();
                data_norm[i][1] = len_orig - valores.Length;
            }

            return data_norm;
        }

        private static void TransfGeomCap(ref Mat pos, int NumPerf, bool esEquil, int NumFilasCapOrig)
        {

            /*
            // Inicializamos el visualizador 3D
            string id = "Nube puntos";
            Viz3d viz = new Viz3d(id);
            viz.SetBackgroundMeshLab();
            viz.ShowWidget(id + "_cs", new WCoordinateSystem(10.0));
            Rgb ColorWhite = new Rgb(Color.White);
            //          para mostrar:
            viz.ShowWidget(id, new WCloud(pos, ColorWhite.MCvScalar));
            viz.Spin();
            */

            // Inicializamos variables a usar en el switch
            Mat cos, sen, ch1, ch3;

            switch (NumPerf)
            {
                case 1:

                    // rotamos respecto al centro la inclinación del perf.
                    //
                    // componente del coseno
                    cos = new Mat();
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(
                        Math.Cos(angPerf_P1 / 360 * 2 * Math.PI),
                        1,
                        Math.Cos(angPerf_P1 / 360 * 2 * Math.PI))), cos);
                    // componente del seno
                    sen = new Mat();
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(
                        Math.Sin(angPerf_P1 / 360 * 2 * Math.PI),
                        1,
                        Math.Sin(angPerf_P1 / 360 * 2 * Math.PI))), sen);
                    // le damos el signo negativo a las 'z' de la componente seno
                    CvInvoke.Multiply(sen, new ScalarArray(new MCvScalar(
                        1,
                        1,
                        -1)), sen);
                    // intercambiamos las componentes de x y z para que en la suma 
                    // se sumen componentes diferentes
                    ch1 = new Mat();
                    ch3 = new Mat();
                    CvInvoke.ExtractChannel(sen, ch3, 2);
                    CvInvoke.ExtractChannel(sen, ch1, 0);
                    CvInvoke.InsertChannel(ch3, sen, 0);
                    CvInvoke.InsertChannel(ch1, sen, 2);
                    // se suman componentes
                    CvInvoke.Add(cos, sen, pos);


                    // trasladamos el centro al eje de giro
                    pos -= new MCvScalar(
                        dstXPerf_centDisc_P1,
                        0,
                        0);


                    // cambiamos de signo las X para quedarnos en el semiplano positivo
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(-1, 1, 1)), pos);
                    break;

                case 2:
                    // cambiamos los valores de Y
                    float dist;
                    if (esEquil) dist = (float)dstPtos2D_Polar(new PointF((float)radioDisco, 0), new PointF((float)radioDisco, (float)(2 * Math.PI / NumFilasCapOrig)));
                    else dist = (float)dstPtos2D_Polar(new PointF((float)radioDisco, 0), new PointF((float)radioDisco, (float)(2 * Math.PI / pos.Rows)));
                    dist *= 10;
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(1, dist, 1)), pos);

                    // movemos en X para poner el 0 en el canto opuesto al gorro
                    pos -= new MCvScalar(dstXPerf_centDisc_P2, 0, 0);
                    break;

                case 3:
                    // trasladamos el centro al eje de giro
                    pos -= new MCvScalar(dstXPerf_centDisc_P3, 0, 0);

                    // cambiamos de signo las X para quedarnos en el semiplano positivo
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(-1, 1, 1)), pos);
                    break;

                case 4:

                    // rotamos respecto al centro la inclinación del perf.
                    //
                    // componente del coseno
                    cos = new Mat();
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(
                        Math.Cos(angPerf_P4 / 360 * 2 * Math.PI),
                        1,
                        Math.Cos(angPerf_P4 / 360 * 2 * Math.PI))), cos);
                    // componente del seno
                    sen = new Mat();
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(
                        Math.Sin(angPerf_P4 / 360 * 2 * Math.PI),
                        1,
                        Math.Sin(angPerf_P4 / 360 * 2 * Math.PI))), sen);
                    // le damos el signo negativo a las 'z' de la componente seno
                    CvInvoke.Multiply(sen, new ScalarArray(new MCvScalar(
                        1,
                        1,
                        -1)), sen);
                    // intercambiamos las componentes de x y z para que en la suma 
                    // se sumen componentes diferentes
                    ch1 = new Mat();
                    ch3 = new Mat();
                    CvInvoke.ExtractChannel(sen, ch3, 2);
                    CvInvoke.ExtractChannel(sen, ch1, 0);
                    CvInvoke.InsertChannel(ch3, sen, 0);
                    CvInvoke.InsertChannel(ch1, sen, 2);
                    // se suman componentes
                    CvInvoke.Add(cos, sen, pos);

                    // trasladamos el centro al eje de giro
                    pos -= new MCvScalar(
                        dstXPerf_centDisc_P4,
                        0,
                        0);

                    // cambiamos de signo las X para quedarnos en el semiplano positivo
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(-1, 1, 1)), pos);
                    break;

                case 5:
                    // trasladamos el centro al eje de giro
                    pos -= new MCvScalar(dstXPerf_centDisc_P5, 0, 0);

                    // cambiamos de signo las X para quedarnos en el semiplano positivo
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(-1, 1, 1)), pos);
                    break;

                default:
                    throw new Exception("El nº de perfilometro" + NumPerf + " no tiene asignada transformacion");
            }

        }

        private static analisisDefectos[] AnalisisCandidatos_Polar(Rectangle[] marcos_px, Mat posROI_crudo,
            Mat posROI_rect, float[] medCol, float cotaROI_rect, Rectangle ROI, int NumPerf)
        {
            // variables locales
            double radFrame = 2 * Math.PI / posROI_crudo.Rows;
            analisisDefectos[] datosDef = new analisisDefectos[0];

            // Calculamos la inclinación del plano en X
            float inclinacionPlanoEnX = 0;
            for (int j = 1; j < medCol.Length; j++)
                inclinacionPlanoEnX += (medCol[j] - medCol[j - 1]) / medCol.Length;

            // Trasladamos y rotamos la nube de puntos cruda para que el valor
            // de X coincida con el valor del radio.
            TransfGeomCap(ref posROI_crudo, NumPerf, false, 0);


            /*
            // Inicializamos el visualizador 3D
            string id = "Nube puntos";
            Viz3d viz = new Viz3d(id);
            viz.SetBackgroundMeshLab();
            viz.ShowWidget(id + "_cs", new WCoordinateSystem(1.0));
            Rgb color = new Rgb(System.Drawing.Color.White);
            //          para mostrar:
            viz.ShowWidget(id, new WCloud(posROI_rect, color.MCvScalar));
            viz.Spin();
            */

            // recorremos la lista de rectangulos para analizar cada defecto 
            // de forma individual
            for (int i = 0; i < marcos_px.Length; i++)
            {
                float[] valor = new float[3];

                // Hacemos más grande el recorte y limitamos valores
                Rectangle recorte = marcos_px[i];
                recorte.Inflate(recorte.Width / 2, recorte.Height / 2);
                if (recorte.X < 0) { recorte.Width += recorte.X; recorte.X = 0; }
                if (recorte.Y < 0) { recorte.Height += recorte.Y; recorte.Y = 0; }
                if (recorte.Right > posROI_rect.Cols) { recorte.Width -= recorte.Right - posROI_rect.Cols; }
                if (recorte.Bottom > posROI_rect.Rows) { recorte.Height -= recorte.Bottom - posROI_rect.Rows; }

                // sacamos recorte de zona recta
                Mat cand = new Mat(posROI_rect, recorte);
                cand = TransformaMatrizPosiciones(cand, cotaROI_rect);
                cand.ConvertTo(cand, DepthType.Cv32F);
                // normalizamos los valores en Y
                float[] valRef = new float[3];
                cand.Row(0).Col(0).CopyTo(valRef);
                cand -= new MCvScalar(0, valRef[1], 0);
                //          para mostrar:
                //viz.ShowWidget(id, new WCloud(cand, color.MCvScalar));
                //viz.Spin();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Filtramos recorte

                Mat dst = new Mat();
                CvInvoke.ExtractChannel(cand, dst, 2);

                dst.ConvertTo(dst, DepthType.Cv32S);
                dst = filtroHampel(dst, 3, AnalisCandPol_Hampel_nDevTip);
                dst.ConvertTo(dst, DepthType.Cv32F);

                /*
                CvInvoke.InsertChannel(dst, cand, 2);
                viz.ShowWidget(id, new WCloud(cand, color.MCvScalar));
                viz.Spin();
                CvInvoke.ExtractChannel(cand, dst, 2);
                */

                CvInvoke.BilateralFilter(dst.Clone(), dst, -1, AnalisCandPol_Bilat_sigma, AnalisCandPol_Bilat_sigma);
                
                /*
                CvInvoke.InsertChannel(dst, cand, 2);
                viz.ShowWidget(id, new WCloud(cand, color.MCvScalar));
                viz.Spin();
                */

                cand.Dispose();
                ////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Binarizamos por debajo de la cota y analizamos cada zona
                Mat dstBin = new Mat();
                datosCand[] datosZonas = new datosCand[0];
                CvInvoke.Threshold(dst, dstBin, (cotaROI_rect - AnalisCandPol_umbralBin) * 1000, 255, ThresholdType.BinaryInv);
                dstBin.ConvertTo(dstBin, DepthType.Cv8U);

                //MostrarImagenReducida(dstBin, - 1, 5, 5, "dstBin");
                //CvInvoke.WaitKey();

                Mat datos = new Mat();
                Mat zonas = new Mat();
                int[] val = new int[5];
                CvInvoke.ConnectedComponentsWithStats(dstBin, zonas, datos, new Mat());

                for(int j = 1; j < datos.Rows; j ++)
                {
                    datosZonas = datosZonas.Append(new datosCand()).ToArray();
                    int idxDatos = datosZonas.Length - 1;

                    Mat zonaBin = new Mat();
                    CvInvoke.InRange(zonas, new ScalarArray(new MCvScalar(j)), new ScalarArray(new MCvScalar(j)), zonaBin);
                    VectorOfVectorOfPoint cont = new VectorOfVectorOfPoint();
                    CvInvoke.FindContours(zonaBin, cont, new Mat(), RetrType.Tree, ChainApproxMethod.ChainApproxNone);

                    datos.Row(j).CopyTo(val);
                    float areaCont = val[4];
                    float areaMarco = val[2] * val[3];
                    float perimCont = (float)CvInvoke.ArcLength(cont[0], true);
                    RotatedRect rect = CvInvoke.MinAreaRect(cont[0]);
                    cont.Dispose();

                    datosZonas[idxDatos].marco = rect;
                    datosZonas[idxDatos].diampx = (float)Math.Sqrt(Math.Pow(rect.Size.Width, 2) + Math.Pow(rect.Size.Height, 2));
                    datosZonas[idxDatos].area = areaCont * AnalisCandPol_areaPixel;
                    datosZonas[idxDatos].circul = (float)(4 * Math.PI * areaCont / Math.Pow(perimCont, 2));
                    datosZonas[idxDatos].rectang = areaCont / areaMarco;
                    
                    Mat dstZona = new Mat();
                    AplicaMascara(dst, zonaBin, ref dstZona);
                    zonaBin.Dispose();
                    dstZona.MinMax(out double[] minVal_zona, out double[] _, out _, out _);

                    datosZonas[idxDatos].profundidad = cotaROI_rect - (float)minVal_zona[0] / 1000;

                    float[] dstZonas_data = new float[dstZona.Rows * dstZona.Cols];
                    dstZona.CopyTo(dstZonas_data);
                    datosZonas[idxDatos].volumen = dstZonas_data.Where(x => !float.IsNaN(x))
                        .Select(x => Math.Abs(cotaROI_rect * 1000 - x)).Sum() / 1E3f * AnalisCandPol_areaPixel;

                }

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Binarizamos por encima de la cota y analizamos cada zona

                dstBin = new Mat();
                CvInvoke.Threshold(dst, dstBin, (cotaROI_rect + AnalisCandPol_umbralBin) * 1000, 255, ThresholdType.Binary);
                dstBin.ConvertTo(dstBin, DepthType.Cv8U);

                //MostrarImagenReducida(dstBin, -1, 5, 5, "dstBin");
                //CvInvoke.WaitKey();

                datos = new Mat();
                zonas = new Mat();
                CvInvoke.ConnectedComponentsWithStats(dstBin, zonas, datos, new Mat());

                for (int j = 1; j < datos.Rows; j++)
                {
                    datosZonas = datosZonas.Append(new datosCand()).ToArray();
                    int idxDatos = datosZonas.Length - 1;

                    Mat zonaBin = new Mat();
                    CvInvoke.InRange(zonas, new ScalarArray(new MCvScalar(j)), new ScalarArray(new MCvScalar(j)), zonaBin);
                    VectorOfVectorOfPoint cont = new VectorOfVectorOfPoint();
                    CvInvoke.FindContours(zonaBin, cont, new Mat(), RetrType.Tree, ChainApproxMethod.ChainApproxNone);

                    datos.Row(j).CopyTo(val);
                    float areaCont = val[4];
                    float areaMarco = val[2] * val[3];
                    float perimCont = (float)CvInvoke.ArcLength(cont[0], true);
                    RotatedRect rect = CvInvoke.MinAreaRect(cont[0]);
                    cont.Dispose();

                    datosZonas[idxDatos].marco = rect;
                    datosZonas[idxDatos].diampx = (float)Math.Sqrt(Math.Pow(rect.Size.Width, 2) + Math.Pow(rect.Size.Height, 2));
                    datosZonas[idxDatos].area = areaCont * AnalisCandPol_areaPixel;
                    datosZonas[idxDatos].circul = (float)(4 * Math.PI * areaCont / Math.Pow(perimCont, 2));
                    datosZonas[idxDatos].rectang = areaCont / areaMarco;

                    Mat dstZona = new Mat();
                    AplicaMascara(dst, zonaBin, ref dstZona);
                    zonaBin.Dispose();
                    dstZona.MinMax(out _, out double[] maxVal_zona, out _, out Point[] _);

                    datosZonas[idxDatos].profundidad = cotaROI_rect - (float)maxVal_zona[0] / 1000;

                    float[] dstZonas_data = new float[dstZona.Rows * dstZona.Cols];
                    dstZona.CopyTo(dstZonas_data);
                    datosZonas[idxDatos].volumen = dstZonas_data.Where(x => !float.IsNaN(x))
                        .Select(x => Math.Abs(cotaROI_rect * 1000 - x)).Sum() / 1E3f * AnalisCandPol_areaPixel;

                }

                dst.Dispose();
                datos.Dispose();
                zonas.Dispose();

                CvInvoke.DestroyAllWindows();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Descartamos los candidatos que no son defTemp

                int[] idx_rech = new int[0];

                // se rechazan las zonas pequeñas
                for (int j = 0; j < datosZonas.Length; j++)
                {
                    // Si es muy pequeño
                    if (datosZonas[j].area < rechazoCandidPol_minArea &&
                        ((datosZonas[j].profundidad > 0 &&
                        datosZonas[j].profundidad < rechazoCandidPol_minProf) ||
                        (datosZonas[j].profundidad < 0)))
                    {
                        idx_rech = idx_rech.Append(j).ToArray();
                        continue;
                    }
                }
                if (idx_rech.Length > 0)
                {
                    // Lista temporal para ir eliminando los candidatos no validos
                    List<datosCand> temp = datosZonas.ToList();

                    // recorremos el vector de idx_rech al revés para que
                    // según eliminemos, no se alteren las posiciones de los candidatos que queremos eliminar
                    for (int j = idx_rech.Length - 1; j >= 0; j--)
                        temp.RemoveAt(idx_rech[j]);

                    // volvemos a pasar la lista a vector
                    datosZonas = temp.ToArray();
                }
                idx_rech = new int[0];

                // Se rechazan las zonas cuya altura media 
                // supere la altura maxima (irreales)
                for (int j = 0; j < datosZonas.Length; j++)
                    if (datosZonas[j].volumen / datosZonas[j].area > Math.Abs(datosZonas[j].profundidad))
                        idx_rech = idx_rech.Append(j).ToArray();
                if (idx_rech.Length > 0)
                {
                    // Lista temporal para ir eliminando los candidatos no validos
                    List<datosCand> temp = datosZonas.ToList();

                    // recorremos el vector de idx_rech al revés para que
                    // según eliminemos, no se alteren las posiciones de los candidatos que queremos eliminar
                    for (int j = idx_rech.Length - 1; j >= 0; j--)
                        temp.RemoveAt(idx_rech[j]);

                    // volvemos a pasar la lista a vector
                    datosZonas = temp.ToArray();
                    temp = null;
                }
                idx_rech = new int[0];

                // se rechazan los candidatos que tengan mayor
                // volumen de exceso de material que de defecto
                float vol_exc = 0;
                float vol_def = 0;
                for(int j = 0; j < datosZonas.Length; j++)
                {
                    if (datosZonas[j].profundidad > 0) vol_def += datosZonas[j].volumen;
                    if (datosZonas[j].profundidad < 0) vol_exc += datosZonas[j].volumen;
                }
                if (vol_def != 0 && vol_exc / vol_def > rechazoCandidPol_MaxRelVol) continue;

                // se rechazan las zonas de exceso de material que no sean rebabas
                for (int j = 0; j < datosZonas.Length; j++)
                {
                    float areaCircunfDef = (float)(Math.PI * Math.Pow(datosZonas[j].diampx / 2, 2));

                    if (datosZonas[j].profundidad < 0 &&
                    ((datosZonas[j].area / AnalisCandPol_areaPixel) / areaCircunfDef  > rechazoCandidPol_relAreaRebaba ||
                    -datosZonas[j].profundidad < rechazoCandidPol_alturaRebaba))
                        idx_rech = idx_rech.Append(j).ToArray();
                }
                if (idx_rech.Length > 0)
                {
                    // Lista temporal para ir eliminando los candidatos no validos
                    List<datosCand> temp = datosZonas.ToList();

                    // recorremos el vector de idx_rech al revés para que
                    // según eliminemos, no se alteren las posiciones de los candidatos que queremos eliminar
                    for (int j = idx_rech.Length - 1; j >= 0; j--)
                        temp.RemoveAt(idx_rech[j]);

                    // volvemos a pasar la lista a vector
                    datosZonas = temp.ToArray();
                }
                idx_rech = new int[0];

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Si no sobrevive ninguna zona, pasamos a siguiente candidato
                if (datosZonas.Length == 0) continue;

                // Si sobrevive alguna, sacamos datos de defecto
                analisisDefectos def = new analisisDefectos();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Pos centro px lo ponemos en relación a la captura original
                def.posXpx = marcos_px[i].X + marcos_px[i].Width / 2 + ROI.X;
                def.posYpx = marcos_px[i].Y + marcos_px[i].Height / 2 + ROI.Y;

                // Guardamos el RotatedRect en la estructura para dibujarlo luego
                def.marco = marcos_px[i];

                // Pos centro mm
                posROI_crudo.Row(marcos_px[i].Y + marcos_px[i].Height / 2).
                    Col(marcos_px[i].X + marcos_px[i].Width / 2).CopyTo(valor);
                def.posRmm = valor[0];
                def.posArad = def.posYpx * radFrame;
                

                // El diametro en pixels es la diagonal entre dos extremos:
                def.diampx = (int)Math.Sqrt(
                    Math.Pow(marcos_px[i].Size.Width, 2) +
                    Math.Pow(marcos_px[i].Size.Height, 2));


                // El alto y el ancho lo hacemos con la distancia entre vertices
                Point[] vertices_px = new Point[4];
                vertices_px[0] = new Point(marcos_px[i].X, marcos_px[i].Y);
                vertices_px[1] = new Point(marcos_px[i].X + marcos_px[i].Width, marcos_px[i].Y);
                vertices_px[2] = new Point(marcos_px[i].X + marcos_px[i].Width, marcos_px[i].Y + marcos_px[i].Height);
                vertices_px[3] = new Point(marcos_px[i].X, marcos_px[i].Y + marcos_px[i].Height);
                Point3f[] vertices_mm = new Point3f[4];
                for (int j = 0; j < vertices_mm.Length; j++)
                {
                    // Limitamos valores de vertices a valores dentro de la matriz
                    int X = vertices_px[j].X;
                    if (X < 0) X = 0;
                    if (X > posROI_crudo.Cols - 1) X = posROI_crudo.Cols - 1;
                    int Y = vertices_px[j].Y;
                    if (Y < 0) Y = 0;
                    if (Y > posROI_crudo.Rows - 1) Y = posROI_crudo.Rows - 1;

                    posROI_crudo.Row(Y).Col(X).CopyTo(valor);
                    vertices_mm[j] = new Point3f();
                    vertices_mm[j].x = valor[0];
                    vertices_mm[j].y = Y * (float)radFrame;
                    if (!float.IsNaN(valor[2])) vertices_mm[j].z = valor[2];
                    else
                    {
                        // Sustituimos la Z por la media de la columna
                        vertices_mm[j].z = medCol[X];

                        // Hayamos la media de X de la columna quitando los valores NaN
                        float[] XCol = new float[posROI_crudo.Rows];
                        float[] ZCol = new float[posROI_crudo.Rows];
                        posROI_crudo.Col(X).Split()[0].CopyTo(XCol);
                        posROI_crudo.Col(X).Split()[2].CopyTo(ZCol);
                        ZCol = ZCol.Select(x => x * 0).ToArray();
                        XCol = XCol.Zip(ZCol, (x, y) => x + y).Where(x => !float.IsNaN(x)).ToArray();
                        // Si hay datos, se estima con la media
                        if (XCol.Length > 0) vertices_mm[j].x = XCol.Average();
                        // Si no hay datos, dejamos el NaN
                        else vertices_mm[j].z = float.NaN;
                    }
                }

                // Se calculan el alto y al ancho con los 3 primero vertices
                def.ancho1 = dstPtos3D_Polar(vertices_mm[0], vertices_mm[1]);
                def.alto1 = dstPtos3D_Polar(vertices_mm[1], vertices_mm[2]);
                def.ancho2 = dstPtos3D_Polar(vertices_mm[2], vertices_mm[3]);
                def.alto2 = dstPtos3D_Polar(vertices_mm[3], vertices_mm[0]);


                // El diametro en milimetros lo hallamos como el diametro de la circunferencia contendia
                // por el trapecio.

                // Definimos puntos medios 
                Point3f[] ptosMed = new Point3f[4];
                ptosMed[0] = new Point3f(
                    (vertices_mm[0].x + vertices_mm[1].x) / 2,
                    (vertices_mm[0].y + vertices_mm[1].y) / 2,
                    (vertices_mm[0].z + vertices_mm[1].z) / 2);
                ptosMed[1] = new Point3f(
                    (vertices_mm[1].x + vertices_mm[2].x) / 2,
                    (vertices_mm[1].y + vertices_mm[2].y) / 2,
                    (vertices_mm[1].z + vertices_mm[2].z) / 2);
                ptosMed[2] = new Point3f(
                    (vertices_mm[2].x + vertices_mm[3].x) / 2,
                    (vertices_mm[2].y + vertices_mm[3].y) / 2,
                    (vertices_mm[2].z + vertices_mm[3].z) / 2);
                ptosMed[3] = new Point3f(
                    (vertices_mm[3].x + vertices_mm[0].x) / 2,
                    (vertices_mm[3].y + vertices_mm[0].y) / 2,
                    (vertices_mm[3].z + vertices_mm[0].z) / 2);

                // Sacamos distancias de puntos medios a centro, suponiendo altura de centro como 
                // la media de la altura de los cuatro vertices.
                float posZcent = 0;
                int div = 0;
                for (int j = 0; j < vertices_mm.Length; j++)
                {
                    if (!float.IsNaN(vertices_mm[j].z))
                    {
                        posZcent += vertices_mm[j].z;
                        div++;
                    }
                }
                if (div != 0)
                    posZcent /= div;

                double MaxDstPtoMed = 0;
                double MinDstPtoMed = double.MaxValue;
                for (int j = 0; j < ptosMed.Length; j++)
                {
                    double temp = dstPtos3D_Polar(
                        new Point3f((float)def.posRmm, (float)def.posArad, posZcent),
                        ptosMed[j]);
                    if (temp > MaxDstPtoMed) MaxDstPtoMed = temp;
                    if (temp < MinDstPtoMed) MinDstPtoMed = temp;
                }

                // Si ha habido alguna distancia valida, se estima el diametro
                if (MaxDstPtoMed != 0 && MinDstPtoMed != double.MaxValue)
                    def.diammm = (MaxDstPtoMed + MinDstPtoMed) / 2 * 2;
                else
                    def.diammm = 0;

                // Se limita el valor máximo del diametro al escalado por pixeles, 
                // teniendo en cuenta la inclinación del plano
                if (def.diammm > def.diampx * Math.Sqrt(AnalisCandPol_areaPixel + Math.Pow(inclinacionPlanoEnX, 2)))
                    def.diammm = def.diampx * Math.Sqrt(AnalisCandPol_areaPixel + Math.Pow(inclinacionPlanoEnX, 2));

                // La profundidad es la de la zona. Si hay más de una, se considera un golpe y 
                // será la más grande de las zonas.
                def.prof = datosZonas.Max(x => x.profundidad);
                // Si todas son negativas, la profundidad será la más pequeña
                if (def.prof < 0) def.prof = datosZonas.Min(x => x.profundidad);

                // Agregamos el defecto a la lista
                datosDef = datosDef.Append(def).ToArray();

                GC.Collect();
            }
            //viz.Dispose();
            return datosDef;

        }

        private static analisisDefectos[] AnalisisCandidatos_Cart(Rectangle[] marcos_px, Mat posROI_crudo,
            Mat posROI_rect, float[] medCol, float cotaROI_rect, Rectangle ROI, int NumPerf, bool EsEquilibrado, int NumFilasCapOrig)
        {

            // variables locales
            analisisDefectos[] datosDef = new analisisDefectos[0];

            // Calculamos la inclinación del plano en X
            float inclinacionPlanoEnX = 0;
            for (int j = 1; j < medCol.Length; j++)
                inclinacionPlanoEnX += (medCol[j] - medCol[j - 1]) / medCol.Length;

            // modificamos las matrices de posicion para cambiar la separación fija
            // entre capturas
            TransfGeomCap(ref posROI_crudo, NumPerf, EsEquilibrado, NumFilasCapOrig);



            /*
            // Inicializamos el visualizador 3D
            string id = "Nube puntos";
            Viz3d viz = new Viz3d(id);
            viz.SetBackgroundMeshLab();
            viz.ShowWidget(id + "_cs", new WCoordinateSystem(1.0));
            Rgb color = new Rgb(System.Drawing.Color.White);
            */


            // recorremos la lista de valores en pixels para 
            // calcular la informacion en mm
            for (int i = 0; i < marcos_px.Length; i++)
            {
                float[] valor = new float[3];
                

                // Hacemos más grande el recorte y limitamos valores
                Rectangle recorte = marcos_px[i];
                recorte.Inflate(recorte.Width / 2, recorte.Height / 2);
                if (recorte.X < 0) { recorte.Width += recorte.X; recorte.X = 0; }
                if (recorte.Y < 0) { recorte.Height += recorte.Y; recorte.Y = 0; }
                if (recorte.Right > posROI_rect.Cols) { recorte.Width -= recorte.Right - posROI_rect.Cols; }
                if (recorte.Bottom > posROI_rect.Rows) { recorte.Height -= recorte.Bottom - posROI_rect.Rows; }

                // sacamos recorte de zona recta
                Mat cand = new Mat(posROI_rect, recorte);
                cand = TransformaMatrizPosiciones(cand, cotaROI_rect);
                cand.ConvertTo(cand, DepthType.Cv32F);
                // normalizamos los valores en Y
                float[] valRef = new float[3];
                cand.Row(0).Col(0).CopyTo(valRef);
                cand -= new MCvScalar(0, valRef[1], 0);
                //          para mostrar:
                //viz.ShowWidget(id, new WCloud(cand, color.MCvScalar));
                //viz.Spin();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Filtramos recorte

                Mat dst = new Mat();
                CvInvoke.ExtractChannel(cand, dst, 2);

                dst.ConvertTo(dst, DepthType.Cv32S);
                dst = filtroHampel(dst, 3, AnalisCandCart_Hampel_nDevTip);
                dst.ConvertTo(dst, DepthType.Cv32F);

                CvInvoke.InsertChannel(dst, cand, 2);

                //viz.ShowWidget(id, new WCloud(cand, color.MCvScalar));
                //viz.Spin();

                CvInvoke.ExtractChannel(cand, dst, 2);
                CvInvoke.BilateralFilter(dst.Clone(), dst, -1, AnalisCandCart_Bilat_sigma, AnalisCandCart_Bilat_sigma);
                CvInvoke.InsertChannel(dst, cand, 2);

                //viz.ShowWidget(id, new WCloud(cand, color.MCvScalar));
                //viz.Spin();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Binarizamos por debajo de la cota y analizamos cada zona
                Mat dstBin = new Mat();
                datosCand[] datosZonas = new datosCand[0];
                CvInvoke.Threshold(dst, dstBin, (cotaROI_rect - AnalisCandCart_umbralBin) * 1000, 255, ThresholdType.BinaryInv);
                dstBin.ConvertTo(dstBin, DepthType.Cv8U);

                //MostrarImagenReducida(dstBin, - 1, 1, 1, "dstBin");
                //CvInvoke.WaitKey();

                Mat datos = new Mat();
                Mat zonas = new Mat();
                int[] val = new int[5];
                CvInvoke.ConnectedComponentsWithStats(dstBin, zonas, datos, new Mat());

                for (int j = 1; j < datos.Rows; j++)
                {
                    datosZonas = datosZonas.Append(new datosCand()).ToArray();
                    int idxDatos = datosZonas.Length - 1;

                    Mat zonaBin = new Mat();
                    CvInvoke.InRange(zonas, new ScalarArray(new MCvScalar(j)), new ScalarArray(new MCvScalar(j)), zonaBin);
                    VectorOfVectorOfPoint cont = new VectorOfVectorOfPoint();
                    CvInvoke.FindContours(zonaBin, cont, new Mat(), RetrType.Tree, ChainApproxMethod.ChainApproxNone);

                    datos.Row(j).CopyTo(val);
                    float areaCont = val[4];
                    float areaMarco = val[2] * val[3];
                    float perimCont = (float)CvInvoke.ArcLength(cont[0], true);
                    RotatedRect rect = CvInvoke.MinAreaRect(cont[0]);

                    datosZonas[idxDatos].marco = rect;
                    datosZonas[idxDatos].diampx = (float)Math.Sqrt(Math.Pow(rect.Size.Width, 2) + Math.Pow(rect.Size.Height, 2));
                    datosZonas[idxDatos].area = areaCont * AnalisCandCart_areaPixel;
                    datosZonas[idxDatos].circul = (float)(4 * Math.PI * areaCont / Math.Pow(perimCont, 2));
                    datosZonas[idxDatos].rectang = areaCont / areaMarco;

                    Mat dstZona = new Mat();
                    AplicaMascara(dst, zonaBin, ref dstZona);
                    dstZona.MinMax(out double[] minVal_zona, out double[] _, out _, out _);

                    datosZonas[idxDatos].profundidad = cotaROI_rect - (float)minVal_zona[0] / 1000;

                    float[] dstZonas_data = new float[dstZona.Rows * dstZona.Cols];
                    dstZona.CopyTo(dstZonas_data);
                    datosZonas[idxDatos].volumen = dstZonas_data.Where(x => !float.IsNaN(x))
                        .Select(x => Math.Abs(cotaROI_rect * 1000 - x)).Sum() / 1E3f * AnalisCandCart_areaPixel;

                }

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Binarizamos por encima de la cota y analizamos cada zona

                dstBin = new Mat();
                CvInvoke.Threshold(dst, dstBin, (cotaROI_rect + AnalisCandCart_umbralBin) * 1000, 255, ThresholdType.Binary);
                dstBin.ConvertTo(dstBin, DepthType.Cv8U);

                //MostrarImagenReducida(dstBin, -1, 1, 1, "dstBin");
                //CvInvoke.WaitKey();

                datos = new Mat();
                zonas = new Mat();
                CvInvoke.ConnectedComponentsWithStats(dstBin, zonas, datos, new Mat());

                for (int j = 1; j < datos.Rows; j++)
                {
                    datosZonas = datosZonas.Append(new datosCand()).ToArray();
                    int idxDatos = datosZonas.Length - 1;

                    Mat zonaBin = new Mat();
                    CvInvoke.InRange(zonas, new ScalarArray(new MCvScalar(j)), new ScalarArray(new MCvScalar(j)), zonaBin);
                    VectorOfVectorOfPoint cont = new VectorOfVectorOfPoint();
                    CvInvoke.FindContours(zonaBin, cont, new Mat(), RetrType.Tree, ChainApproxMethod.ChainApproxNone);

                    datos.Row(j).CopyTo(val);
                    float areaCont = val[4];
                    float areaMarco = val[2] * val[3];
                    float perimCont = (float)CvInvoke.ArcLength(cont[0], true);
                    RotatedRect rect = CvInvoke.MinAreaRect(cont[0]);

                    datosZonas[idxDatos].marco = rect;
                    datosZonas[idxDatos].diampx = (float)Math.Sqrt(Math.Pow(rect.Size.Width, 2) + Math.Pow(rect.Size.Height, 2));
                    datosZonas[idxDatos].area = areaCont * AnalisCandCart_areaPixel;
                    datosZonas[idxDatos].circul = (float)(4 * Math.PI * areaCont / Math.Pow(perimCont, 2));
                    datosZonas[idxDatos].rectang = areaCont / areaMarco;

                    Mat dstZona = new Mat();
                    AplicaMascara(dst, zonaBin, ref dstZona);
                    dstZona.MinMax(out _, out double[] maxVal_zona, out _, out Point[] _);

                    datosZonas[idxDatos].profundidad = cotaROI_rect - (float)maxVal_zona[0] / 1000;

                    float[] dstZonas_data = new float[dstZona.Rows * dstZona.Cols];
                    dstZona.CopyTo(dstZonas_data);
                    datosZonas[idxDatos].volumen = dstZonas_data.Where(x => !float.IsNaN(x))
                        .Select(x => Math.Abs(cotaROI_rect * 1000 - x)).Sum() / 1E3f * AnalisCandCart_areaPixel;

                }


                CvInvoke.DestroyAllWindows();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Descartamos los candidatos que no son defTemp
                int[] idx_rech = new int[0];


                // Si es equilibrado, filtramos el candidato correspondiente a las paredes
                bool descartarMarco = false;
                if(EsEquilibrado && 
                    (marcos_px[i].X == 0  || marcos_px[i].Right == posROI_crudo.Cols) &&
                    (float)marcos_px[i].Height / posROI_crudo.Rows >= rechazoCandidCart_proporcionLargoEquil)
                {
                    for (int j = 0; j < datosZonas.Length; j++)
                        if (-datosZonas[j].profundidad > rechazoCandidCart_alturaMinEquil)
                        {
                            descartarMarco = true;
                            continue;
                        }
                }
                if (descartarMarco) continue;


                // se rechazan las zonas pequeñas
                for (int j = 0; j < datosZonas.Length; j++)
                {
                    // Si es muy pequeño
                    if (datosZonas[j].area < rechazoCandidCart_minArea &&
                        ((datosZonas[j].profundidad > 0 &&
                        datosZonas[j].profundidad < rechazoCandidCart_minProf) ||
                        (datosZonas[j].profundidad < 0)))
                    {
                        idx_rech = idx_rech.Append(j).ToArray();
                        continue;
                    }
                }
                if (idx_rech.Length > 0)
                {
                    // Lista temporal para ir eliminando los candidatos no validos
                    List<datosCand> temp = datosZonas.ToList();

                    // recorremos el vector de idx_rech al revés para que
                    // según eliminemos, no se alteren las posiciones de los candidatos que queremos eliminar
                    for (int j = idx_rech.Length - 1; j >= 0; j--)
                        temp.RemoveAt(idx_rech[j]);

                    // volvemos a pasar la lista a vector
                    datosZonas = temp.ToArray();
                }
                idx_rech = new int[0];

                // Se rechazan las zonas cuya altura media 
                // supere la altura maxima (irreales)
                for (int j = 0; j < datosZonas.Length; j++)
                    if (datosZonas[j].volumen / datosZonas[j].area > Math.Abs(datosZonas[j].profundidad))
                        idx_rech = idx_rech.Append(j).ToArray();
                if (idx_rech.Length > 0)
                {
                    // Lista temporal para ir eliminando los candidatos no validos
                    List<datosCand> temp = datosZonas.ToList();

                    // recorremos el vector de idx_rech al revés para que
                    // según eliminemos, no se alteren las posiciones de los candidatos que queremos eliminar
                    for (int j = idx_rech.Length - 1; j >= 0; j--)
                        temp.RemoveAt(idx_rech[j]);

                    // volvemos a pasar la lista a vector
                    datosZonas = temp.ToArray();
                }
                idx_rech = new int[0];

                // se rechazan los candidatos que tengan mayor
                // volumen de exceso de material que de defecto
                float vol_exc = 0;
                float vol_def = 0;
                for (int j = 0; j < datosZonas.Length; j++)
                {
                    if (datosZonas[j].profundidad > 0) vol_def += datosZonas[j].volumen;
                    if (datosZonas[j].profundidad < 0) vol_exc += datosZonas[j].volumen;
                }
                if (vol_def != 0 && vol_exc / vol_def > rechazoCandidCart_MaxRelVol) continue;

                // se rechazan las zonas de exceso de material que no sean rebabas
                for (int j = 0; j < datosZonas.Length; j++)
                {
                    float areaCircunfDef = (float)(Math.PI * Math.Pow(datosZonas[j].diampx / 2, 2));

                    if (datosZonas[j].profundidad < 0 &&
                    ((datosZonas[j].area / AnalisCandCart_areaPixel) / areaCircunfDef > rechazoCandidCart_relAreaRebaba ||
                    -datosZonas[j].profundidad < rechazoCandidCart_alturaRebaba))
                        idx_rech = idx_rech.Append(j).ToArray();
                }
                if (idx_rech.Length > 0)
                {
                    // Lista temporal para ir eliminando los candidatos no validos
                    List<datosCand> temp = datosZonas.ToList();

                    // recorremos el vector de idx_rech al revés para que
                    // según eliminemos, no se alteren las posiciones de los candidatos que queremos eliminar
                    for (int j = idx_rech.Length - 1; j >= 0; j--)
                        temp.RemoveAt(idx_rech[j]);

                    // volvemos a pasar la lista a vector
                    datosZonas = temp.ToArray();
                }
                idx_rech = new int[0];

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Si no sobrevive ninguna zona, pasamos a siguiente candidato
                if (datosZonas.Length == 0) continue;

                // Si sobrevive alguna, sacamos datos de defecto
                analisisDefectos def = new analisisDefectos();

                // Y actualizamos el marco y ImgROI para el análisis con las zonas supervivientes
                Point[] verticesZonas = new Point[0];
                for(int j = 0; j < datosZonas.Length; j++)
                    verticesZonas = verticesZonas.Concat(datosZonas[j].marco.GetVertices().
                        Select(x => Point.Round(x)).ToArray()).ToArray();
                
                Rectangle marcoNuevo = CvInvoke.BoundingRectangle(verticesZonas);
                
                marcos_px[i].X = recorte.X + marcoNuevo.X;
                marcos_px[i].Y = recorte.Y + marcoNuevo.Y;
                marcos_px[i].Width = marcoNuevo.Width;
                marcos_px[i].Height = marcoNuevo.Height;
                

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Pos centro px lo ponemos en relación a la captura original
                def.posXpx = marcos_px[i].X + marcos_px[i].Width / 2 + ROI.X;
                def.posYpx = marcos_px[i].Y + marcos_px[i].Height / 2 + ROI.Y;

                // Guardamos el RotatedRect en la estructura para dibujarlo luego
                def.marco = marcos_px[i];

                // Pos centro mm
                posROI_crudo.Row(marcos_px[i].Y + marcos_px[i].Height / 2).
                    Col(marcos_px[i].X + marcos_px[i].Width / 2).CopyTo(valor);

                def.posYmm = valor[1];
                if (!float.IsNaN(valor[2]))
                {   
                    def.posXmm = valor[0];
                }
                else
                {
                    int X = marcos_px[i].X + marcos_px[i].Width / 2;
                    int Y = marcos_px[i].Y + marcos_px[i].Height / 2;

                    // Hayamos la media de X de la columna quitando los valores NaN
                    float[] XCol = new float[posROI_crudo.Rows];
                    float[] ZCol = new float[posROI_crudo.Rows];
                    posROI_crudo.Col(X).Split()[0].CopyTo(XCol);
                    posROI_crudo.Col(X).Split()[2].CopyTo(ZCol);
                    ZCol = ZCol.Select(x => x * 0).ToArray();
                    XCol = XCol.Zip(ZCol, (x, y) => x + y).Where(x => !float.IsNaN(x)).ToArray();
                    // Si hay datos, se estiman con la media
                    if (XCol.Length > 0)
                    {
                        def.posXmm = XCol.Average();
                    }
                    // Si no hay datos, dejamos el NaN
                    else
                    {
                        def.posXmm = float.NaN;
                        def.posYmm = float.NaN;
                    }
                }
                // Si no se han conseguido valores, pasamos a siguiente marco
                if (double.IsNaN(def.posXmm))
                {
                    datosDef = datosDef.Append(def).ToArray();
                    continue;
                }

                // El diametro en pixels es la diagonal entre dos extremos:
                def.diampx = (int)Math.Sqrt(
                    Math.Pow(marcos_px[i].Size.Width, 2) +
                    Math.Pow(marcos_px[i].Size.Height, 2));


                // El alto y el ancho lo hacemos con la distancia entre vertices
                Point[] vertices_px = new Point[4];
                vertices_px[0] = new Point(marcos_px[i].X, marcos_px[i].Y);
                vertices_px[1] = new Point(marcos_px[i].X + marcos_px[i].Width, marcos_px[i].Y);
                vertices_px[2] = new Point(marcos_px[i].X + marcos_px[i].Width, marcos_px[i].Y + marcos_px[i].Height);
                vertices_px[3] = new Point(marcos_px[i].X, marcos_px[i].Y + marcos_px[i].Height);
                Point3f[] vertices_mm = new Point3f[4];
                for (int j = 0; j < vertices_mm.Length; j++)
                {
                    // Limitamos valores de vertices a valores dentro de la matriz
                    int X = vertices_px[j].X;
                    if (X < 0) X = 0;
                    if (X > posROI_crudo.Cols - 1) X = posROI_crudo.Cols - 1;
                    int Y = vertices_px[j].Y;
                    if (Y < 0) Y = 0;
                    if (Y > posROI_crudo.Rows - 1) Y = posROI_crudo.Rows - 1;

                    posROI_crudo.Row(Y).Col(X).CopyTo(valor);
                    vertices_mm[j] = new Point3f();
                    vertices_mm[j].x = valor[0];
                    vertices_mm[j].y = valor[1];
                    if (!float.IsNaN(valor[2])) vertices_mm[j].z = valor[2];
                    else
                    {
                        // Sustituimos la Z por la media de la columna
                        vertices_mm[j].z = medCol[X];

                        // Hayamos la media de X de la columna quitando los valores NaN
                        float[] XCol = new float[posROI_crudo.Rows];
                        float[] ZCol = new float[posROI_crudo.Rows];
                        posROI_crudo.Col(X).Split()[0].CopyTo(XCol);
                        posROI_crudo.Col(X).Split()[2].CopyTo(ZCol);
                        ZCol = ZCol.Select(x => x * 0).ToArray();
                        XCol = XCol.Zip(ZCol, (x, y) => x + y).Where(x => !float.IsNaN(x)).ToArray();
                        // Si hay datos, se estima con la media
                        if (XCol.Length > 0) vertices_mm[j].x = XCol.Average();
                        // Si no hay datos, dejamos el NaN
                        else vertices_mm[j].z = float.NaN;
                    }

                }

                // Se calculan el alto y al ancho con los 3 primero vertices
                def.ancho1 = dstPtos3D_Cart(vertices_mm[0], vertices_mm[1]);
                def.alto1 = dstPtos3D_Cart(vertices_mm[1], vertices_mm[2]);
                def.ancho2 = dstPtos3D_Cart(vertices_mm[2], vertices_mm[3]);
                def.alto2 = dstPtos3D_Cart(vertices_mm[3], vertices_mm[0]);


                // El diametro en milimetros lo hallamos como el diametro de la circunferencia contendia
                // por el trapecio

                // Definimos puntos medios 
                Point3f[] ptosMed = new Point3f[4];
                ptosMed[0] = new Point3f(
                    (vertices_mm[0].x + vertices_mm[1].x) / 2,
                    (vertices_mm[0].y + vertices_mm[1].y) / 2,
                    (vertices_mm[0].z + vertices_mm[1].z) / 2);
                ptosMed[1] = new Point3f(
                    (vertices_mm[1].x + vertices_mm[2].x) / 2,
                    (vertices_mm[1].y + vertices_mm[2].y) / 2,
                    (vertices_mm[1].z + vertices_mm[2].z) / 2);
                ptosMed[2] = new Point3f(
                    (vertices_mm[2].x + vertices_mm[3].x) / 2,
                    (vertices_mm[2].y + vertices_mm[3].y) / 2,
                    (vertices_mm[2].z + vertices_mm[3].z) / 2);
                ptosMed[3] = new Point3f(
                    (vertices_mm[3].x + vertices_mm[0].x) / 2,
                    (vertices_mm[3].y + vertices_mm[0].y) / 2,
                    (vertices_mm[3].z + vertices_mm[0].z) / 2);

                // Sacamos distancias de puntos medios a centro, suponiendo altura de centro como 
                // la media de la altura de los cuatro vertices.
                float posZcent = 0;
                int div = 0;
                for (int j = 0; j < vertices_mm.Length; j++)
                {
                    if (!float.IsNaN(vertices_mm[j].z))
                    {
                        posZcent += vertices_mm[j].z;
                        div++;
                    }
                }
                if (div != 0)
                    posZcent /= div;

                double MaxDstPtoMed = 0;
                double MinDstPtoMed = double.MaxValue;
                for (int j = 0; j < ptosMed.Length; j++)
                {
                    double temp = dstPtos3D_Cart(
                        new Point3f((float)def.posXmm, (float)def.posYmm, posZcent),
                        ptosMed[j]);
                    if (temp > MaxDstPtoMed) MaxDstPtoMed = temp;
                    if (temp < MinDstPtoMed) MinDstPtoMed = temp;
                }

                // Si ha habido alguna distancia valida, se estima el diametro
                if (MaxDstPtoMed != 0 && MinDstPtoMed != double.MaxValue)
                    def.diammm = (MaxDstPtoMed + MinDstPtoMed) / 2 * 2;
                else
                    def.diammm = 0;

                // Se limita el valor máximo del diametro al escalado por pixeles, 
                // teniendo en cuenta la inclinación del plano
                if (def.diammm > def.diampx * Math.Sqrt(AnalisCandCart_areaPixel + Math.Pow(inclinacionPlanoEnX, 2)))
                    def.diammm = def.diampx * Math.Sqrt(AnalisCandCart_areaPixel + Math.Pow(inclinacionPlanoEnX, 2));


                // La profundidad es la de la zona. Si hay más de una, se considera un golpe y 
                // será la más grande de las zonas.
                def.prof = datosZonas.Max(x => x.profundidad);
                // Si todas son negativas, la profundidad será la más pequeña
                if (def.prof < 0) def.prof = datosZonas.Min(x => x.profundidad);


                // Agregamos el defecto a la lista
                datosDef = datosDef.Append(def).ToArray();

                GC.Collect();
            }
            
            //viz.Dispose();
            return datosDef;

        }

        public static double dstPtos3D_Polar(Point3f p1, Point3f p2)
        {
            return Math.Sqrt(
                    Math.Pow(p2.z - p1.z, 2) +
                    Math.Pow(p1.x, 2) +
                    Math.Pow(p2.x, 2) -
                    2 * p1.x * p2.x * Math.Cos(p2.y - p1.y));
        }


        public static double dstPtos3D_Cart(Point3f p1, Point3f p2)
        {
            return Math.Sqrt(
                    Math.Pow(p2.x - p1.x, 2) +
                    Math.Pow(p2.y - p1.y, 2) +
                    Math.Pow(p2.z - p1.z, 2));
        }


        public static double dstPtos2D_Polar(PointF p1, PointF p2)
        {
            return Math.Sqrt(
                    Math.Pow(p1.X, 2) +
                    Math.Pow(p2.X, 2) -
                    2 * p1.X * p2.X * Math.Cos(p2.Y - p1.Y));
        }


        public static double dstPtos2D_Cart(PointF p1, PointF p2)
        {
            return Math.Sqrt(
                    Math.Pow(p2.X - p1.X, 2) +
                    Math.Pow(p2.Y - p1.Y, 2));
        }

        /// <summary>
        /// Función que calcula la matriz de posiciones de cada pixel de la imagen
        /// </summary>
        /// <param name="Imagen"> Imagen de rangos capturada por el perfilómetro. </param>
        /// <param name="perfilometro"> Número de perfilóimetro que capturo la imagen. De 1 a 5 </param>
        /// <returns> Matriz de mismas dimensiones que la imagen de rangos que contiene la posición real a cada pixel. </returns>
        public static Mat CalculaMatrizPosiciones(Mat Imagen, int perfilometro)
        {
            // Variables internas
            PointCloud nubePuntos;
            Calib calibracion = new Calib();
            AT.cx.NET.Image img = new AT.cx.NET.Image();
            
            // En función del nº. de perfilómetro,
            // cargamos su calibracion
            switch (perfilometro)
            {
                case 1:
                    calibracion.load(EXEN_Conexion.CalibracionP1_path);
                    break;

                case 2:
                    calibracion.load(EXEN_Conexion.CalibracionP2_path);
                    break;

                case 3:
                    calibracion.load(EXEN_Conexion.CalibracionP3_path);
                    break;

                case 4:
                    calibracion.load(EXEN_Conexion.CalibracionP4_path);
                    break;

                case 5:
                    calibracion.load(EXEN_Conexion.CalibracionP5_path);
                    break;

                default:
                    throw new Exception("El nº de perfilometro " + perfilometro + " no tiene asignada calibración");
            }

            // Ajustamos el valor del fondo
            calibracion.setParam(cx_3d_calib_param_t.CX_3D_PARAM_METRIC_IDV, float.NaN);

            // Cargamos los datos de la captura en la variable img
            img.create((uint)Imagen.Rows, (uint)Imagen.Cols,
                AT_Common.cv2pf(Imagen.Depth), Imagen.DataPointer,
                (uint)Imagen.Rows * (uint)Imagen.Cols * (uint)Imagen.Dims);

            nubePuntos = new PointCloud((uint)Imagen.Rows, (uint)Imagen.Cols);

            // Calculamos la nube de puntos
            PointCloud.calculatePointCloud(calibracion, img, nubePuntos);

            // Sacamos los puntos de la nube como Matriz
            Mat puntos_temp =  new Mat(new Size(Imagen.Cols, Imagen.Rows),
                DepthType.Cv32F,
                3,
                nubePuntos.points.DataPointer(),
                Imagen.Cols * 4 * 3); //4 bytes por cada float, 3 float por pixel, mismos pixeles en fila que la columna


            Mat puntos = new Mat();
            puntos_temp.CopyTo(puntos);

            img.Dispose();
            nubePuntos.Dispose();
            puntos_temp.Dispose();


            return puntos;
        }

        private static Mat TransformaMatrizPosiciones(Mat pos, float val_patchNaN)
        {
            
            // Desacoplamos X e Y de Z
            Mat posX = pos.Clone().Split()[0];
            Mat posY = pos.Clone().Split()[1];
            Mat posZ = pos.Clone().Split()[2];

            for (int c = 0; c < pos.Cols; c++)
            {
                float[] val_data = new float[posX.Rows];
                Mat val = Mat.Ones(posX.Rows, 1, DepthType.Cv32F, 1);
                val *= c * 100;
                val.CopyTo(val_data);
                posX.Col(c).SetTo(val_data);
            }
            posX.ConvertTo(posX, DepthType.Cv32S);

            posY *= 2000f;
            posY.ConvertTo(posY, DepthType.Cv32S);


            float[] data = new float[posZ.Rows * posZ.Cols];
            posZ.CopyTo(data);
            // Si hay algún NaN lo sustituimos por la media de la columna
            for (int i = 0; i < data.Length; i++)
            {
                if (float.IsNaN(data[i]))
                {
                    int col = i % pos.Cols;
                    data[i] = val_patchNaN;
                }
            }

            posZ.SetTo(data);
            posZ *= 1000;
            posZ.ConvertTo(posZ, DepthType.Cv32S);


            pos.ConvertTo(pos, DepthType.Cv32S);
            CvInvoke.InsertChannel(posX, pos, 0);
            CvInvoke.InsertChannel(posY, pos, 1);
            CvInvoke.InsertChannel(posZ, pos, 2);

            return pos.Clone();
        }


        /// <summary>
        /// Devuelve la matriz de floats de la entrada con la mascara aplicada.
        /// </summary>
        private static void AplicaMascara(Mat matrizEntrada, Mat mascaraEntrada,ref Mat output)
        {
            Mat mascara1 = new Mat();
            Mat mascara2 = new Mat();

            // hacemos la máscara original de tipo float
            mascaraEntrada.ConvertTo(mascara1, DepthType.Cv32F);

            // Ponemos los 0's en NaN y los 255's a 0 en mascara2
            CvInvoke.Threshold(mascara1, mascara2, 200, float.NaN, ThresholdType.BinaryInv);

            // Ponemos los 255's en 1 en mascara1
            CvInvoke.Threshold(mascara1, mascara1, 200, 1, ThresholdType.Binary);

            // Hacemos OR con las mascaras para combinar los 1 y los NaN's
            CvInvoke.BitwiseOr(mascara1, mascara2, mascara1);

            // Multiplicamos la matriz por la máscara y volcamos en la salida
            CvInvoke.Multiply(matrizEntrada, mascara1, output);

        }


        /// <summary>
        /// Función que visualiza una adquisición en 3D
        /// </summary>
        /// <param name="file_path"> Path de la imagen a visualizar. </param>
        /// <returns></returns>
        public static void Muestra3D(string file_path)
        {
            // Variables locales
            Mat pos = new Mat();

            // Sacamos la extensión de archivo para diferenicar  el tipo de carga

            char[] formato = new char[3];
            file_path.CopyTo(file_path.LastIndexOf('.') + 1, formato, 0, 3);
            
            switch(string.Concat(formato))
            {
                case "tif":
                    // Cargamosl a imagen de rangos como matriz
                    Mat img = new Mat(file_path, ImreadModes.AnyDepth);

                    // En función del nombre de archivo, sacamos el Nº de perfilometro
                    char[] nombre = new char[1];
                    file_path.CopyTo(file_path.LastIndexOf('\\') + 1, nombre, 0, 1);

                    // Calculamos la nube de puntos
                    int numPerf = Int32.Parse(nombre[0].ToString());
                    CalculaMatrizPosiciones(img, numPerf).CopyTo(pos);

                    break;

                case "xml":
                    CargarMatPos(file_path).CopyTo(pos);
                    break;

                default:
                    throw new Exception("Solo se permiten extensiones .tif y .xml");
            }

            

            // Inicializamos el visualizador 3D
            string id = "Nube puntos";
            Viz3d viz = new Viz3d(id);
            viz.SetBackgroundMeshLab();
            viz.ShowWidget(id + "_cs", new WCoordinateSystem(10.0));
            Rgb color = new Rgb(System.Drawing.Color.White);

            // Mostramos 3D
            viz.ShowWidget(id, new WCloud(pos, color.MCvScalar));
            viz.Spin();


            // Liberamos espacio
            viz.Dispose();
        }

        public static void ExportaDatosDiscos(int ID)
        {
            string pathCSV = DirectorioGuardado + "\\Resultados.csv";
#if OFFLINE
            pathCSV = aux.pathResultadosDebug + "\\Resultados.csv";
#endif
            int idx = result.Select(x => x.ID).ToList().IndexOf(ID);
            if (idx >= 0)
            {
                // Si no existe el archivo, lo creamos y ponemos la cabecera
                if (!File.Exists(pathCSV))
                {
                    using (StreamWriter sw = new StreamWriter(pathCSV))
                    {
                        sw.WriteLine("ID;Fecha;Hora;Resultado Disco;Diametro Interior;;;Diametro Exterior;;;TaladrosSuperiores;;;;;;;;TaladrosInferiores;;;;;;;CantoInferior;;;CantoSuperior;;;Poros;;;;;");
                        sw.WriteLine(";;;;Resultado;Medida;Excentricidad;Resultado;Medida;Excentricidad;Resultado;NumTaladros;NumAvellanados;Num;Circularidad;Diametro;PosX;PosY;Resultado;NumTaladros;Num;Circularidad;Diametro;PosX;PosY;Resultado;Min;Max;Resultado;Min;Max;ResultadoGeneral;Valido;Num Perf;Num ROI;Diametro;Profunidad");
                        sw.Close();
                    }
                }

                // Volcamos datos al CSV
                try
                {
                    using (StreamWriter sw = new StreamWriter(pathCSV, true))
                    {
                        sw.Write(result[idx].ID);
                        sw.Write(";");
                        sw.Write(result[idx].fecha.Year.ToString("0000") + result[idx].fecha.Month.ToString("00") + result[idx].fecha.Day.ToString("00"));
                        sw.Write(";");
                        sw.Write(result[idx].fecha.Hour.ToString("00") + result[idx].fecha.Minute.ToString("00"));
                        sw.Write(";");
                        sw.Write(result[idx].DiscoRes.ToString());
                        sw.Write(";");
                        sw.Write(result[idx].DiamIntRes.ToString());
                        sw.Write(";");
                        if (result[idx].DiamIntData != null && result[idx].DiamIntData.Length >= 2)
                        {
                            sw.Write(result[idx].DiamIntData[0].ToString());
                            sw.Write(";");
                            sw.Write(result[idx].DiamIntData[1].ToString());
                            sw.Write(";");
                        }
                        else
                            sw.Write(";;");
                        sw.Write(result[idx].DiamExtRes.ToString());
                        sw.Write(";");
                        if (result[idx].DiamExtData != null && result[idx].DiamExtData.Length >= 2)
                        {
                            sw.Write(result[idx].DiamExtData[0].ToString());
                            sw.Write(";");
                            sw.Write(result[idx].DiamExtData[1].ToString());
                            sw.Write(";");
                        }
                        else
                            sw.Write(";;");
                        sw.Write(result[idx].TalSup.result.ToString());
                        sw.Write(";");
                        sw.Write(result[idx].TalSup.numTaladros.ToString());
                        sw.Write(";");
                        sw.Write(result[idx].NumAvellanados.ToString());
                        sw.Write(";");
                        sw.Write("1;");
                        if (result[idx].TalSup.circul != null && result[idx].TalSup.circul.Length >= 1)
                            sw.Write(result[idx].TalSup.circul[0].ToString());
                        sw.Write(";");
                        if (result[idx].TalSup.diam != null && result[idx].TalSup.diam.Length >= 1)
                            sw.Write(result[idx].TalSup.diam[0].ToString());
                        sw.Write(";");
                        if (result[idx].TalSup.posX != null && result[idx].TalSup.posX.Length >= 1)
                            sw.Write(result[idx].TalSup.posX[0].ToString());
                        sw.Write(";");
                        if (result[idx].TalSup.posY != null && result[idx].TalSup.posY.Length >= 1)
                            sw.Write(result[idx].TalSup.posY[0].ToString());
                        sw.Write(";");
                        sw.Write(result[idx].TalInf.result.ToString());
                        sw.Write(";");
                        sw.Write(result[idx].TalInf.numTaladros.ToString());
                        sw.Write(";");
                        sw.Write("1;");
                        if (result[idx].TalInf.circul != null && result[idx].TalInf.circul.Length >= 1)
                            sw.Write(result[idx].TalInf.circul[0].ToString());
                        sw.Write(";");
                        if (result[idx].TalInf.diam != null && result[idx].TalInf.diam.Length >= 1)
                            sw.Write(result[idx].TalInf.diam[0].ToString());
                        sw.Write(";");
                        if (result[idx].TalInf.posX != null && result[idx].TalInf.posX.Length >= 1)
                            sw.Write(result[idx].TalInf.posX[0].ToString());
                        sw.Write(";");
                        if (result[idx].TalInf.posY != null && result[idx].TalInf.posY.Length >= 1)
                            sw.Write(result[idx].TalInf.posY[0].ToString());
                        sw.Write(";");
                        sw.Write(result[idx].CantInfRes);
                        sw.Write(";");
                        if (result[idx].CantData != null && result[idx].CantData.Length >= 4)
                        {
                            sw.Write(result[idx].CantData[0, 0]);
                            sw.Write(";");
                            sw.Write(result[idx].CantData[0, 1]);
                            sw.Write(";");
                        }
                        else
                            sw.Write(";;");
                        sw.Write(result[idx].CantSupRes);
                        sw.Write(";");
                        if (result[idx].CantData != null && result[idx].CantData.Length >= 4)
                        {
                            sw.Write(result[idx].CantData[1, 0]);
                            sw.Write(";");
                            sw.Write(result[idx].CantData[1, 1]);
                            sw.Write(";");
                        }
                        else
                            sw.Write(";;");
                        sw.Write(result[idx].PorosRes.ToString());
                        sw.Write(";");
                        if (result[idx].defectos != null && result[idx].defectos.Length >= 1)
                        {
                            if (result[idx].defectos[0].Valido) sw.Write("SI");
                            sw.Write(";");
                            sw.Write(result[idx].defectos[0].Perfilometro.ToString());
                            sw.Write(";");
                            sw.Write(result[idx].defectos[0].ROI.ToString());
                            sw.Write(";");
                            sw.Write(result[idx].defectos[0].diam.ToString());
                            sw.Write(";");
                            sw.Write(result[idx].defectos[0].prof.ToString());
                            sw.Write(";");
                        }
                        sw.Write("\r\n");

                        // Completamos la info en las siguientes filas
                        for (int i = 1; i < result[idx].TalSup.numTaladros || i < result[idx].TalInf.numTaladros
                            || (result[idx].defectos != null && i < result[idx].defectos.Length); i++)
                        {
                            sw.Write(";;;;;;;;;;;;;");
                            // Tal Superior
                            if (i < result[idx].TalSup.numTaladros)
                            {
                                sw.Write(i + 1);
                                sw.Write(";");
                                if (result[idx].TalSup.circul != null && result[idx].TalSup.circul.Length >= i)
                                    sw.Write(result[idx].TalSup.circul[i].ToString());
                                sw.Write(";");
                                if (result[idx].TalSup.diam != null && result[idx].TalSup.diam.Length >= i)
                                    sw.Write(result[idx].TalSup.diam[i].ToString());
                                sw.Write(";");
                                if (result[idx].TalSup.posX != null && result[idx].TalSup.posX.Length >= i)
                                    sw.Write(result[idx].TalSup.posX[i].ToString());
                                sw.Write(";");
                                if (result[idx].TalSup.posY != null && result[idx].TalSup.posY.Length >= i)
                                    sw.Write(result[idx].TalSup.posY[i].ToString());
                                sw.Write(";;;");
                            }
                            else
                                sw.Write(";;;;;;;");
                            // Tal Inferior
                            if (i < result[idx].TalInf.numTaladros)
                            {
                                sw.Write(i + 1);
                                sw.Write(";");
                                if (result[idx].TalInf.circul != null && result[idx].TalInf.circul.Length >= i)
                                    sw.Write(result[idx].TalInf.circul[i].ToString());
                                sw.Write(";");
                                if (result[idx].TalInf.diam != null && result[idx].TalInf.diam.Length >= i)
                                    sw.Write(result[idx].TalInf.diam[i].ToString());
                                sw.Write(";");
                                if (result[idx].TalInf.posX != null && result[idx].TalInf.posX.Length >= i)
                                    sw.Write(result[idx].TalInf.posX[i].ToString());
                                sw.Write(";");
                                if (result[idx].TalInf.posY != null && result[idx].TalInf.posY.Length >= i)
                                    sw.Write(result[idx].TalInf.posY[i].ToString());
                                sw.Write(";;;;;;;;");
                            }
                            else
                                sw.Write(";;;;;;;;;;;;");

                            // Poros
                            if (i < result[idx].defectos.Length)
                            {
                                if (result[idx].defectos[i].Valido) sw.Write("SI");
                                sw.Write(";");
                                sw.Write(result[idx].defectos[i].Perfilometro.ToString());
                                sw.Write(";");
                                sw.Write(result[idx].defectos[i].ROI.ToString());
                                sw.Write(";");
                                sw.Write(result[idx].defectos[i].diam.ToString());
                                sw.Write(";");
                                sw.Write(result[idx].defectos[i].prof.ToString());
                                sw.Write(";");
                            }

                            sw.Write("\r\n");
                        }


                        sw.Close();
                    }

                    IDsExportadosCSV = IDsExportadosCSV.Append(result[idx].ID).ToArray();
                }
                catch (Exception e)
                {
                    aux.AnadirAlarma("Error al exportar datos a CSV: " + e.Message);
                }
            }

        }
    }
}