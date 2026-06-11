using AT.cx.NET;
using Emgu.CV;
using EXEN;
using System;
using System.Data.SqlClient;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Threading;
using System.Threading.Tasks;
using static EXEN.EXEN_Procesamiento;

namespace Inspeccion_de_poros
{
    public class Ciclos
    {
        private static ConPLC con = new ConPLC();

        // * CICLO DE TRABAJO DE LA ESTACIÓN 1 *

        /// Este método envía el perfilometro a las distintas posiciones de captura de la estación 1, toma las capturas y procesa las imagenes
        public static float[][] PosicionesE1 = new float[4][];
        public static int[] VelGiroE1 = new int[3];
        public static bool[] ZonasEstacion1 = Enumerable.Repeat(true, 4).ToArray();
        public static string NombreCarpeta;

        public async Task Ciclo_Est1(SemaphoreSlim SemafAdq, CancellationToken ct)
        {
            await CargarReceta(1, ct);

            int IDAdq = 0, IDCalc = 0; // ID del disco
            int estado = 0;
            byte resultado = 0; // Resultado de la adquisición
            byte resGlobal = 0; // Resultado de la adquisición

            short NumCaptura = 0;

            Emgu.CV.Mat MatrizCaptura = new Emgu.CV.Mat();

            Task tCapturas = Task.CompletedTask;
            Task tProcesar = Task.CompletedTask;

            Stopwatch sw1 = Stopwatch.StartNew();

            Estaciones.sEstacion1.Estado = true;

            // Ciclo de medida
            while (!ct.IsCancellationRequested)
            {
                switch (estado)
                {
                    case 0:
                        await Task.Delay(10, ct);
                        NumCaptura = 0;
                        resGlobal = 0;


                        if (Estaciones.eEstacion1.IniciarMedida == true)
                            estado = 1;
                        break;
                    case 1:
                        // Hay disco en la estación 1
                        IDAdq = Estaciones.eEstacion1.IDDisco; // Obtenemos el ID del disco a medir

                        //Reseteamos las marcas de las banderas
                        Estaciones.sEstacion1.Finalizado = false;
                        Estaciones.sEstacion1.Midiendo = false;
                        Estaciones.sEstacion1.NuevaPos = false;
                        Estaciones.sEstacion1.Resultado = 0;
                        Estaciones.ResetCiclo1 = false;
                        Estaciones.sEstacion1.Abortar = false;

                        Directory.CreateDirectory(NombreCarpeta + "\\" + IDAdq.ToString());
                       
                        sw1.Restart();

                        //if (Estaciones.eEstacion1.Giro == true)
                        estado = 2;
                        break;
                    case 2:
                        //Comprobamos si hay que inspeccionar la zona
                        if (!ZonasEstacion1[NumCaptura])
                        {
                            if (NumCaptura >= ZonasEstacion1.Length - 1) //La última zona está deshabilitada, terminamos el ciclo
                            {
                                estado = 8; // No hay más zonas a inspeccionar
                                break;
                            }
                            NumCaptura++;
                            estado = 1;
                            break;
                        }
                        // Enviamos la posicion del perfilometro
                        Estaciones.sEstacion1.PosX = PosicionesE1[NumCaptura][0];
                        Estaciones.sEstacion1.PosY = PosicionesE1[NumCaptura][1];
                        Estaciones.sEstacion1.PosZ = PosicionesE1[NumCaptura][2];
                        Estaciones.sEstacion1.VelGiro = (ushort)VelGiroE1[NumCaptura];
                        con.escrituraPLC();
                        Estaciones.sEstacion1.NuevaPos = true; // Indicamos que hemos cambiado de posición
                        Estaciones.sEstacion1.Midiendo = false;
                        EXEN_Configuracion.ActualizarConfiguracionC5(1, NumCaptura);

                        if (Estaciones.eEstacion1.EcoPos == true) // Esperamos el eco del PLC
                            estado = 3;
                        break;
                    case 3:
                        // Leemos la posicion del PLC                        
                        Estaciones.sEstacion1.NuevaPos = false;
                        if (Math.Abs(Estaciones.eEstacion1.PosX - PosicionesE1[NumCaptura][0] * 100) < 10 &&
                            Math.Abs(Estaciones.eEstacion1.PosY - PosicionesE1[NumCaptura][1] * 100) < 10 &&
                            Math.Abs(Estaciones.eEstacion1.PosZ - PosicionesE1[NumCaptura][2] * 100) < 10)
                            estado = 4;
                        else
                            estado = 2; // Si no coincide, volvemos a la posición 1
                        break;
                    case 4:
                        // Esperamos a que llegue a la posicion
                        await Task.Delay(10, ct);
                        if (sw1.Elapsed.Seconds > 20)
                        {
                            aux.AnadirAlarma("Posicion SMC Estación 1 no alcanzada");
                            estado = 0;
                        }

                        Estaciones.sEstacion1.NuevaPos = false;
                        if (Estaciones.eEstacion1.CamPos == true)
                            estado = 5;
                        break;
                    case 5:
                        // Captura imagen posición 1
                        sw1.Stop();

                        tCapturas = Task.Run(() =>
                        {
                            // Si tu método ya acepta ct, pásalo; si no, internamente gestiona timeout.
                            var m = EXEN_Adquisicion.CapturaIndividual(EXEN_Conexion.PerfilometrosConectados[0], ct);
                            Interlocked.Exchange(ref MatrizCaptura, m);
                        }, ct);

                        Estaciones.sEstacion1.Giro = true;
                        Estaciones.sEstacion1.Midiendo = true;

                        estado = 6;
                        break;
                    case 6:
                        // Esperamos a que termine la captura
                        await Task.Delay(10, ct);
                        if (tCapturas.IsCompleted && tProcesar.IsCompleted)
                            estado = 7;
                        break;
                    case 7:
                        // Procesar imagen posición 1
                        IDAdq = Estaciones.eEstacion1.IDDisco;

                        Estaciones.sEstacion1.Giro = false;
                        Estaciones.sEstacion1.Midiendo = false; // Hemos terminado la medición

                        IDCalc = IDAdq;
                        if (resultado == 2) resGlobal = 1; //Para el PLC 1-NOK 3-OK

                        if (MatrizCaptura != null && !MatrizCaptura.IsEmpty)
                        {
                            // Procesado como Task
                            var matClon = MatrizCaptura.Clone();
                            tProcesar = Task.Run(() =>
                            {
                                resultado = Procesar_INS1_auto(matClon, IDCalc, NumCaptura);
                                matClon.Dispose();
                            }, ct);

                            // Guardado
                            var path = Path.Combine(NombreCarpeta, IDAdq.ToString(), NumCaptura + ".tiff");
                            try { CvInvoke.Imwrite(path, MatrizCaptura); }
                            catch { aux.AnadirAlarma("Excepción guardando captura"); }
                        }

                        await Task.Delay(20, ct);
                        if (NumCaptura < ZonasEstacion1.Length - 1)
                        {
                            NumCaptura++;
                            estado = 2;
                        }
                        else
                            estado = 8;
                        break;
                    case 8:
                        //No hay más posiciones
                        Estaciones.sEstacion1.Finalizado = true;
                        NumCaptura = 0;

                        // Esperamos a que se procese
                        await Task.Delay(10, ct);
                        if (tProcesar.IsCompleted || await Task.WhenAny(tProcesar, Task.Delay(100, ct)) != tProcesar)
                            estado = 9;
                        break;
                    case 9:
                        if (resultado == 2) resGlobal = 1;
                        if (resGlobal != 1 && resultado != 0) resGlobal = 3;
                        else if (resultado == 0)
                        {
                            resGlobal = 3;
                            Estaciones.sEstacion1.Abortar = true;
                        }
                        Estaciones.sEstacion1.IDCalculado = IDCalc;
                        Estaciones.sEstacion1.Resultado = resGlobal;
                        con.escrituraPLC();
                        await Task.Delay(50, ct);
                        Estaciones.sEstacion1.Calculado = true;     // Marcamos que ha finalizado el procesamiento
                        NumDiscosAnalizados_E1++; // Incrementamos el contador de discos analizados en la estación 1
                        if (resGlobal != 3)
                            NumDiscosRechazados_E1++; // Incrementamos el contador de discos rechazados en la estación 1
                        estado = 10;
                        break;
                    case 10:
                        if (Estaciones.eEstacion1.DatosGuardados == true)
                            estado = 11;
                        await Task.Delay(10, ct);
                        break;
                    case 11:
                        Estaciones.sEstacion1.Calculado = false;
                        estado = 0;
                        break;
                    default:
                        break;
                }
                //Reseteamos la marca de reinicio de la APP cuando el plc haya recibido el 1
                if (Estaciones.eEstacion1.Reset)
                    Estaciones.sEstacion1.Estado = false;
                //Si hay alguna alarma o hay que abortar el ciclo, lo reiniciamos
                if (Estaciones.eEstacion1.Abortar || ConPLC.AlarmaPLC)
                    estado = 0;
                if (Estaciones.ResetCiclo1)
                    estado = 1;
                con.escrituraPLC();
            }
            try { MatrizCaptura?.Dispose(); } catch { }
        }

