using AT.cx.NET;
using System;
using System.Windows.Forms;
using System.Runtime.InteropServices;
using System.Numerics;
using System.Collections.Generic;
using System.Runtime.CompilerServices;
using Inspeccion_de_poros;
using System.Linq;
using System.Web.UI.WebControls;
using System.Threading;
using System.IO;

namespace EXEN
{
    public class EXEN_Configuracion
    {

        public static string[] Parametros = new string[]
        {
            "Std::AcquisitionFrameCount",
            "Std::Height",
            "Std::TriggerDivider",
            "Std::ExposureTime",
            "Std::LightBrightness",
            "Cust::AoiHeight", 
            "Cust::AoiOffsetY", 
            "Cust::FramePeriod"
        };


        public static SemaphoreSlim semafAccesoConfigPerfs = new SemaphoreSlim(1);

        public static DatosParam[] DatosParametros;

        // Estructura para los datos de cada parametro
        public struct DatosParam
        {
            public string Nombre;              // String con el que accedemos al parámetro

            public int ValorIntLeido;                // Valor del parámetro si es Int
            public string ValorEnumLeido;            // Valor del parámetro si es Enumeracion
            public float ValorFloatLeido;            // Valor del parámetro si es Float  
            public string ValorStrLeido;             // Valor del parámetro si es String
            public bool ValorBoolLeido;              // Valor del parámetro si es Bool

            public int ValorIntEscrito;               
            public string ValorEnumEscrito;            
            public float ValorFloatEscrito;              
            public string ValorStrEscrito;             
            public bool ValorBoolEscrito;

            public bool ValorEscritoOK;         // Almacena la validez del dato escrito

            public cx_param_type_t EnumTipo;                // Tipo de dato que es

            public long[] RangoInt;             // El valor Min, max e incremento si es Int
            public double[] RangoFloat;         // El valor Min, max e incremento si es Float
            public int StrLength;              // Máx caracteres si es String
            public long[] EnumValores;          // Si es una enumeracion de int, los valores que puede tomar

            public string Descripcion;         // Descripcion del paramtero

            public string ToolTip;             // cadena de caracteres con el "tooltip"

            public cx_param_access_mode ModoAcceso;
                                        // Modo de acceso al parametro

            public string[] EnumOpciones;  // Si es una enumeracion, una cadena de caracteres "null separated" con los posibles valores

            public cx_param_representation Representacion;
                                        // Modo de representación adecuado para el parámetro

            public string Unidad;              // Unidades del parámetro

            public cx_param_float_notations FloatNotacion;
                                        // Notacion del valor si este es float

            public int FloatPrecision;         // Precision del valor si este es float

            public string NombreParametroAT;   // Nombre del parametro según AT

            public bool EsSelector;

        }


