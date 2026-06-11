using System;
using System.Threading.Tasks;
using System.Windows.Forms;
using Emgu.CV;
using AT.cx.NET;
using System.Threading;
using System.CodeDom;
using Inspeccion_de_poros;
using System.Linq;

namespace EXEN
{
    public class EXEN_Adquisicion
    {
        public static Mat[] CapINS1;
        public static Mat[] CapINS2;
        public static SemaphoreSlim semafCapINS1;
        public static SemaphoreSlim semafCapINS2;

        /// <summary>
        /// Función que lanza un hilo por cada perfilometro conectado del puesto INS1. Devueve una matriz de capturas
        /// </summary>
        /// <param name="Perfilometros"></param>
        /// <returns></returns>
        public static void CapturasSimultaneasINS1(Device[] Perfilometros_orig, SemaphoreSlim semaf, CancellationToken token)
        {
            try
            {

                semaf.Wait();

                Device[] Perfilometros = Perfilometros_orig;

                // Creamos el vector de imagenes
                Mat[] Capturas = new Mat[6];

                // Creamos un hilo para cada perfilometro
                Thread[] HilosCapturarImg = new Thread[3];

                // Establecemos la función que ejecutará cada hilo
                for (int i = 0; i < 3; i++)
                {
                    int indiceLocal = i;
                    if (Perfilometros[indiceLocal] != null)
                        HilosCapturarImg[i] = new Thread(() =>
                        {
                            try { Capturas[indiceLocal + 1] = CapturaIndividual(Perfilometros[indiceLocal], token); }
                            catch (Exception ex)
                            {
                                throw new Exception("Excepcion en adquisicion de perf nº " +
                                (indiceLocal + 1).ToString() + ";\n" + ex.Message);
                            }
                        });
                }
                // iniciamos los hilos en orden inverso
                for (int i = 2; i >= 0; i--) HilosCapturarImg[i]?.Start();
                // Esperamos a que los hilos se ejecuten
                for (int i = 0; i < 3; i++) HilosCapturarImg[i]?.Join();


                CapINS1 = Capturas;

                semaf.Release();
            }
            catch (Exception e)
            {
                if (semaf.CurrentCount == 0) semaf.Release();

                if (e.Message != "Subproceso anulado.")
                {
                    aux.AnadirAlarma("Excepción capturando simultaneamente de los perfilometros: " + e.Message);
                }
            }
        }


        /// <summary>
        /// Función que lanza un hilo por cada perfilometro conectado del puesto INS2. Devueve una matriz de capturas
        /// </summary>
        /// <param name="Perfilometros"></param>
        /// <returns></returns>
        public static void CapturasSimultaneasINS2(Device[] Perfilometros_orig, SemaphoreSlim semaf)
        {
            semaf.Wait();

            Device[] Perfilometros = Perfilometros_orig;

            // Creamos el vector de imagenes
            Mat[] Capturas = new Mat[6];

            // las sacamso seguidas y no en paralelo por el reflejo del laser de uno en otro
            Capturas[4] = CapturaIndividual(Perfilometros[3], new CancellationToken());
            Capturas[5] = CapturaIndividual(Perfilometros[4], new CancellationToken());


            CapINS2 = Capturas;
            semaf.Release();
        }