        // * CICLO DE TRABAJO DE LA ESTACIÓN 2 *

        // * Sustituye a Ciclo_INS2
        /// Este método envía el perfilometro a las distintas posiciones de captura de la estación 2, toma las capturas y procesa las imagenes
        public static float[][] PosicionesE2 = new float[4][];
        public static int[] VelGiroE2 = new int[3];
        public static bool[] ZonasEstacion2 = Enumerable.Repeat(true, 4).ToArray();

        public async Task Ciclo_Est2(SemaphoreSlim SemafAdq, CancellationToken ct)
        {
            await CargarReceta(2, ct);

            int IDAdq = 0, IDCalc = 0; // ID del disco
            int estado = 0;
            byte resultado = 0; // Resultado de la adquisición
            byte resGlobal = 0; // Si algun ensayo es NOK, se pone a 2

            short NumCaptura = 0;

            Emgu.CV.Mat MatrizCaptura = new Emgu.CV.Mat();

            Task tCapturas = Task.CompletedTask;
            Task tProcesar = Task.CompletedTask;

            Estaciones.sEstacion2.Estado = true;

            Stopwatch sw2 = Stopwatch.StartNew();

            // Ciclo de medida
            while (!ct.IsCancellationRequested)
            {
                switch (estado)
                {
                    case 0:
                        NumCaptura = 0;
                        resGlobal = 0;

                        await Task.Delay(10, ct);
                        if (Estaciones.eEstacion2.IniciarMedida == true)
                            estado = 1;
                        break;
                    case 1:
                        // Hay disco en la estación 2
                        IDAdq = Estaciones.eEstacion2.IDDisco; // Obtenemos el ID del disco a medir

                        //Reseteamos las marcas de las banderas
                        Estaciones.sEstacion2.Finalizado = false;
                        Estaciones.sEstacion2.Midiendo = false;
                        Estaciones.sEstacion2.NuevaPos = false;
                        Estaciones.sEstacion2.Resultado = 0;
                        Estaciones.ResetCiclo2 = false;

                        Directory.CreateDirectory(NombreCarpeta + "\\" + IDAdq.ToString());
                        await Task.Delay(10, ct);
                        sw2.Restart();
                        //if (Estaciones.eEstacion1.Giro == true)
                        estado = 2;
                        break;
                    case 2:
                        //Comprobamos si hay que inspeccionar la zona
                        if (!ZonasEstacion2[NumCaptura])
                        {
                            if (NumCaptura >= ZonasEstacion2.Length - 1) //La última zona está deshabilitada, terminamos el ciclo
                            {
                                estado = 8; // No hay más zonas a inspeccionar
                                break;
                            }
                            NumCaptura++;
                            estado = 1;
                            break;
                        }
                        // Enviamos la posicion del perfilometro
                        Estaciones.sEstacion2.PosX = PosicionesE2[NumCaptura][0];
                        Estaciones.sEstacion2.PosY = PosicionesE2[NumCaptura][1];
                        Estaciones.sEstacion2.PosZ = PosicionesE2[NumCaptura][2];
                        Estaciones.sEstacion2.VelGiro = (ushort)VelGiroE2[NumCaptura];
                        con.escrituraPLC();
                        Estaciones.sEstacion2.NuevaPos = true; // Indicamos que hemos cambiado de posición
                        Estaciones.sEstacion2.Midiendo = false;
                        EXEN_Configuracion.ActualizarConfiguracionC5(2, NumCaptura);



                        if (Estaciones.eEstacion2.EcoPos == true) // Esperamos el eco del PLC
                            estado = 3;
                        break;
                    case 3:
                        // Leemos la posicion del PLC                        
                        if (Math.Abs(Estaciones.eEstacion2.PosX - PosicionesE2[NumCaptura][0] * 100) < 10 &&
                            Math.Abs(Estaciones.eEstacion2.PosY - PosicionesE2[NumCaptura][1] * 100) < 10 &&
                            Math.Abs(Estaciones.eEstacion2.PosZ - PosicionesE2[NumCaptura][2] * 100) < 10)
                            estado = 4;
                        else
                            estado = 2; // Si no coincide, volvemos a la posición 1
                        break;
                    case 4:
                        // Esperamos a que llegue a la posicion
                        await Task.Delay(10, ct);
                        if (sw2.Elapsed.Seconds > 20)
                        {
                            estado = 0;
                            aux.AnadirAlarma("Posicion SMC Estación 2 no alcanzada");
                        }

                        Estaciones.sEstacion2.NuevaPos = false;
                        if (Estaciones.eEstacion2.CamPos == true)
                            estado = 5;
                        break;
                    case 5:

                        sw2.Stop();
                        // Captura imagen posición

                        tCapturas = Task.Run(() =>
                        {
                            // Si tu método ya acepta ct, pásalo; si no, internamente gestiona timeout.
                            var m = EXEN_Adquisicion.CapturaIndividual(EXEN_Conexion.PerfilometrosConectados[1], ct);
                            Interlocked.Exchange(ref MatrizCaptura, m);
                        }, ct);

                        Estaciones.sEstacion2.Giro = true;
                        Estaciones.sEstacion2.Midiendo = true;

                        estado = 6;
                        break;
                    case 6:
                        // Esperamos a que termine la captura
                        await Task.Delay(10, ct);
                        if (tCapturas.IsCompleted && tProcesar.IsCompleted)
                            estado = 7;
                        break;
                    case 7:
                        // Procesar imagen posición 1
                        IDAdq = Estaciones.eEstacion2.IDDisco;

                        Estaciones.sEstacion2.Giro = false;
                        Estaciones.sEstacion2.Midiendo = false; // Hemos terminado la medición

                        IDCalc = IDAdq;
                        if (resultado == 2) resGlobal = 1;

                        if (MatrizCaptura != null && !MatrizCaptura.IsEmpty)
                        {
                            // Procesado como Task
                            var matClon = MatrizCaptura.Clone();
                            tProcesar = Task.Run(() =>
                            {
                                resultado = Procesar_INS2_auto(matClon, IDCalc, NumCaptura);
                                matClon.Dispose();
                            }, ct);

                            // Guardado
                            var path = Path.Combine(NombreCarpeta, IDAdq.ToString(), (NumCaptura + 4) + ".tiff");
                            try { CvInvoke.Imwrite(path, MatrizCaptura); }
                            catch { aux.AnadirAlarma("Excepción guardando captura"); }
                        }

                        await Task.Delay(20, ct);

                        if (NumCaptura < ZonasEstacion2.Length - 1)
                        {
                            NumCaptura++;
                            estado = 2;
                        }
                        else
                            estado = 8;
                        break;
                    case 8:
                        //No hay más posiciones
                        Estaciones.sEstacion2.Finalizado = true;
                        NumCaptura = 0;

                        // Esperamos a que se procese
                        await Task.Delay(10, ct);
                        if (tProcesar.IsCompleted || await Task.WhenAny(tProcesar, Task.Delay(100, ct)) != tProcesar)
                            estado = 9;
                        break;
                    case 9:
                        if (resultado == 2) resGlobal = 1;
                        if (resGlobal != 1 && resultado != 0) resGlobal = 3;
                        Estaciones.sEstacion2.IDCalculado = IDCalc;
                        Estaciones.sEstacion2.Resultado = resGlobal;
                        con.escrituraPLC();
                        await Task.Delay(50, ct);
                        Estaciones.sEstacion2.Calculado = true; // Marcamos que ha finalizado el procesamiento
                        NumDiscosAnalizados_E2++;       // Incrementamos el contador de discos analizados en la estación 1
                        if (resGlobal != 3)
                            NumDiscosRechazados_E2++;   // Incrementamos el contador de discos rechazados en la estación 1
                        estado = 10;
                        break;
                    case 10:
                        if (Estaciones.eEstacion2.DatosGuardados == true)
                            estado = 11;
                        await Task.Delay(10, ct);
                        break;
                    case 11:
                        Estaciones.sEstacion2.Calculado = false;
                        estado = 0;
                        break;
                    default:
                        break;
                }
                //Reseteamos la marca de reinicio de la APP cuando el plc haya recibido el 1
                if (Estaciones.eEstacion2.Reset)
                    Estaciones.sEstacion2.Estado = false;
                //Si hay alguna alarma o hay que abortar el ciclo, lo reiniciamos
                if (Estaciones.eEstacion2.Abortar || ConPLC.AlarmaPLC || Estaciones.ResetCiclo2)
                    estado = 0;
                if (Estaciones.ResetCiclo2)
                    estado = 1;
                con.escrituraPLC();
            }
            try { MatrizCaptura?.Dispose(); } catch { }
        }