        /// <summary>
        /// Función para descargar los parámetros de un perfilometro en la aplicacion.
        /// </summary>
        /// <param name="Perfilometro"></param>
        /// <param name="DatosParametros"></param>
       public static int DescargarParametros (Device Perfilometro, string[] Parametros)
        {
            // primero comprobamos que la conexion con el perfilometro esta okey
            if (Perfilometro == null || !(Perfilometro.isOpen()))
            {
                aux.AnadirAlarma("Se ha seleccioando un perfilómetro para descargar su configuracion con el que no hay conexión");

                return -1;
            }

            // inicializamos variables
            bool ExcpecionGenerada = false;
            DatosParametros = new DatosParam[Parametros.Length];

            //recorremos el vector de Parametros para ir recogiendo su valor y datos
            for (int i = 0; i < Parametros.Length; i++)
            {
                // inicializamos variables
                Variant valor = 0;

                // Guardamos el nombre de búsqueda del parámetro
                DatosParametros[i].Nombre = Parametros[i];

                // recogemos el tipo de dato que es
                try
                {
                    Perfilometro.getParamInfo(cx_param_info.CX_PARAM_INFO_TYPE, Parametros[i], valor);
                    DatosParametros[i].EnumTipo = (cx_param_type_t)(int)valor;
                }
                catch (Exception e)
                {
                    string mnsj = String.Concat(e.Message, "\n\tParámetro: ", Parametros[i], "\n\tRecogiendo: EnumTipo");

                    Perfilometro.getParam("Std::DeviceUserID", valor);
                    aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro" + valor.ToString() + ": " + mnsj);
                    ExcpecionGenerada = true;
                }

                // recogemos el valor del parámetro
                try
                {   
                    valor = 0;
                    Perfilometro.getParam(Parametros[i], valor);
                    switch (DatosParametros[i].EnumTipo)
                    {
                        case cx_param_type_t.CX_PARAM_INTEGER:
                            DatosParametros[i].ValorIntLeido = (int)valor;
                            DatosParametros[i].ValorIntEscrito = (int)valor;
                            break;

                        case cx_param_type_t.CX_PARAM_BOOLEAN:
                            DatosParametros[i].ValorBoolLeido = (bool)valor;
                            DatosParametros[i].ValorBoolEscrito = (bool)valor;
                            break;

                        case cx_param_type_t.CX_PARAM_COMMAND:
                            DatosParametros[i].ValorStrLeido = (string)valor;
                            DatosParametros[i].ValorStrEscrito = (string)valor;
                            break;

                        case cx_param_type_t.CX_PARAM_FLOAT:
                            DatosParametros[i].ValorFloatLeido = (float)valor;
                            DatosParametros[i].ValorFloatEscrito = (float)valor;
                            break;

                        case cx_param_type_t.CX_PARAM_STRING:
                            DatosParametros[i].ValorStrLeido = (string)valor;
                            DatosParametros[i].ValorStrEscrito = (string)valor;
                            break;

                        case cx_param_type_t.CX_PARAM_CATEGORY:
                            DatosParametros[i].ValorStrLeido = (string)valor;
                            DatosParametros[i].ValorStrEscrito = (string)valor;
                            break;

                        case cx_param_type_t.CX_PARAM_ENUM:
                            DatosParametros[i].ValorEnumLeido = (string)valor;
                            DatosParametros[i].ValorEnumEscrito = (string)valor;
                            break;

                        default:
                            DatosParametros[i].ValorIntLeido = (int)valor;
                            DatosParametros[i].ValorIntEscrito = (int)valor;
                            aux.AnadirAlarma("Se ha recibido un parámetro de tipo desconcido descargando configuración de perfilómetro");
                            break;

                    }
                }
                catch (Exception e)
                {
                    string mnsj = String.Concat(e.Message, "\n\tParámetro: ", Parametros[i], "\n\tRecogiendo: Valor de parámetro");
                    Perfilometro.getParam("Std::DeviceUserID", valor);
                    aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro " + (string)valor + ": " + mnsj);
                    ExcpecionGenerada = true;
                }

                // recogemos su rango
                try
                {
                    valor = 0;
                    Perfilometro.getParamInfo(cx_param_info.CX_PARAM_INFO_RANGE, Parametros[i], valor);
                    switch (DatosParametros[i].EnumTipo)
                    {
                        case cx_param_type_t.CX_PARAM_INTEGER:
                            valor.get(ref DatosParametros[i].RangoInt);
                            break;

                        case cx_param_type_t.CX_PARAM_FLOAT:
                            valor.get(ref DatosParametros[i].RangoFloat);
                            break;

                        case cx_param_type_t.CX_PARAM_STRING:
                            valor.get(ref DatosParametros[i].StrLength);
                            break;

                        case cx_param_type_t.CX_PARAM_ENUM:
                            valor.get(ref DatosParametros[i].EnumValores);
                            break;

                        default:

                            break;

                    }
                }
                catch (Exception e)
                {
                    string mnsj = String.Concat(e.Message, "\n\tParámetro: ", Parametros[i], "\n\tRecogiendo: Rango de valores");
                    Perfilometro.getParam("Std::DeviceUserID", valor);
                    aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro " + (string)valor + ": " + mnsj);
                    ExcpecionGenerada = true;
                }

                // recogemos su descripción
                try
                {
                    valor = 0;
                    Perfilometro.getParamInfo(cx_param_info.CX_PARAM_INFO_DESCRIPTION, Parametros[i], valor);
                    DatosParametros[i].Descripcion = (string)valor;
                }
                catch (Exception e)
                {
                    string mnsj = String.Concat(e.Message, "\n\tParámetro: ", Parametros[i], "\n\tRecogiendo: Descripción");
                    Perfilometro.getParam("Std::DeviceUserID", valor);
                    aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro " + (string)valor + ": " + mnsj);
                    ExcpecionGenerada = true;
                }

                // recogemos su "tooltip"
                try
                {
                    valor = 0;
                    Perfilometro.getParamInfo(cx_param_info.CX_PARAM_INFO_TOOLTIP, Parametros[i], valor);
                    DatosParametros[i].ToolTip = (string)valor;
                }
                catch (Exception e)
                {
                    string mnsj = String.Concat(e.Message, "\n\tParámetro: ", Parametros[i], "\n\tRecogiendo: \"ToolTip\"");
                    Perfilometro.getParam("Std::DeviceUserID", valor);
                    aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro " + (string)valor + ": " + mnsj);
                    ExcpecionGenerada = true;
                }

                // recogemos su modo de acceso
                try
                {
                    valor = 0;
                    Perfilometro.getParamInfo(cx_param_info.CX_PARAM_INFO_ACCESSS_MODE, Parametros[i], valor);
                    DatosParametros[i].ModoAcceso = (cx_param_access_mode)(int)valor;
                }
                catch (Exception e)
                {
                    string mnsj = String.Concat(e.Message, "\n\tParámetro: ", Parametros[i], "\n\tRecogiendo: Modo de acceso");
                    Perfilometro.getParam("Std::DeviceUserID", valor);
                    aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro " + (string)valor + ": " + mnsj);
                    ExcpecionGenerada = true;
                }

                // si es enum, recogemos los nombres de las enumeraciones
                if (DatosParametros[i].EnumTipo == cx_param_type_t.CX_PARAM_ENUM)
                {

                    try
                    {
                        // Recogemos los datos
                        valor = 0;
                        STD_vector_string OpcionesTemp = new STD_vector_string { "" };
                        Perfilometro.getParamInfo(cx_param_info.CX_PARAM_INFO_ENUM_VALID_SYMBOLS, Parametros[i], valor);
                        valor.get(OpcionesTemp);

                        DatosParametros[i].EnumOpciones = new string[OpcionesTemp.Count];
                        OpcionesTemp.CopyTo(DatosParametros[i].EnumOpciones);

                    }
                    catch (Exception e)
                    {
                        string mnsj = String.Concat(e.Message, "\n\tParámetro: ", Parametros[i], "\n\tRecogiendo: Nombre de enumeraciones");
                        Perfilometro.getParam("Std::DeviceUserID", valor);
                        aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro " + (string)valor + ": " + mnsj);
                        ExcpecionGenerada = true;
                    }
                }

                // si es int o float, recogemos modo de representacion adecuado
                if (DatosParametros[i].EnumTipo == cx_param_type_t.CX_PARAM_INTEGER || DatosParametros[i].EnumTipo == cx_param_type_t.CX_PARAM_FLOAT)
                {
                    try
                    {
                        valor = 0;
                        Perfilometro.getParamInfo(cx_param_info.CX_PARAM_INFO_REPRESENTATION, Parametros[i], valor);
                        DatosParametros[i].Representacion = (cx_param_representation)(int)valor;
                    }
                    catch (Exception e)
                    {
                        string mnsj = String.Concat(e.Message, "\nParámetro: ", Parametros[i], "\nRecogiendo: Modo representación");
                        Perfilometro.getParam("Std::DeviceUserID", valor);
                        aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro" + valor.ToString() + ": " + mnsj);
                        ExcpecionGenerada = true;
                    }
                }

                // si es int o float, recogemos la unidad
                if (DatosParametros[i].EnumTipo == cx_param_type_t.CX_PARAM_INTEGER || DatosParametros[i].EnumTipo == cx_param_type_t.CX_PARAM_FLOAT)
                {
                    try
                    {
                        valor = 0;
                        Perfilometro.getParamInfo(cx_param_info.CX_PARAM_INFO_UNIT, Parametros[i], valor);
                        DatosParametros[i].Unidad = (string)valor;
                    }
                    catch (Exception e)
                    {
                        string mnsj = String.Concat(e.Message, "\n\tParámetro: ", Parametros[i], "\n\tRecogiendo: Nombre unidad");
                        Perfilometro.getParam("Std::DeviceUserID", valor);
                        aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro " + (string)valor + ": " + mnsj);
                        ExcpecionGenerada = true;
                    }
                }

                // si es float, recogemos la notación del valor
                if (DatosParametros[i].EnumTipo == cx_param_type_t.CX_PARAM_FLOAT)
                {
                    try
                    {
                        valor = 0;
                        Perfilometro.getParamInfo(cx_param_info.CX_PARAM_INFO_FLOAT_NOTATION, Parametros[i], valor);
                        DatosParametros[i].FloatNotacion = (cx_param_float_notations)(int)valor;
                    }
                    catch (Exception e)
                    {
                        string mnsj = String.Concat(e.Message, "\n\tParámetro: ", Parametros[i], "\n\tRecogiendo: Notación de float");
                        Perfilometro.getParam("Std::DeviceUserID", valor);
                        aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro " + (string)valor + ": " + mnsj);
                        ExcpecionGenerada = true;
                    }
                }

                // si es float, recogemos la precisión del valor
                if (DatosParametros[i].EnumTipo == cx_param_type_t.CX_PARAM_FLOAT)
                {
                    try
                    {
                    valor = 0;
                    Perfilometro.getParamInfo(cx_param_info.CX_PARAM_INFO_FLOAT_PRECISION, Parametros[i], valor);
                    DatosParametros[i].FloatPrecision = (int)valor;
                    }
                    catch (Exception e)
                    {
                        string mnsj = String.Concat(e.Message, "\n\tParámetro: ", Parametros[i], "\n\tRecogiendo: Precision de Float");
                        aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro " + (string)valor + ": " + mnsj);
                        ExcpecionGenerada = true;
                    }
                }

                // recogemos el nombre del parametro que le da AT
                try
                {
                    valor = 0;
                    Perfilometro.getParamInfo(cx_param_info.CX_PARAM_INFO_DISPLAYNAME, Parametros[i], valor);
                    DatosParametros[i].NombreParametroAT = (string)valor;
                }
                catch (Exception e)
                {
                    string mnsj = String.Concat(e.Message, "\n\tParámetro: ", Parametros[i], "\n\tRecogiendo: Nombre de parámetro AT");
                    Perfilometro.getParam("Std::DeviceUserID", valor);
                    aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro " + (string)valor + ": " + mnsj);
                    ExcpecionGenerada = true;
                }

                // recogemos si es selector.
                try
                {
                    valor = 0;
                    Perfilometro.getParamInfo(cx_param_info.CX_PARAM_INFO_IS_SELECTOR, Parametros[i], valor);
                    DatosParametros[i].EsSelector = (bool)valor;
                }
                catch (Exception e)
                {
                    string mnsj = String.Concat(e.Message, "\n\tParámetro: ", Parametros[i], "\n\tRecogiendo: Si es selector");
                    Perfilometro.getParam("Std::DeviceUserID", valor);
                    aux.AnadirAlarma("Excepción no controlada descargando parámetro de perfilómetro " + (string)valor + ": " + mnsj);
                    ExcpecionGenerada = true;
                }

            }
            
            // Si ha habido excepciones, se notifica a la llamada
            if (ExcpecionGenerada) return 1;
            else return 0;
        }
        
