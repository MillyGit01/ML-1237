using AT.cx.NET;
using Inspeccion_de_poros;
using System;
using System.Linq;
using System.Security.Policy;
using System.Threading;
using System.Windows.Forms;

namespace EXEN
{
    public class EXEN_Conexion
    {
        // Variables de configuración

        // Calibraciones
        public static string CalibracionP1_path = "C:\\Recursos\\01_Laseres\\04_Calibraciones\\21312688\\CalibrationFactory.xml";
        public static string CalibracionP2_path = "C:\\Recursos\\01_Laseres\\04_Calibraciones\\21312689\\CalibrationFactory.xml";
        public static string CalibracionP3_path = "C:\\Recursos\\01_Laseres\\04_Calibraciones\\-51U1\\CalibrationUser.xml";
        public static string CalibracionP4_path = "C:\\Recursos\\01_Laseres\\04_Calibraciones\\-51U1\\CalibrationUser.xml";
        public static string CalibracionP5_path = "C:\\Recursos\\01_Laseres\\04_Calibraciones\\-51U1\\CalibrationUser.xml";

        /// <summary>
        /// Vector que almacena los perfilómetros encontrados en red
        /// </summary>
        private static STD_vector_DeviceInfoList _VectorPerfilometros = new STD_vector_DeviceInfoList(5);
        /// <summary>
        /// Bandera que señala si hay alguna conexión activa con los perfilómetros.
        /// </summary>
        /// 
        public static Device[] PerfilometrosConectados { get; set; } = new Device[2];
        public static bool PerfilometrosOnline = false;
        public static bool[] EstadoPerfilometros = new bool[2];
        public static string[] Perf_URIs = new string[]
        {      
            //Perfilometro Oficina
            //"gev://192.168.0.250/?mac=70-b3-d5-34-5b-01&nif=60-CF-84-AB-D6-6A",
            //Perfilometros L1237
            "gev://192.168.100.52/?mac=70-b3-d5-02-8e-17&nif=60-CF-84-AB-D6-6A",
            "gev://192.168.100.51/?mac=70-b3-d5-02-8e-18&nif=60-CF-84-AB-D6-6A"

        };
        public static string[] Perf_URIs_filter = new string[]
        {
            //Perfilometro Oficina
            //"filter://192.168.0.250",
            //Perfilometros L1237
            "filter://192.168.100.52",
            "filter://192.168.100.51"
            
            
        };
        static ThreadStart ComprobarConexion_ThStart = new ThreadStart(() =>
        {
            bool online = true;

            // Buscamos dispositivos
            for (int i = 0; i < Perf_URIs_filter.Length; i++)
            {
                //STD_vector_DeviceInfoList PerfilometrosOnline = DeviceFactory.findDevices(Perf_URIs_filter[i], 500);

                if (PerfilometrosConectados[i] != null && PerfilometrosConectados[i].isOpen())
                    EstadoPerfilometros[i] = true;
                else
                    EstadoPerfilometros[i] = false;

                online &= EstadoPerfilometros[i];
            }

            PerfilometrosOnline = online;

        });
        static Thread ComprobarConexion_Th = new Thread(ComprobarConexion_ThStart);

        public static void ConectarPerfilometrosBackGround()
        {
            Thread[] ConectarPerfilometros = new Thread[PerfilometrosConectados.Length];

            for (int i = 0; i < PerfilometrosConectados.Length; i++)
            { 
                int indiceLocal = i;
                ConectarPerfilometros[i] = new Thread(() =>
                {
                    try
                    {
                        //var devList = DeviceFactory.findDevices();

                        //var cam = DeviceFactory.openDevice(devList[0].deviceURI);

                        if (PerfilometrosConectados[indiceLocal] == null ||
                        !PerfilometrosConectados[indiceLocal].isOpen())
                        {
                            PerfilometrosConectados[indiceLocal] =
                            DeviceFactory.openDevice(Perf_URIs[indiceLocal]);

                            if (PerfilometrosConectados[indiceLocal].isOpen())
                            {
                                try
                                {
                                    EXEN_Configuracion.ActualizarConfiguracionPerfilometros(indiceLocal + 1);
                                }
                                catch (Exception ex)
                                {
                                    aux.AnadirAlarma("Excepción capturada actualizando configuracion de perfilómetro " + (indiceLocal + 1) + ": " + ex.Message);
                                };
                            }
                        }
                    }
                    catch (Exception e)
                    {
                        if (e.Message != "cx_openDevice :failed")
                        {
                            aux.AnadirAlarma("Excepción capturada conectándose al perfilómetro " + (indiceLocal + 1) + ": " + e.Message);
                        }
                    };
                });
            }

            for (int i = 0; i < ConectarPerfilometros.Length; i++) ConectarPerfilometros[i].Start();
            for (int i = 0; i < ConectarPerfilometros.Length; i++) ConectarPerfilometros[i].Join(100);
        }


        /// <summary>
        /// Comprueba si hay conexión con algún perfilometro
        /// </summary>
        /// <param name="PerfilometrosActivos">Lista de perfilómetros para comprobar su conexión</param>
        /// <returns>True si hay alguna conexión establecida</returns>
        public static void ComprobarConexion()
        {
            if (!ComprobarConexion_Th.IsAlive)
            {
                ComprobarConexion_Th = new Thread(ComprobarConexion_ThStart);
                ComprobarConexion_Th.Start();
            }
        }