        private async Task CargarReceta(int estacion, CancellationToken ct)
        {
            // backoff exponencial con tope + pequeño jitter
            int delayMs = 500;          // inicio
            const int maxDelayMs = 60000;

            while (true)
            {
                ct.ThrowIfCancellationRequested();

                try
                {
                    using (var context = new ApplicationDBContext())
                    {
                        // opcional: límite de tiempo de comando (segundos)
                        context.Database.CommandTimeout = 5;

                        // Sugerencia: No-tracking para solo lectura
                        var pos = context.Posiciones
                            .AsNoTracking()
                            .Where(r => r.Receta == Estados.Receta && r.Estacion == estacion)
                            .OrderBy(s => s.NumeroCaptura)
                            .ToList();

                        // si no hay datos, puedes decidir si reintentar o continuar
                        if (pos.Count == 0)
                            throw new InvalidOperationException("No hay posiciones para la receta/estación solicitada.");

                        // Asignación atómica de referencias (por si otras hebras leen)
                        if (estacion == 1)
                        {
                            PosicionesE1 = pos.Select(t => new float[] { t.PosX ?? 0, t.PosY ?? 0, t.PosZ ?? 0 }).ToArray();
                            VelGiroE1 = pos.Select(t => t.VelGiro ?? 0).ToArray();
                            ZonasEstacion1 = pos.Select(t => t.Enabled).ToArray();
                        }
                        else if (estacion == 2)
                        {
                            PosicionesE2 = pos.Select(t => new float[] { t.PosX ?? 0, t.PosY ?? 0, t.PosZ ?? 0 }).ToArray();
                            VelGiroE2 = pos.Select(t => t.VelGiro ?? 0).ToArray();
                            ZonasEstacion2 = pos.Select(t => t.Enabled).ToArray();
                        }
                        else
                            throw new InvalidOperationException("No hay variables para la estacion seleccionada.");
                    }

                    // Éxito: salimos del bucle
                    return;
                }
                catch (OperationCanceledException) { throw; }
                catch (SqlException) { /* BBDD no disponible/transitorio */ }
                catch (TimeoutException) { /* tiempo de comando agotado */ }
                catch (InvalidOperationException) { /* sin datos u obj. contexto */ }
                catch { /* cualquier otro fallo transitorio */ }

                // Espera antes del siguiente intento
                var jitter = new Random().Next(0, 200);
                var wait = Math.Min(delayMs, maxDelayMs) + jitter;

                try { await Task.Delay(wait, ct); }
                catch (OperationCanceledException) { throw; }

                // incrementa el backoff para próximos intentos
                delayMs = Math.Min(delayMs * 2, maxDelayMs);
            }
        }
    }
}