        /// <summary>
        /// Función para cargar los parámetros de la aplicacion al perfilómetro.
        /// </summary>
        /// <param name="Perfilometro"></param>
        /// <param name="Datos"></param>
        /// <exception cref="Exception"></exception>
       private static void CargarParametros(Device Perfilometro, DatosParam[] Datos)
        {
            //Inicializamos variables globales
            Variant valor = 0;

            // Recorremos los datos para irles cargando
            for(int i = 0; i < Datos.Length; i++)
            {
                // Si el paráemtro es de sólo lectura, pasamos a la siguiente iteracion
                if (Datos[i].ModoAcceso == cx_param_access_mode.CX_PARAM_ACCESS_RO )
                    continue;
                

                // Cargamos el dato en Variant
                switch(Datos[i].EnumTipo)
                {
                    case cx_param_type_t.CX_PARAM_INTEGER:
                        valor.set(Datos[i].ValorIntEscrito);
                        break;

                    case cx_param_type_t.CX_PARAM_FLOAT:
                        valor.set(Datos[i].ValorFloatEscrito);
                        break;

                    case cx_param_type_t.CX_PARAM_STRING:
                        valor.set(Datos[i].ValorStrEscrito);
                        break;

                    case cx_param_type_t.CX_PARAM_ENUM:
                        valor.set(Datos[i].ValorEnumEscrito);
                        break;

                    case cx_param_type_t.CX_PARAM_BOOLEAN:
                        valor.set(Datos[i].ValorBoolEscrito);
                        break;

                    default:
                        throw new Exception("El tipo de " + Datos[i].NombreParametroAT + " no es Int, Float, String, Enum o Bool");
                }

                try
                {
                    Perfilometro.setParam(Datos[i].Nombre, valor);
                }
                catch (Exception e2)
                {
                    throw new Exception("Error al cargar " + Datos[i].NombreParametroAT + ":\n" + e2.Message);
                }
                
            }

            // Notificamos la finalización
            Console.WriteLine("Carga finalizada");

        }