        /// <summary>
        /// Función que inicia las comunicaciones con el perfilometro y adquiere la captura en su totalidad.
        /// </summary>
        /// <param name="Perfilometro"> Perfilómetro con el que se realizará la captura </param>
        /// <returns></returns> 
        /// 
        public static Mat CapturaIndividual(Device Perfilometro, CancellationToken token)
        {
            // Definimos las variables internas
            DeviceBuffer buffer;
            Image rangeImg = new Image();
            bool AdquisicionValida = true;
            short[] Datos = { };

            

            // Inicializamos la matriz de salida
            Mat Matriz_12;

            // Inicializamos el array de capturas
            int indiceCapturas = 0;
            Mat[] ArrayCapturas = new Mat[5];

            
            // Nos apoderamos del buffer de comunicación con el perfilómetro
            Perfilometro.allocAndQueueBuffers();

            // Comenzamos Adquisición
            Perfilometro.startAcquisition();


            // Tomamos N capturas y las concatenamos
            //while (ContinuarAdquisicion || indiceCapturas >= ArrayCapturas.Length)
            while (indiceCapturas < ArrayCapturas.Length)
            {
                if (token.IsCancellationRequested)
                    break;

                //Esperamos una lectura del buffer
                try
                {
                    buffer = Perfilometro.waitForBuffer(3000, false);
                }
                // Si excede el WaitTime, lanza una excepeción.
                // La utilizamos para finalizar la adquisición en la aplicacion
                catch
                {
                    break;
                }


                // Si el buffer es válido
                if (buffer.isValid())
                {
                    // Leemos los datos del buffer
                    try
                    {
                        rangeImg = buffer.getImage();
                    }
                    catch (Exception e)
                    {
                        aux.AnadirAlarma("Excepción capturada adquiriendo imagen: " + e.Message);
                    }


                    // Cargamos los datos a un array
                    Datos = new short[rangeImg.size()];
                    rangeImg.CopyTo(ref Datos);



                    // Transformamos el array en una matriz
                    ArrayCapturas[indiceCapturas] = new Mat((int)rangeImg._height, (int)rangeImg._width, Emgu.CV.CvEnum.DepthType.Cv16U, 1);
                    ArrayCapturas[indiceCapturas].SetTo<short>(Datos);

                    indiceCapturas++;



                    // Devolvemos el buffer al sistema de detección de dipositivos
                    // y liberamos el espacio de memoria de la imagen
                    try
                    {
                        buffer.queueBuffer();
                        rangeImg.Dispose();
                    }
                    catch (Exception e)
                    {
                        aux.AnadirAlarma("Excpeción capturada liberando buffers tras captura: " + e.Message);
                    }


                }
                // Si el buffer no es válido
                else
                {
                    AdquisicionValida = false;
                    //ContinuarAdquisicion = false;
                    break;
                }
            }
            // Paramos la adquisición
            Perfilometro.stopAcquisition();

            
            // Liberamos buffer de cámara
            try
            {
                Perfilometro.freeBuffers();
            }
            catch (Exception e)
            {
                aux.AnadirAlarma("Excepción capturada liberando memoria tras adquisición: " + e.Message);
            }

            if (token.IsCancellationRequested)
                return null;

            // Informamos del fin de la adquisición
            if (!AdquisicionValida)
            {
                Variant valor = 0;
                Perfilometro.getParam("Std::DeviceUserID", valor);
                aux.AnadirAlarma("Adquisición Inválida en " + valor);
                return null;
            }
            else if (indiceCapturas == 0)
            {
                Variant valor = 0;
                Perfilometro.getParam("Std::DeviceUserID", valor);
                aux.AnadirAlarma("No se han recogido capturas de " + valor);

                return null;
            }
                

            // Definimos la variable general
            //Matriz_12 = new Mat(indiceCapturas * ArrayCapturas[0].Rows, ArrayCapturas[0].Cols, Emgu.CV.CvEnum.DepthType.Cv16U, 1);

            
            // Si el array tiene algún elemento que no ha recogido, rellenamos con 0's
            if(indiceCapturas != ArrayCapturas.Length)
            {
                for (int i = 0; i < ArrayCapturas.Length; i++)
                {
                    if (ArrayCapturas[i] == null)
                        ArrayCapturas[i] = Mat.Zeros(ArrayCapturas[0].Rows, ArrayCapturas[0].Cols, Emgu.CV.CvEnum.DepthType.Cv16U, 1);
                }
            }
            

            // Concatenamos todas las capturas en una imagen
            Matriz_12 = new Mat();
            CvInvoke.VConcat(ArrayCapturas, Matriz_12);

            // Recortamos la imagen para enviar sólo las capturas validas
            Matriz_12 = new Mat(Matriz_12, new System.Drawing.Rectangle(0, 0, Matriz_12.Cols, indiceCapturas * ArrayCapturas[0].Rows));


            return Matriz_12;
            
        }


        /// <summary>
        /// Función que lee una imagen guardada y la devuelve cómo si la hubiera capturado Online.
        /// </summary>
        /// <param name="nombreArchivo"></param> Ruta del archivo desde el .exe generado
        /// <returns></returns>
        public static Mat[] CapturarOffline(string nombreArchivoOriginal)
        {
            Mat[] Capturas = new Mat[6];
            int indiceRuta;
            char[] nombreCarpetaChars = new char[nombreArchivoOriginal.Length];
            string nombreCarpeta;
            string nombreArchivo;

            // A partir del nombre del archivo, sacamos el nombre de la carpeta
            indiceRuta = nombreArchivoOriginal.LastIndexOf('\\');
            nombreArchivoOriginal.CopyTo(0, nombreCarpetaChars, 0, indiceRuta);
            nombreCarpeta = new string(nombreCarpetaChars, 0, indiceRuta);


            for(int i = 1; i< Capturas.Length; i++)
            {
                try
                {
                    nombreArchivo = nombreCarpeta + "\\" + (i).ToString() + ".tif";
                    Capturas[i] = new Mat(nombreArchivo, Emgu.CV.CvEnum.ImreadModes.AnyDepth);
                }
                catch
                {
                    Capturas[i] = new Mat();
                }
            }

            return Capturas;
        }
    }
}