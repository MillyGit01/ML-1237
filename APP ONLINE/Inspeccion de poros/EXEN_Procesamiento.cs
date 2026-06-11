using AT.cx.NET;
using Emgu.CV;
using Emgu.CV.CvEnum;
using Emgu.CV.Structure;
using Emgu.CV.Util;
//using static Emgu.Util.Platform;
using Inspeccion_de_poros;
//using OpenCvSharp;
using System;
using System.Collections.Generic;
using System.Data;
using System.Data.Entity;
using System.Data.Entity.Core.Objects.DataClasses;
using System.Data.SqlClient;
using System.Diagnostics;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Security.Policy;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Data;
using System.Windows.Forms;
using System.Windows.Media;
//using System.Windows.Media.Animation;
using System.Xml;
using System.Xml.Serialization;
using static EXEN.EXEN_Procesamiento;
using static Inspeccion_de_poros.Ciclos;
namespace EXEN
{
    public class EXEN_Procesamiento
    {

        public class Resultados
        {
            public ulong ID;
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
            public Defecto[] defectos;

        }
        public struct Defecto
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
        public static DateTime FechaResetContador_E1 = DateTime.MinValue;
        public static int NumDiscosAnalizados_E2 = 0;
        public static int NumDiscosRechazados_E2 = 0;
        public static DateTime FechaResetContador_E2 = DateTime.MinValue;
        public static int NumDiscosAnalizadosDia = 0;
        public static int NumDiscosRechazadosDia = 0;
        public static DateTime FechaResetContadorDia = DateTime.MinValue;


        // Variables globales
        static string nombrePC = Environment.MachineName;
        public static string DirectorioGuardado = Environment.MachineName == "LAPTOP-A9VDML27" ? "C:\\00_Datos\\00_Actuales" : "D:\\00_Datos\\00_Actuales";
        static SemaphoreSlim semafResultados = new SemaphoreSlim(1);
        public static ulong[] IDsExportadosCSV = { };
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
        public static float patron_RefDiamExt = 296; // en mm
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
        public static int Agujeros1_NumTaladros = 7;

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
        public static int CompCantos_anchuraBusqueda = 10;  // ancho de la ventana de búsqueda de cada arista
        public static int CompCantos_medianaK = 3;          // kernel de la mediana
        public static int CompCantos_bilateralD = 5;        // diámetro filtro bilateral
        public static double CompCantos_sigmaColor = 30;
        public static double CompCantos_sigmaSpace = 30;
        public static double CompCantos_anchoMinDefecto = 2.0; // tolerancia en X para considerar desviación
        public static int CompCantos_altoMinDefecto = 8;       // longitud mínima vertical de un run
        public static double CompCantos_ROITopFrac = 0.05, CompCantos_ROIBotFrac = 0.95; // recorte de la imagen arriba/abajo
        public static int CompCantos_equilTolX = 8; // tolerancia en X para equilibrado
        public static int CompCantos_alturaMin = 120; // altura mínima para equilibrado
        public static bool CompCantos_busquedaAutoI = false; // busqueda automática de aristas en el canto
        public static bool CompCantos_busquedaAutoE = false; // busqueda automática de aristas en el canto
        public static int[] CompCantos_offsetAlabeo = { 10, 10, 10, 10 }; // px hacia el interior de las aristas detectadas para considerar el ROI y evitar el alabeo

        public static float CompCantos_porcentajeFondo_DetectMinCanto = 0.05f;
        public static float CompCantos_porcentajeFondo_DetectMaxCanto = 0.55f;
        public static float CompCantos_anchoCantoDisco = 30; // en mm
        public static float CompCantos_anchoBandaInf = 9.0f; // en mm
        public static float CompCantos_TolBandaInf = 0.9f; // en mm
        public static float CompCantos_anchoBandaSup = 8.5f; // en mm
        public static float CompCantos_TolBandaSup = 0.9f; // en mm