        /// <summary>
        /// Función para descargar los parámetros de un perfilometro en un archivo
        /// </summary>
        /// <param name="Perfilometro"></param>
        /// <param name="UbicacionArchivo"></param>
        public static void DescargarParametrosArchivo(Device Perfilometro, string UbicacionArchivo)
        {
            try
            {
                Variant val = 0;
                Perfilometro.getParam("Std::DeviceUserID", val);
                UbicacionArchivo += "\\" + (string)val + "\\Featurebag.cfg";

                //Perfilometro.downloadFile("UserSetCurrent", UbicacionArchivo);
                Perfilometro.downloadFile("FeatureBag", UbicacionArchivo);
            }
            catch(Exception ep)
            {
                aux.AnadirAlarma("Excepción descargando parametros del perfilometro: " + ep.Message);
            }
           

        }

        public static void DescargarGCS(Device Perfilometro, string UbicacionArchivo)
        {
            Variant val = 0;
            Perfilometro.getParam("Std::DeviceUserID", val);
            UbicacionArchivo += "\\" + (string)val + "\\Device.gcs";

            string[] paramNames = File.ReadAllLines(UbicacionArchivo)
                .Where(line => line.Contains('='))
                .Select(line => line.Split('=')[0].Trim())
                .Select(raw => raw.Contains("::") ? raw.Split(new[] { "::" }, StringSplitOptions.None)[1] : raw)
                .Distinct()
                .ToArray();
            if (Perfilometro == null || paramNames == null || paramNames.Length == 0)
                return;

            try
            {
                using (var writer = new StreamWriter(UbicacionArchivo))
                {
                    foreach (var rawName in paramNames)
                    {
                        var name = rawName.Trim();
                        if (string.IsNullOrWhiteSpace(name))
                            continue;

                        try
                        {
                            Variant variant = 0;
                            Perfilometro.getParam(name, variant);

                            string prefix = name.StartsWith("Cust") ? "Cust::" : "Std::";
                            writer.WriteLine($"{prefix}{name} = \"{variant.ToString()}\"");
                        }
                        catch (Exception ex)
                        {
                            aux.AnadirAlarma($"Error leyendo parámetro '{name}': {ex.Message}");
                        }
                    }
                }

                aux.AnadirAlarma($"Archivo GCS guardado correctamente en: {UbicacionArchivo}");
                return;
            }
            catch (Exception ex)
            {
                aux.AnadirAlarma($"Error al guardar archivo GCS: {ex.Message}");
                return;
            }
        }