        /// <summary>
        /// Se realiza la conexión al Perfilómetro indicado
        /// </summary>
        /// <param name="Perfilometro"></param>
        /// <param name="indiceComboBox"></param>
        /// <param name="IP"></param>
        /// <param name="URI"></param>
        /// <param name="deviceUserID"></param>
        /// <exception cref="Exception"></exception>
        public static void ConectarPerfilometro(ref Device Perfilometro, int indiceComboBox, string IP, string URI, string deviceUserID)
        {
            // Comporbamos que haya una IP seleccioanda para el perfilómetro
            if (indiceComboBox >= 0)
            {
                // Probamos
                try
                {
                    // Comporbamos que no sea nulo el puntero y si este está abierto
                    if (Perfilometro != null && Perfilometro.isOpen())
                        // Si está abierto, se cierra
                        Perfilometro.close();

                    // Nos conectamos al perfilómetro
                    Perfilometro = DeviceFactory.openDevice(URI);
                }
                // Capturamos excepciones producidas
                catch (Exception e)
                {
                    aux.AnadirAlarma("Excepción capturada conectándose al perfilómetro con IP " + IP + ": " + e.Message);
                }

                // Comprobamos si está abierto
                if (Perfilometro != null && Perfilometro.isOpen())
                {

                    // Cargamos calibracion a perfilómetro
                    try
                    {
                        CargarCalibracion(Perfilometro, "");

                    }
                    catch (Exception e)
                    {
                        aux.AnadirAlarma("Excepción capturada cargando la calibración al perfilómetro con IP " + IP + ": " + e.Message);
                    }


                    // Actualizamos bandera
                    PerfilometrosOnline = true;
                }
            }

        }

        /// <summary>
        /// Se realiza la desconexion del perfilometro
        /// </summary>
        /// <param name="Perfilometro"></param>
        /// <param name="IP"></param>
        /// <param name="Nombre"></param>
        /// <param name="EstadoConexion"></param>
        public static void DesconectarPerfilometro(ref Device Perfilometro, ComboBox IP, Label Nombre, Label EstadoConexion)
        {
            // Intentamos la desconexión
            try
            {
                // Comporbamos que no sea nulo el puntero y si este está abierto
                if (Perfilometro != null && Perfilometro.isOpen())
                {
                    // Lo cerramos
                    Perfilometro.close();

                    if (Perfilometro != null && !Perfilometro.isOpen())
                    {
                        // Reseteamos el nombre
                        switch (Nombre.Name)
                        {
                            case "Conex_Tabla_Lbl_P1":
                                Nombre.Text = "PUESTO 1 PERFILÓMETRO 1";
                                break;
                            case "Conex_Tabla_Lbl_P2":
                                Nombre.Text = "PUESTO 1 PERFILÓMETRO 2";
                                break;
                            case "Conex_Tabla_Lbl_P3":
                                Nombre.Text = "PUESTO 1 PERFILÓMETRO 3";
                                break;
                            case "Conex_Tabla_Lbl_P4":
                                Nombre.Text = "PUESTO 2 PERFILÓMETRO 1";
                                break;
                            case "Conex_Tabla_Lbl_P5":
                                Nombre.Text = "PUESTO 2 PERFILÓMETRO 2";
                                break;
                        }

                        // Actualizamos el estado de conexión
                        EstadoConexion.Text = "DESCONECTADO";
                        EstadoConexion.BackColor = System.Drawing.Color.Gray;
                    }
                }
            }
            // Capturamos excepciones producidas
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción capturada desconectándose del perfilómetro con IP " + IP + ": " + e.Message);
            }
        }

        /// <summary>
        /// Carga la calibracion del archivo al perfilómetro
        /// </summary>
        /// <param name="Perfilometro"></param>
        /// <param name="UbicacionArchivo"></param>
        public static void CargarCalibracion(Device Perfilometro, string UbicacionArchivo)
        {
            Variant valor = 0;
            Calib calibracion = new Calib();

            // Cargamos y actualizamos la calibración a usar
            Perfilometro.getParam("Std::DeviceUserID", valor);
            switch ((string)valor)
            {
                case "-50U1":
                    calibracion.load(CalibracionP1_path);
                    break;

                case "-51U1":
                    calibracion.load(CalibracionP2_path);
                    break;

                case "-52U1":
                    calibracion.load(CalibracionP3_path);
                    break;

                case "-60U1":
                    calibracion.load(CalibracionP4_path);
                    break;

                case "-61U1":
                    calibracion.load(CalibracionP5_path);
                    break;

                default:
                    AT_Common.downloadCalib(Perfilometro, calibracion);
                    break;
            }


            // Aqui lo de update calib
            AT_Common.updateCalibC6(Perfilometro, calibracion, 0);

            // Forzamos la actualización del caché para que no se actualice en la prmiera captura
            calibracion.setParam(cx_3d_calib_param_t.CX_3D_PARAM_METRIC_CACHE_MODE, 1);
        }



    }
}