        //Poros captura 0
        public static int poros0_IterCierre = 40;
        public static int poros0_IterDilat = 4;
        public static float poros0_porcentajeFondoEliminarColventanas = 0.04f;
        public static Rectangle[] poros0_ROIs = new Rectangle[]{ new Rectangle(),
            new Rectangle(741, 0, 151, 0), new Rectangle(1170, 0, 135, 0),
            new Rectangle(750, 0, 100, 8000), new Rectangle(1180, 0, 100, 8000)};
        public static Rectangle[] poros0_ROIs_Temp = new Rectangle[]{ new Rectangle(),
            new Rectangle(741, 0, 151, 0), new Rectangle(1170, 0, 135, 0),
            new Rectangle(750, 0, 100, 8000), new Rectangle(1180, 0, 100, 8000)};
        public static ParamBusqPoros cap0banda1_param = new ParamBusqPoros()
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
            DiamPxMax = 1000,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap0banda2_param = new ParamBusqPoros()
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
            DiamPxMax = 1000,
            UmbralTamano = 0
        };
        public static ParamBusqPoros cap0Equilbanda1_param = new ParamBusqPoros()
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
        public static ParamBusqPoros cap0Equilbanda2_param = new ParamBusqPoros()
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
        public static CritRechPoros cap0canto_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 2.0,
            profMax = 0.5,
            and = true,
            distMin = 35.0
        };
        public static CritRechPoros cap1canto_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 2.0,
            profMax = 0.5,
            and = true,
            distMin = 35.0
        };


        //poros captura 1. Pared lateral
        public static float poros1_distUmbralFiltReflejos_ROIpared = 9.7f;
        public static double poros1_ancho_banda_ROItal = 5.0;
        public static Rectangle[] poros1_ROIs = new Rectangle[]{ new Rectangle(),
            new Rectangle(430, 0, 122, 0), new Rectangle(552, 0, 34, 0)};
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
        public static CritRechPoros cap1pared_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 3.0,
            profMax = 1,
            and = true,
            distMin = 35.0
        };
        public static CritRechPoros cap1chaf_crit = new CritRechPoros()
        {
            numMax = 1,
            diamMax = 4.0,  
            profMax = 2.0,
            and = true,
            distMin = 0
        };

        //poros captura 2
        public static Rectangle[] poros2_ROIs = new Rectangle[]{ new Rectangle(),
            new Rectangle(120, 0, 1198, 0), new Rectangle(120, 0, 1198, 0)};
        public static ParamBusqPoros cap2fren1_param = new ParamBusqPoros()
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
        public static ParamBusqPoros cap2fren2_param = new ParamBusqPoros()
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
        public static ParamBusqPoros cap2anillo_param = new ParamBusqPoros()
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
        public static CritRechPoros cap2fren_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 2.0,
            profMax = 0.5,
            and = true,
            distMin = 35.0
        };
        public static CritRechPoros cap2anillo_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 3.0,
            profMax = 1.0,
            and = true,
            distMin = 35.0
        };

        //poros captura 3
        public static int poros3_margenMascTal_alto = 30;
        public static int poros3_margenMascTal_ancho = 50;
        public static int poros3_margenMascAv_alto = 40;
        public static int poros3_margenMascAv_ancho = 60;
        public static float poros3_distUmbralFiltReflejos_ROIpared = 9.7f;
        public static float poros3_distUmbralFiltReflejos_ROIgorro2 = 6.5f;
        public static double poros3_ancho_banda_ROItal = 5.0;
        public static Rectangle[] poros3_ROIs = new Rectangle[]{ new Rectangle(),
            new Rectangle(430, 0, 122, 0)};
        public static ParamBusqPoros cap3pared_param = new ParamBusqPoros()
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
        public static ParamBusqPoros cap3chaf_param = new ParamBusqPoros()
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
        public static ParamBusqPoros cap31_param = new ParamBusqPoros()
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

        public static CritRechPoros cap31_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 3.0,
            profMax = 1.0,
            and = true,
            distMin = 35.0
        };
        public static CritRechPoros cap3circ_crit = new CritRechPoros()
        {
            numMax = 0,
            diamMax = 0.3,
            profMax = 0.3,
            and = false,
            distMin = 0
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
            new Rectangle(717, 0, 50, 0), new Rectangle(925, 0, 35, 0),
            new Rectangle()};
        public static ParamBusqPoros cap41_param = new ParamBusqPoros()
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
        public static ParamBusqPoros cap42_param = new ParamBusqPoros()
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

        public static CritRechPoros cap41_crit = new CritRechPoros()
        {
            numMax = 4,
            diamMax = 3.0,
            profMax = 1.0,
            and = true,
            distMin = 35.0
        };
        public static CritRechPoros cap42_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 3.0,
            profMax = 1.0,
            and = true,
            distMin = 35.0
        };
        public static CritRechPoros cap4circ_crit = new CritRechPoros()
        {
            numMax = 0,
            diamMax = 0.1,
            profMax = 0.1,
            and = false,
            distMin = 0
        };

        //poros captura 5
        public static Rectangle[] poros5_ROIs = new Rectangle[]{ new Rectangle(),
            new Rectangle(207, 0, 1165, 0), new Rectangle(1400, 0, 369, 0)};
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
            and = true,
            distMin = 35.0
        };
        public static CritRechPoros cap5med_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 2.0,  // antes 2.0
            profMax = 1.0,
            and = true,
            distMin = 35.0
        };
        public static CritRechPoros cap5inc_crit = new CritRechPoros()
        {
            numMax = 2,  
            diamMax = 2.0, 
            profMax = 1.0,
            and = true,
            distMin = 35.0 
        };

        //poros captura 6
        public static int poros6_margenMascTal_ancho = 6;
        public static int poros6_margenMascTal_alto = 8;
        public static float poros6_distUmbralInfFiltReflejos_ROIpared2 = -15;
        public static float poros6_distUmbralSupFiltReflejos_ROIpared2 = -8.5f;
        public static float poros6_distUmbralInfFiltReflejos_ROIcost = -15;
        public static float poros6_distUmbralSupFiltReflejos_ROIcost = -8.5f;
        public static double poros6_ancho_banda_ROItal = 5.0;
        public static Rectangle[] poros6_ROIs = new Rectangle[]{ new Rectangle(),
            new Rectangle(717, 0, 50, 0), new Rectangle()};

        public static ParamBusqPoros cap61_param = new ParamBusqPoros()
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
        
        public static CritRechPoros cap61_crit = new CritRechPoros()
        {
            numMax = 4,
            diamMax = 2.0,
            profMax = 0.5,
            and = true,
            distMin = 35.0
        };

        public static CritRechPoros cap6circ_crit = new CritRechPoros()
        {
            numMax = 0,
            diamMax = 0.1,
            profMax = 0.1,
            and = false,
            distMin = 0
        };

        //poros captura 7
        public static int poros7_margenMascTal_ancho = 6;
        public static int poros7_margenMascTal_alto = 8;
        public static float poros7_distUmbralInfFiltReflejos_ROI1 = -15;
        public static float poros7_distUmbralSupFiltReflejos_ROI1 = -8.5f;
        public static float poros7_distUmbralInfFiltReflejos_ROI2 = -15;
        public static float poros7_distUmbralSupFiltReflejos_ROI2 = -8.5f;
        public static float poros7_distUmbralInfFiltReflejos_ROI3 = -15;
        public static float poros7_distUmbralSupFiltReflejos_ROI3 = -8.5f;
        public static float poros7_distUmbralInfFiltReflejos_ROI4 = -15;
        public static float poros7_distUmbralSupFiltReflejos_ROI4 = -8.5f;
        public static Rectangle[] poros7_ROIs = new Rectangle[]{ new Rectangle(),
            new Rectangle(717, 0, 50, 0), new Rectangle(925, 0, 35, 0), new Rectangle(985, 0, 75, 0),
            new Rectangle(1061, 0, 619, 0)};
        public static ParamBusqPoros cap71_param = new ParamBusqPoros()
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
        public static ParamBusqPoros cap72_param = new ParamBusqPoros()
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
        public static ParamBusqPoros cap73_param = new ParamBusqPoros()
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
        public static ParamBusqPoros cap74_param = new ParamBusqPoros()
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
        public static CritRechPoros cap71_crit = new CritRechPoros()
        {
            numMax = 4,
            diamMax = 3.0,
            profMax = 1.0,
            and = true,
            distMin = 35.0
        };
        public static CritRechPoros cap72_crit = new CritRechPoros()
        {
            numMax = 4,
            diamMax = 3.0,
            profMax = 1.0,
            and = true,
            distMin = 35.0
        };
        public static CritRechPoros cap73_crit = new CritRechPoros()
        {
            numMax = 2,
            diamMax = 3.0,
            profMax = 1.0,
            and = true,
            distMin = 35.0
        };
        public static CritRechPoros cap74_crit = new CritRechPoros()
        {
            numMax = 4,
            diamMax = 2.0,
            profMax = 0.5,
            and = true,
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


        // Correcciones de posicion capturas
        public static double angPerf_P1 = -45;
        public static double dstXPerf_centDisc_P1 = 0;
        public static double dstPerf_ejePerf_P1 = 49;
        public static double angPerf_P2 = -45;
        public static double dstXPerf_centDisc_P2 = 0;
        public static double dstPerf_ejePerf_P2 = 49;
        public static double mmPx_X = 0.045;
        public static double correccionMedidaDiamExt_320 = 320.5;
        public static double correccionMedidaDiamExt_292 = 290.2;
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
            public bool[] EsAvellanado;
            public int numPuntos;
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
            public int DiamPxMax;
            public float UmbralTamano;
        }

        public struct CritRechPoros
        {
            public int numMax;
            public double diamMax;
            public double profMax;
            public bool and;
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
            SinResultado        = 0b_0000_0000, // 0
            OK                  = 0b_0000_0001, // 1
            Numero_NOK          = 0b_0000_0010, // 2
            Excentricidad_NOK   = 0b_0000_0100, // 4
            Distancia_NOK       = 0b_0000_1000, // 8
            Circularidad_NOK    = 0b_0001_0000, // 16
            Diametro_NOK        = 0b_0010_0000, // 32
            Avellanado_NOK      = 0b_0100_0000, // 64
            Av_SinResultado     = 0b_1000_0000  // 128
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

        // Función para actualizar los parámetros desde la base de datos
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
                Receta = (int)f.db.LeerDato("EstadoMaquina", "RecetaActual", "Id", 1);
                Estados.Receta = (ushort)Receta;
#endif
                // Contadores
                {
                    NumDiscosAnalizados_E1 = (int)f.db.LeerDato("EstadoMaquina", "ContadorDiscosE1", "Id", 1);
                    NumDiscosRechazados_E1 = (int)f.db.LeerDato("EstadoMaquina", "ContadorRechazosE1", "Id", 1);
                    FechaResetContador_E1 = Convert.ToDateTime(f.db.LeerDato("EstadoMaquina", "FechaResetContadorE1", "Id", 1));
                    NumDiscosAnalizados_E2 = (int)f.db.LeerDato("EstadoMaquina", "ContadorDiscosE2", "Id", 1);
                    NumDiscosRechazados_E2 = (int)f.db.LeerDato("EstadoMaquina", "ContadorRechazosE2", "Id", 1);
                    FechaResetContador_E2 = Convert.ToDateTime(f.db.LeerDato("EstadoMaquina", "FechaResetContadorE2", "Id", 1));
                    FechaResetContadorDia = Convert.ToDateTime(f.db.LeerDato("EstadoMaquina", "FechaResetContadorDia", "Id", 1));
                }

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
                    Agujeros1_NumTaladros = Convert.ToInt32(f.db.LeerDato("TalSup", "NumTaladros", "Receta", Receta));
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
                    poros3_margenMascAv_alto = Convert.ToInt32(f.db.LeerDato("Avellanado", "margenMascTal_alto", "Receta", Receta));
                    poros3_margenMascAv_ancho = Convert.ToInt32(f.db.LeerDato("Avellanado", "margenMascTal_ancho", "Receta", Receta));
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
                    CompCantos_anchuraBusqueda = Convert.ToInt32(f.db.LeerDato("Cantos", "AnchuraBusqueda", "Receta", Receta));
                    CompCantos_medianaK = Convert.ToInt32(f.db.LeerDato("Cantos", "MedianaK", "Receta", Receta));
                    CompCantos_bilateralD = Convert.ToInt32(f.db.LeerDato("Cantos", "BilateralD", "Receta", Receta));
                    CompCantos_sigmaColor = Convert.ToSingle(f.db.LeerDato("Cantos", "SigmaColor", "Receta", Receta));
                    CompCantos_sigmaSpace = Convert.ToSingle(f.db.LeerDato("Cantos", "SigmaSpace", "Receta", Receta));
                    CompCantos_anchoMinDefecto = Convert.ToSingle(f.db.LeerDato("Cantos", "AnchoMinDefecto", "Receta", Receta));
                    CompCantos_altoMinDefecto = Convert.ToInt32(f.db.LeerDato("Cantos", "AltoMinDefecto", "Receta", Receta));
                    CompCantos_ROITopFrac = Convert.ToSingle(f.db.LeerDato("Cantos", "ROITopFrac", "Receta", Receta));
                    CompCantos_ROIBotFrac = Convert.ToSingle(f.db.LeerDato("Cantos", "ROIBotFrac", "Receta", Receta));
                    CompCantos_equilTolX = Convert.ToInt32(f.db.LeerDato("Cantos", "EquilTolX", "Receta", Receta));
                    CompCantos_alturaMin = Convert.ToInt32(f.db.LeerDato("Cantos", "EquilAlturaMin", "Receta", Receta));
                    CompCantos_busquedaAutoI = (bool)f.db.LeerDato("Cantos", "BusquedaAutoI", "Receta", Receta);
                    CompCantos_busquedaAutoE = (bool)f.db.LeerDato("Cantos", "BusquedaAutoI", "Receta", Receta);
                    CompCantos_offsetAlabeo[0] = Convert.ToInt32(f.db.LeerDato("Cantos", "OffsetAlabeo0", "Receta", Receta));
                    CompCantos_offsetAlabeo[1] = Convert.ToInt32(f.db.LeerDato("Cantos", "OffsetAlabeo1", "Receta", Receta));
                    CompCantos_offsetAlabeo[2] = Convert.ToInt32(f.db.LeerDato("Cantos", "OffsetAlabeo2", "Receta", Receta));
                    CompCantos_offsetAlabeo[3] = Convert.ToInt32(f.db.LeerDato("Cantos", "OffsetAlabeo3", "Receta", Receta));

                    //CompCantos_porcentajeFondo_DetectMinCanto = Convert.ToSingle(f.db.LeerDato("Cantos", "PorcentajeFondo_DetectMinCanto", "Receta", Receta));
                    //CompCantos_porcentajeFondo_DetectMaxCanto = Convert.ToSingle(f.db.LeerDato("Cantos", "PorcentajeFondo_DetectMaxCanto", "Receta", Receta));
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
                    Agujeros2_ROI_Busqueda.X = (int)f.db.LeerDato("TalInf", "InicioROI", "Receta", Receta);
                    Agujeros2_ROI_Busqueda.Width = (int)f.db.LeerDato("TalInf", "FinROI", "Receta", Receta) - Agujeros2_ROI_Busqueda.X;
                    Agujeros2_KernelMediana = Convert.ToInt32(f.db.LeerDato("TalInf", "FiltMed_Kernel", "Receta", Receta));
                    Agujeros2_IterMediana = Convert.ToInt32(f.db.LeerDato("TalInf", "FiltMed_Iter", "Receta", Receta));
                    Agujeros2_GradMin = Convert.ToInt32(f.db.LeerDato("TalInf", "BinGrad_min", "Receta", Receta));
                    Agujeros2_GradMax = Convert.ToInt32(f.db.LeerDato("TalInf", "BinGrad_max", "Receta", Receta));
                    Agujeros2_IterAperturaCierre = Convert.ToInt32(f.db.LeerDato("TalInf", "MejoraBin_ApertCierre", "Receta", Receta));
                    Agujeros2_AreaMaxComp = Convert.ToSingle(f.db.LeerDato("TalInf", "SelTal_AreaMax", "Receta", Receta));
                    Agujeros2_AreaMinComp = Convert.ToSingle(f.db.LeerDato("TalInf", "SelTal_AreaMin", "Receta", Receta));
                    Agujeros2_IterMaxAgujeroPartido = Convert.ToInt32(f.db.LeerDato("TalInf", "IterMaxAgujeroPartido", "Receta", Receta));
                }

                using (var context = new ApplicationDBContext())
                {

                    PosicionesE1 = context.Posiciones
                        .Where(r => r.Receta == Estados.Receta && r.Estacion == 1)
                        .OrderBy(s => s.NumeroCaptura)
                        .AsEnumerable()
                        .Select(t => new[] { t.PosX ?? 0, t.PosY ?? 0, t.PosZ ?? 0 })
                        .ToArray();
                    VelGiroE1 = context.Posiciones
                            .Where(r => r.Receta == Estados.Receta && r.Estacion == 1)
                            .OrderBy(s => s.NumeroCaptura)
                            .AsEnumerable()
                            .Select(t => t.VelGiro ?? 0)
                            .ToArray();
                    ZonasEstacion1 = context.Posiciones
                            .Where(r => r.Receta == Estados.Receta && r.Estacion == 1)
                            .OrderBy(s => s.NumeroCaptura)
                            .AsEnumerable()
                            .Select(t => t.Enabled)
                            .ToArray();
                    PosicionesE2 = context.Posiciones
                            .Where(r => r.Receta == Estados.Receta && r.Estacion == 2)
                            .OrderBy(s => s.NumeroCaptura)
                            .AsEnumerable()
                            .Select(t => new[] { t.PosX ?? 0, t.PosY ?? 0, t.PosZ ?? 0 })
                            .ToArray();
                    VelGiroE2 = context.Posiciones
                            .Where(r => r.Receta == Estados.Receta && r.Estacion == 2)
                            .OrderBy(s => s.NumeroCaptura)
                            .AsEnumerable()
                            .Select(t => t.VelGiro ?? 0)
                            .ToArray();
                    ZonasEstacion2 = context.Posiciones
                            .Where(r => r.Receta == Estados.Receta && r.Estacion == 2)
                            .OrderBy(s => s.NumeroCaptura)
                            .AsEnumerable()
                            .Select(t => t.Enabled)
                            .ToArray();
                }

                // Zona 1. Posicion 0 Antiguo P2
                NumPerf = 0;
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
                            poros0_IterCierre = Convert.ToInt32(f.db.LeerDato("ROIs", "Mascara_Cierre",
                            new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                            new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));
                            poros0_IterDilat = Convert.ToInt32(f.db.LeerDato("ROIs", "Mascara_Dilat",
                            new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                            new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));
                            poros0_porcentajeFondoEliminarColventanas = Convert.ToSingle(f.db.LeerDato("ROIs", "EliminarVentanas_PorcentFondo",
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
                        if(r<3)
                        {
                            poros0_ROIs[r].X = (int)f.db.LeerDato("ROIs", "InicioROI",
                            new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                            new object[] { Receta, NumPerf, NumRoi, 0 });
                            poros0_ROIs[r].Width = (int)f.db.LeerDato("ROIs", "FinROI",
                                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                    new object[] { Receta, NumPerf, NumRoi, 0 }) - poros0_ROIs[r].X;
                        }
                        else
                        {
                            poros0_ROIs[r].X = (int)f.db.LeerDato("ROIs", "InicioROI",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, (NumRoi - 2), 1 });
                            poros0_ROIs[r].Width = (int)f.db.LeerDato("ROIs", "FinROI",
                                    new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                    new object[] { Receta, NumPerf, (NumRoi - 2), 1 }) - poros0_ROIs[r].X;
                        }   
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
                        paramTemp.DiamPxMax = (int)f.db.LeerDato("ROIs", "FiltCand_DiamMax",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) });
                        paramTemp.UmbralTamano = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltDef_ProfMin",
                                new string[] { "Receta", "Perfilometro", "ROI", "EsEquilibrado" },
                                new object[] { Receta, NumPerf, NumRoi, Convert.ToInt32(r > 4) }));

                        if (r<3)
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
                            critTemp.and = (bool)f.db.LeerDato("ROIs", "Rech_AND",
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
                                cap0banda1_param = paramTemp;
                                cap0canto_crit = critTemp;
                                break;
                            case 2:
                                cap0banda2_param = paramTemp;
                                cap1canto_crit = critTemp;
                                break;
                            case 5:
                                cap0Equilbanda1_param = paramTemp;
                                break;
                            case 6:
                                cap0Equilbanda2_param = paramTemp;
                                break;
                        }
                    }
                }

                // Zona 2. Pared lateral
                NumPerf = 1;
                for (NumRoi = 1; NumRoi <= 2; NumRoi++)
                {
                    ParamBusqPoros paramTemp = new ParamBusqPoros();
                    CritRechPoros critTemp = new CritRechPoros();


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

                    if (NumRoi != 2)
                    {
                        poros1_distUmbralFiltReflejos_ROIpared = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_Cota",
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
                        critTemp.and = (bool)f.db.LeerDato("ROIs", "Rech_AND",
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
                    }
                }

                // Zona 3. Pista de frenado. Posicion 2 Antiguo P2
                NumPerf = 2;
                for (NumRoi = 1; NumRoi <= 2; NumRoi++)
                {
                    ParamBusqPoros paramTemp = new ParamBusqPoros();
                    CritRechPoros critTemp = new CritRechPoros();


                    poros2_ROIs[NumRoi].X = (int)f.db.LeerDato("ROIs", "InicioROI",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { Receta, NumPerf, NumRoi });
                    poros2_ROIs[NumRoi].Width = (int)f.db.LeerDato("ROIs", "FinROI",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }) - poros2_ROIs[NumRoi].X;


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
                    critTemp.and = (bool)f.db.LeerDato("ROIs", "Rech_AND",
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
                            cap2fren1_param = paramTemp;
                            cap2fren_crit = critTemp;
                            break;
                        case 2:
                            cap2anillo_param = paramTemp;
                            cap2anillo_crit = critTemp;
                            break;
                    }
                }

                //Zona 4. Posicion 3 Antiguo P1
                NumPerf = 3;
                for (NumRoi = 1; NumRoi <= 2; NumRoi++)
                {
                    ParamBusqPoros paramTemp = new ParamBusqPoros();
                    CritRechPoros critTemp = new CritRechPoros();

                    switch (NumRoi)
                    {
                        default:
                            break;
                        case 1:
                            poros3_margenMascTal_alto = Convert.ToInt32(f.db.LeerDato("ROIs", "margenMascTal_alto",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            poros3_margenMascTal_ancho = Convert.ToInt32(f.db.LeerDato("ROIs", "margenMascTal_ancho",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            poros3_distUmbralFiltReflejos_ROIgorro2 = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaRelativa",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                        case 2:
                            poros3_ancho_banda_ROItal = Convert.ToSingle(f.db.LeerDato("ROIs", "AnchoROICircular",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                    }

                    if (NumRoi != 2)
                    {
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
                    critTemp.and = (bool)f.db.LeerDato("ROIs", "Rech_AND",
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
                            cap31_param = paramTemp;
                            cap31_crit = critTemp;
                            break;
                        case 2:
                            cap3circ_crit = critTemp;
                            break;
                    }
                }


                // P4
                NumPerf = 4;
                for (NumRoi = 1; NumRoi <= 3; NumRoi++)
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
                            poros4_ancho_banda_ROItal = Convert.ToSingle(f.db.LeerDato("ROIs", "AnchoROICircular",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                    }

                    if (NumRoi != 3)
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


                    critTemp.numMax = (int)f.db.LeerDato("ROIs", "Rech_Num",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    critTemp.diamMax = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Diam",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));
                    critTemp.profMax = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Prof",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));
                    critTemp.and = (bool)f.db.LeerDato("ROIs", "Rech_AND",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                    critTemp.distMin = Convert.ToSingle(f.db.LeerDato("ROIs", "Rech_Dist",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }));

                    switch (NumRoi)
                    {
                        case 1:
                            cap41_param = paramTemp;
                            cap41_crit = critTemp;
                            break;
                        case 2:
                            cap42_param = paramTemp;
                            cap42_crit = critTemp;
                            break;
                        case 3:
                            cap4circ_crit = critTemp;
                            break;
                        default:
                            break;
                    }
                }

                // P5
                NumPerf = 5;
                for (NumRoi = 1; NumRoi <= 2; NumRoi++)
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
                    critTemp.and = (bool)f.db.LeerDato("ROIs", "Rech_AND",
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
                    }
                }

                // P6
                NumPerf = 6;
                for (NumRoi = 1; NumRoi <= 2; NumRoi++)
                {
                    ParamBusqPoros paramTemp = new ParamBusqPoros();
                    CritRechPoros critTemp = new CritRechPoros();

                    switch (NumRoi)
                    {
                        default:
                            break;
                        case 1:
                            poros6_margenMascTal_alto = Convert.ToInt32(f.db.LeerDato("ROIs", "margenMascTal_alto",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            poros6_margenMascTal_ancho = Convert.ToInt32(f.db.LeerDato("ROIs", "margenMascTal_ancho",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                        case 2:
                            poros6_ancho_banda_ROItal = Convert.ToSingle(f.db.LeerDato("ROIs", "AnchoROICircular",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                    }

                    if (NumRoi != 2)
                    {
                        poros6_ROIs[NumRoi].X = (int)f.db.LeerDato("ROIs", "InicioROI",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi });
                        poros6_ROIs[NumRoi].Width = (int)f.db.LeerDato("ROIs", "FinROI",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }) - poros6_ROIs[NumRoi].X;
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
                    critTemp.and = (bool)f.db.LeerDato("ROIs", "Rech_AND",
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
                            cap61_param = paramTemp;
                            cap61_crit = critTemp;
                            break;
                        case 2:
                            cap6circ_crit = critTemp;
                            break;
                    }
                }

                // P7
                NumPerf = 7;
                for (NumRoi = 1; NumRoi <= 4; NumRoi++)
                {
                    ParamBusqPoros paramTemp = new ParamBusqPoros();
                    CritRechPoros critTemp = new CritRechPoros();

                    switch (NumRoi)
                    {
                        default:
                            break;
                        case 1:
                            poros7_distUmbralInfFiltReflejos_ROI1 = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaInf",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            poros7_distUmbralSupFiltReflejos_ROI1 = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaSup",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                        case 2:
                            poros7_distUmbralInfFiltReflejos_ROI2 = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaInf",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            poros7_distUmbralSupFiltReflejos_ROI2 = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaSup",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                        case 3:
                            poros7_distUmbralInfFiltReflejos_ROI3 = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaInf",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            poros7_distUmbralSupFiltReflejos_ROI3 = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaSup",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                        case 4:
                            poros7_distUmbralInfFiltReflejos_ROI4 = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaInf",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            poros7_distUmbralSupFiltReflejos_ROI4 = Convert.ToSingle(f.db.LeerDato("ROIs", "FiltRefl_CotaSup",
                                new string[] { "Receta", "Perfilometro", "ROI" },
                                new object[] { Receta, NumPerf, NumRoi }));
                            break;
                    }

                    poros7_ROIs[NumRoi].X = (int)f.db.LeerDato("ROIs", "InicioROI",
                        new string[] { "Receta", "Perfilometro", "ROI" },
                        new object[] { Receta, NumPerf, NumRoi });
                    poros7_ROIs[NumRoi].Width = (int)f.db.LeerDato("ROIs", "FinROI",
                            new string[] { "Receta", "Perfilometro", "ROI" },
                            new object[] { Receta, NumPerf, NumRoi }) - poros7_ROIs[NumRoi].X;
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
                    critTemp.and = (bool)f.db.LeerDato("ROIs", "Rech_AND",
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
                            cap71_param = paramTemp;
                            cap71_crit = critTemp;
                            break;
                        case 2:
                            cap72_param = paramTemp;
                            cap72_crit = critTemp;
                            break;
                        case 3:
                            cap73_param = paramTemp;
                            cap73_crit = critTemp;
                            break;
                        case 4:
                            cap74_param = paramTemp;
                            cap74_crit = critTemp;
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
                    angPerf_P2 = Convert.ToSingle(f.db.LeerDato("PosicionesPerfilometros", "P2_ang", "Receta", Receta));
                    dstXPerf_centDisc_P1 = Convert.ToSingle(f.db.LeerDato("PosicionesPerfilometros", "P1_dX", "Receta", Receta));
                    dstXPerf_centDisc_P2 = Convert.ToSingle(f.db.LeerDato("PosicionesPerfilometros", "P2_dX", "Receta", Receta));
                    dstPerf_ejePerf_P1 = Convert.ToSingle(f.db.LeerDato("PosicionesPerfilometros", "P1_dist", "Receta", Receta));
                    dstPerf_ejePerf_P2 = Convert.ToSingle(f.db.LeerDato("PosicionesPerfilometros", "P2_dist", "Receta", Receta));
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
                    //ThreadOp[1] = new Thread(() => DiametroExterior = MideDiametroExterior(cap2.Clone(), ref Equilibrados, ref mascZonasPlanasP2));
                    ThreadOp[2] = new Thread(() => tal = MideTaladrosINS1(cap1.Clone()));
                    ThreadOp[3] = new Thread(() => resultCantos = CompruebaCantos(cap2.Clone(), out grosoresCantos));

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
                    NumOp = 3;
                    ThreadOp = new Thread[NumOp];


                    ThreadOp[0] = new Thread(() => PorosCaptura1(cap1.Clone(), ref resultPoros[0], ref defDetectados[0]));
                    //ThreadOp[1] = new Thread(() => PorosCaptura2(cap2.Clone(), 0, mascZonasPlanasP2, Equilibrados, ref resultPoros[1], ref defDetectados[1]));
                    //ThreadOp[2] = new Thread(() => PorosCaptura3(cap3.Clone(), 0, ref resultPoros[2], ref defDetectados[2]));
                    ThreadOp[1] = new Thread(() => NumAvellanados = BuscaAvellanadosINS1(cap1.Clone()));
                    ThreadOp[2] = new Thread(() => analizaTaladros_INS1(ref tal, filasCap1));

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
                    if (ExportarDatosCSV) ExportaDatosDiscos((ulong)ID);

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

                    //ThreadOp[0] = new Thread(() => PorosCaptura4(cap4.Clone(), 0, tal, ref resultPoros[0], ref defDetectados[0]));
                    ThreadOp[1] = new Thread(() => PorosCaptura5(cap5.Clone(), ref resultPoros[1], ref defDetectados[1]));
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
                    if (ExportarDatosCSV) ExportaDatosDiscos((ulong)ID);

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

        private static readonly object _lockLogTiempos = new object();
        private static int _logProcesoId;
        private static int _logProcesoCaptura;
        private static string _logProcesoEstacion = "";

        private static void GuardarTiempoProcesamiento(string estacion, int id, int numAnalisis, long tiempoMs, string region = null, string etapa = null)
        {
            string carpetaLogs = @"C:\LogsPoros";
            string archivoLog = Path.Combine(carpetaLogs, "tiempos_procesamiento.txt");

            string linea;
            if (!string.IsNullOrEmpty(etapa))
                linea = string.Format(
                    "{0:yyyy-MM-dd HH:mm:ss.fff};{1};ID={2};Captura={3};Region={4};Etapa={5};TiempoMs={6}",
                    DateTime.Now, estacion, id, numAnalisis, region, etapa, tiempoMs);
            else if (!string.IsNullOrEmpty(region))
                linea = string.Format(
                    "{0:yyyy-MM-dd HH:mm:ss.fff};{1};ID={2};Captura={3};Region={4};TiempoMs={5}",
                    DateTime.Now, estacion, id, numAnalisis, region, tiempoMs);
            else
                linea = string.Format(
                    "{0:yyyy-MM-dd HH:mm:ss.fff};{1};ID={2};Captura={3};TiempoMs={4}",
                    DateTime.Now, estacion, id, numAnalisis, tiempoMs);

            lock (_lockLogTiempos)
            {
                if (!Directory.Exists(carpetaLogs))
                    Directory.CreateDirectory(carpetaLogs);

                File.AppendAllText(archivoLog, linea + Environment.NewLine);
            }
        }

        private static void LogEtapaBuscaPoros(string logRegion, string etapa, Stopwatch sw)
        {
            if (string.IsNullOrEmpty(logRegion) || sw == null) return;
            sw.Stop();
            GuardarTiempoProcesamiento(_logProcesoEstacion, _logProcesoId, _logProcesoCaptura, sw.ElapsedMilliseconds, logRegion, etapa);
            sw.Restart();
        }

        // Se emite cuando hay resultados intermedios en modo pruebas
        public static event Action<analisisDefectos[][]> DefectosListos;

        public static byte Procesar_INS1_auto(Mat cap, int ID, int NumAnalisis, bool pruebas = false)
        {
            // comprobamos las capturas
            if (cap == null || cap.IsEmpty) throw new Exception("Captura 1 vacia");
            Stopwatch swProcess = Stopwatch.StartNew();


            try
            {
                _logProcesoEstacion = "INS1";
                _logProcesoId = ID;
                _logProcesoCaptura = NumAnalisis;

                // Forzamos la recolección de memoria no utilizada
                GC.Collect();

                // Variables del proceso
                double[] DiametroInterior = new double[2];
                double[] DiametroExterior = new double[2];
                Rectangle[] Equilibrados = new Rectangle[0];
                Mat mascZonasPlanasZ1 = new Mat();
                var tal = new AnalisisTaladros.AnalysisResult();
                ResTal resTal = ResTal.SinResultado;
                analisisDefectos[][] defDetectados = new analisisDefectos[3][]; // El primer indice es el ROI, el segundo los valores del poro
                resultadoPoros[] resultPoros = new resultadoPoros[0]; // Cada elemento es el resultado de un ROI
                int NumAvellanados = 0;
                float[,] grosoresCantos = new float[2, 2]; // [banda(0=izq/inf, 1=dch/sup), max/min(0=min, 1=max)]
                int[,] grosoresCantosPx = new int[2, 2]; // [banda(0=izq/inf, 1=dch/sup), max/min(0=min, 1=max)]
                resultadoCantos[] resultCantos = new resultadoCantos[2]; // [banda(0=izq/inf, 1=dch/sup)]
                //double[] A = new double[4], phi = new double[4], offsetsX = new double[4];
                //double omega = 0.0;
                double[][] coefsPorArista = new double[4][];
                resultadoDisco resultDisco = resultadoDisco.OK;


                // Guardamos las matrices
                //Mat capClone = cap.Clone();

                //new Thread(() => {

                //    // Guardamos las matrices
                //    GuardarMatPos(CalculaMatrizPosiciones(capClone, 1), DirectorioGuardado, ID, NumAnalisis);
                //    capClone.Dispose();

                //    // Marca de sincronismo
                //    MarcaFinAnalisisINS1.WaitOne();

                //    // Eliminamos si es necesario
                //    if ((ModoGuardadoMatrices == 1 && resultDisco == resultadoDisco.NOK) || // Sólo discos OK y disco NOK
                //        (ModoGuardadoMatrices == 2 && resultDisco == resultadoDisco.OK)) // Sólo discos NOK y disco OK
                //    {
                //        if (File.Exists(DirectorioGuardado + "\\" + ID.ToString() + "\\" + NumAnalisis.ToString() + ".xml"))
                //            File.Delete(DirectorioGuardado + "\\" + ID.ToString() + "\\" + NumAnalisis.ToString() + ".xml");
                //    }
                //}
                //);//.Start();

                Thread[] ThreadOp = new Thread[3];

                //Ejecutamos los analisis
                switch(NumAnalisis)
                {
                    case 0: //Captura canto 45º. Zona 1
                        (ThreadOp[0] = new Thread(() => DiametroExterior = MideDiametroExterior(cap.Clone(), ref Equilibrados, ref mascZonasPlanasZ1, ID))).Start();
                        Mat salida = new Mat();
                        var compruebaCantos = new Cantos();
                        (ThreadOp[1] = new Thread(() => resultCantos = compruebaCantos.CompruebaCantos45(
                            cap.Clone(),
                            out grosoresCantosPx, 
                            out salida,
                            out coefsPorArista))).Start();
                            //out A,
                            //out phi,
                            //out omega,
                            //out offsetsX))).Start();
                        ThreadOp[0].Join(); ThreadOp[1].Join();

                        //Aristas interiores
                        if (CompCantos_busquedaAutoI == true)
                        {
                            if(pruebas == true) salida.Save(aux.pathResultadosDebug + "\\Salida comprueba cantos.tif");

                            //offsetsX[0] += CompCantos_offsetAlabeo[0];
                            //offsetsX[2] += CompCantos_offsetAlabeo[2];
                            //offsetsX[1] -= CompCantos_offsetAlabeo[1];
                            //offsetsX[3] -= CompCantos_offsetAlabeo[3];

                            //poros0_ROIs_Temp[1].X = (int)offsetsX[0];
                            //poros0_ROIs_Temp[1].Width = (int)(offsetsX[1] - offsetsX[0]);
                            //poros0_ROIs_Temp[2].X = (int)offsetsX[2];
                            //poros0_ROIs_Temp[2].Width = (int)(offsetsX[3] - offsetsX[2]);
                            coefsPorArista[1][0] -= CompCantos_offsetAlabeo[1];
                            coefsPorArista[2][0] += CompCantos_offsetAlabeo[2];
                            poros0_ROIs_Temp[2].X = grosoresCantosPx[1,0];
                        }
                        else
                        {
                            coefsPorArista[1] = new double[] { poros0_ROIs[1].X + poros0_ROIs[1].Width, 0, 0, 0, 0 };
                            coefsPorArista[2] = new double[] { poros0_ROIs[2].X, 0, 0, 0, 0 };
                            poros0_ROIs_Temp[2].X = poros0_ROIs[2].X;
                        }
                        //Aristas exteriores
                        if (CompCantos_busquedaAutoE == true)
                        {
                            coefsPorArista[0][0] += CompCantos_offsetAlabeo[0];
                            coefsPorArista[3][0] -= CompCantos_offsetAlabeo[3];
                            poros0_ROIs_Temp[1].X = grosoresCantosPx[0,0];
                        }
                        else
                        {
                            coefsPorArista[0] = new double[] { poros0_ROIs[1].X, 0, 0, 0, 0 };
                            coefsPorArista[3] = new double[] { poros0_ROIs[2].X + poros0_ROIs[2].Width, 0, 0, 0, 0 };
                            poros0_ROIs_Temp[1].X = poros0_ROIs[1].X;
                        }

                        poros0_ROIs_Temp[1].Width = CompCantos_busquedaAutoI == true ? grosoresCantosPx[0, 1] - poros0_ROIs_Temp[1].X : (poros0_ROIs[1].X + poros0_ROIs[1].Width) - poros0_ROIs_Temp[1].X;
                        poros0_ROIs_Temp[2].Width = CompCantos_busquedaAutoE == true ? grosoresCantosPx[1, 1] - poros0_ROIs_Temp[2].X : (poros0_ROIs[2].X + poros0_ROIs[2].Width) - poros0_ROIs_Temp[2].X;

                        (ThreadOp[0] = new Thread(() => PorosCaptura0(
                            cap.Clone(), 
                            mascZonasPlanasZ1, 
                            Equilibrados, 
                            ref resultPoros, 
                            ref defDetectados,
                            coefsPorArista))).Start();
                            //A,
                            //phi,
                            //omega,
                            //offsetsX))).Start();
                        ThreadOp[0].Join();

                        if (defDetectados.Any(roi => roi != null && roi.Length>0)) DibujaDefectos(cap.Clone(), defDetectados,"Poros detectados Zona 1", ID);

                        break;
                    case 1: //Captura gorro cilindrado exterior

                        (ThreadOp[0] = new Thread(() => PorosCaptura1(cap.Clone(), ref resultPoros, ref defDetectados))).Start();
                        ThreadOp[0].Join();

                        if (defDetectados.Any(roi => roi != null && roi.Length > 0)) DibujaDefectos(cap.Clone(), defDetectados, "Poros detectados Zona 2", ID);

                        break;
                    case 2: //Captura pista frenado superior
                        (ThreadOp[0] = new Thread(() => PorosCaptura2(cap.Clone(), ref resultPoros, ref defDetectados))).Start();
                        ThreadOp[0].Join();

                        if (defDetectados.Any(roi => roi != null && roi.Length > 0)) DibujaDefectos(cap.Clone(), defDetectados, "Poros detectados Zona 3", ID);

                        break;
                    case 3: //Captura refrentado taladros

                        (ThreadOp[0] = new Thread(() => DiametroInterior = MideDiametroInterior(cap.Clone()))).Start();

                        var p = new AnalisisTaladros.AnalysisParams()
                        {
                            ColStart = Agujeros1_ROI_Busqueda.X,
                            ColEnd = Agujeros1_ROI_Busqueda.X + Agujeros1_ROI_Busqueda.Width,
                            CenterOffsetMm = dstXPerf_centDisc_P1 + PosicionesE1[NumAnalisis][0],
                            MinDistanceValue16U = 53000, //Valor distancia corte profundidad gorro para evitar ver los dedos
                            ExpectedRingDiameterMm = 114.3,
                            RadialMmPerPx = 0.0445,
                            WrapPadRows = 180,
                            CountersinkDiameterColsThreshold = null,
                            DebugOverlaySavePath = pruebas ? aux.pathResultadosDebug+"\\Captura taladros debug.tiff": null,
                        };

                        (ThreadOp[1] = new Thread(() => tal = AnalisisTaladros.MideTaladros(cap.Clone(), p))).Start();
                        ThreadOp[1].Join(); //Esperamos a que terminen los hilos

                        (ThreadOp[1] = new Thread(() => PorosCaptura3(cap.Clone(), tal, ref resultPoros, ref defDetectados))).Start();
                        (ThreadOp[2] = new Thread(() => resTal = analizaTaladros(tal, cap.Rows, cap.Cols,1))).Start();

                        ThreadOp[0].Join(); 
                        ThreadOp[1].Join(); 
                        ThreadOp[2].Join();

                        if (defDetectados.Any(roi => roi != null && roi.Length > 0)) DibujaDefectos(cap.Clone(), defDetectados, "Poros detectados Zona 4", ID);

                        break;
                    default:
                        break;
                }

                // Forzamos la recolección de memoria no utilizada
                cap.Dispose();
                GC.Collect();

                swProcess.Stop();

                GuardarTiempoProcesamiento("INS1", ID, NumAnalisis, swProcess.ElapsedMilliseconds);

                if (pruebas == true)
                {
                    // Notificar sin tocar la UI
                    DefectosListos?.Invoke(defDetectados);
                    return ((byte)resultadoDisco.NOK);
                }
                else
                    FormMenuPrincipal._pruebas = false;

                //Evaluamos los resultados y los guardamos en la BBDD
                #region Evaluamos resultados
                Inspeccion DatosGuardados = new Inspeccion();
                resultDisco = resultadoDisco.OK;
                bool ResultPorosOK = true; //Variable para almacenar el resultado global de poros
                string poros = ""; //Variable para guardar los valores de los poros como string en la BBDD
                int semana = CultureInfo.CurrentCulture.Calendar.GetWeekOfYear(DateTime.Now, CalendarWeekRule.FirstDay, DayOfWeek.Monday);
                string key = (DateTime.Now.Year%100).ToString("D2") + semana.ToString("D2") + ((int)DateTime.Now.DayOfWeek).ToString("D2") + ID.ToString();

                switch (NumAnalisis)
                {
                    case 0: //Captura canto 45º. Zona 1
                        resultadoDiam ResultDiamExt = analizaDiam(DiametroExterior, patron_RefDiamExt, patron_TolerDiamExt, patron_ExcentDiamExt);
                        if (aux.Ensayos[1] && ResultDiamExt != resultadoDiam.OK) resultDisco = resultadoDisco.NOK;
                        if (aux.Ensayos[5] && resultCantos[0] != resultadoCantos.OK) resultDisco = resultadoDisco.NOK;
                        if (aux.Ensayos[5] && resultCantos[3] != resultadoCantos.OK) resultDisco = resultadoDisco.NOK;

                        poros = "";
                        for (int i = 0; resultPoros != null && i < resultPoros.Length; i++)
                        {
                            if (resultPoros[i] != resultadoPoros.OK)
                            {
                                // Si está descativada esa ROI, hacemos un break 
                                switch (i + 1)
                                {
                                    case 1: if (aux.Ensayos[6]) resultDisco = resultadoDisco.NOK; break;
                                    case 2: if (aux.Ensayos[7]) resultDisco = resultadoDisco.NOK; break;
                                    default: break;
                                }
                                ResultPorosOK = false;
                            }
                            //Generamos el string con todos los poros
                            
                            foreach (var poro in defDetectados[i])
                            {
                                poros += (NumAnalisis+1).ToString() + ";";
                                poros += (i+1).ToString() + ";";
                                poros += poro.defValido == true ? "NOK;" : "OK;";
                                poros += ((float)poro.diammm).ToString() + ";";
                                poros += ((float)poro.prof).ToString() + "|";
                            }
                        }

                        //Guardamos en la DB
                        using (var context = new ApplicationDBContext())
                        {
                            DatosGuardados = context.Inspecciones.FirstOrDefault(d => d.Id == key);

                           if (DatosGuardados != null) //Si ya existe el ID actualizamos los campos
                            {
                                if (DatosGuardados.Resultado != false) //Si el disco ya era malo, no actualizamos los campos. Actualizamos si es true o null
                                    DatosGuardados.Resultado = resultDisco == resultadoDisco.OK ? true : false;
                                DatosGuardados.DiamExt_resultado = ResultDiamExt.ToString();
                                DatosGuardados.DiamExt_medida = DiametroExterior[0];
                                DatosGuardados.DiamExt_excentricidad = DiametroExterior[1];
                                DatosGuardados.Alabeo = coefsPorArista[3][0];
                                if (DatosGuardados.Poros_resultado != false)
                                    DatosGuardados.Poros_resultado = ResultPorosOK;
                                DatosGuardados.Poros += "|" + poros;
                                DatosGuardados.CantoInf_resultado = resultCantos[0] == resultadoCantos.OK ? true : false;
                                DatosGuardados.CantoSup_resultado = resultCantos[3] == resultadoCantos.OK ? true : false;

                                context.SaveChanges();
                            }
                            else //Si no existe creamos un nuevo registro
                            {
                                var resultado = new Inspeccion
                                {
                                    Id = key,
                                    Fecha = DateTime.Now,
                                    Resultado = resultDisco == resultadoDisco.OK ? true : false,
                                    DiamExt_resultado = ResultDiamExt.ToString(),
                                    DiamExt_medida = DiametroExterior[0],
                                    DiamExt_excentricidad = DiametroExterior[1],
                                    Alabeo = coefsPorArista[3][0],
                                    Poros_resultado = ResultPorosOK,
                                    Poros = poros,
                                    CantoInf_resultado = resultCantos[0] == resultadoCantos.OK ? true : false,
                                    CantoSup_resultado = resultCantos[3] == resultadoCantos.OK ? true : false,
                                };
                                context.Inspecciones.Add(resultado);
                                context.SaveChanges();
                            }
                        }
                        break;
                    case 1: //Captura gorro cilindrado exterior 45º
                        poros = "";
                        for (int i = 0; resultPoros != null && i < resultPoros.Length; i++)
                        {
                            if (resultPoros[i] != resultadoPoros.OK)
                            {
                                // Si está descativada esa ROI, hacemos un break 
                                switch (i + 1)
                                {
                                    case 1: if (aux.Ensayos[8]) resultDisco = resultadoDisco.NOK; break;
                                    case 2: if (aux.Ensayos[9]) resultDisco = resultadoDisco.NOK; break;
                                    default: break;
                                }
                                ResultPorosOK = false;
                            }
                            //Generamos el string con todos los poros
                            
                            foreach (var poro in defDetectados[i])
                            {
                                poros += (NumAnalisis+1).ToString() + ";";
                                poros += (i+1).ToString() + ";";
                                poros += poro.defValido == true ? "NOK;" : "OK;";
                                poros += ((float)poro.diammm).ToString() + ";";
                                poros += ((float)poro.prof).ToString() + "|";
                            }
                        }
                        //Guardamos en la DB

                        using (var context = new ApplicationDBContext())
                        {
                            DatosGuardados = context.Inspecciones.FirstOrDefault(d => d.Id == key);

                            if (DatosGuardados != null) //Si ya existe el ID actualizamos los campos
                            {
                                if (DatosGuardados.Resultado != false) //Si el disco ya era malo, no actualizamos los campos. Actualizamos si es true o null
                                    DatosGuardados.Resultado = resultDisco == resultadoDisco.OK ? true : false;
                                if (DatosGuardados.Poros_resultado != false)
                                    DatosGuardados.Poros_resultado = ResultPorosOK;
                                DatosGuardados.Poros += "|" + poros;

                                context.SaveChanges();
                            }
                            else //Si no existe creamos un nuevo registro
                            {
                                var resultado = new Inspeccion
                                {
                                    Id = key,
                                    Fecha = DateTime.Now,
                                    Resultado = resultDisco == resultadoDisco.OK ? true : false,
                                    Poros_resultado = ResultPorosOK,
                                    Poros = poros,
                                };
                                context.Inspecciones.Add(resultado);
                                context.SaveChanges();
                            }
                        }
                        break;
                    case 2: //Captura pista frenado superior 90º
                        poros = "";
                        for (int i = 0; resultPoros != null && i < resultPoros.Length; i++)
                        {
                            if (resultPoros[i] != resultadoPoros.OK)
                            {
                                // Si está descativada esa ROI, hacemos un break 
                                switch (i + 1)
                                {
                                    case 1: if (aux.Ensayos[10]) resultDisco = resultadoDisco.NOK; break;
                                    case 2: if (aux.Ensayos[11]) resultDisco = resultadoDisco.NOK; break;
                                    case 3: if (aux.Ensayos[12]) resultDisco = resultadoDisco.NOK; break;
                                    default: break;
                                }
                                ResultPorosOK = false;
                            }
                            //Generamos el string con todos los poros
                            
                            foreach (var poro in defDetectados[i])
                            {
                                poros += (NumAnalisis+1).ToString() + ";";
                                poros += (i+1).ToString() + ";";
                                poros += poro.defValido == true ? "NOK;" : "OK;";
                                poros += ((float)poro.diammm).ToString() + ";";
                                poros += ((float)poro.prof).ToString() + "|";
                            }
                        }
                        //Guardamos en la DB
                        
                        using (var context = new ApplicationDBContext())
                        {
                            DatosGuardados = context.Inspecciones.FirstOrDefault(d => d.Id == key);

                            if (DatosGuardados != null) //Si ya existe el ID actualizamos los campos
                            {
                                if (DatosGuardados.Resultado != false) //Si el disco ya era malo, no actualizamos los campos. Actualizamos si es true o null
                                    DatosGuardados.Resultado = resultDisco == resultadoDisco.OK ? true : false;
                                if (DatosGuardados.Poros_resultado != false)
                                    DatosGuardados.Poros_resultado = ResultPorosOK;
                                DatosGuardados.Poros += "|" + poros;

                                context.SaveChanges();
                            }
                            else //Si no existe creamos un nuevo registro
                            {
                                var resultado = new Inspeccion
                                {
                                    Id = key,
                                    Fecha = DateTime.Now,
                                    Resultado = resultDisco == resultadoDisco.OK ? true : false,
                                    Poros_resultado = ResultPorosOK,
                                    Poros = poros,
                                };
                                context.Inspecciones.Add(resultado);
                                context.SaveChanges();
                            }
                        }
                        break;
                    case 3: //Captura zona 4

                        //Diametro interior
                        resultadoDiam ResultDiamInt = analizaDiam(DiametroInterior, patron_RefDiamInt, patron_TolerDiamInt, patron_ExcentDiamInt);
                        if (aux.Ensayos[0] && ResultDiamInt != resultadoDiam.OK) resultDisco = resultadoDisco.NOK;

                        //Numero de taladros totales
                        if (aux.Ensayos[2] && resTal.HasFlag(ResTal.Numero_NOK)) resultDisco = resultadoDisco.NOK;

                        //Circularidad, diametro y posicion
                        if (aux.Ensayos[24] && resTal.HasFlag(
                            ResTal.Diametro_NOK |
                            ResTal.Excentricidad_NOK |
                            ResTal.Circularidad_NOK |
                            ResTal.Distancia_NOK))
                            resultDisco = resultadoDisco.NOK;

                        //Poros
                        poros = "";
                        for (int i = 0; resultPoros != null && i < resultPoros.Length; i++)// i indica el numero de ROI
                        {
                            if (resultPoros[i] != resultadoPoros.OK)
                            {
                                // Si está descativada esa ROI, hacemos un break 
                                switch (i + 1)
                                {
                                    case 1: if (aux.Ensayos[13]) resultDisco = resultadoDisco.NOK; break;
                                    case 2: if (aux.Ensayos[14]) resultDisco = resultadoDisco.NOK; break;
                                    case 3: if (aux.Ensayos[15]) resultDisco = resultadoDisco.NOK; break;
                                    default: break;
                                }
                                ResultPorosOK = false;
                            }
                            //Generamos el string con todos los poros
                            
                            foreach (var poro in defDetectados[i])
                            {
                                poros += (NumAnalisis + 1).ToString() + ";";
                                poros += (i+1).ToString() + ";";
                                poros += poro.defValido == true ? "NOK;" : "OK;";
                                poros += ((float)poro.diammm).ToString() + ";";
                                poros += ((float)poro.prof).ToString() + "|";
                            }

                        }

                        //Guardamos en la DB
                        using (var context = new ApplicationDBContext())
                        {
                            DatosGuardados = context.Inspecciones.FirstOrDefault(d => d.Id == key);

                            if (DatosGuardados != null) //Si ya existe el ID actualizamos los campos
                            {
                                if (DatosGuardados.Resultado != false) //Si el disco ya era malo, no actualizamos los campos. Actualizamos si es true o null
                                    DatosGuardados.Resultado = resultDisco == resultadoDisco.OK ? true : false;
                                DatosGuardados.DiamInt_resultado = ResultDiamInt.ToString();
                                DatosGuardados.DiamInt_medida = DiametroInterior[0];
                                DatosGuardados.DiamInt_excentricidad = DiametroInterior[1];
                                DatosGuardados.TalSup_resultado = resTal.ToString();
                                DatosGuardados.TalSup_numTaladros = (short)tal.DetectedCount;
                                DatosGuardados.TalSup_numAvellanados = (short)tal.Holes.Where(t => t.Countersunk==true).Count();
                                DatosGuardados.TalSup_circularidad = BBDD.SerializarDatos(tal.Holes.Select(t => t.Circularity).ToArray());
                                DatosGuardados.TalSup_diametro = BBDD.SerializarDatos(tal.Holes.Select(t => t.DiameterMm ?? 0).ToArray());
                                DatosGuardados.TalSup_posX = BBDD.SerializarDatos(tal.Holes.Select(t => t.Xmm ?? 0).ToArray());
                                DatosGuardados.TalSup_posY = BBDD.SerializarDatos(tal.Holes.Select(t => t.Ymm ?? 0).ToArray());
                                if (DatosGuardados.Poros_resultado != false)
                                    DatosGuardados.Poros_resultado = ResultPorosOK;
                                DatosGuardados.Poros += "|" + poros;

                                context.SaveChanges();
                            }
                            else //Si no existe creamos un nuevo registro
                            {
                                var resultado = new Inspeccion
                                {
                                    Id = key,
                                    Fecha = DateTime.Now,
                                    Resultado = resultDisco == resultadoDisco.OK ? true : false,
                                    DiamInt_resultado = ResultDiamInt.ToString(),
                                    DiamInt_medida = DiametroInterior[0],
                                    DiamInt_excentricidad = DiametroInterior[1],
                                    TalSup_resultado = resTal.ToString(),
                                    TalSup_numTaladros = (short)tal.DetectedCount,
                                    TalSup_numAvellanados = (short)tal.Holes.Where(t => t.Countersunk == true).Count(),
                                    TalSup_circularidad = BBDD.SerializarDatos(tal.Holes.Select(t => t.Circularity).ToArray()),
                                    TalSup_diametro = BBDD.SerializarDatos(tal.Holes.Select(t => t.DiameterMm ?? 0).ToArray()),
                                    TalSup_posX = BBDD.SerializarDatos(tal.Holes.Select(t => t.Xmm ?? 0).ToArray()),
                                    TalSup_posY = BBDD.SerializarDatos(tal.Holes.Select(t => t.Ymm ?? 0).ToArray()),
                                    Poros_resultado = ResultPorosOK,
                                    Poros = poros,
                                };
                                context.Inspecciones.Add(resultado);
                                context.SaveChanges();
                            }
                        }
                        break;
                    default:
                        break;
                }
                #endregion
                //Fin del analisis de resultados

                // Permitimos evaluar la eliminación de las matrices
                MarcaFinAnalisisINS1.Set();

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
        public static byte Procesar_INS2_auto(Mat cap, int ID, int NumAnalisis, bool pruebas = false)
        {
            // comprobamos las capturas
            if (cap == null || cap.IsEmpty) throw new Exception("Captura 2 vacia");
            Stopwatch swProcess = Stopwatch.StartNew();

            try
            {

                // Forzamos la recolección de memoria no utilizada
                GC.Collect();

                // Variables del proceso
                var tal = new AnalisisTaladros.AnalysisResult();
                ResTal resTal = ResTal.SinResultado;
                analisisDefectos[][] defDetectados = null; // El primer indice es el ROI, el segundo los valores del poro
                resultadoPoros[] resultPoros = null; // Cada elemento es el resultado de un ROI
                resultadoDisco resultDisco = resultadoDisco.OK;

                // Guardamos las matrices
                Mat capClone = cap.Clone();

                //new Thread(() => {

                //    // Guardamos las matrices
                //    GuardarMatPos(CalculaMatrizPosiciones(capClone, 2), DirectorioGuardado, ID, NumAnalisis);
                //    capClone.Dispose();

                //    // Marca de sincronismo
                //    MarcaFinAnalisisINS2.WaitOne();

                //    // Eliminamos matrices si es necesario
                //    if ((ModoGuardadoMatrices == 1 && resultDisco == resultadoDisco.NOK) || // Sólo discos OK y disco NOK
                //        (ModoGuardadoMatrices == 2 && resultDisco == resultadoDisco.OK)) // Sólo discos NOK y disco OK
                //    {
                //        if (File.Exists(DirectorioGuardado + "\\" + ID.ToString() + "\\" + NumAnalisis.ToString() + ".xml"))
                //            File.Delete(DirectorioGuardado + "\\" + ID.ToString() + "\\" + NumAnalisis.ToString() + ".xml");
                //    }
                //});//.Start();

                Thread[] ThreadOp = new Thread[2];

                //Ejecutamos los analisis
                switch (NumAnalisis)
                {
                    case 4: //Captura cilindrado interior lejos
                        (ThreadOp[0] = new Thread(() => PorosCaptura4(cap.Clone(), tal, ref resultPoros, ref defDetectados))).Start();
                        ThreadOp[0].Join();
                        break;
                    case 1: //Captura pista frenado inferior
                        (ThreadOp[0] = new Thread(() => PorosCaptura5(cap.Clone(), ref resultPoros, ref defDetectados))).Start();
                        ThreadOp[0].Join();

                        if (defDetectados.Any(roi => roi != null && roi.Length > 0)) DibujaDefectos(cap.Clone(), defDetectados, "Poros detectados Zona 6", ID);

                        break;
                    case 2: //Captura refrentado taladros TALADROS ESTACION 2
                        var p = new AnalisisTaladros.AnalysisParams()
                        {
                            ColStart = Agujeros2_ROI_Busqueda.X,
                            ColEnd = Agujeros2_ROI_Busqueda.X + Agujeros2_ROI_Busqueda.Width,
                            CenterOffsetMm = dstXPerf_centDisc_P2 + PosicionesE2[NumAnalisis][0],
                            MinDistanceValue16U = 38400, //Valor distancia corte profundidad gorro para evitar ver los dedos
                            ExpectedRingDiameterMm = 114.3,
                            RadialMmPerPx = 0.0445,
                            WrapPadRows = 200,
                            CountersinkDiameterColsThreshold = null,
                            DebugOverlaySavePath = pruebas ? aux.pathResultadosDebug + "\\Captura taladros E2 debug.tiff" : null,
                        };
                        ThreadOp[0] = new Thread(() =>
                        {
                            tal = AnalisisTaladros.MideTaladros(cap.Clone(), p);
                        });
                        ThreadOp[0].Start();
                        ThreadOp[0].Join();

                        ThreadOp[0] = new Thread(() =>
                        {
                            PorosCaptura6(cap.Clone(), tal, ref resultPoros, ref defDetectados);
                        });
                        ThreadOp[1] = new Thread(() => {
                            resTal = analizaTaladros(tal, cap.Rows, cap.Cols, 2);
                        });

                        ThreadOp[0].Start(); ThreadOp[1].Start();
                        ThreadOp[0].Join(); ThreadOp[1].Join();

                        if (defDetectados.Any(roi => roi != null && roi.Length > 0)) DibujaDefectos(cap.Clone(), defDetectados, "Poros detectados Zona 7", ID);

                        break;
                    case 3: //Captura cilindrado interior cerca CHAFLAN INTERIOR
                        (ThreadOp[0] = new Thread(() => PorosCaptura7(cap.Clone(), ref resultPoros, ref defDetectados))).Start();
                        ThreadOp[0].Join();

                        if (defDetectados.Any(roi => roi != null && roi.Length > 0)) DibujaDefectos(cap.Clone(), defDetectados, "Poros detectados Zona 8", ID);

                        break;
                    default:
                        break;
                }

                // Forzamos la recolección de memoria no utilizada
                cap.Dispose();
                GC.Collect();

                swProcess.Stop();

                GuardarTiempoProcesamiento("INS2", ID, NumAnalisis, swProcess.ElapsedMilliseconds);

                if (pruebas == true)
                {
                    // Notificar sin tocar la UI
                    DefectosListos?.Invoke(defDetectados);
                    return ((byte)resultadoDisco.NOK);
                }
                else
                    FormMenuPrincipal._pruebas = false;

                //Evaluamos los resultados y los guardamos en la BBDD
                #region Evaluamos resultados E2
                Inspeccion DatosGuardados = new Inspeccion();
                resultDisco = resultadoDisco.OK;
                bool ResultPorosOK = true; //Variable para almacenar el resultado global de poros
                string poros = ""; //Variable para guardar los valores de los poros como string en la BBDD
                int semana = CultureInfo.CurrentCulture.Calendar.GetWeekOfYear(DateTime.Now, CalendarWeekRule.FirstDay, DayOfWeek.Monday);
                string key = (DateTime.Now.Year % 100).ToString("D2") + semana.ToString("D2") + ((int)DateTime.Now.DayOfWeek).ToString("D2") + ID.ToString();

                switch (NumAnalisis)
                {
                    case 1: //Captura pista frenado inferior
                        //Poros
                        poros = "";
                        for (int i = 0; resultPoros != null && i < resultPoros.Length; i++)
                        {
                            if (resultPoros[i] != resultadoPoros.OK)
                            {
                                // Si está descativada esa ROI, hacemos un break 
                                switch (i + 1)
                                {
                                    case 1: if (aux.Ensayos[17]) resultDisco = resultadoDisco.NOK; break;
                                    case 2: if (aux.Ensayos[18]) resultDisco = resultadoDisco.NOK; break;
                                    default: break;
                                }
                                ResultPorosOK = false;
                            }
                            //Generamos el string con todos los poros
                            
                            foreach (var poro in defDetectados[i])
                            {
                                poros += (NumAnalisis+5).ToString() + ";";
                                poros += (i+1).ToString() + ";";
                                poros += poro.defValido == true ? "NOK;" : "OK;";
                                poros += ((float)poro.diammm).ToString() + ";";
                                poros += ((float)poro.prof).ToString() + "|";
                            }
                        }
                        //Guardamos en la DB
                        using (var context = new ApplicationDBContext())
                        {
                            DatosGuardados = context.Inspecciones.FirstOrDefault(d => d.Id == key);

                            if (DatosGuardados != null) //Si ya existe el ID actualizamos los campos
                            {
                                if (DatosGuardados.Resultado != false) //Si el disco ya era malo, no actualizamos los campos. Actualizamos si es true o null
                                    DatosGuardados.Resultado = resultDisco == resultadoDisco.OK ? true : false;
                                if (DatosGuardados.Poros_resultado != false)
                                    DatosGuardados.Poros_resultado = ResultPorosOK;
                                DatosGuardados.Poros += "|" + poros;

                                context.SaveChanges();
                            }
                            else //Si no existe creamos un nuevo registro
                            {
                                var resultado = new Inspeccion
                                {
                                    Id = key,
                                    Fecha = DateTime.Now,
                                    Resultado = resultDisco == resultadoDisco.OK ? true : false,
                                    Poros_resultado = ResultPorosOK,
                                    Poros = poros,
                                };
                                context.Inspecciones.Add(resultado);
                                context.SaveChanges();
                            }
                        }
                        break;

                    case 2:
                        //Taladros
                        if (aux.Ensayos[4] && resTal.HasFlag(ResTal.Numero_NOK)) resultDisco = resultadoDisco.NOK;

                        //Numero de avellanados
                        if (aux.Ensayos[3])
                        {
                            if (resTal.HasFlag(ResTal.Avellanado_NOK))
                            {
                                resTal &= ~ResTal.OK;
                                resultDisco = resultadoDisco.NOK;
                            }
                            resTal &= ~ResTal.Av_SinResultado;
                        }
                        else
                            resTal |= ResTal.Av_SinResultado;

                        if (aux.Ensayos[25] && resTal.HasFlag(
                            ResTal.Diametro_NOK |
                            ResTal.Excentricidad_NOK |
                            ResTal.Circularidad_NOK |
                            ResTal.Distancia_NOK))
                            resultDisco = resultadoDisco.NOK;

                        //Poros
                        poros = "";
                        for (int i = 0; resultPoros != null && i < resultPoros.Length; i++)// i indica el numero de ROI
                        {
                            if (resultPoros[i] != resultadoPoros.OK)
                            {
                                // Si está descativada esa ROI, hacemos un break 
                                switch (i + 1)
                                {
                                    case 1: if (aux.Ensayos[19]) resultDisco = resultadoDisco.NOK; break;
                                    default: break;
                                }
                                ResultPorosOK = false;
                            }
                            //Generamos el string con todos los poros
                            
                            foreach (var poro in defDetectados[i])
                            {
                                poros += (NumAnalisis+5).ToString() + ";";
                                poros += (i + 1).ToString() + ";";
                                poros += poro.defValido == true ? "NOK;" : "OK;";
                                poros += ((float)poro.diammm).ToString() + ";";
                                poros += ((float)poro.prof).ToString() + "|";
                            }
                        }

                        //Guardamos en la DB
                        using (var context = new ApplicationDBContext())
                        {
                            DatosGuardados = context.Inspecciones.FirstOrDefault(d => d.Id == key);

                            if (DatosGuardados != null) //Si ya existe el ID actualizamos los campos
                            {
                                if (DatosGuardados.Resultado != false) //Si el disco ya era malo, no actualizamos los campos. Actualizamos si es true o null
                                    DatosGuardados.Resultado = resultDisco == resultadoDisco.OK ? true : false;
                                DatosGuardados.TalInf_resultado = resTal.ToString();
                                DatosGuardados.TalInf_numTaladros = (short)tal.DetectedCount;
                                DatosGuardados.TalInf_circularidad = BBDD.SerializarDatos(tal.Holes.Select(t => t.Circularity).ToArray());
                                DatosGuardados.TalInf_diametro = BBDD.SerializarDatos(tal.Holes.Select(t => t.DiameterMm ?? 0).ToArray());
                                DatosGuardados.TalInf_posX = BBDD.SerializarDatos(tal.Holes.Select(t => t.Xmm ?? 0).ToArray());
                                DatosGuardados.TalInf_posY = BBDD.SerializarDatos(tal.Holes.Select(t => t.Ymm ?? 0).ToArray());
                                if (DatosGuardados.Poros_resultado != false)
                                    DatosGuardados.Poros_resultado = ResultPorosOK;
                                DatosGuardados.Poros += "|" + poros;

                                context.SaveChanges();
                            }
                            else //Si no existe creamos un nuevo registro
                            {
                                var resultado = new Inspeccion
                                {
                                    Id = key,
                                    Fecha = DateTime.Now,
                                    Resultado = resultDisco == resultadoDisco.OK ? true : false,
                                    TalInf_resultado = resTal.ToString(),
                                    TalInf_numTaladros = (short)tal.DetectedCount,
                                    TalInf_circularidad = BBDD.SerializarDatos(tal.Holes.Select(t => t.Circularity).ToArray()),
                                    TalInf_diametro = BBDD.SerializarDatos(tal.Holes.Select(t => t.DiameterMm ?? 0).ToArray()),
                                    TalInf_posX = BBDD.SerializarDatos(tal.Holes.Select(t => t.Xmm ?? 0).ToArray()),
                                    TalInf_posY = BBDD.SerializarDatos(tal.Holes.Select(t => t.Ymm ?? 0).ToArray()),
                                    Poros_resultado = ResultPorosOK,
                                    Poros = poros,
                                };
                                context.Inspecciones.Add(resultado);
                                context.SaveChanges();
                            }
                        }
                        break;

                    case 3: //Captura inclinada inferior
                        //Poros
                        poros = "";
                        for (int i = 0; resultPoros != null && i < resultPoros.Length; i++)
                        {
                            if (resultPoros[i] != resultadoPoros.OK)
                            {
                                // Si está descativada esa ROI, hacemos un break 
                                switch (i + 1)
                                {
                                    case 1: if (aux.Ensayos[20]) resultDisco = resultadoDisco.NOK; break;
                                    case 2: if (aux.Ensayos[21]) resultDisco = resultadoDisco.NOK; break;
                                    case 3: if (aux.Ensayos[22]) resultDisco = resultadoDisco.NOK; break;
                                    case 4: if (aux.Ensayos[23]) resultDisco = resultadoDisco.NOK; break;
                                    default: break;
                                }
                                ResultPorosOK = false;
                            }
                            //Generamos el string con todos los poros

                            foreach (var poro in defDetectados[i])
                            {
                                poros += (NumAnalisis+5).ToString() + ";";
                                poros += (i + 1).ToString() + ";";
                                poros += poro.defValido == true ? "NOK;" : "OK;";
                                poros += ((float)poro.diammm).ToString() + ";";
                                poros += ((float)poro.prof).ToString() + "|";
                            }
                        }
                        //Guardamos en la DB
                        using (var context = new ApplicationDBContext())
                        {
                            DatosGuardados = context.Inspecciones.FirstOrDefault(d => d.Id == key);

                            if (DatosGuardados != null) //Si ya existe el ID actualizamos los campos
                            {
                                if (DatosGuardados.Resultado != false) //Si el disco ya era malo, no actualizamos los campos. Actualizamos si es true o null
                                    DatosGuardados.Resultado = resultDisco == resultadoDisco.OK ? true : false;
                                if (DatosGuardados.Poros_resultado != false)
                                    DatosGuardados.Poros_resultado = ResultPorosOK;
                                DatosGuardados.Poros += "|" + poros;

                                context.SaveChanges();
                            }
                            else //Si no existe creamos un nuevo registro
                            {
                                var resultado = new Inspeccion
                                {
                                    Id = key,
                                    Fecha = DateTime.Now,
                                    Resultado = resultDisco == resultadoDisco.OK ? true : false,
                                    Poros_resultado = ResultPorosOK,
                                    Poros = poros,
                                };
                                context.Inspecciones.Add(resultado);
                                context.SaveChanges();
                            }
                        }
                        break;

                    default:
                        break;
                }
                #endregion
                //Fin del analisis de resultados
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
            int idx = result.Select(x => x.ID).ToList().IndexOf((ulong)ID);

            // Sacamos los resultPoros del analisis de poros
            resultadoPoros defResTemp = resultadoPoros.OK;
            for (int i = 0; defResTemp == resultadoPoros.OK && i < defRes.Length; i++)
                for (int j = 0; defResTemp == resultadoPoros.OK && defRes[i] != null && j < defRes[i].Length; j++)
                    if (defRes[i][j] != resultadoPoros.OK)
                        defResTemp = resultadoPoros.NOK;

            Defecto[] defTemp = new Defecto[0];
            for (int p = 0; p < def.Length; p++)
            {
                for (int r = 0; def[p] != null && r < def[p].Length; r++)
                {
                    for (int i = 0; def[p][r] != null && i < def[p][r].Length; i++)
                    {
                        defTemp = defTemp.Append(new Defecto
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
                            result[idx].defectos = result[idx].defectos.Append(new Defecto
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
                ExportaDatosDiscos((ulong)ID);
#endif

            }
            // creamos nuevo resultado
            else
            {
                result.Add(new Resultados
                {
                    ID = (ulong)ID,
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
                if (Estados.BypassEstacion2) ExportaDatosDiscos((ulong)ID);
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
                        cmd.Parameters.AddWithValue("@12", BBDD.SerializarDatos(talRes.circul));
                        cmd.Parameters.AddWithValue("@13", BBDD.SerializarDatos(talRes.diam));
                        cmd.Parameters.AddWithValue("@14", BBDD.SerializarDatos(talRes.posX));
                        cmd.Parameters.AddWithValue("@15", BBDD.SerializarDatos(talRes.posY));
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
                        Defecto[] defActuales = BBDD.DeserializarDefectos((string)reader["Poros"]);
                        foreach (Defecto defTempAnterior in defTemp)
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
                        cmd.Parameters.AddWithValue("@13", BBDD.SerializarDatos(talRes.circul));
                        cmd.Parameters.AddWithValue("@14", BBDD.SerializarDatos(talRes.diam));
                        cmd.Parameters.AddWithValue("@15", BBDD.SerializarDatos(talRes.posX));
                        cmd.Parameters.AddWithValue("@16", BBDD.SerializarDatos(talRes.posY));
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
            int idx = result.Select(x => x.ID).ToList().IndexOf((ulong)ID);

            // Sacamos los resultPoros del analisis de poros
            resultadoPoros defResTemp = resultadoPoros.OK;
            for (int i = 0; defResTemp == resultadoPoros.OK && i < defRes.Length; i++)
                for (int j = 0; defResTemp == resultadoPoros.OK && defRes[i] != null && j < defRes[i].Length; j++)
                    if (defRes[i][j] != resultadoPoros.OK)
                        defResTemp = resultadoPoros.NOK;

            Defecto[] defTemp = new Defecto[0];
            for (int p = 0; p < def.Length; p++)
            {
                for (int r = 0; def[p] != null && r < def[p].Length; r++)
                {
                    for (int i = 0; def[p][r] != null && i < def[p][r].Length; i++)
                    {
                        defTemp = defTemp.Append(new Defecto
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
                            result[idx].defectos = result[idx].defectos.Append(new Defecto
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
                ExportaDatosDiscos((ulong)ID);
#endif
            }
            // creamos nuevo resultado
            else
            {
                result.Add(new Resultados
                {
                    ID = (ulong)ID,
                    fecha = DateTime.Now,
                    DiscoRes = DiscoRes,
                    TalInf = talRes,
                    PorosRes = defResTemp,
                    defectos = defTemp
                });

#if !OFFLINE
                // Si está anulada la otra estación, exportamos datos a CSV
                if (Estados.BypassEstacion1) ExportaDatosDiscos((ulong)ID);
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
                        cmd.Parameters.AddWithValue("@5", BBDD.SerializarDatos(talRes.circul));
                        cmd.Parameters.AddWithValue("@6", BBDD.SerializarDatos(talRes.diam));
                        cmd.Parameters.AddWithValue("@7", BBDD.SerializarDatos(talRes.posX));
                        cmd.Parameters.AddWithValue("@8", BBDD.SerializarDatos(talRes.posY));
                        if ((string)reader["Poros_resultado"] != "OK" || defResTemp != resultadoPoros.OK)
                            cmd.Parameters.AddWithValue("@9", resultadoPoros.NOK.ToString());
                        else
                            cmd.Parameters.AddWithValue("@9", resultadoPoros.OK.ToString());
                        Defecto[] defActuales = BBDD.DeserializarDefectos((string)reader["Poros"]);
                        foreach (Defecto defTempAnterior in defTemp)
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
                        cmd.Parameters.AddWithValue("@6", BBDD.SerializarDatos(talRes.circul));
                        cmd.Parameters.AddWithValue("@7", BBDD.SerializarDatos(talRes.diam));
                        cmd.Parameters.AddWithValue("@8", BBDD.SerializarDatos(talRes.posX));
                        cmd.Parameters.AddWithValue("@9", BBDD.SerializarDatos(talRes.posY));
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

                    CvInvoke.PutText(capColor, (i+1).ToString() + "-" + j.ToString(),
                        new Point(defDet[i][j].posXpx, defDet[i][j].posYpx - (defDet[i][j].diampx / 2)),
                        FontFace.HersheyPlain, grosor, color);
                }
            }

            CvInvoke.Rotate(capColor, capColor, RotateFlags.Rotate90CounterClockwise);
            string dir = Path.Combine(NombreCarpeta,ID.ToString(),nombre);
            capColor.Save(dir + ".tif");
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
        public static void GuardarMatPos(Mat pos, string DirectorioRaiz, ulong ID, int NumPerf)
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

                //string titulo;

                // Mostramos la imagen cargada
                //titulo = "POR FUNCION " +
                //    "escalada factorAncho=" +
                //    factorAncho.ToString() +
                //    " factorAlto=" + factorAlto.ToString();
                //MostrarImagenReducida(Captura, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


                // Filtramos la imagen con un filtro de la mediana
                Captura = FiltroMediana(Captura, DiametroInterior_KernelMediana, DiametroInterior_IterMediana);

                // La mostramos
                //titulo = "FILTRADA CON KERNEL " + DiametroInterior_KernelMediana +
                //    " Y " + DiametroInterior_IterMediana + " ITERACIONES.";
                //MostrarImagenReducida(Captura, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos las distancias de la imagen procesada
                Mat MatrizPosiciones = new Mat();
                CalculaMatrizPosiciones(Captura, 3).CopyTo(MatrizPosiciones);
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
                //titulo = "GRADIENTES MATRIZ DISTANCIA CON KERNEL";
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
                //titulo = "GRADIENTES BINARIZADOS";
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

                //titulo = "TRAS CIERRE";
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
                //titulo = "TRAS APERTURA";
                //MostrarImagenReducida(DistanciasBin, -1, factorAncho, factorAlto, titulo);
                //DistanciasBin.Save(aux.pathResultadosDebug + "\\DistBinDiamInt.tif");


                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Buscamos las columnas de los pixeles más a la
                // izquierda de la imagen binarizada (borde interior)

                int[] colBordeInterior = new int[DistanciasBin.Rows];

                for (int i = 0; i< DistanciasBin.Rows; i++)
                {
                    using (var pixelesNoZero = new VectorOfPoint())
                    {
                        // Encontramos de cada fila los valores que no sean 0
                        CvInvoke.FindNonZero(DistanciasBin.Row(i), pixelesNoZero);

                        if (pixelesNoZero.Size == 0)
                        {
                            colBordeInterior[i] = (i == 0) ? 0 : colBordeInterior[i - 1];
                        }
                        else
                        {
                            var pts = pixelesNoZero.ToArray();    
                            int rightmostCol = pts.Max(p => p.X); // columna más a la derecha
                            colBordeInterior[i] = rightmostCol;
                        }
                    }
                }

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                // Cálculo del diámetro interior corrigiendo por el eje del disco
                //    — Opción A (recomendada por tu petición): trabajar en píxeles usando el offset y luego pasar a mm
                //       • colCentro: centro geométrico de la imagen
                //       • colEje:    posición del eje en columnas (corrigiendo por el offset conocido en mm)
                //       • colMediaBorde: media de columnas detectadas del borde interior
                double pixelSize_mm = 0.049; // mm por píxel (ajústalo si tienes el valor exacto)
                double offsetCentroAEje_mm = PosicionesE1[3][0] + dstXPerf_centDisc_P1;
                double ovalidad_mm = 0;
                int cols = DistanciasBin.Cols;
                double colCentro = (cols - 1) / 2.0;
                int AOIOffsetY = 700;
                //double colEje = colCentro + (offsetCentroAEje_mm / pixelSize_mm);

                // Media de columnas válidas del borde, la calculamos a partir de colBordeInterior filtrando ceros)
                double colMediaBorde = colBordeInterior.Where(v => v > 0).DefaultIfEmpty(0).Average();

                // Radio interior en píxeles respecto al eje
                double radio_mm = offsetCentroAEje_mm - (AOIOffsetY + colMediaBorde - colCentro) * pixelSize_mm;
                // Diámetro interior en mm
                double diametroInterior_mm = 2.0 * radio_mm;

                var validCols = colBordeInterior.Where(c => c > 0).ToArray();
                if (validCols.Length < 2)
                {
                    ovalidad_mm = double.NaN;
                }
                else
                {
                    ovalidad_mm = (validCols.Max() - validCols.Min()) * pixelSize_mm * Math.Cos(angPerf_P1 * Math.PI / 180.0);
                }

                // Devuelve: [diámetro interior corregido, ovalidad proyectada]
                return new double[] { diametroInterior_mm, ovalidad_mm };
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
        private static double[] MideDiametroExterior(Mat Captura, ref Rectangle[] Equilibrados, ref Mat ZonasPlanas, int Id)
        {
            try
            {

                Mat cap = Captura.Clone();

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

                //titulo = "TRAS CIERRE";
                //MostrarImagenReducida(Captura, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


                // Filtramos la imagen con un filtro de la mediana
                Captura = FiltroMediana(Captura, DiametroExterior_KernelMediana, DiametroExterior_IterMediana);

                // La mostramos
                //titulo = "FILTRADA CON KERNEL " + DiametroExterior_KernelMediana +
                //    " Y " + DiametroExterior_IterMediana + " ITERACIONES.";
                //MostrarImagenReducida(Captura, -1, factorAncho, factorAlto, titulo);

                //Captura.Save(aux.pathResultadosDebug + "\\Filtrada.tif");

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos las distancias de la imagen procesada
                Mat MatrizPosiciones = new Mat();
                CalculaMatrizPosiciones(Captura, 2).CopyTo(MatrizPosiciones);
                Mat MatrizDistancias = new Mat(MatrizPosiciones.Rows, MatrizPosiciones.Cols, MatrizPosiciones.Depth, 1);
                CvInvoke.ExtractChannel(MatrizPosiciones, MatrizDistancias, 2);
                MatrizPosiciones.Dispose();

                // ROI del canto en X
                var roiCant = new Rectangle(poros0_ROIs[1].X, 0, (poros0_ROIs[2].X + poros0_ROIs[2].Width - poros0_ROIs[1].X), Captura.Rows);
                Mat Zroi = new Mat(MatrizDistancias, roiCant);

                // === Nivelado: ajustar plano z = a*x + b*y + c y restarlo ===
                Mat Zlev = NivelarPlano(MatrizDistancias, poros0_ROIs[1].X, (poros0_ROIs[2].X + poros0_ROIs[2].Width)); // ver función abajo

                // Reemplazamos por la versión nivelada para el resto del pipeline
                MatrizDistancias.Dispose();
                MatrizDistancias = Zlev;

                // (Opcional) Guarda debug
                //Zlev.Save(aux.pathResultadosDebug + "\\DistanciasNiveladas.tif");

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
                //titulo = "GRADIENTES MATRIZ DISTANCIA CON KERNEL";
                //MostrarImagenReducida(CapturaGradientes, -1, factorAncho, factorAlto, titulo);
                //CapturaGradientes.Save(aux.pathResultadosDebug + "\\Gradientes.tif");

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Buscamos el equilibrado en el disco y lo eliminamos de la imagen y los gradientes
                Equilibrados = new Rectangle[0];
                int EquilibradosDetectados = BuscaEquilibrado(cap.Clone(), CapturaGradientes, ref Equilibrados, Id);
                cap.Dispose();

                // Borramos los equilibrados detectados
                for (int i = 0; i < EquilibradosDetectados; i++)
                {
                    CvInvoke.Rectangle(Captura, Equilibrados[i], new MCvScalar(255), -1);
                    CvInvoke.Rectangle(CapturaGradientes, Equilibrados[i], new MCvScalar(255), -1);
                }

                // lo mostramos
                //titulo = "EQUILIBRADOS DETECTADOS: " + EquilibradosDetectados;
                //MostrarImagenReducida(Captura, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Binarizamos la imagen de gradientes para quedarnos 
                // con los gradientes más planos

                CvInvoke.InRange(CapturaGradientes,
                    new ScalarArray(new MCvScalar(DiametroExterior_UmbralMinGrad)),
                    new ScalarArray(new MCvScalar(DiametroExterior_UmbralMaxGrad)),
                    CapturaGradientes);
                CapturaGradientes.ConvertTo(CapturaGradientes, DepthType.Cv8U);

                //titulo = "GRADIENTES PEQUEÑOS";
                //MostrarImagenReducida(CapturaGradientes, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Seleccionamos los componentes de mayor area de la binarización de gradientes

                //Mat CapturaConComponentes = new Mat();
                //Mat Estadisticas = new Mat();
                // En las estadisticas, las filas son los componentes y las columnas las esatdisticas:
                // 0-> cv2.CC_STAT_LEFT The leftmost(x) coordinate which is the inclusive start of the bounding box in the horizontal direction.
                // 1-> cv2.CC_STAT_TOP The topmost(y) coordinate which is the inclusive start of the bounding box in the vertical direction.
                // 2-> cv2.CC_STAT_WIDTH The horizontal size of the bounding box
                // 3-> cv2.CC_STAT_HEIGHT The vertical size of the bounding box
                // 4-> cv2.CC_STAT_AREA The total area(in pixels) of the connected component

                


                //int NumComponentes = CvInvoke.ConnectedComponentsWithStats(CapturaGradientes, CapturaConComponentes, Estadisticas, new Mat());
                ZonasPlanas = Mat.Zeros(CapturaGradientes.Rows, CapturaGradientes.Cols, CapturaGradientes.Depth, 1);
                MascaraDosZonasYArea(
                    CapturaGradientes, out ZonasPlanas,
                    poros0_ROIs[1].X, poros0_ROIs[1].X + poros0_ROIs[1].Width,
                    poros0_ROIs[2].X, poros0_ROIs[2].X + poros0_ROIs[2].Width,
                    DiametroExterior_AreaMinComp * CapturaGradientes.Rows * CapturaGradientes.Cols);

                //for (int i = 1; i < NumComponentes; i++)
                //{
                //    int[] area = new int[1];

                //    Estadisticas.Row(i).Col(4).CopyTo<int>(area);
                //    if (area[0] >= (DiametroExterior_AreaMinComp * CapturaGradientes.Rows * CapturaGradientes.Cols))
                //    {
                //        Mat mascaraTemp = new Mat();

                //        CvInvoke.InRange(CapturaConComponentes,
                //           new ScalarArray(new MCvScalar(i)),
                //           new ScalarArray(new MCvScalar(i)),
                //           mascaraTemp);

                //        CvInvoke.BitwiseOr(mascaraTemp, ZonasPlanas, ZonasPlanas);

                //        mascaraTemp.Dispose();
                //    }
                //}
                //Estadisticas.Dispose();
                //CapturaConComponentes.Dispose();

                //titulo = "MÁSCARA DE LAS ZONAS PLANAS GRANDES";
                //MostrarImagenReducida(ZonasPlanas, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Hayamos la media de las distancias de las zonas planas

                // Aplicamos la mascara de ZonasPlanas a la matriz de distancias
                Mat DistZonasPlanas = new Mat();
                AplicaMascara(MatrizDistancias, ZonasPlanas, ref DistZonasPlanas);
                MatrizDistancias.Dispose();

                //titulo = "Distancias zonas planas";
                //MostrarImagenReducida(DistZonasPlanas, -1, factorAncho, factorAlto, titulo);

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
                if (medDist != null)
                {
                    if (Estados.Receta == 320)
                        return new double[] { medDist.Average() + correccionMedidaDiamExt_320, varDist.Average() };
                    else
                        return new double[] { medDist.Average() + correccionMedidaDiamExt_292, varDist.Average() };
                }
                else
                    return new double[] { 0, 0 };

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
        private static int BuscaEquilibrado(Mat cap, Mat CapturaGradientes, ref Rectangle[] Equilibrados, int Id)
        {
            const int AlturaMinOpuesta = 20;
            // umbral para descartar pares muy pequeños (ruido)
            const int minAlturaPar = 10;                  // en píxeles, ajústalo a ojo
            const int minAreaPar = 20;                  // en píxeles², opcional

            bool GuardarImagenes = FormMenuPrincipal._pruebas;

            // 1) Binariza gradientes en el rango buscado (positivo y negativo)
            var CapturaGradientesPositivos = new Mat();
            var CapturaGradientesNegativos = new Mat();
            var CapturaGradientesMuesca = new Mat();

            CvInvoke.InRange(
                CapturaGradientes,
                new ScalarArray(new MCvScalar(BuscaEquil_UmbralMinGrad)),
                new ScalarArray(new MCvScalar(BuscaEquil_UmbralMaxGrad)),
                CapturaGradientesPositivos);
            CapturaGradientesPositivos.ConvertTo(CapturaGradientesPositivos, DepthType.Cv8U);

            CvInvoke.InRange(
                CapturaGradientes,
                new ScalarArray(new MCvScalar(-BuscaEquil_UmbralMaxGrad)),
                new ScalarArray(new MCvScalar(-BuscaEquil_UmbralMinGrad)),
                CapturaGradientesNegativos);
            CapturaGradientesNegativos.ConvertTo(CapturaGradientesNegativos, DepthType.Cv8U);

            CvInvoke.BitwiseOr(CapturaGradientesPositivos, CapturaGradientesNegativos, CapturaGradientesMuesca);
            CapturaGradientesPositivos.Dispose();
            CapturaGradientesNegativos.Dispose();
            if (GuardarImagenes)
            {
                CapturaGradientesMuesca.Save(aux.pathResultadosDebug + "\\GradientesMuesca_bin.tif");
            }
            // :contentReference[oaicite:2]{index=2}

            // 2) Cierre morfológico para unir fragmentos
            using (var kernel1 = CvInvoke.GetStructuringElement(
                Emgu.CV.CvEnum.ElementShape.Rectangle,
                new Size(7, 7),
                new Point(-1, -1)))
            {
                CvInvoke.Dilate(CapturaGradientesMuesca, CapturaGradientesMuesca, kernel1, new Point(-1, -1), BuscaEquil_IterCierre, Emgu.CV.CvEnum.BorderType.Default, new MCvScalar(255));
                CvInvoke.Erode(CapturaGradientesMuesca, CapturaGradientesMuesca, kernel1, new Point(-1, -1), BuscaEquil_IterCierre, Emgu.CV.CvEnum.BorderType.Default, new MCvScalar(255));
            }
            if (GuardarImagenes)
            {
                CapturaGradientesMuesca.Save(aux.pathResultadosDebug + "\\GradientesMuesca_cierre.tif");
            }
            // :contentReference[oaicite:3]{index=3}

            // 3) Limitar la búsqueda a tus dos ROIs verticales (cantos)
            var ROIequil1 = new Rectangle(poros0_ROIs[3].X, 0, poros0_ROIs[3].Width, CapturaGradientes.Rows);
            var ROIequil2 = new Rectangle(poros0_ROIs[4].X, 0, poros0_ROIs[4].Width, CapturaGradientes.Rows);

            using (var mascara = new Mat(CapturaGradientes.Rows, CapturaGradientes.Cols, DepthType.Cv8U, 1))
            {
                mascara.SetTo(new MCvScalar(0));
                CvInvoke.Rectangle(mascara, ROIequil1, new MCvScalar(255), -1);
                CvInvoke.Rectangle(mascara, ROIequil2, new MCvScalar(255), -1);
                CvInvoke.BitwiseAnd(CapturaGradientesMuesca, mascara, CapturaGradientesMuesca);
            }
            if (GuardarImagenes)
            {
                CapturaGradientesMuesca.Save(aux.pathResultadosDebug + "\\GradientesMuesca_ROIs.tif");
            }
            // :contentReference[oaicite:4]{index=4}

            // 4) Componentes conectados + filtro por ancho
            var CapturaConComponentes = new Mat();
            var Estadisticas = new Mat();
            int numComponentes = CvInvoke.ConnectedComponentsWithStats(CapturaGradientesMuesca, CapturaConComponentes, Estadisticas, new Mat());
            CapturaGradientesMuesca.Dispose();
            // Estadísticas: 0 Left, 1 Top, 2 Width, 3 Height, 4 Area. :contentReference[oaicite:5]{index=5}

            var compValidos = new List<int>();
            for (int i = 1; i < numComponentes; i++)
            {
                int[] ancho = new int[1];
                Estadisticas.Row(i).Col(2).CopyTo(ancho);
                int[] area = new int[1];
                Estadisticas.Row(i).Col(4).CopyTo(area);
                if (area[0] < minAreaPar)
                    continue;
                if (ancho[0] <= BuscaEquil_AnchoMaxComp * CapturaConComponentes.Cols)
                    compValidos.Add(i);

            }
            // :contentReference[oaicite:6]{index=6}

            // 5) Elegir pares alineados y a distancia (X/Y) adecuadas ⇒ BoundingRectangle de cada par
            Equilibrados = new Rectangle[0];
            for (int i = 0; i < compValidos.Count; i++)
            {
                int[] posX1 = new int[1], posY1 = new int[1];
                Estadisticas.Row(compValidos[i]).Col(0).CopyTo(posX1);
                Estadisticas.Row(compValidos[i]).Col(1).CopyTo(posY1);

                for (int j = i + 1; j < compValidos.Count; j++)
                {
                    int[] posX2 = new int[1], posY2 = new int[1];
                    Estadisticas.Row(compValidos[j]).Col(0).CopyTo(posX2);
                    Estadisticas.Row(compValidos[j]).Col(1).CopyTo(posY2);

                    int distX = Math.Abs(Math.Abs(posX1[0]) - Math.Abs(posX2[0]));
                    int distY = Math.Abs(Math.Abs(posY1[0]) - Math.Abs(posY2[0]));

                    if (distX >= BuscaEquil_DistXMin && distX <= BuscaEquil_DistXMax && distY <= BuscaEquil_DistYMax)
                    {
                        using (var comp1 = new Mat())
                        using (var comp2 = new Mat())
                        {
                            CvInvoke.InRange(CapturaConComponentes,
                                new ScalarArray(new MCvScalar(compValidos[i])),
                                new ScalarArray(new MCvScalar(compValidos[i])),
                                comp1);
                            CvInvoke.InRange(CapturaConComponentes,
                                new ScalarArray(new MCvScalar(compValidos[j])),
                                new ScalarArray(new MCvScalar(compValidos[j])),
                                comp2);
                            CvInvoke.BitwiseOr(comp1, comp2, comp1);

                            Rectangle temp = CvInvoke.BoundingRectangle(comp1);
                            int areaTemp = temp.Width * temp.Height;
                            if (temp.Height < minAlturaPar || areaTemp < minAreaPar)
                                continue;

                            Equilibrados = Equilibrados.Append(temp).ToArray();
                        }
                    }
                }
            }
            // :contentReference[oaicite:7]{index=7}

            // 6) Filtrado final + expansión con WRAP VERTICAL (sin pintar máscara, solo devolvemos rects)
            int rows = CapturaConComponentes.Rows;
            int cols = CapturaConComponentes.Cols;

            var EquilOriginalList = new List<Rectangle>();   // para dibujar el “antes”
            var finales = new List<Rectangle>();    // resultado final con wrap

            double altoMin = BuscaEquil_AltoMinComp * rows;

            // Helper local: bounding box de una lista de rects, clamp a imagen
            Rectangle BoundingAll(List<Rectangle> list)
            {
                int minX = list.Min(r => r.X);
                int minY = list.Min(r => r.Y);
                int maxRight = list.Max(r => r.Right);
                int maxBottom = list.Max(r => r.Bottom);

                minX = Math.Max(0, minX);
                minY = Math.Max(0, minY);
                maxRight = Math.Min(cols, maxRight);
                maxBottom = Math.Min(rows, maxBottom);

                return Rectangle.FromLTRB(minX, minY, maxRight, maxBottom);
            }

            var equilibradosLocal = Equilibrados;

            void ProcesarRoi(Rectangle roi)
            {
                // Todas las piezas de este ROI que pasan el filtro de altura
                var rectsRoi = equilibradosLocal
                    .Where(r => r.Height >= altoMin && r.IntersectsWith(roi))
                    .ToList();

                if (rectsRoi.Count == 0)
                    return;

                // Piezas que tocan arriba y abajo
                var topRects = rectsRoi.Where(r => r.Y == 0).ToList();
                var bottomRects = rectsRoi.Where(r => r.Bottom == rows).ToList();

                bool partido = topRects.Count > 0 && bottomRects.Count > 0;

                if (partido)
                {
                    // Arriba y abajo usando TODAS las piezas que tocan arriba/abajo
                    Rectangle sup = BoundingAll(topRects);
                    Rectangle inf = BoundingAll(bottomRects);

                    // Unificar X y Width usando TODAS las piezas de este ROI
                    int minX = rectsRoi.Min(r => r.X);
                    int maxRight = rectsRoi.Max(r => r.Right);
                    minX = Math.Max(0, minX);
                    maxRight = Math.Min(cols, maxRight);

                    sup = Rectangle.FromLTRB(minX, sup.Top, maxRight, sup.Bottom);
                    inf = Rectangle.FromLTRB(minX, inf.Top, maxRight, inf.Bottom);

                    EquilOriginalList.Add(sup);
                    EquilOriginalList.Add(inf);

                    // Inflar con wrap, repartiendo “alargar” vertical entre las dos mitades
                    var supWrap = InflateWithVerticalWrap(
                        sup,
                        BuscaEquil_ensanchar,
                        BuscaEquil_alargar / 2,
                        cols, rows);

                    var infWrap = InflateWithVerticalWrap(
                        inf,
                        BuscaEquil_ensanchar,
                        BuscaEquil_alargar / 2,
                        cols, rows);

                    var all = supWrap.Concat(infWrap).ToList();
                    all = NormalizeXAndWidth(all, cols);   // mismo X y Width en todos
                    finales.AddRange(all);
                }
                else if (topRects.Count > 0)
                {
                    // --- CASO 2: solo hay equilibrado tocando ARRIBA ---
                    // Creamos una banda opuesta en la parte de ABAJO, mismo ancho y >= 30 px

                    // Bounding de TODO el equilibrado en este ROI (para el ancho)
                    int minX = rectsRoi.Min(r => r.X);
                    int maxRight = rectsRoi.Max(r => r.Right);
                    minX = Math.Max(0, minX);
                    maxRight = Math.Min(cols, maxRight);
                    int width = maxRight - minX;

                    // Rect real de arriba (puedes usar solo topRects o todas las rectsRoi; aquí uso todas)
                    Rectangle sup = BoundingAll(rectsRoi);
                    sup = Rectangle.FromLTRB(minX, sup.Top, maxRight, sup.Bottom);

                    // Banda inventada abajo
                    int yInf = rows - AlturaMinOpuesta;
                    if (yInf < 0) yInf = 0;

                    Rectangle inf = new Rectangle(minX, yInf, width, AlturaMinOpuesta);

                    EquilOriginalList.Add(sup);
                    EquilOriginalList.Add(inf);

                    // Inflamos ambas bandas como si fuera partido
                    var supWrap = InflateWithVerticalWrap(
                        sup,
                        BuscaEquil_ensanchar,
                        BuscaEquil_alargar / 2,
                        cols, rows);

                    var infWrap = InflateWithVerticalWrap(
                        inf,
                        BuscaEquil_ensanchar,
                        BuscaEquil_alargar / 2,
                        cols, rows);

                    var all = supWrap.Concat(infWrap).ToList();
                    all = NormalizeXAndWidth(all, cols);
                    finales.AddRange(all);
                }
                else if (bottomRects.Count > 0)
                {
                    // --- CASO 3: solo hay equilibrado tocando ABAJO ---
                    // Creamos una banda opuesta en la parte de ARRIBA, mismo ancho y >= 30 px

                    int minX = rectsRoi.Min(r => r.X);
                    int maxRight = rectsRoi.Max(r => r.Right);
                    minX = Math.Max(0, minX);
                    maxRight = Math.Min(cols, maxRight);
                    int width = maxRight - minX;

                    // Rect real de abajo
                    Rectangle inf = BoundingAll(rectsRoi);
                    inf = Rectangle.FromLTRB(minX, inf.Top, maxRight, inf.Bottom);

                    // Banda inventada arriba
                    int ySup = 0;
                    Rectangle sup = new Rectangle(minX, ySup, width, AlturaMinOpuesta);

                    EquilOriginalList.Add(sup);
                    EquilOriginalList.Add(inf);

                    var supWrap = InflateWithVerticalWrap(
                        sup,
                        BuscaEquil_ensanchar,
                        BuscaEquil_alargar / 2,
                        cols, rows);

                    var infWrap = InflateWithVerticalWrap(
                        inf,
                        BuscaEquil_ensanchar,
                        BuscaEquil_alargar / 2,
                        cols, rows);

                    var all = supWrap.Concat(infWrap).ToList();
                    all = NormalizeXAndWidth(all, cols);
                    finales.AddRange(all);
                }
                else
                {
                    // No partido: un único rect que abarque TODAS las piezas del ROI
                    Rectangle combinado = BoundingAll(rectsRoi);
                    EquilOriginalList.Add(combinado);

                    var wrap = InflateWithVerticalWrap(
                        combinado,
                        BuscaEquil_ensanchar,
                        BuscaEquil_alargar,
                        cols, rows);

                    finales.AddRange(wrap);
                }
            }

            // Procesar cara izquierda y derecha
            ProcesarRoi(ROIequil1);
            ProcesarRoi(ROIequil2);

            // Resultado final
            Equilibrados = finales.ToArray();
            var EquilOriginal = EquilOriginalList.ToArray();

            DibujaEquilibrado(cap.Clone(), EquilOriginal, Equilibrados, "Equilibrados", Id);
            cap.Dispose();

            return Equilibrados.Length;
        }

        private static List<Rectangle> InflateWithVerticalWrap(Rectangle r, int dx, int dy, int maxCols, int maxRows)
        {
            // 1) Inflar simétricamente
            r.Inflate(dx, dy);

            // 2) Calcular desbordes verticales (top/bottom) ANTES de recortar
            int overflowTop = 0;
            int overflowBottom = 0;

            if (r.Y < 0) overflowTop = -r.Y;
            if (r.Bottom > maxRows) overflowBottom = r.Bottom - maxRows;

            // 3) Clampear el rectángulo principal dentro de la imagen (recorte normal)
            int x = r.X;
            int y = r.Y;
            int w = r.Width;
            int h = r.Height;

            // Horizontal (sin wrap horizontal; si lo quieres, se hace simétrico a Y)
            if (x < 0) { w += x; x = 0; }
            if (x + w > maxCols) w = maxCols - x;

            // Vertical
            if (y < 0) { h += y; y = 0; }
            if (y + h > maxRows) h = maxRows - y;

            var rects = new List<Rectangle>();

            // Rectángulo principal (si queda algo visible)
            if (w > 0 && h > 0)
                rects.Add(new Rectangle(x, y, w, h));

            // 4) Generar rectángulos de WRAP
            //    Si me salí por arriba, el "exceso" aparece al final (parte de abajo)
            if (overflowTop > 0)
            {
                // Misma X y W originales (clamp por si acaso), altura = overflowTop, colocado en la base
                int wrapX = r.X;
                int wrapW = r.Width;

                if (wrapX < 0) { wrapW += wrapX; wrapX = 0; }
                if (wrapX + wrapW > maxCols) wrapW = maxCols - wrapX;

                if (wrapW > 0)
                    rects.Add(new Rectangle(wrapX, maxRows - overflowTop, wrapW, overflowTop));
            }

            //    Si me salí por abajo, el "exceso" aparece al principio (parte de arriba)
            if (overflowBottom > 0)
            {
                int wrapX = r.X;
                int wrapW = r.Width;

                if (wrapX < 0) { wrapW += wrapX; wrapX = 0; }
                if (wrapX + wrapW > maxCols) wrapW = maxCols - wrapX;

                if (wrapW > 0)
                    rects.Add(new Rectangle(wrapX, 0, wrapW, overflowBottom));
            }

            // 5) Caso extremo: si dy es tan grande que el inflado “cubre” toda la altura,
            //    los dos wraps podrían solaparse con el principal. No es un problema para enmascarar,
            //    pero si quieres evitar solapes, puedes normalizar aquí.

            return rects;
        }
        private static List<Rectangle> NormalizeXAndWidth(List<Rectangle> rects, int maxCols)
        {
            if (rects == null || rects.Count == 0) return rects ?? new List<Rectangle>();

            // Ancho objetivo = máximo ancho (sin superar el ancho de imagen)
            int targetW = Math.Min(maxCols, rects.Max(r => r.Width));

            // X objetivo = la más a la izquierda que permita colocar targetW dentro de la imagen
            int minX = rects.Min(r => r.X);
            int targetX = Math.Max(0, Math.Min(minX, maxCols - targetW));

            // Aplicar a todas
            for (int i = 0; i < rects.Count; i++)
                rects[i] = new Rectangle(targetX, rects[i].Y, targetW, rects[i].Height);

            return rects;
        }

        public static void DibujaEquilibrado(
            Mat img,
            Rectangle[] zonasOriginales,
            Rectangle[] zonasEnsanchadas,
            string nombre,
            int id)
        {
            if (img == null) throw new ArgumentNullException(nameof(img));

            // Colores en 16 bits
            MCvScalar colOriginal = new MCvScalar(0, 0, ushort.MaxValue);       // rojo
            MCvScalar colEnsanchado = new MCvScalar(0, ushort.MaxValue, 0);     // verde
            int grosor = 2;

            Mat capColor = new Mat();
            if (img.NumberOfChannels == 1)
                CvInvoke.CvtColor(img, capColor, ColorConversion.Gray2Bgr);
            else
                capColor = img.Clone();

            int n = Math.Max(zonasOriginales?.Length ?? 0, zonasEnsanchadas?.Length ?? 0);

            for (int i = 0; i < n; i++)
            {
                // Zona original (antes de ensanchar)
                if (zonasOriginales != null && i < zonasOriginales.Length)
                {
                    Rectangle r = zonasOriginales[i];
                    if (r.Width > 0 && r.Height > 0)
                    {
                        CvInvoke.Rectangle(capColor, r, colOriginal, grosor);

                        // Etiqueta "O1", "O2", ...
                        CvInvoke.PutText(
                            capColor,
                            $"O{i + 1}",
                            new Point(r.Left, Math.Max(0, r.Top - 10)),
                            FontFace.HersheyPlain,
                            2.0,
                            colOriginal);
                    }
                }

                // Zona ensanchada
                if (zonasEnsanchadas != null && i < zonasEnsanchadas.Length)
                {
                    Rectangle r = zonasEnsanchadas[i];
                    if (r.Width > 0 && r.Height > 0)
                    {
                        CvInvoke.Rectangle(capColor, r, colEnsanchado, grosor);

                        // Etiqueta "E1", "E2", ...
                        CvInvoke.PutText(
                            capColor,
                            $"E{i + 1}",
                            new Point(r.Left, r.Bottom + 20),
                            FontFace.HersheyPlain,
                            2.0,
                            colEnsanchado);
                    }
                }
            }

            // Mismo giro que en DibujaDefectos para que todo sea consistente
            CvInvoke.Rotate(capColor, capColor, RotateFlags.Rotate90CounterClockwise);

            string dir = Path.Combine(NombreCarpeta, id.ToString(), nombre);
            capColor.Save(dir + ".tif");

            capColor.Dispose();

        }

        private static resultadoCantos[] CompruebaCantos(Mat cap, out float[,] medidasCantos)
        {
            try
            {
                Rectangle roi = new Rectangle(poros0_ROIs[1].X, 0, poros0_ROIs[2].X + poros0_ROIs[2].Width - poros0_ROIs[1].X, cap.Rows);
                cap = new Mat(cap, roi);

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
                MostrarImagenReducida(captura, -1, factorAncho, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos la ImgROI de agujeros
                Agujeros1_ROI_Busqueda.Height = captura.Rows;
                Mat zonaAgujeros = new Mat(captura, Agujeros1_ROI_Busqueda);
                //captura.Dispose();

                // La mostramos
                titulo = "ROI AGUJEROS";
                MostrarImagenReducida(zonaAgujeros, -1, factorAncho * 2, factorAlto, titulo);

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
                MostrarImagenReducida(gradAgujeros, -1, factorAncho * 2, factorAlto, titulo);

                // Nos quedamos con un rango de valores y binarizamos
                Mat gradAgujerosBin = new Mat();
                CvInvoke.InRange(gradAgujeros,
                    new ScalarArray(new MCvScalar(Agujeros1_GradMin)),
                    new ScalarArray(new MCvScalar(Agujeros1_GradMax)),
                    gradAgujerosBin);
                gradAgujeros.Dispose();

                // La mostramos
                titulo = "BIN GRAD TENDENCIA";
                MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Invertimos la imagen para capturar mejor la información de los agujeros
                CvInvoke.BitwiseNot(gradAgujerosBin, gradAgujerosBin);

                // La mostramos
                titulo = "GRAD AGUJEROS INVERT.";
                MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);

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
                MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);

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
                MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);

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
                MostrarImagenReducida(gradAgujerosBin, -1, factorAncho * 2, factorAlto, titulo);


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

        private static ResTal analizaTaladros(AnalisisTaladros.AnalysisResult tal, int filasCap, int colsCap, short est)
        {
            ResTal taladrosRes = new ResTal();
            taladrosRes = ResTal.SinResultado;
            double pixelSize_mm = 0.049; // mm por píxel en X
            double expectedRad = 114.3 / 2; //radio en mm esperado para el centro de los taladros
            int centralCol = (colsCap - 1) / 2; //index columna central de la captura: está a offsetCentroAEje_mm del eje de giro del disco
            float[] distY_px = new float[tal.DetectedCount];
            int n = tal.Holes.Count;
            int NumAve = tal.Holes.Where(t => t.Countersunk == true).Count();
            int AOIOffsetYE1 = 700; // offset en px de la cámara
            int AOIOffsetYE2 = 450;

            try
            {
                // Comparamos resultPoros con patrón para saber si okey

                if (Agujeros1_NumTaladros - Agujeros1_NumAvellanadosObjetivo != n - NumAve)
                {
                    taladrosRes |= ResTal.Numero_NOK;
                }

                tal.Holes = tal.Holes.OrderBy(h => h.CentroidRow).ToList();

                for (int i = 0; i < n; i++)
                {
                    if (i != n - 1)
                        distY_px[i] = (float)(tal.Holes[i+1].CentroidRow - tal.Holes[i].CentroidRow);
                    else
                        distY_px[i] = (float)(tal.Holes[0].CentroidRow + (filasCap - tal.Holes[i].CentroidRow));
                }

                // Reordenamos los taladros para empezar a comprobar desde el más aislado. Así sabemos que el más aislado es 0 y los avellanados son 2 y 5
                tal.Holes = tal.Holes.Skip(tal.MostIsolatedHoleId).Concat(tal.Holes.Take(tal.MostIsolatedHoleId)).ToList();

                float ExcentMax, TolerDist, TolerCircul, TolerDiam, RefDistGrande, RefDistPequena, RefCircul, RefDiam;

                if (est == 1)
                {
                    ExcentMax = patron_ExcentMaxTalSup;
                    RefDistGrande = patron_RefDistTalSupGrande;
                    RefDistPequena = patron_RefDistTalSupPeque;
                    TolerDist = patron_TolerDistTalSup;
                    RefCircul = patron_RefCirculTalSup;
                    TolerCircul = patron_TolerCirculTalSup;
                    RefDiam = patron_RefDiamTalSup;
                    TolerDiam = patron_TolerDiamTalSup;
                }
                else
                {
                    ExcentMax = patron_ExcentMaxTalInf;
                    RefDistGrande = patron_RefDistTalInfGrande;
                    RefDistPequena = patron_RefDistTalInfPeque;
                    TolerDist = patron_TolerDistTalInf;
                    RefCircul = patron_RefCirculTalInf;
                    TolerCircul = patron_TolerCirculTalInf;
                    RefDiam = patron_RefDiamTalInf_Grande;
                    TolerDiam = patron_TolerDiamTalInf_Grande;

                    if (NumAve != Agujeros1_NumAvellanadosObjetivo)
                    {
                        taladrosRes |= ResTal.Avellanado_NOK;
                    }
                }

                for (int i = 0; i < n; i++)
                {
                    // Ignoramos los avellanados
                    if (i == 2 || i == 5) continue;

                    // Comprobamos excentricidad
                    double offsetCentroAEje_mm = 0;

                    if (est == 1)
                        offsetCentroAEje_mm = PosicionesE1[3][0] + dstXPerf_centDisc_P1 - (AOIOffsetYE1 + tal.Holes[i].CentroidCol - centralCol) * pixelSize_mm;

                    else
                        offsetCentroAEje_mm = PosicionesE2[2][0] + dstXPerf_centDisc_P2 - (AOIOffsetYE2 + tal.Holes[i].CentroidCol - centralCol) * pixelSize_mm;

                    if (Math.Abs(offsetCentroAEje_mm - expectedRad) > ExcentMax)
                        taladrosRes |= ResTal.Excentricidad_NOK;

                    //Comprobamos distancia angular entre taladros recorriendo el vector distY_px

                    int idx = (tal.MostIsolatedHoleId + i) % n;       // índice físico real en la lista
                    bool useDistMayor = (i == 0 || i == 3 || i == 6); // distancias grandes entre taladros 0-3-6
                    double reference = useDistMayor ? RefDistGrande : RefDistPequena;

                    if ((Math.Abs(distY_px[idx]) - reference) > TolerDist)
                        taladrosRes |= ResTal.Distancia_NOK;

                    if (Math.Abs(tal.Holes[i].Circularity - RefCircul) > TolerCircul)
                        taladrosRes |= ResTal.Circularidad_NOK;

                    if (Math.Abs((tal.Holes[i].DiameterMm ?? 0) - RefDiam) > TolerDiam)
                        taladrosRes |= ResTal.Diametro_NOK;
                }

                if (taladrosRes == ResTal.SinResultado) taladrosRes = ResTal.OK;

                return taladrosRes;
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción analizando taladros Estación 1: " + e.Message);
                return taladrosRes;
            }
        }

        private static void analizaTaladros_INS1(ref analisisTaladros tal, int filasCap)
        {
            try
            {

                // Comparamos resultPoros con patrón para saber si okey
                tal.result = resultTal.OK;
                tal.resultado = ResTal.SinResultado;

                if (patron_refNumTal != tal.numTaladros)
                {
                    tal.result = resultTal.Numero_NOK;
                    tal.resultado |= ResTal.Numero_NOK;
                }
                for (int i = 0; i < tal.numTaladros; i++)
                {
                    // Ignoramos los avellanados
                    if (i == 2 || i == 5) continue;

                    if (Math.Abs(tal.posX[i] - patron_posXref_TalSup) > patron_ExcentMaxTalSup)
                    {
                        tal.result = resultTal.Excentricidad_NOK;
                        tal.resultado |= ResTal.Excentricidad_NOK;
                    }

                    float dist;
                    if (i != tal.numTaladros - 1)
                        dist = (float)(tal.posY[i + 1] - tal.posY[i]) / filasCap * 360f;
                    else
                        dist = (float)(tal.posY[0] + (filasCap - tal.posY[i])) / filasCap * 360f;
                    if ((i == 0 || i == 3 || i == 6)
                        && Math.Abs(dist - patron_RefDistTalSupGrande) > patron_TolerDistTalSup)
                    {
                        tal.result = resultTal.Distancia_NOK;
                        tal.resultado |= ResTal.Distancia_NOK;
                    }
                    if ((i == 1 || i == 4)
                        && Math.Abs(dist - patron_RefDistTalSupPeque) > patron_TolerDistTalSup)
                    {
                        tal.result = resultTal.Distancia_NOK;
                        tal.resultado |= ResTal.Distancia_NOK;
                    }
                    if (Math.Abs(tal.circul[i] - patron_RefCirculTalSup) > patron_TolerCirculTalSup)
                    {
                        tal.result = resultTal.Circularidad_NOK;
                        tal.resultado |= ResTal.Circularidad_NOK;
                    } 
                    if (Math.Abs(tal.diam[i] - patron_RefDiamTalSup) > patron_TolerDiamTalSup)
                    {
                        tal.result = resultTal.Diametro_NOK;
                        tal.resultado |= ResTal.Diametro_NOK;
                    }   
                }

                if (tal.resultado == ResTal.SinResultado) tal.resultado=ResTal.OK;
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

        private static void PorosCaptura0(
            Mat cap, 
            Mat mascZonasPlanas, 
            Rectangle[] Equil,
            ref resultadoPoros[] resultados, 
            ref analisisDefectos[][] defectos,
            double[][] coefsPorArista)
            //double[] A,
            //double[] phi,
            //double omega,
            //double[] offsetsX)
        {
            bool GuardarImagenes = FormMenuPrincipal._pruebas;

            try
            {

                //string titulo;


                //titulo = "CAPTURA";
                //MostrarImagenReducida(cap, -1, factorAncho, factorAlto, titulo);

                //Mat cap2color = cap.Clone();

                //////////////////////////////////////////////////////////////////////////////////////////////////////////
                
                //-----------------------------MASCARA ZONAS PLANAS-------------------------------------------------------
                /*
                // Aislamos las zonas planas modificando ligeramente la mascara enviada

                // Primero un cierre para no eliminar las faltas de material gruesas de los cantos
                Mat kernel = CvInvoke.GetStructuringElement(ElementShape.Ellipse,
                    new Size(5, 5),
                    new Point(-1, -1));

                // Hacemos las operaciones
                CvInvoke.Dilate(mascZonasPlanas, mascZonasPlanas, kernel,
                    new Point(-1, -1),
                    poros0_IterCierre,
                    BorderType.Default,
                    new MCvScalar(255));
                CvInvoke.Erode(mascZonasPlanas, mascZonasPlanas, kernel,
                    new Point(-1, -1),
                    poros0_IterCierre,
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
                    poros0_IterDilat,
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

                */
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
                    Mat capEquil1 = new Mat(cap, Equil[0]);
                    Mat vacio = Mat.Zeros(Equil[0].Height, X, DepthType.Cv16U, 1);
                    Mat capEquil2 = new Mat();
                    CvInvoke.HConcat(vacio, capEquil1, capEquil2);
                    capEquil1.Dispose();
                    vacio = Mat.Zeros(Equil[0].Height, cap.Cols - Right, DepthType.Cv16U, 1);
                    CvInvoke.HConcat(capEquil2, vacio, capEquil);
                    capEquil2.Dispose();
                    vacio.Dispose();

                }
                else if (Equil.Length == 2)
                {
                    // Juntamos las dos capturas seguidas
                    Mat capEquil1 = new Mat(cap, new Rectangle(0, Equil[0].Y, cap.Width, Equil[0].Height));
                    Mat capEquil2 = new Mat(cap, new Rectangle(0, Equil[1].Y, cap.Width, Equil[1].Height));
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

                if(GuardarImagenes && !capEquil.IsEmpty) capEquil.Save(aux.pathResultadosDebug + "\\capEquil.tif");


                // Quitamos las ventanas del medio
                bool ColAntElim = false;
                for (int i = X; i < Right; i++)
                {
                    short[] data = new short[Height];
                    capEquil.Col(i).CopyTo(data);
                    int pxZero = data.Where(x => x == 0).Count();
                    if ((float)pxZero / (float)Height > poros0_porcentajeFondoEliminarColventanas)
                    {
                        Mat.Zeros(Height, 1, DepthType.Cv16U, 1).CopyTo(data);
                        capEquil.Col(i).SetTo(data);
                        ColAntElim = true;
                    }
                    else if (ColAntElim && X < capEquil.Cols) ColAntElim = false;
                    else if (ColAntElim && X >= capEquil.Cols) break;
                }
                if (GuardarImagenes && !capEquil.IsEmpty) capEquil.Save(aux.pathResultadosDebug + "\\capEquil_sinVent.tif");


                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Aplicamos la mascara al disco
                // Quitamos los nervios de ventilacion de cap2
                //mascZonasPlanas.ConvertTo(mascZonasPlanas, DepthType.Cv16U);
                //mascZonasPlanas *= ushort.MaxValue / byte.MaxValue;
                //CvInvoke.BitwiseAnd(cap, mascZonasPlanas, cap);
                //mascZonasPlanas.Dispose();

                // Eliminar el equilibrado de la captura principal 'cap'

                if (Equil != null)
                {
                    // Si quieres añadir margen alrededor del equilibrado, puedes hacer un Inflate
                    // int margen = 0; // por ejemplo 2 o 5 px si quieres
                    foreach (var r in Equil)
                    {
                        //var rInfl = r;
                        //rInfl.Inflate(margen, 0);
                        CvInvoke.Rectangle(cap, r, new MCvScalar(0), -1);
                    }
                }
                if (GuardarImagenes) cap.Save(aux.pathResultadosDebug + "\\cap0SinBordes.tif");

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos = new Mat();
                CalculaMatrizPosiciones(cap, 1).CopyTo(pos);

                // La guardamos
                //Mat pos2Clone = pos.Clone();
                //new Thread(() => GuardarMatPos(pos2Clone, DirectorioGuardado, ID, 0)).Start();

                Mat posEquil = new Mat();
                if (!capEquil.IsEmpty)
                    CalculaMatrizPosiciones(capEquil, 1).CopyTo(posEquil);
                capEquil.Dispose();
                //if (!pos.IsEmpty && cap != null) cap.Dispose();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos las ImgROI a partir de los datos de ajuste

                // El ImgROI de la parte alta de la pared del gorro
                poros0_ROIs_Temp[1].Height = pos.Height;
                Rectangle ROIbanda1 = poros0_ROIs_Temp[1];

                // El ImgROI de la parte baja de la pared del gorro
                poros0_ROIs_Temp[2].Height = pos.Height;
                Rectangle ROIbanda2 = poros0_ROIs_Temp[2];

                // Cambiamos los ROI a los cantos fuera del equilibrado
                //ROIbanda1 = new Rectangle(poros0_ROIs[1].X, 0, poros0_ROIs[3].X- poros0_ROIs[1].X, pos.Height);
                //ROIbanda2 = new Rectangle(poros0_ROIs[4].X+ poros0_ROIs[4].Width, 0, poros0_ROIs[2].X+ poros0_ROIs[2].Width - poros0_ROIs[4].X - poros0_ROIs[4].Width, pos.Height);


                Rectangle ROIEquilBanda1 = new Rectangle();
                Rectangle ROIEquilBanda2 = new Rectangle();
                if (!posEquil.IsEmpty)
                {
                    ROIEquilBanda1 = new Rectangle(X, 0, ROIbanda1.Right - X, Height);
                    ROIEquilBanda2 = new Rectangle(ROIbanda2.X, 0, Right - ROIbanda2.X, Height);
                }

                // Sacamos las ImgROI's de las matrices de posiciones
                Mat posbanda1 = new Mat(pos, ROIbanda1);
                Mat posbanda2 = new Mat(pos, ROIbanda2);
                int pos_Rows = pos.Rows;
                pos.Dispose();
                Mat posEquilbanda1 = new Mat();
                Mat posEquilbanda2 = new Mat();
                //if (!posEquil.IsEmpty)
                //{
                //    posEquilbanda1 = new Mat(posEquil, ROIEquilBanda1);
                //    posEquilbanda2 = new Mat(posEquil, ROIEquilBanda2);
                //}

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                //----------------------------------PRUEBA POROS------------------------------------------------------
                Mat resultado = new Mat();
                if (GuardarImagenes)
                {
                    // Dibujamos los rectangulos de ImgROI en la captura y guardamos esa captura.
                    // Crear máscara negra (canal único, 8 bits)
                    Mat mask = new Mat(cap.Size, DepthType.Cv8U, 1);
                    mask.SetTo(new MCvScalar(0)); // fondo negro

                    // Rellenar de blanco los dos rectángulos en la máscara
                    CvInvoke.Rectangle(mask, ROIbanda1, new MCvScalar(255), -1);
                    CvInvoke.Rectangle(mask, ROIbanda2, new MCvScalar(255), -1);

                    // Aplicar la máscara
                    
                    CvInvoke.BitwiseAnd(cap, cap, resultado, mask);

                    resultado.Save(aux.pathResultadosDebug + "\\ROIs_Cap2.tif");
                }

                Mat maskFinal = Mat.Zeros(cap.Rows, cap.Cols, DepthType.Cv8U, 1);
                // Máscara para la banda inferior del canto
                //Mat maskFranjaInf = ConstruirMaskFranjaCanto(
                //    cap,
                //    ROIbanda1,
                //    A,
                //    phi,
                //    omega,
                //    offsetsX,
                //    idxC1: 0,   // curva 0
                //    idxC2: 1);  // curva 1
                Mat maskFranjaInf = ConstruirMaskFranjaCantoPoli(
                    cap,
                    ROIbanda1,
                    coefsPorArista,
                    idxC1: 0,
                    idxC2: 1);

                maskFranjaInf.CopyTo(new Mat(maskFinal, ROIbanda1));

                // Máscara para la banda superior del canto
                //Mat maskFranjaSup = ConstruirMaskFranjaCanto(
                //    cap,
                //    ROIbanda2,
                //    A,
                //    phi,
                //    omega,
                //    offsetsX,
                //    idxC1: 2,   // curva 2
                //    idxC2: 3);  // curva 3
                

                Mat maskFranjaSup = ConstruirMaskFranjaCantoPoli(
                    cap,
                    ROIbanda2,
                    coefsPorArista,
                    idxC1: 2,
                    idxC2: 3);


                if (GuardarImagenes)
                {
                    maskFranjaSup.CopyTo(new Mat(maskFinal, ROIbanda2));
                    resultado = new Mat();
                    CvInvoke.BitwiseAnd(cap, cap, resultado, maskFinal);

                    resultado.Save(aux.pathResultadosDebug + "\\Mascara alabeo.tif");
                }
                cap.Dispose(); resultado.Dispose();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Variables para recoger datos de poros.
                // primer indice: ImgROI, segundo indice: Nºporo.
                analisisDefectos[][] defectos_temp = new analisisDefectos[2][];

                Thread[] ThROIs = new Thread[2];

                ThROIs[0] = new Thread(() => defectos_temp[0] = BuscaPoros(posbanda1, ROIbanda1, 0, true, 0, cap0banda1_param, GuardarImagenes ? "Zona 11":"",Equil, maskFranjaInf));
                ThROIs[1] = new Thread(() => defectos_temp[1] = BuscaPoros(posbanda2, ROIbanda2, 0, true, 0, cap0banda2_param, GuardarImagenes ? "Zona 12":"",Equil, maskFranjaSup));

                posEquil.Dispose();

                defectos_temp[0] = new analisisDefectos[0];
                defectos_temp[1] = new analisisDefectos[0];
                

                GC.Collect();
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Start(); }
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Join(); }
                posbanda1.Dispose();
                posbanda2.Dispose();
                posEquilbanda1.Dispose();
                posEquilbanda2.Dispose();
                defectos = defectos_temp;
                defectos_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Eliminamos los defectos de exceso de material con un exceso mayor al umbral

                for (int j = 0; j < defectos[0].Length; j++)
                {
                    if (defectos[0][j].prof < 0 && (Math.Abs(defectos[0][j].prof) < cap0banda1_param.bandaInferior_superf) ||
                        defectos[0][j].diampx > cap0banda1_param.DiamPxMax)
                    {
                        List<analisisDefectos> temp = new List<analisisDefectos>();
                        temp = defectos[0].ToList();
                        temp.RemoveAt(j);
                        defectos[0] = temp.ToArray();
                    }
                }

                for (int j = 0; j < defectos[1].Length; j++)
                {
                    if (defectos[1][j].prof < 0 && (Math.Abs(defectos[1][j].prof) < cap0banda2_param.bandaInferior_superf) ||
                        defectos[1][j].diampx > cap0banda2_param.DiamPxMax)
                    {
                        List<analisisDefectos> temp = new List<analisisDefectos>();
                        temp = defectos[1].ToList();
                        temp.RemoveAt(j);
                        defectos[1] = temp.ToArray();
                    }
                }
                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[2];

                resultados[0] = AnalizaPoros_Cart(ref defectos[0], cap0canto_crit);
                resultados[1] = AnalizaPoros_Cart(ref defectos[1], cap1canto_crit);

            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción analizando poros captura 0: " + e.Message);
            }

        }

        /// <summary>
        /// Construye una máscara 8U 1 canal (0/255) con la franja comprendida
        /// entre dos curvas senoidales:
        ///   x_i(y) = offsetsX[idx] + A * sin(omega * yNorm + phi)
        /// donde:
        ///   - yNorm = yGlobal / (Hfull-1)  en [0,1]
        ///   - A, phi, omega son comunes a las 4 aristas
        ///   - offsetsX[idxC1] y offsetsX[idxC2] delimitan la banda
        /// La máscara se recorta al ROI (Rectangle en coords globales).
        /// </summary>
        public static Mat ConstruirMaskFranjaCanto(
            Mat src,
            Rectangle roi,
            double[] A,
            double[] phi,
            double omega,
            double[] offsetsX,
            int idxC1,
            int idxC2)
        {
            int Hroi = roi.Height;
            int Wroi = roi.Width;

            Mat mask = Mat.Zeros(Hroi, Wroi, DepthType.Cv8U, 1);
            int Hfull = src.Rows;
            if (Hfull <= 1) return mask;

            for (int yLocal = 0; yLocal < Hroi; yLocal++)
            {
                int yGlobal = roi.Y + yLocal;
                if (yGlobal < 0 || yGlobal >= Hfull)
                    continue;

                double yNorm = yGlobal / (Hfull - 1.0);

                double x1g = offsetsX[idxC1] + A[idxC1] * Math.Sin(omega * yNorm + phi[idxC1]);
                double x2g = offsetsX[idxC2] + A[idxC2] * Math.Sin(omega * yNorm + phi[idxC2]);

                double xMinGd = Math.Min(x1g, x2g);
                double xMaxGd = Math.Max(x1g, x2g);

                int xMinG = (int)Math.Floor(xMinGd);
                int xMaxG = (int)Math.Ceiling(xMaxGd);

                int xMinLocal = xMinG - roi.X;
                int xMaxLocal = xMaxG - roi.X;

                if (xMaxLocal < 0 || xMinLocal >= Wroi) continue;

                xMinLocal = Math.Max(0, xMinLocal);
                xMaxLocal = Math.Min(Wroi - 1, xMaxLocal);
                if (xMaxLocal < xMinLocal) continue;

                Rectangle filaRect = new Rectangle(xMinLocal, yLocal, xMaxLocal - xMinLocal + 1, 1);
                CvInvoke.Rectangle(mask, filaRect, new MCvScalar(255), -1);
            }

            return mask;
        }

        public static Mat ConstruirMaskFranjaCantoPoli(
            Mat src,
            Rectangle roi,
            double[][] coefsPorArista,   // coefs[edgeIdx][k]
            int idxC1,
            int idxC2)
        {
            int Hroi = roi.Height;
            int Wroi = roi.Width;
            Mat mask = Mat.Zeros(Hroi, Wroi, DepthType.Cv8U, 1);

            int Hfull = src.Rows;
            if (Hfull <= 1) return mask;

            double yCentro = (Hfull - 1) / 2.0;
            double escala = yCentro;

            var c1 = coefsPorArista[idxC1];
            var c2 = coefsPorArista[idxC2];
            if (c1 == null || c2 == null) return mask;

            for (int yLocal = 0; yLocal < Hroi; yLocal++)
            {
                int yGlobal = roi.Y + yLocal;
                if (yGlobal < 0 || yGlobal >= Hfull)
                    continue;

                double t = (yGlobal - yCentro) / escala;

                double x1g = Cantos.EvalPoly(c1, t);
                double x2g = Cantos.EvalPoly(c2, t);

                double xMinGd = Math.Min(x1g, x2g);
                double xMaxGd = Math.Max(x1g, x2g);

                int xMinG = (int)Math.Floor(xMinGd);
                int xMaxG = (int)Math.Ceiling(xMaxGd);

                int xMinLocal = xMinG - roi.X;
                int xMaxLocal = xMaxG - roi.X;

                if (xMaxLocal < 0 || xMinLocal >= Wroi) continue;

                xMinLocal = Math.Max(0, xMinLocal);
                xMaxLocal = Math.Min(Wroi - 1, xMaxLocal);
                if (xMaxLocal < xMinLocal) continue;

                Rectangle filaRect = new Rectangle(xMinLocal, yLocal, xMaxLocal - xMinLocal + 1, 1);
                CvInvoke.Rectangle(mask, filaRect, new MCvScalar(255), -1);
            }

            return mask;
        }
        

        /// <summary>
        /// Función que segmenta la captura 1 y manda los ROIs a analizar en búsqueda de faltas de material.
        /// </summary>
        private static void PorosCaptura1(Mat cap, ref resultadoPoros[] resultados, ref analisisDefectos[][] defDetect)
        {
            bool GuardarImagenes = FormMenuPrincipal._pruebas;
            try
            {
                //string titulo;

                //titulo = "CAPTURA";
                //MostrarImagenReducida(cap3, -1, factorAncho, factorAlto, titulo);

                //Mat cap1color = cap1.Clone();

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos = new Mat();
                CalculaMatrizPosiciones(cap, 1).CopyTo(pos);
                int cap_Cols = cap.Cols;
                int cap_Rows = cap.Rows;
                if (!pos.IsEmpty) cap.Dispose();
                // La guardamos
                //Mat pos1Clone = pos1.Clone();
                //new Thread(() => GuardarMatPos(pos1Clone, DirectorioGuardado, ID, 1)).Start();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos las ImgROI a partir de los datos de ajuste

                // El ImgROI de la pared exterior del gorro (sin zona de reflejos). Total es x = 430, ancho = 122
                poros1_ROIs[1].Height = pos.Rows;

                // El ImgROI del chaflan del gorro
                poros1_ROIs[2].Height = pos.Rows;

                // Sacamos las ImgROI's de las matrices de posiciones en diferentes tareas
                Mat pos1ROIpared = new Mat(pos, poros1_ROIs[1]);
                Mat pos1ROIchaf = new Mat(pos, poros1_ROIs[2]);
                if (!pos.IsEmpty && cap != null) cap.Dispose();
                pos.Dispose();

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
                analisisDefectos[][] defDetect_temp = new analisisDefectos[2][];

                Thread[] ThROIs = new Thread[2];

                ThROIs[0] = new Thread(() => defDetect_temp[0] = BuscaPoros(pos1ROIpared, poros1_ROIs[1], 1, false, 0, cap1pared_param, GuardarImagenes ? "Zona21" : ""));
                ThROIs[1] = new Thread(() => defDetect_temp[1] = BuscaPoros(pos1ROIchaf,  poros1_ROIs[2], 1, false, 0, cap1chaf_param,  GuardarImagenes ? "Zona22" : ""));

                defDetect_temp[0] = new analisisDefectos[0];
                defDetect_temp[1] = new analisisDefectos[0];

                GC.Collect();
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Start(); }
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Join(); }
                pos1ROIpared.Dispose();
                pos1ROIchaf.Dispose();
                defDetect = defDetect_temp;
                defDetect_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[2];

                resultados[0] = AnalizaPoros_Polar(ref defDetect[0], cap1pared_crit);
                resultados[1] = AnalizaPoros_Polar(ref defDetect[1], cap1chaf_crit);
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción analizando poros captura 1: " + e.Message);
            }
        }

        // <summary>
        /// Función que segmenta la captura 2 de la pista de frenado y manda los ROIs a analizar en búsqueda de faltas de material.
        /// </summary>
        private static void PorosCaptura2(Mat cap, ref resultadoPoros[] resultados, ref analisisDefectos[][] defectos)
        {
            bool GuardarImagenes = FormMenuPrincipal._pruebas;
            try
            {

                //string titulo;


                //titulo = "CAPTURA";
                //MostrarImagenReducida(cap3, -1, factorAncho, factorAlto, titulo);


                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Eliminamos la zona del canto exterior para que no interfiera con 
                // el suavizado
                //Rectangle ROIchafExt = new Rectangle(100, 0, 125, cap.Rows);
                //CvInvoke.Rectangle(cap, ROIchafExt, new MCvScalar(0), -1);

                //Mat cap3color = cap3.Clone();

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos = new Mat();
                CalculaMatrizPosiciones(cap, 3).CopyTo(pos);
                if (!pos.IsEmpty) cap.Dispose();
                // La guardamos
                //Mat pos3Clone = pos3.Clone();
                //new Thread(() => GuardarMatPos(pos3Clone, DirectorioGuardado, ID, 3)).Start();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos las ImgROI a partir de los datos de ajuste

                // El ImgROI de la pista de rodadura y el canto interior
                poros2_ROIs[1].Height = pos.Rows;
                Rectangle ROI1 = poros2_ROIs[1];
                poros2_ROIs[2].Height = pos.Rows;
                Rectangle ROI2 = poros2_ROIs[2];

                // Sacamos las ImgROI's de las matrices de posiciones en diferentes tareas
                Mat posROI1 = new Mat(pos, ROI1);
                Mat posROI2 = new Mat(pos, ROI2);

                if (!pos.IsEmpty && cap != null) cap.Dispose();
                pos.Dispose();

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
                analisisDefectos[][] defectos_temp = new analisisDefectos[2][];

                defectos_temp[0] = new analisisDefectos[0];

                Thread[] ThROIs = new Thread[2];

                ThROIs[0] = new Thread(() =>
                {
                    var swRoi = Stopwatch.StartNew();
                    defectos_temp[0] = BuscaPoros(posROI1, ROI1, 2, false, 0, cap2fren1_param, GuardarImagenes ? "Zona 31" : "", null, null, "Zona31");
                    swRoi.Stop();
                    GuardarTiempoProcesamiento(_logProcesoEstacion, _logProcesoId, _logProcesoCaptura, swRoi.ElapsedMilliseconds, "Zona31");
                });
                ThROIs[1] = new Thread(() =>
                {
                    var swRoi = Stopwatch.StartNew();
                    defectos_temp[1] = BuscaPoros(posROI2, ROI2, 2, false, 0, cap2anillo_param, GuardarImagenes ? "Zona 32" : "");
                    swRoi.Stop();
                    GuardarTiempoProcesamiento(_logProcesoEstacion, _logProcesoId, _logProcesoCaptura, swRoi.ElapsedMilliseconds, "Zona32");
                });

                GC.Collect();

                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Start(); }
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Join(); }
                posROI1.Dispose();
                defectos = defectos_temp;
                defectos_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[2];

                resultados[0] = AnalizaPoros_Polar(ref defectos[0], cap2fren_crit);
                resultados[1] = AnalizaPoros_Polar(ref defectos[1], cap2anillo_crit);

            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción analizando poros captura 2: " + e.Message);
            }
        }

        // <summary>
        /// Función que segmenta la captura 3 de la superficie de taladros y manda los ROIs a analizar en búsqueda de faltas de material.
        /// </summary>
        private static void PorosCaptura3(Mat cap, AnalisisTaladros.AnalysisResult tal, 
            ref resultadoPoros[] resultados, ref analisisDefectos[][] defDetect)
        {
            bool GuardarImagenes = FormMenuPrincipal._pruebas;
            try
            {
                int margenAncho = 0;
                int margenAlto  = 0;
                //string titulo;

                //titulo = "CAPTURA";
                //MostrarImagenReducida(cap, -1, factorAncho, factorAlto, "Captura entrada");

                //Mat cap1color = cap.Clone();

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos = new Mat();
                CalculaMatrizPosiciones(cap, 1).CopyTo(pos);
                int cap_Cols = cap.Cols;
                int cap_Rows = cap.Rows;
                //if (!pos.IsEmpty) cap.Dispose();
                // La guardamos
                //Mat pos1Clone = pos1.Clone();
                //new Thread(() => GuardarMatPos(pos1Clone, DirectorioGuardado, ID, 1)).Start();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos las ImgROI a partir de los datos de ajuste
                // El ImgROI de la costura entre gorro y pared
                poros3_ROIs[1].Height = pos.Rows;

                //// El ImgROI de la parte alta del gorro (tornillos)
                //poros3_ROIs[2].Height = pos.Rows;
                // Creamos la mascara para los agujeros
                OpenCvSharp.Mat mascAguj_temp = OpenCvSharp.Mat.Zeros(new OpenCvSharp.Size(pos.Cols, pos.Rows), OpenCvSharp.MatType.CV_8U);
                for (int i = 0; i < tal.DetectedCount; i++)
                {
                    //OpenCvSharp.Cv2.Ellipse(mascAguj_temp,
                    //new OpenCvSharp.Point((int)tal.posX[i], (int)tal.posY[i]),
                    //    new OpenCvSharp.Size((int)tal.ancho[i] / 2 + poros3_margenMascTal_ancho,
                    //    (int)tal.alto[i] / 2 + poros3_margenMascTal_alto),
                    //    0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    margenAncho = !tal.Holes[i].Countersunk ? poros3_margenMascTal_ancho : poros3_margenMascAv_ancho;
                    margenAlto  = !tal.Holes[i].Countersunk ? poros3_margenMascTal_alto  : poros3_margenMascAv_alto;

                    OpenCvSharp.Cv2.Ellipse(mascAguj_temp,
                    new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow),
                        new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + margenAncho,
                        (int)tal.LargestEllipseMinorPx / 2 + margenAlto),
                        0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    // Si el agujero está en un borde, lo dibujamos también en el borde opuesto
                    if ((tal.Holes[i].CentroidRow - tal.LargestEllipseMinorPx / 2- margenAlto) < 0)
                    {
                        OpenCvSharp.Cv2.Ellipse(mascAguj_temp,
                            new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow + pos.Rows),
                            new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + margenAncho,
                            (int)tal.LargestEllipseMinorPx / 2 + margenAlto),
                            0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);

                    }
                    else if ((tal.Holes[i].CentroidRow + tal.LargestEllipseMinorPx / 2+margenAlto) > pos.Rows)
                    {
                        OpenCvSharp.Cv2.Ellipse(mascAguj_temp,
                            new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow - pos.Rows),
                            new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + margenAncho,
                            (int)tal.LargestEllipseMinorPx / 2 + margenAlto),
                            0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    }
                }
                Mat mascAguj = new Mat(pos.Rows, pos.Cols, DepthType.Cv8U, 1);
                CvInvoke.Imdecode(mascAguj_temp.ToBytes(), ImreadModes.AnyColor, mascAguj);
                mascAguj_temp.Dispose();
                CvInvoke.BitwiseNot(mascAguj, mascAguj);

                //-----------------------------------------------------------------------------------------------//
                // Mostrar máscara de taladros

                //Mat mascAguj_16U = mascAguj.Clone();
                //mascAguj_16U.ConvertTo(mascAguj_16U, DepthType.Cv16U);
                //mascAguj_16U /= byte.MaxValue;
                //mascAguj_16U *= ushort.MaxValue;

                //Mat cap1_conAguj = new Mat();
                //CvInvoke.BitwiseAnd(cap, mascAguj_16U, cap1_conAguj);
                //cap1_conAguj = new Mat(cap1_conAguj, poros3_ROIs[1]);
                //cap1_conAguj.Save(aux.pathResultadosDebug + "\\Cap1conAguj.tif");
                //CvInvoke.BitwiseNot(mascAguj_16U, mascAguj_16U);

                ////MostrarImagenReducida(mascAguj_16U, -1, factorAncho, factorAlto, "mascAguj");
                //mascAguj_16U.Save(aux.pathResultadosDebug + "\\Mascarataladros.tif");
                //CvInvoke.WaitKey();

                //Mat cap1_sinAguj = new Mat();
                //CvInvoke.BitwiseAnd(cap, mascAguj_16U, cap1_sinAguj);

                ////MostrarImagenReducida(cap1_sinAguj, -1, factorAncho, factorAlto, "mascAguj");
                //cap1_sinAguj.Save(aux.pathResultadosDebug + "\\Cap1sinAguj.tif");
                //CvInvoke.WaitKey();
                //CvInvoke.DestroyAllWindows();

                //----------------------------------------------------------------------------------------------//

                // Sacamos las ImgROI's de las matrices de posiciones en diferentes tareas
                Mat posROI1 = SacaROI(pos, mascAguj, poros3_ROIs[1]);
                if (!pos.IsEmpty && cap != null) cap.Dispose();
                pos.Dispose();
                mascAguj.Dispose();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Filtramos reflejos de pared del gorro


                //// Inicializamos el visualizador 3D
                //string id = "Nube puntos";
                //Viz3d viz = new Viz3d(id);
                //viz.SetBackgroundMeshLab();
                //viz.ShowWidget(id + "_cs", new WCoordinateSystem(10.0));
                //Rgb color = new Rgb(System.Drawing.Color.White);
                ////          para mostrar:
                //viz.ShowWidget(id, new WCloud(posROIgorro2, color.MCvScalar));
                //viz.Spin();
                //------------------------------------------------------------------------------------------------------//

                //posROIgorro2 = filtraReflejos_relativo(posROIgorro2, poros3_distUmbralFiltReflejos_ROIgorro2);

                //------------------------------------------------------------------------------------------------------//
                //viz.ShowWidget(id, new WCloud(posROIgorro2, color.MCvScalar));
                //viz.Spin();

                //viz.Dispose();


                //// Dibujamos los rectangulos de ImgROI en la captura y guardamos esa captura.
                //CvInvoke.Rectangle(cap1color, poros3_ROIs[1], new MCvScalar(ushort.MaxValue), 1);
                //CvInvoke.Rectangle(cap1color, poros3_ROIs[2], new MCvScalar(ushort.MaxValue), 1);
                //posROIgorro2.Save(aux.pathResultadosDebug + "\\ROIs_Cap1.tif");


                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Variables para recoger datos de poros.
                // primer indice: ImgROI, segundo indice: Nºporo.
                analisisDefectos[][] defDetect_temp = new analisisDefectos[2][];

                Thread[] ThROIs = new Thread[1];
                ThROIs[0] = new Thread(() => defDetect_temp[0] = BuscaPoros(posROI1, poros3_ROIs[1], 3, false, 0, cap31_param, GuardarImagenes ? "Zona 41":""));
                

                defDetect_temp[0] = new analisisDefectos[0];
                defDetect_temp[1] = new analisisDefectos[0];

                GC.Collect();
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Start(); }
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Join(); }
                posROI1.Dispose();
                defDetect = defDetect_temp;
                defDetect_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Los defTemp del gorro los separamos en función de si 
                // están en la banda al rededor del agujero o no.
                // Se separan pq son zonas de inspección diferentes

                int px_X = (int)(poros3_ancho_banda_ROItal / mmPx_X);
                int px_Y = (int)(poros3_ancho_banda_ROItal /
                    dstPtos2D_Polar(new PointF((float)radioCentTornillos, 0),
                    new PointF((float)radioCentTornillos, (float)(2 * Math.PI / cap_Rows))));

                // Creamos una imagen con el area que ocuparian los agujeros
                // más el ancho de la banda de búsqueda
                
                OpenCvSharp.Mat ROIcirc_temp = OpenCvSharp.Mat.Zeros(new OpenCvSharp.Size(cap_Cols, cap_Rows), OpenCvSharp.MatType.CV_8U);
                for (int i = 0; i < tal.DetectedCount; i++)
                {
                    margenAncho = !tal.Holes[i].Countersunk ? poros3_margenMascTal_ancho : poros3_margenMascAv_ancho;
                    margenAlto =  !tal.Holes[i].Countersunk ? poros3_margenMascTal_alto  : poros3_margenMascAv_alto;

                    OpenCvSharp.Cv2.Ellipse(ROIcirc_temp,
                        new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow),
                        new OpenCvSharp.Size((int)(tal.Holes[i].EllipseMajorPx / 2) + margenAncho, (int)(tal.Holes[i].EllipseMinorPx / 2) + margenAlto),
                        0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    if ((tal.Holes[i].CentroidRow - tal.LargestEllipseMinorPx / 2 - margenAlto) < 0)
                    {
                        OpenCvSharp.Cv2.Ellipse(ROIcirc_temp,
                            new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow + cap_Rows),
                            new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + margenAncho,
                            (int)tal.LargestEllipseMinorPx / 2 + margenAlto),
                            0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);

                    }
                    else if ((tal.Holes[i].CentroidRow + tal.LargestEllipseMinorPx / 2+margenAlto) > cap_Rows)
                    {
                        OpenCvSharp.Cv2.Ellipse(ROIcirc_temp,
                            new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow - cap_Rows),
                            new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + margenAncho,
                            (int)tal.LargestEllipseMinorPx / 2 + margenAlto),
                            0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    }
                }
                Mat ROIcirc = new Mat(cap_Rows, cap_Cols, DepthType.Cv8U, 1);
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
                    for (int j = 0; j < defDetect[0].Length; j++)
                    {
                        PointF centDef = new PointF(defDetect[0][j].posXpx, defDetect[0][j].posYpx);
                        if (CvInvoke.PointPolygonTest(cont[i], centDef, false) > 0)
                            idx_DefDetectCirc = idx_DefDetectCirc.Append(j).ToArray();
                    }
                }
                cont.Dispose();

                // Los poros detectados los pasamos a ImgROI de circulos
                List<analisisDefectos> defDetect3_temp = defDetect[0].ToList();
                for (int i = idx_DefDetectCirc.Length - 1; i >= 0; i--)
                {
                    defDetect[1] = defDetect[1].Append(defDetect[0][idx_DefDetectCirc[i]]).ToArray();
                    defDetect3_temp.RemoveAt(idx_DefDetectCirc[i]);
                }
                defDetect[0] = defDetect3_temp.ToArray();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[2];

                resultados[0] = AnalizaPoros_Polar(ref defDetect[0], cap31_crit);
                resultados[1] = AnalizaPoros_Polar(ref defDetect[1], cap3circ_crit);

            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción analizando poros captura 3: " + e.Message);
            }
        }

        /// <summary>
        /// Función que segmenta la captura 4 y manda los ROIs a analizar en búsqueda de faltas de material.
        /// </summary>
        private static void PorosCaptura4(Mat cap, AnalisisTaladros.AnalysisResult tal,
            ref resultadoPoros[] resultados, ref analisisDefectos[][] defectos)
        {
            try
            {

                // En esta captura se analizan las zonas 6.1, 6.2, 6.4 y 6.5. 
                //string titulo;


                //titulo = "CAPTURA";
                //MostrarImagenReducida(cap4, -1, factorAncho, factorAlto, titulo);

                //Mat cap4color = cap4.Clone();

                // Busqueda de ROIs automáticamente

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos = new Mat();
                Mat dist = new Mat();
                CalculaMatrizPosiciones(cap, 4).CopyTo(pos);
                CvInvoke.ExtractChannel(pos, dist, 2);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos las ImgROI a partir de los datos de ajuste

                // El ImgROI de la parte alta de la pared del gorro
                poros4_ROIs[1].Height = pos.Rows;
                Rectangle ROI1 = poros4_ROIs[1];

                // El ImgROI de la parte baja de la pared del gorro
                poros4_ROIs[2].Height = pos.Rows;
                Rectangle ROI2 = poros4_ROIs[2];

                // Creamos la mascara para los agujeros
                OpenCvSharp.Mat mascAguj_temp = OpenCvSharp.Mat.Zeros(new OpenCvSharp.Size(pos.Cols, pos.Rows), OpenCvSharp.MatType.CV_8U);
                for (int i = 0; i < tal.DetectedCount; i++)
                {
                    OpenCvSharp.Cv2.Ellipse(mascAguj_temp,
                        new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow),
                        new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + poros4_margenMascTal_ancho,
                        (int)tal.LargestEllipseMinorPx / 2 + poros4_margenMascTal_alto),
                        0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    // Si el agujero está en un borde, lo dibujamos también en el borde opuesto
                    if ((tal.Holes[i].CentroidRow - tal.LargestEllipseMinorPx / 2) < 0)
                    {
                        OpenCvSharp.Cv2.Ellipse(mascAguj_temp,
                            new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow + pos.Rows),
                            new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + poros4_margenMascTal_ancho,
                            (int)tal.LargestEllipseMinorPx / 2 + poros4_margenMascTal_alto),
                            0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);

                    }
                    else if ((tal.Holes[i].CentroidRow + tal.LargestEllipseMinorPx / 2) > pos.Rows)
                    {
                        OpenCvSharp.Cv2.Ellipse(mascAguj_temp,
                            new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow - pos.Rows),
                            new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + poros4_margenMascTal_ancho,
                            (int)tal.LargestEllipseMinorPx / 2 + poros4_margenMascTal_alto),
                            0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    }
                }
                Mat mascAguj = new Mat(pos.Rows, pos.Cols, DepthType.Cv8U, 1);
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

                if (!pos.IsEmpty && cap != null) cap.Dispose();

                // Sacamos las ImgROI's de las matrices de posiciones en diferentes tareas
                Mat posROI1 = new Mat(pos.Clone(), ROI1);
                Mat posROI2 = SacaROI(pos.Clone(), mascAguj, ROI2);

                mascAguj.Dispose();
                int pos_Rows = pos.Rows;
                int pos_Cols = pos.Cols;
                pos.Dispose();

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

                //posROIprd2 = filtraReflejos_absoluto(posROIprd2, poros4_distUmbralInfFiltReflejos_ROIpared2,
                //    poros4_distUmbralInfFiltReflejos_ROIpared2);

                //posROIcost = filtraReflejos_absoluto(posROIcost, poros4_distUmbralInfFiltReflejos_ROIcost, 
                //    poros4_distUmbralSupFiltReflejos_ROIcost);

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
                analisisDefectos[][] defectos_temp = new analisisDefectos[3][];

                Thread[] ThROIs = new Thread[2];

                ThROIs[0] = new Thread(() => defectos_temp[0] = BuscaPoros(posROI1, ROI1, 4, false, 0, cap41_param));
                //ThROIs[1] = new Thread(() => defectos_temp[1] = BuscaPoros(posROI2, ROI2, 4, false, 0, cap42_param));
               
                defectos_temp[0] = new analisisDefectos[0];
                defectos_temp[1] = new analisisDefectos[0];
                defectos_temp[2] = new analisisDefectos[0];


                GC.Collect();
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Start(); }
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Join(); }
                posROI1.Dispose();
                posROI2.Dispose();
                defectos = defectos_temp;
                defectos_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Los defTemp del gorro los separamos en función de si 
                // están en la banda al rededor del agujero o no.
                // Se separan pq son zonas de inspección diferentes

                int px_X = (int)(poros4_ancho_banda_ROItal / mmPx_X);
                int px_Y = (int)(poros4_ancho_banda_ROItal /
                    dstPtos2D_Polar(new PointF((float)radioCentTornillos, 0),
                    new PointF((float)radioCentTornillos, (float)(2 * Math.PI / pos_Rows))));

                // Creamos una imagen con el area que ocuparian los agujeros
                // más el ancho de la banda de búsqueda
                OpenCvSharp.Mat ROIcirc_temp = OpenCvSharp.Mat.Zeros(new OpenCvSharp.Size(pos_Cols, pos_Rows), OpenCvSharp.MatType.CV_8U);
                for (int i = 0; i < tal.DetectedCount; i++)
                {
                    OpenCvSharp.Cv2.Ellipse(ROIcirc_temp,
                        new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow),
                        new OpenCvSharp.Size((int)(tal.LargestEllipseMajorPx / 2) + px_X, (int)(tal.LargestEllipseMinorPx / 2) + px_Y),
                        0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    if ((tal.Holes[i].CentroidRow - tal.LargestEllipseMinorPx / 2) < 0)
                    {
                        OpenCvSharp.Cv2.Ellipse(ROIcirc_temp,
                            new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow + pos.Rows),
                            new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + poros6_margenMascTal_ancho,
                            (int)tal.LargestEllipseMinorPx / 2 + poros6_margenMascTal_alto),
                            0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);

                    }
                    else if ((tal.Holes[i].CentroidRow + tal.LargestEllipseMinorPx / 2) > pos.Rows)
                    {
                        OpenCvSharp.Cv2.Ellipse(ROIcirc_temp,
                            new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow - pos.Rows),
                            new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + poros6_margenMascTal_ancho,
                            (int)tal.LargestEllipseMinorPx / 2 + poros6_margenMascTal_alto),
                            0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    }
                }
                Mat ROIcirc = new Mat(pos_Rows, pos_Cols, DepthType.Cv8U, 1);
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
                    for (int j = 0; j < defectos[1].Length; j++)
                    {
                        PointF centDef = new PointF(defectos[1][j].posXpx, defectos[1][j].posYpx);
                        if (CvInvoke.PointPolygonTest(cont[i], centDef, false) > 0)
                            idx_DefDetectCirc = idx_DefDetectCirc.Append(j).ToArray();
                    }
                }
                cont.Dispose();

                // Los poros detectados los pasamos a ImgROI de circulos
                List<analisisDefectos> defDetect3_temp = defectos[3].ToList();
                for (int i = idx_DefDetectCirc.Length - 1; i >= 0; i--)
                {
                    defectos[2] = defectos[2].Append(defectos[2][idx_DefDetectCirc[i]]).ToArray();
                    defDetect3_temp.RemoveAt(idx_DefDetectCirc[i]);
                }
                defectos[2] = defDetect3_temp.ToArray();
                defDetect3_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[3];

                resultados[0] = AnalizaPoros_Polar(ref defectos[0], cap41_crit);
                resultados[1] = AnalizaPoros_Polar(ref defectos[1], cap41_crit);
                resultados[2] = AnalizaPoros_Polar(ref defectos[5], cap4circ_crit);


            }
            catch (Exception ex)
            {
                aux.AnadirAlarma("Excepción analizando poros cap4: " + ex.Message);
            }
        }



        /// <summary>
        /// Función que segmenta la captura 5 y manda los ROIs a analizar en búsqueda de faltas de material.
        /// </summary>
        private static void PorosCaptura5(Mat cap, ref resultadoPoros[] resultados, ref analisisDefectos[][] defectos)
        {
            bool GuardarImagenes = FormMenuPrincipal._pruebas;
            try
            {
                // En esta captura se analizan las zonas 6.7 y 6.4. La 6.4 serían dos
                // por haber un cambio de peniendiente.
                //string titulo;

                //titulo = "CAPTURA";
                //MostrarImagenReducida(cap5, -1, 1, 1, titulo);

                // Busqueda de ROIs automáticamente


                //Mat cap5color = cap5.Clone();

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos = new Mat();
                CalculaMatrizPosiciones(cap, 5).CopyTo(pos);

                // La guardamos
                //Mat pos5Clone = pos5.Clone();
                //new Thread(() => GuardarMatPos(pos5Clone, DirectorioGuardado, ID, 5)).Start();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Con los datos de los componentes, se definen las ImgROI

                // El ImgROI exterior es el primer componente detectado
                poros5_ROIs[1].Height = pos.Rows;
                Rectangle ROIext = poros5_ROIs[1];

                // El ImgROI del medio empieza en el fin del cuarto componente
                // y termina en el inicio del tercer componente
                poros5_ROIs[2].Height = pos.Rows;
                Rectangle ROImed = poros5_ROIs[2];

                // El ImgROI de zona inclinada es el tercer componente
                //poros5_ROIs[3].Height = pos.Rows;
                //Rectangle ROIincl = poros5_ROIs[3];

                // Sacamos las ImgROI's de las matrices de posiciones
                Mat pos5ROIext = new Mat(pos, ROIext);
                Mat pos5ROImed = new Mat(pos, ROImed);
                //Mat pos5ROIincl = new Mat(pos, ROIincl);
                if (!pos.IsEmpty && cap != null) cap.Dispose();
                pos.Dispose();

                //titulo = "pos5ROIext";
                //MostrarImagenReducida(pos5ROIext, -1, factorAncho, factorAlto, titulo);
                //titulo = "pos5ROImed";
                //MostrarImagenReducida(pos5ROImed, -1, factorAncho, factorAlto, titulo);
                //titulo = "pos5ROIincl";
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
                analisisDefectos[][] defectos_temp = new analisisDefectos[2][];
                Thread[] ThROIs = new Thread[3];

                ThROIs[0] = new Thread(() => defectos_temp[0] = BuscaPoros(pos5ROIext, ROIext, 5, false, 0, cap5ext_param, GuardarImagenes ? "Zona 61" : ""));
                ThROIs[1] = new Thread(() => defectos_temp[1] = BuscaPoros(pos5ROImed, ROImed, 5, false, 0, cap5med_param, GuardarImagenes ? "Zona 62" : ""));
                //ThROIs[2] = new Thread(() => defectos_temp[2] = BuscaPoros(pos5ROIincl, ROIincl, 5, false, 0, cap5inc_param));

                defectos_temp[0] = new analisisDefectos[0];
                defectos_temp[1] = new analisisDefectos[0];
                //defectos_temp[2] = new analisisDefectos[0];

                GC.Collect();
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Start(); }
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Join(); }
                pos5ROIext.Dispose();
                pos5ROImed.Dispose();
                //pos5ROIincl.Dispose();
                defectos = defectos_temp;
                defectos_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[2];

                resultados[0] = AnalizaPoros_Polar(ref defectos[0], cap5ext_crit);
                resultados[1] = AnalizaPoros_Polar(ref defectos[1], cap5med_crit);
                //resultados[2] = AnalizaPoros_Polar(ref defectos[2], cap5inc_crit);
            }
            catch (Exception ex)
            {
                aux.AnadirAlarma("Excepción analizando poros captura 5: " + ex.Message);
            }
        }

        private static void PorosCaptura6(Mat cap, AnalisisTaladros.AnalysisResult tal,
            ref resultadoPoros[] resultados, ref analisisDefectos[][] defectos)
        {
            bool GuardarImagenes = FormMenuPrincipal._pruebas;
            try
            {

                // En esta captura se analizan las zonas 6.1, 6.2, 6.4 y 6.5. 
                //string titulo;


                //titulo = "CAPTURA";
                //MostrarImagenReducida(cap4, -1, factorAncho, factorAlto, titulo);

                //Mat cap4color = cap4.Clone();

                // Busqueda de ROIs automáticamente

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos = new Mat();
                Mat dist = new Mat();
                CalculaMatrizPosiciones(cap, 6).CopyTo(pos);
                CvInvoke.ExtractChannel(pos, dist, 2);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos las ImgROI a partir de los datos de ajuste

                // El ImgROI de la parte alta de la pared del gorro
                poros6_ROIs[1].Height = pos.Rows;
                Rectangle ROI1 = poros6_ROIs[1];

                // Creamos la mascara para los agujeros
                OpenCvSharp.Mat mascAguj_temp = OpenCvSharp.Mat.Zeros(new OpenCvSharp.Size(pos.Cols, pos.Rows), OpenCvSharp.MatType.CV_8U);
                for (int i = 0; i < tal.DetectedCount; i++)
                {
                    OpenCvSharp.Cv2.Ellipse(mascAguj_temp,
                        new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow),
                        new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + poros6_margenMascTal_ancho,
                        (int)tal.LargestEllipseMinorPx / 2 + poros6_margenMascTal_alto),
                        0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    
                    if ((tal.Holes[i].CentroidRow - tal.LargestEllipseMinorPx / 2- poros6_margenMascTal_alto) < 0)
                    {
                        OpenCvSharp.Cv2.Ellipse(mascAguj_temp,
                            new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow + pos.Rows),
                            new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + poros6_margenMascTal_ancho,
                            (int)tal.LargestEllipseMinorPx / 2 + poros6_margenMascTal_alto),
                            0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);

                    }
                    else if ((tal.Holes[i].CentroidRow + tal.LargestEllipseMinorPx / 2+ poros6_margenMascTal_alto) > pos.Rows)
                    {
                        OpenCvSharp.Cv2.Ellipse(mascAguj_temp,
                            new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow - pos.Rows),
                            new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + poros6_margenMascTal_ancho,
                            (int)tal.LargestEllipseMinorPx / 2 + poros6_margenMascTal_alto),
                            0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    }
                }

                Mat mascAguj = new Mat(pos.Rows, pos.Cols, DepthType.Cv8U, 1);
                CvInvoke.Imdecode(mascAguj_temp.ToBytes(), ImreadModes.AnyColor, mascAguj);
                mascAguj_temp.Dispose();
                CvInvoke.BitwiseNot(mascAguj, mascAguj);

                // ---------------------------   MOSTRAR IMAGEN MASCARA TALADROS   ---------------------------------------------//

                if (GuardarImagenes)
                {
                    Mat mascAguj_16U = mascAguj.Clone();
                    mascAguj_16U.ConvertTo(mascAguj_16U, DepthType.Cv16U);
                    mascAguj_16U /= byte.MaxValue;
                    mascAguj_16U *= ushort.MaxValue;

                    Mat cap1_conAguj = new Mat();
                    CvInvoke.BitwiseAnd(cap, mascAguj_16U, cap1_conAguj);
                    cap1_conAguj = new Mat(cap1_conAguj, poros6_ROIs[1]);
                    cap1_conAguj.Save(aux.pathResultadosDebug + "\\Cap7conAguj.tif");
                    CvInvoke.BitwiseNot(mascAguj_16U, mascAguj_16U);

                    mascAguj_16U.Save(aux.pathResultadosDebug + "\\Mascara 7.tif");
                    CvInvoke.WaitKey();

                    Mat cap1_sinAguj = new Mat();
                    CvInvoke.BitwiseAnd(cap, mascAguj_16U, cap1_sinAguj);

                    cap1_sinAguj.Save(aux.pathResultadosDebug + "\\Cap7sinAguj.tif");
                    mascAguj_16U.Dispose(); cap1_conAguj.Dispose(); cap1_sinAguj.Dispose();
                }


                //--------------------------------------------------------------------------------------------------------------//

                if (!pos.IsEmpty && cap != null) cap.Dispose();

                // Sacamos las ImgROI's de las matrices de posiciones en diferentes tareas
                Mat posROI1 = SacaROI(pos.Clone(), mascAguj, ROI1);


                mascAguj.Dispose();
                int pos_Rows = pos.Rows;
                int pos_Cols = pos.Cols;
                pos.Dispose();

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

                //posROIprd2 = filtraReflejos_absoluto(posROIprd2, poros6_distUmbralInfFiltReflejos_ROIpared2,
                //    poros6_distUmbralInfFiltReflejos_ROIpared2);

                //posROIcost = filtraReflejos_absoluto(posROIcost, poros6_distUmbralInfFiltReflejos_ROIcost,
                //    poros6_distUmbralSupFiltReflejos_ROIcost);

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
                analisisDefectos[][] defectos_temp = new analisisDefectos[2][];

                Thread[] ThROIs = new Thread[7];

                ThROIs[0] = new Thread(() =>
                {
                    Stopwatch swRoi = Stopwatch.StartNew();
                    defectos_temp[0] = BuscaPoros(posROI1, ROI1, 6, false, 0, cap61_param, GuardarImagenes ? "Zona 71" : "");
                    swRoi.Stop();
                    GuardarTiempoProcesamiento(_logProcesoEstacion, _logProcesoId, _logProcesoCaptura, swRoi.ElapsedMilliseconds, "Zona71");
                });

                defectos_temp[0] = new analisisDefectos[0];
                defectos_temp[1] = new analisisDefectos[0];


                GC.Collect();
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Start(); }
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Join(); }
                
                defectos = defectos_temp;
                defectos_temp = null;
                posROI1.Dispose();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Los defTemp del gorro los separamos en función de si 
                // están en la banda al rededor del agujero o no.
                // Se separan pq son zonas de inspección diferentes

                int px_X = (int)(poros6_ancho_banda_ROItal / mmPx_X);
                int px_Y = (int)(poros6_ancho_banda_ROItal /
                    dstPtos2D_Polar(new PointF((float)radioCentTornillos, 0),
                    new PointF((float)radioCentTornillos, (float)(2 * Math.PI / pos_Rows))));

                // Creamos una imagen con el area que ocuparian los agujeros
                // más el ancho de la banda de búsqueda
                OpenCvSharp.Mat ROIcirc_temp = OpenCvSharp.Mat.Zeros(new OpenCvSharp.Size(pos_Cols, pos_Rows), OpenCvSharp.MatType.CV_8U);
                for (int i = 0; i < tal.DetectedCount; i++)
                {
                    OpenCvSharp.Cv2.Ellipse(ROIcirc_temp,
                        new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow),
                        new OpenCvSharp.Size((int)(tal.LargestEllipseMajorPx / 2) + px_X, (int)(tal.LargestEllipseMinorPx / 2) + px_Y),
                        0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    if ((tal.Holes[i].CentroidRow - tal.LargestEllipseMinorPx / 2- poros6_margenMascTal_alto) < 0)
                    {
                        OpenCvSharp.Cv2.Ellipse(ROIcirc_temp,
                            new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow + pos_Rows),
                            new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + poros6_margenMascTal_ancho,
                            (int)tal.LargestEllipseMinorPx / 2 + poros6_margenMascTal_alto),
                            0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);

                    }
                    else if ((tal.Holes[i].CentroidRow + tal.LargestEllipseMinorPx / 2+ poros6_margenMascTal_alto) > pos_Rows)
                    {
                        OpenCvSharp.Cv2.Ellipse(ROIcirc_temp,
                            new OpenCvSharp.Point((int)tal.Holes[i].CentroidCol, (int)tal.Holes[i].CentroidRow - pos_Rows),
                            new OpenCvSharp.Size((int)tal.LargestEllipseMajorPx / 2 + poros6_margenMascTal_ancho,
                            (int)tal.LargestEllipseMinorPx / 2 + poros6_margenMascTal_alto),
                            0, 0, 360, new OpenCvSharp.Scalar(byte.MaxValue), -1);
                    }
                }
                Mat ROIcirc = new Mat(pos_Rows, pos_Cols, DepthType.Cv8U, 1);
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
                    for (int j = 0; j < defectos[0].Length; j++)
                    {
                        PointF centDef = new PointF(defectos[0][j].posXpx, defectos[0][j].posYpx);
                        if (CvInvoke.PointPolygonTest(cont[i], centDef, false) > 0)
                            idx_DefDetectCirc = idx_DefDetectCirc.Append(j).ToArray();
                    }
                }
                cont.Dispose();

                // Los poros detectados los pasamos a ImgROI de circulos
                List<analisisDefectos> defDetect_temp = defectos[0].ToList();
                for (int i = idx_DefDetectCirc.Length - 1; i >= 0; i--)
                {
                    defectos[1] = defectos[1].Append(defectos[0][idx_DefDetectCirc[i]]).ToArray();
                    defDetect_temp.RemoveAt(idx_DefDetectCirc[i]);
                }
                defectos[0] = defDetect_temp.ToArray();
                defDetect_temp = null;

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[2];

                resultados[0] = AnalizaPoros_Polar(ref defectos[0], cap61_crit);
                resultados[1] = AnalizaPoros_Polar(ref defectos[1], cap6circ_crit);

            }
            catch (Exception ex)
            {
                aux.AnadirAlarma("Excepción analizando poros cap6: " + ex.Message);
            }
        }

        private static void PorosCaptura7(Mat cap, ref resultadoPoros[] resultados, ref analisisDefectos[][] defectos)
        {
            bool GuardarImagenes = FormMenuPrincipal._pruebas;
            try
            {

                // En esta captura se analizan las zonas 6.1, 6.2, 6.4 y 6.5. 
                //string titulo;


                //titulo = "CAPTURA";
                //MostrarImagenReducida(cap4, -1, factorAncho, factorAlto, titulo);

                //Mat cap4color = cap4.Clone();

                // Busqueda de ROIs automáticamente

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos = new Mat();
                Mat dist = new Mat();
                CalculaMatrizPosiciones(cap, 4).CopyTo(pos);
                CvInvoke.ExtractChannel(pos, dist, 2);

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Sacamos las ImgROI a partir de los datos de ajuste

                // El ImgROI de la parte alta de la pared del gorro
                poros7_ROIs[1].Height = pos.Rows;
                Rectangle ROI1 = poros7_ROIs[1];

                // El ImgROI de la parte baja de la pared del gorro
                poros7_ROIs[2].Height = pos.Rows;
                Rectangle ROI2 = poros7_ROIs[2];

                // El ImgROI de la costura entre gorro y pared
                poros7_ROIs[3].Height = pos.Rows;
                Rectangle ROI3 = poros7_ROIs[3];

                // El ImgROI del gorro
                poros7_ROIs[4].Height = pos.Rows;
                Rectangle ROI4 = poros7_ROIs[4];
                


                if (!pos.IsEmpty && cap != null) cap.Dispose();



                // Sacamos las ImgROI's de las matrices de posiciones en diferentes tareas
                Mat posROI1 = new Mat(pos.Clone(), ROI1);
                Mat posROI2 = new Mat(pos.Clone(), ROI2);
                Mat posROI3 = new Mat(pos.Clone(), ROI3);
                Mat posROI4 = new Mat(pos.Clone(), ROI4);

                int pos_Rows = pos.Rows;
                int pos_Cols = pos.Cols;
                pos.Dispose();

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
                posROI1 = filtraReflejos_absoluto(posROI1, poros7_distUmbralInfFiltReflejos_ROI1,
                    poros7_distUmbralSupFiltReflejos_ROI1);
                posROI2 = filtraReflejos_absoluto(posROI2, poros7_distUmbralInfFiltReflejos_ROI2,
                    poros7_distUmbralSupFiltReflejos_ROI2);
                posROI3 = filtraReflejos_absoluto(posROI3, poros7_distUmbralInfFiltReflejos_ROI3,
                    poros7_distUmbralSupFiltReflejos_ROI3);
                posROI4 = filtraReflejos_absoluto(posROI4, poros7_distUmbralInfFiltReflejos_ROI4,
                    poros7_distUmbralSupFiltReflejos_ROI4);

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
                analisisDefectos[][] defectos_temp = new analisisDefectos[4][];

                Thread[] ThROIs = new Thread[4];

                ThROIs[0] = new Thread(() => defectos_temp[0] = BuscaPoros(posROI1, ROI1, 7, true,  0, cap71_param, GuardarImagenes ? "Zona81" : ""));
                ThROIs[1] = new Thread(() => defectos_temp[1] = BuscaPoros(posROI2, ROI2, 7, false, 0, cap72_param, GuardarImagenes ? "Zona82" : ""));
                ThROIs[2] = new Thread(() => defectos_temp[2] = BuscaPoros(posROI3, ROI3, 7, false, 0, cap73_param, GuardarImagenes ? "Zona83" : ""));
                ThROIs[3] = new Thread(() => defectos_temp[3] = BuscaPoros(posROI4, ROI4, 7, false, 0, cap74_param, GuardarImagenes ? "Zona84" : ""));

                defectos_temp[0] = new analisisDefectos[0];
                defectos_temp[1] = new analisisDefectos[0];
                defectos_temp[2] = new analisisDefectos[0];
                defectos_temp[3] = new analisisDefectos[0];

                GC.Collect();
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Start(); }
                for (int i = 0; i < ThROIs.Length; i++) { ThROIs[i]?.Join(); }
                

                defectos = defectos_temp;
                defectos_temp = null;
                posROI1.Dispose();
                posROI2.Dispose();
                posROI3.Dispose();
                posROI4.Dispose();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Analizamos los poros obtenidos en funcion de los criterios
                resultados = new resultadoPoros[4];

                resultados[0] = AnalizaPoros_Polar(ref defectos[0], cap71_crit);
                resultados[1] = AnalizaPoros_Polar(ref defectos[1], cap72_crit);
                resultados[2] = AnalizaPoros_Polar(ref defectos[2], cap73_crit);
                resultados[3] = AnalizaPoros_Polar(ref defectos[3], cap74_crit);

            }
            catch (Exception ex)
            {
                aux.AnadirAlarma("Excepción analizando poros cap7: " + ex.Message);
            }
        }

        /// <summary>
        /// Funcion general que segmenta una captura en ROI's y manda cada ROI a analizar en búsqueda de faltas de material.
        /// </summary>
        private static void PorosCaptura(Mat cap, ref resultadoPoros[] resultados, ref analisisDefectos[][] defectos)
        {
            try
            {
                // En esta captura se analizan las zonas 6.7 y 6.4. La 6.4 serían dos
                // por haber un cambio de peniendiente.
                //string titulo;

                //titulo = "CAPTURA";
                //MostrarImagenReducida(cap5, -1, 1, 1, titulo);

                // Busqueda de ROIs automáticamente


                //Mat cap5color = cap5.Clone();

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Calculamos matriz distancias
                Mat pos = new Mat();
                CalculaMatrizPosiciones(cap, 5).CopyTo(pos);

                // La guardamos
                //Mat pos5Clone = pos5.Clone();
                //new Thread(() => GuardarMatPos(pos5Clone, DirectorioGuardado, ID, 5)).Start();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Con los datos de los componentes, se definen las ImgROI

                // El ImgROI exterior es el primer componente detectado
                poros5_ROIs[1].Height = pos.Rows;
                Rectangle ROIext = poros5_ROIs[1];

                // El ImgROI del medio empieza en el fin del cuarto componente
                // y termina en el inicio del tercer componente
                poros5_ROIs[2].Height = pos.Rows;
                Rectangle ROImed = poros5_ROIs[2];

                // El ImgROI de zona inclinada es el tercer componente
                poros5_ROIs[3].Height = pos.Rows;
                Rectangle ROIincl = poros5_ROIs[3];

                // Sacamos las ImgROI's de las matrices de posiciones
                Mat pos5ROIext = new Mat(pos, ROIext);
                Mat pos5ROImed = new Mat(pos, ROImed);
                Mat pos5ROIincl = new Mat(pos, ROIincl);
                if (!pos.IsEmpty && cap != null) cap.Dispose();
                pos.Dispose();

                //titulo = "pos5ROIext";
                //MostrarImagenReducida(pos5ROIext, -1, factorAncho, factorAlto, titulo);
                //titulo = "pos5ROImed";
                //MostrarImagenReducida(pos5ROImed, -1, factorAncho, factorAlto, titulo);
                //titulo = "pos5ROIincl";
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
                if (  crit.and && (defectos[i].diammm > crit.diamMax && defectos[i].prof > crit.profMax) ||
                   ( !crit.and && (defectos[i].diammm > crit.diamMax || defectos[i].prof > crit.profMax) ))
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
                if ( crit.and && (defectos[i].diammm > crit.diamMax && defectos[i].prof > crit.profMax) ||
                   (!crit.and && (defectos[i].diammm > crit.diamMax || defectos[i].prof > crit.profMax) ))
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


        private static analisisDefectos[] BuscaPoros(
            Mat posROI_crudo, 
            Rectangle ROI, 
            int NumPerfilometro,
            bool Imagen45grados, 
            int NumFilasCapOrig, 
            ParamBusqPoros param, 
            string DebugSaveName = "", 
            Rectangle[] Equil = null,
            Mat maskFranja = null,
            string logRegion = null)
        {
            Stopwatch swEtapa = string.IsNullOrEmpty(logRegion) ? null : Stopwatch.StartNew();
            try
            {
                // Aislamos las distancias en una matriz
                Mat dst = new Mat();
                CvInvoke.ExtractChannel(posROI_crudo, dst, 2);
                LogEtapaBuscaPoros(logRegion, "01_ExtractChannel", swEtapa);

                // --- MÁSCARAS DE APOYO ---
                // 255 = válido, 0 = NaN
                Mat maskValid = new Mat(dst.Size, DepthType.Cv8U, 1);
                CvInvoke.Compare(dst, dst, maskValid, Emgu.CV.CvEnum.CmpType.Equal);

                // 255 = NaN, 0 = válido
                Mat maskNaN = new Mat();
                CvInvoke.BitwiseNot(maskValid, maskNaN);

                // --- máscara de zonas del equilibrado ---
                Mat maskEquil = Mat.Zeros(dst.Rows, dst.Cols, DepthType.Cv8U, 1);
                if (Imagen45grados && Equil != null && Equil.Length > 0)
                {
                    var bounds = new Rectangle(0, 0, dst.Cols, dst.Rows);
                    for (int i = 0; i < Equil.Length; i++)
                    {
                        // pasar de coords globales a coords locales del ROI
                        var rLocal = new Rectangle(
                            Equil[i].X - ROI.X,
                            Equil[i].Y - ROI.Y,
                            Equil[i].Width,
                            Equil[i].Height
                        );
                        rLocal = Rectangle.Intersect(rLocal, bounds);
                        if (rLocal.Width > 0 && rLocal.Height > 0)
                            CvInvoke.Rectangle(maskEquil, rLocal, new MCvScalar(255), -1);
                    }
                }
                // Distancia en píxeles a la máscara del equilibrado
                Mat invEquil = new Mat();
                CvInvoke.BitwiseNot(maskEquil, invEquil);  // 255 en NO-EQUIL
                Mat dist = new Mat();
                CvInvoke.DistanceTransform(invEquil, dist, null, DistType.L2, 3);
                // dist = float32 con la distancia Euclídea a EQUIL

                // Umbral de distancia (p. ej. 8 px)
                float minDist = 8f; //pixeles de exclusion alrededor del equilibrado
                Mat nearEquil = new Mat();
                CvInvoke.Threshold(dist, nearEquil, minDist, 255, ThresholdType.BinaryInv);
                nearEquil.ConvertTo(nearEquil, DepthType.Cv8U);

                // Poros NaN REALES (excluye EQUIL)
                Mat M_NAN = new Mat();
                if (Imagen45grados)
                {
                    Mat notEquil = new Mat();
                    CvInvoke.BitwiseNot(maskEquil, notEquil);
                    CvInvoke.BitwiseAnd(maskNaN, notEquil, M_NAN);  // NaN fuera de EQUIL
                    notEquil.Dispose();
                }
                else
                {
                    M_NAN = Mat.Zeros(dst.Rows, dst.Cols, DepthType.Cv8U, 1);
                }

                if (maskFranja != null)
                {
                    CvInvoke.BitwiseAnd(M_NAN, maskFranja, M_NAN);
                }

                LogEtapaBuscaPoros(logRegion, "02_Mascaras_apoyo", swEtapa);

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Convertimos la ImgROI en un plano recto

                // Si no es equilibrado, alineamos por columnas
                // si e sequilibardo, alineamos por filas
                Mat posModif = new Mat();
                Mat posROI_rect = new Mat();
                float[] medias = new float[0], medianas = new float[0];
                float refMedias = 0;


                if (!Imagen45grados)
                {

                    // Sacamos la media de cada columna

                    medias = new float[posROI_crudo.Cols];


                    for (int i = 0; i < posROI_crudo.Cols; i++)
                    {
                        float[] col = new float[posROI_crudo.Rows];
                        dst.Col(i).CopyTo(col);

                        col = col.Where(x => !float.IsNaN(x)).ToArray();

                        if (col.Length == 0)
                            medias[i] = float.NaN;
                        else
                            medias[i] = col.Average();
                    }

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

                    posModif = posROI_crudo.Clone();
                    CvInvoke.InsertChannel(dst, posModif, 2);
                    posROI_rect = posModif.Clone();

                }
                else
                {
                    int H = dst.Rows;
                    int W = dst.Cols;
                    int stride = 1;
                    var (a, b, c) = FitPlaneLeastSquares(dst, stride);

                    // Nivelar y rellenar NaN del ROI con 0
                    var leveled = new Mat(dst.Size, DepthType.Cv32F, 1);
                    // Pasar a array
                    float[] z = MatToFloatArray(dst);
                    float[] zLev = new float[z.Length];

                    for (int y = 0; y < H; y++)
                    {
                        int rowOff = y * W;
                        double by = b * y;
                        for (int x = 0; x < W; x++)
                        {
                            int idx = rowOff + x;
                            float val = z[idx];
                            double plane = a * x + by + c;
                            if (!float.IsNaN(val))
                                zLev[idx] = (float)(val - plane);   // distancia al plano
                            else
                                zLev[idx] = float.NaN;              // NaN -> distancia 0 (equivalente a usar z=plano)
                        }
                    }

                    // Volcar a Mat y guardar
                    FloatArrayToMat(zLev, leveled);

                    // Sacamos la mediana de cada fila 
                    medianas = new float[posROI_crudo.Cols];
                    //medias = new float[posROI_crudo.Rows];
                    for (int i = 0; i < posROI_crudo.Cols; i++)
                    {
                        //float[] fila = new float[posROI_crudo.Cols];
                        float[] col = new float[posROI_crudo.Rows];
                        //dst.Row(i).CopyTo(fila);
                        dst.Col(i).CopyTo(col);

                        //fila = fila.Where(x => !float.IsNaN(x)).ToArray();
                        col = col.Where(x => !float.IsNaN(x)).ToArray();

                        //if (fila.Length == 0) medias[i] = float.NaN;
                        //else
                        //{
                        //    Array.Sort(fila);
                        //    medias[i] = fila[(fila.Length - 1) / 2];
                        //}
                        if (col.Length == 0)
                        {
                            // Si no hay datos en la fila, ponemos NaN
                            medianas[i] = float.NaN;
                        }
                        else
                        {
                            var ordenados = col.OrderBy(x => x).ToArray();
                            int n = ordenados.Length;

                            if (n % 2 == 1) // Si es impar, el del medio
                                medianas[i] = ordenados[n / 2];
                            else
                                // Si es par, el promedio de los dos centrales
                                medianas[i] = (ordenados[(n / 2) - 1] + ordenados[n / 2]) / 2f;
                        }
                    }

                    // Sacamos el valor de referencia para el factor de escalado
                    // Es el más cercano a 0
                    refMedias = medianas.Max();

                    //Utilizamos como referencia la mediana
                    float[] dstColARef = medianas.Select(x => x - refMedias).ToArray();

                    // Sumamos a todas las columnas su valor para ponerlas en un plano a la misma altura

                    for (int i = 0; i < dst.Cols; i++)
                    {
                        float[] col = new float[dst.Rows];
                        dst.Col(i).CopyTo(col);
                        col = col.Select(x => x - dstColARef[i]).ToArray();
                        dst.Col(i).SetTo(col);
                    }

                    posModif = posROI_crudo.Clone();
                    CvInvoke.InsertChannel(leveled, posModif, 2);
                    posROI_rect = posModif.Clone();

                    medias = medianas;
                }

                LogEtapaBuscaPoros(logRegion, "03_Alineacion_plano", swEtapa);

                //////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Aplicamos filtro Hampel y bilateral
                posModif = TransformaMatrizPosiciones(posModif, refMedias);
                LogEtapaBuscaPoros(logRegion, "04_TransformaMatrizPosiciones", swEtapa);
                Mat display = new Mat();

                CvInvoke.ExtractChannel(posModif, dst, 2);
                dst = filtroHampel(dst, param.Hampel_kSize, param.Hampel_nDevTip);
                LogEtapaBuscaPoros(logRegion, "05_FiltroHampel", swEtapa);

                if (!String.IsNullOrEmpty(DebugSaveName))
                {

                    //MostrarImagenReducida(dst, -1, factorAncho, factorAlto, "dstBin");
                    dst.ConvertTo(display, DepthType.Cv32F);
                    display.Save(aux.pathResultadosDebug + "\\" + DebugSaveName + " Hampel.tif");
                    //CvInvoke.WaitKey();
                }

                dst.ConvertTo(dst, DepthType.Cv32F);
                CvInvoke.BilateralFilter(dst.Clone(), dst, -1, param.Bilat_sigmaValor, param.Bilat_sigmaEspacio);
                LogEtapaBuscaPoros(logRegion, "06_FiltroBilateral", swEtapa);

                if (!String.IsNullOrEmpty(DebugSaveName))
                {
                    dst.ConvertTo(display, DepthType.Cv32F);
                    //MostrarImagenReducida(dstBin, -1, factorAncho, factorAlto, "dstBin");
                    display.Save(aux.pathResultadosDebug + "\\" + DebugSaveName + " Bilateral.tif");
                    //CvInvoke.WaitKey();
                }
                display.Dispose();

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

                        // aislamos los datos de la ventana y una copia para trabajo
                        Mat zona = new Mat(dst, ventana);                // datos reales (no tocamos EQUIL)
                        Mat zonaStats = zona.Clone();                    // solo para estadística de moda

                        // Aplicar máscara de franja (si viene de la senoidal)
                        if (maskFranja != null)
                        {
                            using (var zonaMask = new Mat(maskFranja, ventana))
                            {
                                // Queremos IGNORAR lo que esté fuera de la franja -> poner NaN
                                // Creamos una máscara invertida (1 fuera de franja)
                                Mat zonaMaskInv = new Mat();
                                CvInvoke.BitwiseNot(zonaMask, zonaMaskInv);   // 255 fuera de franja

                                // ZonaStats está en float; ponemos NaN donde zonaMaskInv=255
                                zonaStats.SetTo(new MCvScalar(float.NaN), zonaMaskInv);
                                zona.SetTo(new MCvScalar(float.NaN), zonaMaskInv);

                                zonaMaskInv.Dispose();
                            }
                        }

                        // Extrae datos válidos para la moda
                        float[] zona_data = new float[zonaStats.Rows * zonaStats.Cols];
                        zonaStats.CopyTo(zona_data);
                        zona_data = zona_data.Where(x => !float.IsNaN(x)).ToArray();

                        if (zona_data.Length == 0)
                        {
                            // Si no hay datos válidos (todo NaN o EQUIL), deja negro
                            ventanasBin[f][c] = Mat.Zeros(zona.Rows, zona.Cols, DepthType.Cv8U, 1);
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

                        if (Imagen45grados)
                        {
                            using (var zonaEquil = new Mat(nearEquil, ventana))
                                zona.SetTo(new MCvScalar(0), zonaEquil);
                        }

                        if (maskFranja != null)
                        {
                            using (var zonaMask = new Mat(maskFranja, ventana))
                            {
                                Mat zonaMaskInv = new Mat();
                                CvInvoke.BitwiseNot(zonaMask, zonaMaskInv);     // 255 fuera franja
                                zona.SetTo(new MCvScalar(0), zonaMaskInv);      // fuera franja = negro (sin poro)
                                zonaMaskInv.Dispose();
                            }
                        }

                        // Guardamos la ventana binarizada
                        ventanasBin[f][c] = zona.Clone();
                    }

                }

                LogEtapaBuscaPoros(logRegion, "07_Binarizacion_ventanas", swEtapa);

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
                Mat dstBin = new Mat();
                CvInvoke.VConcat(masc_filas, dstBin);
                foreach (Mat mat in masc_filas)
                    mat.Dispose();

                // --- FUSIÓN: añade poros de NaN-islas (excluido EQUIL) ---
                CvInvoke.BitwiseOr(dstBin, M_NAN, dstBin);
                if (Imagen45grados)
                    dstBin.SetTo(new MCvScalar(0), nearEquil);

                LogEtapaBuscaPoros(logRegion, "08_Concatenacion_y_fusion_NaN", swEtapa);

                if (!String.IsNullOrEmpty(DebugSaveName))
                {
                    dstBin.Save(aux.pathResultadosDebug + "\\" + DebugSaveName + " dstBin.tif");
                }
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

                LogEtapaBuscaPoros(logRegion, "09_Morfologia_cierre", swEtapa);

                if (!String.IsNullOrEmpty(DebugSaveName))
                {
                    // La guardamos
                    dstBin.Save(aux.pathResultadosDebug + "\\" + DebugSaveName + " dstBinCerrado.tif");
                }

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

                LogEtapaBuscaPoros(logRegion, "10_Morfologia_apertura", swEtapa);

                if (!String.IsNullOrEmpty(DebugSaveName))
                {
                    //// La guardamos
                    //MostrarImagenReducida(dstBin, -1, factorAncho, factorAlto, "dstBin");
                    dstBin.Save(aux.pathResultadosDebug + "\\" + DebugSaveName + " dstBinAbierto.tif");
                    //CvInvoke.WaitKey();
                    //CvInvoke.DestroyAllWindows();
                }
                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Hacemos búsqueda de contornos para sacar datos morfológicos de posibles poros
                if (Imagen45grados)
                {
                    // Forzar negro en EQUIL
                    dstBin.SetTo(new MCvScalar(0), maskEquil);
                }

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

                    if (Imagen45grados)
                    {
                        //Dentro del equilibrado
                        using (var sub = new Mat(maskEquil, temp))
                        {
                            if (CvInvoke.CountNonZero(sub) > 0)
                                continue; // toca el equilibrado
                        }
                        //Cerca del equilibrado
                        //using (var compMask = Mat.Zeros(dstBin.Rows, dstBin.Cols, DepthType.Cv8U, 1))
                        //{
                        //    CvInvoke.DrawContours(compMask, cont, i, new MCvScalar(255), -1);
                        //    using (var overlap = new Mat())
                        //    {
                        //        CvInvoke.BitwiseAnd(compMask, nearEquil, overlap);
                        //        if (CvInvoke.CountNonZero(overlap) > 0)
                        //            continue; // demasiado cerca del equilibrado
                        //    }
                        //}
                    }
                }
                cont.Dispose();

                LogEtapaBuscaPoros(logRegion, "11_FindContours", swEtapa);

                GC.Collect();

                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Conseguimos los datos morfológicos de los defTemp detectados
                analisisDefectos[] datos;
                if (NumPerfilometro == 0) datos = AnalisisCandidatos_Cart(marcos_px, posROI_crudo, posROI_rect, ROI, NumPerfilometro, false);
                else datos = AnalisisCandidatos_Polar(marcos_px, posROI_crudo, posROI_rect, medias, refMedias, ROI, NumPerfilometro);

                LogEtapaBuscaPoros(logRegion, "12_AnalisisCandidatos", swEtapa);

                GC.Collect();
                ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                // Filtramos los poros con valores NaN o con prof. inferior a umbralTamano
                datos = filtraDefectos(datos, param.UmbralTamano);
                LogEtapaBuscaPoros(logRegion, "13_FiltraDefectos", swEtapa);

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

        public static void TransfGeomCap(ref Mat pos, int NumPerf, bool esEquil, int NumFilasCapOrig)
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
            float dist;
            double angRot;

            switch (NumPerf)
            {
                case 0:
                case 1:

                    // rotamos respecto al centro la inclinación del perf.
                    //
                    // componente del coseno
                    angRot = PosicionesE1[NumPerf][2] + angPerf_P1;
                    cos = new Mat();
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(
                        Math.Cos(angRot / 360 * 2 * Math.PI),
                        1,
                        Math.Cos(angRot / 360 * 2 * Math.PI))), cos);
                    // componente del seno
                    sen = new Mat();
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(
                        Math.Sin(angRot / 360 * 2 * Math.PI),
                        1,
                        Math.Sin(angRot / 360 * 2 * Math.PI))), sen);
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
                    pos -= new MCvScalar(dstXPerf_centDisc_P1 + PosicionesE1[NumPerf][0] - dstPerf_ejePerf_P1 * Math.Cos(angRot), 0, 0);
                    //El punto corregido será el offset entre el 0 del eje lineal y el eje de giro del perf - proyeccion horizontal
                    //de la distancia del punto de medida aleje de giro

                    // cambiamos de signo las X para quedarnos en el semiplano positivo
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(-1, 1, 1)), pos);
                    break;

                case 2:
                case 3:
                    // cambiamos los valores de Y
                    //if (esEquil) dist = (float)dstPtos2D_Polar(new PointF((float)radioDisco, 0), new PointF((float)radioDisco, (float)(2 * Math.PI / NumFilasCapOrig)));
                    //else 
                    dist = (float)dstPtos2D_Polar(new PointF((float)radioDisco, 0), new PointF((float)radioDisco, (float)(2 * Math.PI / pos.Rows)));
                    dist *= 10;
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(1, dist, 1)), pos);

                    // movemos en X para poner el 0 en el canto opuesto al gorro
                    pos -= new MCvScalar(dstXPerf_centDisc_P1 + PosicionesE1[NumPerf][0], 0, 0);

                    //// trasladamos el centro al eje de giro
                    //pos -= new MCvScalar(dstXPerf_centDisc_P3, 0, 0);

                    //// cambiamos de signo las X para quedarnos en el semiplano positivo
                    //CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(-1, 1, 1)), pos);

                    break;

                case 4:
                case 7:
                    // rotamos respecto al centro la inclinación del perf.
                    //
                    // componente del coseno
                    angRot = PosicionesE2[NumPerf-4][2] + angPerf_P2;

                    cos = new Mat();
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(
                        Math.Cos(angRot / 360 * 2 * Math.PI),
                        1,
                        Math.Cos(angRot / 360 * 2 * Math.PI))), cos);
                    // componente del seno
                    sen = new Mat();
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(
                        Math.Sin(angRot / 360 * 2 * Math.PI),
                        1,
                        Math.Sin(angRot / 360 * 2 * Math.PI))), sen);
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
                    pos -= new MCvScalar(dstXPerf_centDisc_P2 + PosicionesE2[NumPerf - 4][0] - dstPerf_ejePerf_P2 * Math.Cos(angRot), 0, 0);

                    // cambiamos de signo las X para quedarnos en el semiplano positivo
                    CvInvoke.Multiply(pos, new ScalarArray(new MCvScalar(-1, 1, 1)), pos);
                    break;

                case 5:
                case 6:
                    // trasladamos el centro al eje de giro
                    pos -= new MCvScalar(dstXPerf_centDisc_P2 + PosicionesE2[NumPerf - 4][0], 0, 0);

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

        private static analisisDefectos[] AnalisisCandidatos_Cart(
            Rectangle[] marcos_px,
            Mat posROI_crudo,
            Mat posROI_rect,          // <-- YA NIVELADO: Z son distancias al plano en micras; NaN rellenados => 0
            Rectangle ROI,
            int NumPerf,
            bool EsEquilibrado)
        {
            analisisDefectos[] datosDef = new analisisDefectos[0];

            // Si antes ajustabas geometría aquí, ya no es necesario para el análisis,
            // pues posROI_rect viene preparado. Mantenemos posROI_crudo para lecturas en mm.
            // TransfGeomCap(ref posROI_crudo, NumPerf, EsEquilibrado, NumFilasCapOrig); // <-- NO necesario aquí

            for (int i = 0; i < marcos_px.Length; i++)
            {
                float[] valor = new float[3];

                // Ampliamos recorte y clamp
                Rectangle recorte = marcos_px[i];
                recorte.Inflate(recorte.Width / 2, recorte.Height / 2);
                if (recorte.X < 0) { recorte.Width += recorte.X; recorte.X = 0; }
                if (recorte.Y < 0) { recorte.Height += recorte.Y; recorte.Y = 0; }
                if (recorte.Right > posROI_rect.Cols) { recorte.Width -= recorte.Right - posROI_rect.Cols; }
                if (recorte.Bottom > posROI_rect.Rows) { recorte.Height -= recorte.Bottom - posROI_rect.Rows; }

                // 1) Recorte del ROI YA nivelado
                Mat cand = new Mat(posROI_rect, recorte);

                // 2) (Opcional) normalización de Y como en tu flujo original
                //    (no afecta a Z nivelado; solo a cómo visualizas/usas Y)
                float[] valRef = new float[3];
                cand.Row(0).Col(0).CopyTo(valRef);
                cand -= new MCvScalar(0, valRef[1], 0);

                // 3) Extraemos Z ya NIVELADA (micras; NaN->0)
                Mat dst = new Mat();
                CvInvoke.ExtractChannel(cand, dst, 2);
                dst.ConvertTo(dst, DepthType.Cv32F);

                // 4) Filtrado (igual que en tu pipeline)
                Mat tmpInt = new Mat();
                dst.ConvertTo(tmpInt, DepthType.Cv32S, 255.0, 0.0);
                tmpInt = filtroHampel(tmpInt, 3, AnalisCandCart_Hampel_nDevTip);
                tmpInt.ConvertTo(dst, DepthType.Cv32F);

                CvInvoke.BilateralFilter(dst.Clone(), dst, -1, AnalisCandCart_Bilat_sigma, AnalisCandCart_Bilat_sigma);

                // 5) Binarización respecto a 0 (cota = 0 tras nivelado)
                // Creamos máscara de DEFECTO: valores < -thrMicras  -> 255
                Mat dstBin = new Mat(dst.Size, DepthType.Cv8U, 1);
                datosCand[] datosZonas = new datosCand[0];
                // dst: float32, micras, nivelado (defecto < 0, plano ≈ 0, exceso > 0)
                double thrMicras = AnalisCandCart_umbralBin * 1.0f; // umbral positivo en micras //1000 si son mm

                CvInvoke.Compare(dst, new ScalarArray(-thrMicras), dstBin, CmpType.LessThan);

                Mat datos = new Mat();
                //Col 0 → x(coordenada izquierda del bounding box)
                //Col 1 → y(coordenada superior del bounding box)
                //Col 2 → width(ancho del bounding box)
                //Col 3 → height(alto del bounding box)
                //Col 4 → area(número de píxeles de la componente)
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
                    datosZonas[idxDatos].diampx = (float)Math.Sqrt(rect.Size.Width * rect.Size.Width + rect.Size.Height * rect.Size.Height);
                    datosZonas[idxDatos].area = areaCont * AnalisCandCart_areaPixel;
                    datosZonas[idxDatos].circul = (float)(4 * Math.PI * areaCont / (perimCont * perimCont));
                    datosZonas[idxDatos].rectang = areaCont / areaMarco;

                    Mat dstZona = new Mat();
                    AplicaMascara(dst, zonaBin, ref dstZona);
                    dstZona.MinMax(out double[] minVal_zona, out double[] _, out _, out _);

                    // Profundidad (defecto): dst es micras; valores negativos => profundidad positiva
                    datosZonas[idxDatos].profundidad = (float)(-minVal_zona[0] / 1000.0f); // mm

                    float[] dstZonas_data = new float[dstZona.Rows * dstZona.Cols];
                    dstZona.CopyTo(dstZonas_data);
                    datosZonas[idxDatos].volumen = dstZonas_data
                        .Where(x => !float.IsNaN(x))
                        .Select(x => Math.Abs(x))            // micras
                        .Sum() / 1000f * AnalisCandCart_areaPixel; // mm^3
                }

                // --- Por encima del plano (valores positivos) ---
                dstBin = new Mat();
                CvInvoke.Compare(dst, new ScalarArray(thrMicras), dstBin, CmpType.GreaterThan);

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
                    datosZonas[idxDatos].diampx = (float)Math.Sqrt(rect.Size.Width * rect.Size.Width + rect.Size.Height * rect.Size.Height);
                    datosZonas[idxDatos].area = areaCont * AnalisCandCart_areaPixel;
                    datosZonas[idxDatos].circul = (float)(4 * Math.PI * areaCont / (perimCont * perimCont));
                    datosZonas[idxDatos].rectang = areaCont / areaMarco;

                    Mat dstZona = new Mat();
                    AplicaMascara(dst, zonaBin, ref dstZona);
                    dstZona.MinMax(out _, out double[] maxVal_zona, out _, out _);

                    // Exceso de material: positivo => profundidad negativa según tu convención
                    datosZonas[idxDatos].profundidad = (float)(-maxVal_zona[0] / 1000.0f); // mm (negativa)

                    float[] dstZonas_data = new float[dstZona.Rows * dstZona.Cols];
                    dstZona.CopyTo(dstZonas_data);
                    datosZonas[idxDatos].volumen = dstZonas_data
                        .Where(x => !float.IsNaN(x))
                        .Select(x => Math.Abs(x))            // micras
                        .Sum() / 1000f * AnalisCandCart_areaPixel; // mm^3
                }

                CvInvoke.DestroyAllWindows();

                // --------- Filtros/descartes tal cual tu lógica ---------
                int[] idx_rech = new int[0];

                // Filtrado paredes en equilibrado (si aún aplica en tu flujo)
                bool descartarMarco = false;
                if (EsEquilibrado &&
                    (marcos_px[i].X == 0 || marcos_px[i].Right == posROI_crudo.Cols) &&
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

                // Zonas muy pequeñas
                for (int j = 0; j < datosZonas.Length; j++)
                {
                    if (datosZonas[j].area < rechazoCandidCart_minArea &&
                       ((datosZonas[j].profundidad > 0 && datosZonas[j].profundidad < rechazoCandidCart_minProf) ||
                         (datosZonas[j].profundidad < 0)))
                    {
                        idx_rech = idx_rech.Append(j).ToArray();
                    }
                }
                if (idx_rech.Length > 0)
                {
                    var temp = datosZonas.ToList();
                    for (int j = idx_rech.Length - 1; j >= 0; j--) temp.RemoveAt(idx_rech[j]);
                    datosZonas = temp.ToArray();
                }
                idx_rech = new int[0];

                // Zonas irreales (altura media > profundidad)
                for (int j = 0; j < datosZonas.Length; j++)
                    if (datosZonas[j].volumen / datosZonas[j].area > Math.Abs(datosZonas[j].profundidad))
                        idx_rech = idx_rech.Append(j).ToArray();
                if (idx_rech.Length > 0)
                {
                    var temp = datosZonas.ToList();
                    for (int j = idx_rech.Length - 1; j >= 0; j--) temp.RemoveAt(idx_rech[j]);
                    datosZonas = temp.ToArray();
                }
                idx_rech = new int[0];

                // Relación volúmenes exceso/defecto
                float vol_exc = 0, vol_def = 0;
                for (int j = 0; j < datosZonas.Length; j++)
                {
                    if (datosZonas[j].profundidad > 0) vol_def += datosZonas[j].volumen;
                    if (datosZonas[j].profundidad < 0) vol_exc += datosZonas[j].volumen;
                }
                if (vol_def != 0 && vol_exc / vol_def > rechazoCandidCart_MaxRelVol) continue;

                // Excesos que no sean rebabas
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
                    var temp = datosZonas.ToList();
                    for (int j = idx_rech.Length - 1; j >= 0; j--) temp.RemoveAt(idx_rech[j]);
                    datosZonas = temp.ToArray();
                }
                idx_rech = new int[0];

                // Si no hay supervivientes, siguiente marco
                if (datosZonas.Length == 0) continue;

                // --- Empaquetado de resultados (igual que lo tenías) ---
                analisisDefectos def = new analisisDefectos();

                // Actualiza el marco a partir de zonas supervivientes
                Point[] verticesZonas = new Point[0];
                for (int j = 0; j < datosZonas.Length; j++)
                    verticesZonas = verticesZonas.Concat(datosZonas[j].marco.GetVertices().Select(Point.Round).ToArray()).ToArray();

                Rectangle marcoNuevo = CvInvoke.BoundingRectangle(verticesZonas);
                marcos_px[i].X = recorte.X + marcoNuevo.X;
                marcos_px[i].Y = recorte.Y + marcoNuevo.Y;
                marcos_px[i].Width = marcoNuevo.Width;
                marcos_px[i].Height = marcoNuevo.Height;

                // Pos centro px relativo a la captura original
                def.posXpx = marcos_px[i].X + marcos_px[i].Width / 2 + ROI.X;
                def.posYpx = marcos_px[i].Y + marcos_px[i].Height / 2 + ROI.Y;
                def.marco = marcos_px[i];

                // Pos centro mm desde posROI_crudo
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
                    float[] XCol = new float[posROI_crudo.Rows];
                    float[] ZCol = new float[posROI_crudo.Rows];
                    posROI_crudo.Col(X).Split()[0].CopyTo(XCol);
                    posROI_crudo.Col(X).Split()[2].CopyTo(ZCol);
                    ZCol = ZCol.Select(x => x * 0).ToArray();
                    XCol = XCol.Zip(ZCol, (x, y) => x + y).Where(x => !float.IsNaN(x)).ToArray();
                    def.posXmm = XCol.Length > 0 ? XCol.Average() : float.NaN;
                    if (double.IsNaN(def.posXmm)) def.posYmm = float.NaN;
                }
                if (double.IsNaN(def.posXmm))
                {
                    datosDef = datosDef.Append(def).ToArray();
                    continue;
                }

                // Diámetro en píxeles
                def.diampx = (int)Math.Sqrt(
                    marcos_px[i].Size.Width * marcos_px[i].Size.Width +
                    marcos_px[i].Size.Height * marcos_px[i].Size.Height);

                // (Tu cálculo de vertices_mm, alto/ancho, diámetro mm, etc. se mantiene igual)
                // Importante: si limitabas el diam mm usando una inclinación del plano,
                // ahora la cota es 0 global → puedes eliminar ese ajuste o usar el gradiente global si lo guardaste.
                Point[] vertices_px = new Point[4]; vertices_px[0] = new Point(marcos_px[i].X, marcos_px[i].Y);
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
                    
                    int Y = vertices_px[j].Y; if (Y < 0) Y = 0; 
                    if (Y > posROI_crudo.Rows - 1) Y = posROI_crudo.Rows - 1;
                    
                    posROI_crudo.Row(Y).Col(X).CopyTo(valor); 
                    vertices_mm[j] = new Point3f();
                    vertices_mm[j].x = valor[0]; 
                    vertices_mm[j].y = valor[1]; 
                    if (!float.IsNaN(valor[2])) vertices_mm[j].z = valor[2]; 
                    else 
                    { 
                        // Sustituimos la Z por la media de la columna
                        vertices_mm[j].z = 0.0f; 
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
                ptosMed[0] = new Point3f( (vertices_mm[0].x + vertices_mm[1].x) / 2, (vertices_mm[0].y + vertices_mm[1].y) / 2, (vertices_mm[0].z + vertices_mm[1].z) / 2); 
                ptosMed[1] = new Point3f( (vertices_mm[1].x + vertices_mm[2].x) / 2, (vertices_mm[1].y + vertices_mm[2].y) / 2, (vertices_mm[1].z + vertices_mm[2].z) / 2); 
                ptosMed[2] = new Point3f( (vertices_mm[2].x + vertices_mm[3].x) / 2, (vertices_mm[2].y + vertices_mm[3].y) / 2, (vertices_mm[2].z + vertices_mm[3].z) / 2); 
                ptosMed[3] = new Point3f( (vertices_mm[3].x + vertices_mm[0].x) / 2, (vertices_mm[3].y + vertices_mm[0].y) / 2, (vertices_mm[3].z + vertices_mm[0].z) / 2); 
                // Sacamos distancias de puntos medios a centro, suponiendo altura de centro como 
                // la media de la altura de los cuatro vertices.
                float posZcent = 0; 
                int div = 0; 
                for (int j = 0; j < vertices_mm.Length; j++) 
                {
                    if (!float.IsNaN(vertices_mm[j].z)) 
                    { 
                        posZcent += vertices_mm[j].z; div++; 
                    } 
                } 
                if (div != 0) posZcent /= div; 
                
                double MaxDstPtoMed = 0; 
                double MinDstPtoMed = double.MaxValue; 
                for (int j = 0; j < ptosMed.Length; j++) 
                { 
                    double temp = dstPtos3D_Cart( new Point3f((float)def.posXmm, (float)def.posYmm, posZcent), ptosMed[j]); 
                    if (temp > MaxDstPtoMed) MaxDstPtoMed = temp; 
                    if (temp < MinDstPtoMed) MinDstPtoMed = temp; 
                } 
                // Si ha habido alguna distancia valida, se estima el diametro
                if (MaxDstPtoMed != 0 && MinDstPtoMed != double.MaxValue) 
                    def.diammm = (MaxDstPtoMed + MinDstPtoMed) / 2 * 2; else def.diammm = 0; 
                // Se limita el valor máximo del diametro al escalado por pixeles, 
                // teniendo en cuenta la inclinación del plano
                float escalaDiametro = (float)(def.diampx * Math.Sqrt(AnalisCandCart_areaPixel));
                if (def.diammm > escalaDiametro) 
                    def.diammm = escalaDiametro;

                // Profundidad final (tu lógica)
                def.prof = datosZonas.Max(x => x.profundidad);
                if (def.prof < 0) def.prof = datosZonas.Min(x => x.profundidad);
                def.prof = def.prof * 1000f; // Convertimos a micras


                datosDef = datosDef.Append(def).ToArray();

                GC.Collect();
            }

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
                case 0:
                case 3:
                case 4:
                case 1:
                    calibracion.load(EXEN_Conexion.CalibracionP1_path);
                    break;
                case 5:
                case 6:
                case 7:
                case 2:
                    calibracion.load(EXEN_Conexion.CalibracionP2_path);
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

        public static void ExportaDatosDiscos(ulong ID)
        {
            string pathCSV = DirectorioGuardado + "\\Resultados.csv";
#if OFFLINE
            pathCSV = aux.pathResultadosDebug + "\\Resultados.csv";
#endif
            int idx = result.Select(x => x.ID).ToList().IndexOf((ulong)ID);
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

        private static Mat NivelarPlano(Mat Z, int xIni, int xFin)
        {
            // A 32F y convertir a Image<Gray,float> para acceso seguro por índice
            Mat Z32 = new Mat();
            Z.ConvertTo(Z32, DepthType.Cv32F);
            var img = Z32.ToImage<Gray, float>();

            int rows = img.Height;
            int cols = img.Width;

            xIni = Math.Max(0, xIni);
            xFin = Math.Min(cols - 1, xFin);
            if (xFin <= xIni) return Z32.Clone();

            // Muestreo para LS (ajusta si necesitas más precisión/velocidad)
            const int stepY = 20;
            const int stepX = 8;

            double[] AtA = new double[9]; // 3x3
            double[] Atb = new double[3]; // 3x1
            int count = 0;

            for (int y = 0; y < rows; y += stepY)
            {
                for (int x = xIni; x <= xFin; x += stepX)
                {
                    float z = img.Data[y, x, 0];
                    if (float.IsNaN(z) || float.IsInfinity(z)) continue;

                    double ax = x, ay = y, a1 = 1.0, bz = z;

                    // AtA += a^T a
                    AtA[0] += ax * ax; AtA[1] += ax * ay; AtA[2] += ax * a1;
                    AtA[3] += ay * ax; AtA[4] += ay * ay; AtA[5] += ay * a1;
                    AtA[6] += a1 * ax; AtA[7] += a1 * ay; AtA[8] += a1 * a1;

                    // Atb += a^T b
                    Atb[0] += ax * bz;
                    Atb[1] += ay * bz;
                    Atb[2] += a1 * bz;

                    count++;
                }
            }

            if (count < 10)
            {
                // No hay puntos suficientes para ajustar un plano, devuelve copia
                var fallback = Z32.Clone();
                img.Dispose(); Z32.Dispose();
                return fallback;
            }

            // Construir matrices Emgu para resolver (A^T A) p = A^T b
            var M = new Emgu.CV.Matrix<double>(3, 3);
            M.Data[0, 0] = AtA[0]; M.Data[0, 1] = AtA[1]; M.Data[0, 2] = AtA[2];
            M.Data[1, 0] = AtA[3]; M.Data[1, 1] = AtA[4]; M.Data[1, 2] = AtA[5];
            M.Data[2, 0] = AtA[6]; M.Data[2, 1] = AtA[7]; M.Data[2, 2] = AtA[8];

            var v = new Emgu.CV.Matrix<double>(3, 1);
            v.Data[0, 0] = Atb[0];
            v.Data[1, 0] = Atb[1];
            v.Data[2, 0] = Atb[2];

            var Minv = new Emgu.CV.Matrix<double>(3, 3);
            double det = CvInvoke.Invert(M, Minv, DecompMethod.LU);
            if (Math.Abs(det) < 1e-12)
            {
                var fallback = Z32.Clone();
                img.Dispose(); Z32.Dispose();
                M.Dispose(); v.Dispose(); Minv.Dispose();
                return fallback;
            }

            var p = new Emgu.CV.Matrix<double>(3, 1);
            CvInvoke.Gemm(Minv, v, 1.0, new Emgu.CV.Matrix<double>(3, 1), 0.0, p); // p = Minv * v

            double a = p.Data[0, 0];
            double b = p.Data[1, 0];
            double c = p.Data[2, 0];

            // Restar plano a toda la imagen
            var outImg = new Image<Gray, float>(cols, rows);
            for (int y = 0; y < rows; y++)
            {
                for (int x = 0; x < cols; x++)
                {
                    float z = img.Data[y, x, 0];
                    if (float.IsNaN(z) || float.IsInfinity(z))
                    {
                        outImg.Data[y, x, 0] = z;
                    }
                    else
                    {
                        double plane = a * x + b * y + c;
                        outImg.Data[y, x, 0] = (float)(z - plane);
                    }
                }
            }

            Mat Zlev = outImg.Mat.Clone(); // Clonar para no depender del ciclo de vida de outImg

            // Limpieza
            img.Dispose(); Z32.Dispose();
            M.Dispose(); v.Dispose(); Minv.Dispose(); p.Dispose();
            outImg.Dispose();

            return Zlev;
        }

        // src: imagen base (por ejemplo tu CapturaGradientes ya binarizada o a punto de binarizar)
        // ZonasPlanas: salida con los componentes válidos (máscara 0/255)
        // x1a,x1b,x2a,x2b: límites de columna de las dos zonas [inclusivos]
        // areaMinFrac: fracción mínima de área respecto al área total de las dos franjas (0..1)
        private static void MascaraDosZonasYArea(Mat src, out Mat ZonasPlanas,
            int x1a, int x1b, int x2a, int x2b,
            double areaMinFrac)
        {
            if (src == null || src.IsEmpty) throw new ArgumentException("src vacío");
            int rows = src.Rows, cols = src.Cols;

            // Normaliza y ordena límites
            x1a = Math.Max(0, Math.Min(cols - 1, x1a));
            x1b = Math.Max(0, Math.Min(cols - 1, x1b));
            x2a = Math.Max(0, Math.Min(cols - 1, x2a));
            x2b = Math.Max(0, Math.Min(cols - 1, x2b));
            if (x1a > x1b) (x1a, x1b) = (x1b, x1a);
            if (x2a > x2b) (x2a, x2b) = (x2b, x2a);

            // 1) Máscara de columnas (dos franjas)
            Mat maskX = Mat.Zeros(rows, cols, DepthType.Cv8U, 1);
            CvInvoke.Rectangle(maskX, new Rectangle(x1a, 0, x1b - x1a + 1, rows), new MCvScalar(255), -1);
            CvInvoke.Rectangle(maskX, new Rectangle(x2a, 0, x2b - x2a + 1, rows), new MCvScalar(255), -1);

            // 2) Asegura 8U y binaria (0/255) antes de ConnectedComponents
            Mat src8 = new Mat();
            if (src.Depth != DepthType.Cv8U)
                src.ConvertTo(src8, DepthType.Cv8U);
            else
                src8 = src.Clone();

            // Si todavía no está binaria, umbraliza (ajusta el umbral si procede)
            // Si ya viene binaria, puedes comentar esta línea.
            CvInvoke.Threshold(src8, src8, 127, 255, ThresholdType.Binary);

            // 3) Aplica máscara de columnas
            Mat masked = new Mat();
            CvInvoke.BitwiseAnd(src8, maskX, masked);

            // (Opcional) limpieza morfológica ligera dentro de las franjas
            // var k = CvInvoke.GetStructuringElement(ElementShape.Rectangle, new Size(3,3), new Point(-1,-1));
            // CvInvoke.MorphologyEx(masked, masked, MorphOp.Open, k, new Point(-1,-1), 1, BorderType.Default, new MCvScalar());

            // 4) Componentes conectados
            Mat labels = new Mat();     // CV_32S
            Mat stats = new Mat();     // CV_32S [Left,Top,Width,Height,Area]
            int num = CvInvoke.ConnectedComponentsWithStats(masked, labels, stats, new Mat(), LineType.EightConnected, DepthType.Cv32S);

            // 5) Área mínima relativa a las franjas (no a toda la imagen)
            long areaFranjas = (long)rows * ((x1b - x1a + 1) + (x2b - x2a + 1));
            int areaMinPx = (int)Math.Max(1, areaMinFrac * areaFranjas);

            // 6) Construye la máscara final con los componentes cuyo área >= área mínima
            ZonasPlanas = Mat.Zeros(rows, cols, DepthType.Cv8U, 1);
            for (int i = 1; i < num; i++) // i=0 es el fondo
            {
                int[] area = new int[1];
                // Columna 4 es AREA
                stats.Row(i).Col(4).CopyTo(area);
                if (area[0] >= areaMinPx)
                {
                    using (Mat compMask = new Mat())
                    {
                        CvInvoke.InRange(labels,
                            new ScalarArray(new MCvScalar(i)),
                            new ScalarArray(new MCvScalar(i)),
                            compMask);

                        CvInvoke.BitwiseOr(compMask, ZonasPlanas, ZonasPlanas);
                    }
                }
            }

            // Limpieza
            maskX.Dispose(); src8.Dispose(); masked.Dispose(); labels.Dispose(); stats.Dispose();
        }

        private static (double a, double b, double c) FitPlaneLeastSquares(Mat zFloat32, int stride = 4)
        {
            if (zFloat32.Depth != DepthType.Cv32F || zFloat32.NumberOfChannels != 1)
                throw new ArgumentException("Se espera Mat CV_32F monocanal.");

            int H = zFloat32.Rows;
            int W = zFloat32.Cols;

            float[] z = MatToFloatArray(zFloat32);

            // Recolectar muestras válidas
            var xs = new List<double>();
            var ys = new List<double>();
            var zs = new List<double>();

            for (int y = 0; y < H; y += stride)
            {
                int rowOff = y * W;
                for (int x = 0; x < W; x += stride)
                {
                    float val = z[rowOff + x];
                    if (!float.IsNaN(val))
                    {
                        xs.Add(x);
                        ys.Add(y);
                        zs.Add(val);
                    }
                }
            }

            int n = zs.Count;
            if (n < 3)
            {
                // Degenerado: devuelve plano nulo
                return (0.0, 0.0, 0.0);
            }

            // A (n x 3) y B (n x 1) en CV_64F
            using (var A = new Mat(n, 3, DepthType.Cv64F, 1))
            using (var B = new Mat(n, 1, DepthType.Cv64F, 1))
            using (var X = new Mat(3, 1, DepthType.Cv64F, 1))
            {
                double[] Adata = new double[n * 3];
                double[] Bdata = new double[n];

                for (int i = 0; i < n; i++)
                {
                    Adata[i * 3 + 0] = xs[i];
                    Adata[i * 3 + 1] = ys[i];
                    Adata[i * 3 + 2] = 1.0;
                    Bdata[i] = zs[i];
                }

                Marshal.Copy(Adata, 0, A.DataPointer, Adata.Length);
                Marshal.Copy(Bdata, 0, B.DataPointer, Bdata.Length);

                // Resolver A*X = B (SVD es robusto)
                CvInvoke.Solve(A, B, X, DecompMethod.Svd);

                double[] Xdata = new double[3];
                Marshal.Copy(X.DataPointer, Xdata, 0, 3);
                return (Xdata[0], Xdata[1], Xdata[2]);
            }
        }

        /// <summary>
        /// Convierte un Mat CV_32F, 1 canal, a float[] (sin unsafe).
        /// </summary>
        private static float[] MatToFloatArray(Mat m)
        {
            if (m.Depth != DepthType.Cv32F || m.NumberOfChannels != 1)
                throw new ArgumentException("Se espera Mat CV_32F monocanal.");

            int count = m.Rows * m.Cols;
            var data = new float[count];
            Marshal.Copy(m.DataPointer, data, 0, count);
            return data;
        }

        /// <summary>
        /// Copia un float[] a un Mat CV_32F, 1 canal (sin unsafe).
        /// </summary>
        private static void FloatArrayToMat(float[] data, Mat dst)
        {
            if (dst.Depth != DepthType.Cv32F || dst.NumberOfChannels != 1)
                throw new ArgumentException("Se espera Mat CV_32F monocanal.");
            if (data.Length != dst.Rows * dst.Cols)
                throw new ArgumentException("Tamaño de array != tamaño del Mat.");

            Marshal.Copy(data, 0, dst.DataPointer, data.Length);
        }
    }
}