        /// <summary>
        /// Función para cargar los parámetros de un archivo al perfilómetro.
        /// </summary>
        /// <param name="Perfilometro"></param>
        /// <param name="UbicacionArchivo"></param>
        public static void CargarParametrosArchivo(Device Perfilometro, string UbicacionArchivo)
        {
            try
            {
                Variant val = 0;
                Perfilometro.getParam("Std::DeviceUserID", val);
                UbicacionArchivo += "\\" + (string)val + "\\FeatureBag.cfg";//"\\UserSetDefault";

                Perfilometro.uploadFile(UbicacionArchivo, "FeatureBag");
            }
            catch(Exception e) 
            {
                aux.AnadirAlarma("Excepcion cargando archivo en perfilometro: " + e.Message);
            }

        }
        public static void CargarGCS(Device Perfilometro, string UbicacionArchivo)
        {
            Variant val = 0;
            Perfilometro.getParam("Std::DeviceUserID", val);
            UbicacionArchivo += "\\" + (string)val + "\\Device.gcs";

            if (Perfilometro == null || !File.Exists(UbicacionArchivo))
                return;

            try
            {
                var lines = File.ReadAllLines(UbicacionArchivo);
                foreach (var line in lines)
                {
                    if (string.IsNullOrWhiteSpace(line) || !line.Contains("="))
                        continue;

                    var parts = line.Split('=');
                    var rawName = parts[0].Trim();
                    var rawValue = parts[1].Trim().Trim('"');

                    var paramName = rawName.Contains("::") ? rawName.Split(new[] { "::" }, StringSplitOptions.None)[1] : rawName;

                    try
                    {
                        // Usa el método setParam(string name, Variant value)
                        Perfilometro.setParam(paramName, new Variant(rawValue));
                    }
                    catch (Exception ex)
                    {
                        aux.AnadirAlarma($"No se pudo aplicar el parámetro '{paramName}': {ex.Message}");
                    }
                }

                aux.AnadirAlarma("Configuración del archivo GCS aplicada con éxito.");
                return;
            }
            catch (Exception ex)
            {
                aux.AnadirAlarma($"Error cargando archivo GCS: {ex.Message}");
                return;
            }
        }

        public static void ActualizarParametroFloat(int NumPerfilometro, string parametro, float valor)
        {
#if !OFFLINE
            int receta = Estados.Receta;
#else
            int receta = FormMenuPrincipal.Receta;
#endif

            if(EXEN_Conexion.PerfilometrosOnline)
            {
                DescargarParametros(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], Parametros);

                DatosParametros[Parametros.ToList().FindIndex(x => x == parametro)].ValorFloatEscrito = valor;

                CargarParametros(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], DatosParametros);
                DescargarParametrosArchivo(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);
                CargarParametrosArchivo(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);
                //DescargarGCS(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);
                //CargarGCS(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);
            }
        }
        
        public static void ActualizarParametroInt(int NumPerfilometro, string parametro, int valor)
        {
#if !OFFLINE
            int receta = Estados.Receta;
#else
            int receta = FormMenuPrincipal.Receta;
#endif
            if (EXEN_Conexion.PerfilometrosOnline)
            {
                DescargarParametros(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], Parametros);

                DatosParametros[Parametros.ToList().FindIndex(x => x == parametro)].ValorIntEscrito = valor;

                CargarParametros(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], DatosParametros);
                DescargarParametrosArchivo(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);
                CargarParametrosArchivo(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);
                //DescargarGCS(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);
                //CargarGCS(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);
            }
        }

        public static void ActualizarParametroInt(int NumPerfilometro, string[] parametros, int[] valores)
        {
#if !OFFLINE
            int receta = Estados.Receta;
#else
            int receta = FormMenuPrincipal.Receta;
#endif
            if (EXEN_Conexion.PerfilometrosOnline)
            {
                DescargarParametros(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], Parametros);

                for (int i = 0; i < parametros.Length && i < valores.Length; i++)
                    DatosParametros[Parametros.ToList().FindIndex(x => x == parametros[i])].ValorIntEscrito = valores[i];

                CargarParametros(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], DatosParametros);
                DescargarParametrosArchivo(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);
                CargarParametrosArchivo(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);
                //DescargarGCS(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);
                //CargarGCS(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);
            }
        }

        public static void ActualizarConfiguracionC5(int NumPerfilometro, int NumCaptura)
        {
            int receta = Estados.Receta;

            semafAccesoConfigPerfs.Wait();

            // Cargamos config inicial
            CargarParametrosArchivo(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1],
                aux.pathConfiguracionesIniciales + "\\" + receta);

            //CargarGCS(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1],
            //    aux.pathConfiguracionesIniciales + "\\" + receta);

            // Modificamos los parámetros que nos interesan
            FormMenuPrincipal f = Application.OpenForms["FormMenuPrincipal"] as FormMenuPrincipal;
            string[] parametros = { "Cust::AoiHeight", "Cust::AoiOffsetY", "Cust::FramePeriod" };

            using (var context = new ApplicationDBContext())
            {
                var param = context.Perfilometros.Where(p => p.Receta == receta && p.NumPerf == NumPerfilometro && p.NumCaptura == (NumCaptura + 1)).FirstOrDefault();


                if (param != null)
                {
                    int[] paramIntArray = { param.AoiHeight ?? 0, param.AoiOffsetY ?? 0, param.FramePeriod ?? 0 };

                    ActualizarParametroInt(NumPerfilometro, parametros, paramIntArray);

                    ActualizarParametroFloat(NumPerfilometro, "Std::ExposureTime", param.TiempoExposicion ?? 0);

                    ActualizarParametroFloat(NumPerfilometro, "Std::LightBrightness", param.LightBrightness ?? 0);
                }
            }

            // Descargamos config modificada en archivo
            DescargarParametrosArchivo(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1],
                aux.pathConfiguraciones + "\\" + receta);
            //DescargarGCS(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);

            semafAccesoConfigPerfs.Release();
        }


        public static void ActualizarConfiguracionPerfilometros(int NumPerfilometro)
        {
#if !OFFLINE
            int receta = Estados.Receta;
#else
            int receta = FormMenuPrincipal.Receta;
#endif
            semafAccesoConfigPerfs.Wait();

            // Cargamos config inicial
            CargarParametrosArchivo(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1],
                aux.pathConfiguracionesIniciales + "\\" + receta);

            //CargarGCS(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1],
            //    aux.pathConfiguracionesIniciales + "\\" + receta);

            // Modificamos los parámetros que nos interesan
            object valor;
            FormMenuPrincipal f = Application.OpenForms["FormMenuPrincipal"] as FormMenuPrincipal;
            string[] parametros = { "Std::AcquisitionFrameCount", "Std::Height", "Std::TriggerDivider" };


            //valor = f.db.LeerDato("Perfilometros", "NumCapturasIndex",
            //    new string[] { "Perfilometro", "Receta" }, new object[] { NumPerfilometro, (int)receta });
            switch (Convert.ToInt32(4)) //valor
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
                case 4: //1.024
                    ActualizarParametroInt(NumPerfilometro, parametros, new int[] { 5, 2000, 4 });
                    break;
            }

            valor = f.db.LeerDato("Perfilometros", "TiempoExposicion",
                new string[] { "NumPerf", "Receta" }, new object[] { NumPerfilometro, (int)receta });
            ActualizarParametroFloat(NumPerfilometro, "Std::ExposureTime", Convert.ToSingle(valor));

            valor = f.db.LeerDato("Perfilometros", "LightBrightness",
                new string[] { "NumPerf", "Receta" }, new object[] { NumPerfilometro, (int)receta });
            ActualizarParametroFloat(NumPerfilometro, "Std::LightBrightness", Convert.ToSingle(valor));


            // Descargamos config modificada en archivo
            DescargarParametrosArchivo(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1],
                aux.pathConfiguraciones + "\\" + receta);
            //DescargarGCS(EXEN_Conexion.PerfilometrosConectados[NumPerfilometro - 1], aux.pathConfiguraciones + "\\" + receta);  

            semafAccesoConfigPerfs.Release();
        }
    }
} 