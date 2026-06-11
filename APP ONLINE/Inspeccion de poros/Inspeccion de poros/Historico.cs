using System;
using System.Collections.Generic;
using System.Data;
using System.Diagnostics;
using System.Drawing;
using System.Linq;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;
using static EXEN.EXEN_Procesamiento;

namespace Inspeccion_de_poros
{
    public partial class Historico : Form
    {
        public Historico()
        {
            InitializeComponent();
            if (result.Count > 0) ModificaImagenDisco(result.Last().ID);
            altoFila = tResultados.RowStyles[1].Height;

            if (cbGuardarMatrices.SelectedIndex < 0)
                cbGuardarMatrices.SelectedIndex = ModoGuardadoMatrices;

            pAviso.Visible = false;
            FormActivo_Source = new CancellationTokenSource();
            tbIntervalo.Text = (ActualizarDatos.Interval / 1000).ToString("N1");
            tbNumDatos.Text = NumeroDatosMostrados.ToString("N0");
            ActualizarDatos.Interval = 1000;
            PrimerTickSuperado = false;
            CRCDatosTabla = 0;
            semafTablaResultados = new SemaphoreSlim(1);
            TablaEnBlanco = aux.ClonarTabla(tResultados);
        }

        FormMenuPrincipal f = (FormMenuPrincipal)Application.OpenForms["FormMenuPrincipal"];
        static string ImgDiscosPath = aux.pathRecursos + "\\RenderDisco\\350";
        static public int perfilometro = 0;
        static public int ROI = 0;
        static public Resultados UltimoRes;
        static float altoFila;
        public static int NumResultadosEnTabla = 0;
        static SemaphoreSlim semafTablaResultados = new SemaphoreSlim(1);
        static CancellationTokenSource FormActivo_Source = new CancellationTokenSource();
        static CancellationToken FormActivo = FormActivo_Source.Token;
        static uint CRCDatosTabla = 0;
        static uint CRCDatosBBDD = 0;
        static bool PrimerTickSuperado = false;
        public TableLayoutPanel TablaEnBlanco = new TableLayoutPanel();
        static int IndexDatosMostrados = 0;
        static int NumeroDatosMostrados = 3;

        static ThreadStart Th_start_ActualizarTabla = new ThreadStart(() =>
        {
            try 
            { 
            
                Historico h = Application.OpenForms["Historico"] as Historico;

                // Sacamos los datos recientes de la BBDD
                List<Resultados> DatosRecientes = new List<Resultados>();
                DatosRecientes = h.f.db.ObtenerEntradasRecientes("AnalisisActual", NumeroDatosMostrados);
                CRCDatosBBDD = aux.CalcularCRC(DatosRecientes);

                // Comprobamos si hay cambios
                if (DatosRecientes != null &&
                    DatosRecientes.Count > 0 &&
                    CRCDatosBBDD != CRCDatosTabla &&
                    !FormActivo.IsCancellationRequested)
                {
                    semafTablaResultados.Wait();

                    if (h.InvokeRequired)
                    {
                        h.Invoke((Action)(() =>
                        {
                            // Notificamos que se van ha hacer cambios
                            h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.CargaEnCurso);

                            // Borramos datos y actualizamos
                            h.EliminarFilasIntermedias();
                            h.ActualizaResultados(DatosRecientes);
                            h.ModificaImagenDisco(DatosRecientes.Last().ID);
                            FormMenuPrincipal.NumResultadosEnTabla = NumResultadosEnTabla;

                            // Notificamos que se han finalizado los cambios
                            h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.Cargado);
                        }));

                    }
                    else
                    {
                        // Notificamos que se van ha hacer cambios
                        h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.CargaEnCurso);

                        // Borramos datos y actualizamos
                        h.EliminarFilasIntermedias();
                        h.ActualizaResultados(DatosRecientes);
                        h.ModificaImagenDisco(DatosRecientes.Last().ID);
                        FormMenuPrincipal.NumResultadosEnTabla = NumResultadosEnTabla;

                        // Notificamos que se han finalizado los cambios
                        h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.Cargado);
                    }

                    // Actualizamos datos
                    CRCDatosTabla = CRCDatosBBDD;
                    IndexDatosMostrados = NumeroDatosMostrados;


                    semafTablaResultados.Release();
                }
            }
            catch (Exception ex)
            {
                if (ex.Message != "Subproceso anulado.\n")
                    aux.AnadirAlarma("Ocurrió un problema en Th_Start_bRet: " + ex.Message);
            }

        });
        static Thread Th_ActualizarTabla = new Thread(Th_start_ActualizarTabla);

        static ThreadStart Th_Start_bRet = new ThreadStart(() =>
        {
            try
            {
                semafTablaResultados.Wait();

                // Quitamos la operabilidad del boton para no lanzar varias veces
                Historico h = Application.OpenForms["Historico"] as Historico;
                h.Invoke((Action)(() => h.bRet.Enabled = false));


                // Comprobar que se pueden coger 10 datos más anteriores de la BBDD
                // Si no se puede, mensaje en Alarmas
                int NumEntradas = h.f.db.ContarFilasEnTabla("AnalisisActual");
                if (IndexDatosMostrados == NumEntradas)
                {
                    aux.AnadirAlarma("Ya están cargados los resultados más anteriores");
                    return;
                }

                // Recoger 10 datos más anteriores de bbdd
                List<Resultados> Resultados = h.f.db.ObtenerEntradasRecientes("AnalisisActual", IndexDatosMostrados, NumeroDatosMostrados);
                CRCDatosTabla = aux.CalcularCRC(Resultados);

                if (h.InvokeRequired)
                {
                    h.Invoke((Action)(() =>
                    {
                        // Notificamos que se van ha hacer cambios
                        h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.CargaEnCurso);

                        // Borramos datos y actualizamos
                        h.EliminarFilasIntermedias();
                        h.ActualizaResultados(Resultados);
                        h.ModificaImagenDisco(Resultados.Last().ID);
                        FormMenuPrincipal.NumResultadosEnTabla = NumResultadosEnTabla;

                        // Notificamos que se han finalizado los cambios
                        h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.Cargado);
                    }));

                }
                else
                {
                    // Notificamos que se van ha hacer cambios
                    h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.CargaEnCurso);

                    // Borramos datos y actualizamos
                    h.EliminarFilasIntermedias();
                    h.ActualizaResultados(Resultados);
                    h.ModificaImagenDisco(Resultados.Last().ID);
                    FormMenuPrincipal.NumResultadosEnTabla = NumResultadosEnTabla;

                    // Notificamos que se han finalizado los cambios
                    h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.Cargado);
                }

                // Actualizamos datos
                IndexDatosMostrados += NumeroDatosMostrados;


                semafTablaResultados.Release();
                h.Invoke((Action)(() => h.bRet.Enabled = true));
            }
            catch (Exception ex)
            {
                if (ex.Message != "Subproceso anulado.\n")
                    aux.AnadirAlarma("Ocurrió un problema en Th_Start_bRet: " + ex.Message);
            }

        });
        static Thread Th_bRet = new Thread(Th_start_ActualizarTabla);

        static ThreadStart Th_Start_bAva = new ThreadStart(() =>
        {
            try
            {

                semafTablaResultados.Wait();

                // Quitamos la operabilidad del boton para no lanzar varias veces
                Historico h = Application.OpenForms["Historico"] as Historico;
                h.Invoke((Action)(() => h.bAva.Enabled = false));



                // Comprobar que se pueden coger 10 datos más recientes de la BBDD
                // Si no se puede, mensaje en Alarmas
                if (IndexDatosMostrados - NumeroDatosMostrados == 0)
                {
                    h.Invoke((Action)(() => h.ActualizarDatos.Enabled = true));
                    h.Invoke((Action)(() => h.bActualizar.BackColor = h.ActualizarDatos.Enabled ? Color.FromArgb(128, 128, 255) : Color.Tomato));
                    h.Invoke((Action)(() => h.bActualizar.ForeColor = h.ActualizarDatos.Enabled ? Color.White : Color.Black));
                    h.Invoke((Action)(() => h.bActualizar.Text = h.ActualizarDatos.Enabled ? "PAUSAR" : "REANUDAR"));
                    aux.AnadirAlarma("Ya están cargados los resultados más recientes. Reanudamos la actualización");
                    return;
                }

                // Recoger 10 datos más recientes de bbdd
                int index_temp = IndexDatosMostrados - NumeroDatosMostrados < 0 ? 0 : IndexDatosMostrados - NumeroDatosMostrados;
                List<Resultados> Resultados = h.f.db.ObtenerEntradasRecientes("AnalisisActual", index_temp - NumeroDatosMostrados, NumeroDatosMostrados);
                CRCDatosTabla = aux.CalcularCRC(Resultados);

                /////////////////////////////////////////////////////////////////////


                if (h.InvokeRequired)
                {
                    h.Invoke((Action)(() =>
                    {
                        // Notificamos que se van ha hacer cambios
                        h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.CargaEnCurso);

                        // Borramos datos y actualizamos
                        h.EliminarFilasIntermedias();
                        h.ActualizaResultados(Resultados);
                        h.ModificaImagenDisco(Resultados.Last().ID);
                        FormMenuPrincipal.NumResultadosEnTabla = NumResultadosEnTabla;

                        // Notificamos que se han finalizado los cambios
                        h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.Cargado);
                    }));

                }
                else
                {
                    // Notificamos que se van ha hacer cambios
                    h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.CargaEnCurso);

                    // Borramos datos y actualizamos
                    h.EliminarFilasIntermedias();
                    h.ActualizaResultados(Resultados);
                    h.ModificaImagenDisco(Resultados.Last().ID);
                    FormMenuPrincipal.NumResultadosEnTabla = NumResultadosEnTabla;

                    // Notificamos que se han finalizado los cambios
                    h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.Cargado);
                }

                // Actualizamos datos
                IndexDatosMostrados -= NumeroDatosMostrados;


                semafTablaResultados.Release();
                h.Invoke((Action)(() => h.bAva.Enabled = true));
            }
            catch (Exception ex)
            {
                if (ex.Message != "Subproceso anulado.\n")
                    aux.AnadirAlarma("Ocurrió un problema en Th_Start_bAva: " + ex.Message);
            }
        });
        static Thread Th_bAva = new Thread(Th_start_ActualizarTabla);

        static ThreadStart Th_Start_bRecargar = new ThreadStart(() =>
        {
            try
            {

                semafTablaResultados.Wait();

                // Quitamos la operabilidad del boton para no lanzar varias veces
                Historico h = Application.OpenForms["Historico"] as Historico;
                h.Invoke((Action)(() => h.bRecargar.Enabled = false));



                // Recoger datos más recientes de bbdd
                List<Resultados> Resultados = h.f.db.ObtenerEntradasRecientes("AnalisisActual", IndexDatosMostrados, NumeroDatosMostrados);
                CRCDatosTabla = aux.CalcularCRC(Resultados);

                /////////////////////////////////////////////////////////////////////


                if (h.InvokeRequired)
                {
                    h.Invoke((Action)(() =>
                    {
                        // Notificamos que se van ha hacer cambios
                        h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.CargaEnCurso);

                        // Borramos datos y actualizamos
                        h.EliminarFilasIntermedias();
                        h.ActualizaResultados(Resultados);
                        h.ModificaImagenDisco(Resultados.Last().ID);
                        FormMenuPrincipal.NumResultadosEnTabla = NumResultadosEnTabla;

                        // Notificamos que se han finalizado los cambios
                        h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.Cargado);
                    }));

                }
                else
                {
                    // Notificamos que se van ha hacer cambios
                    h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.CargaEnCurso);

                    // Borramos datos y actualizamos
                    h.EliminarFilasIntermedias();
                    h.ActualizaResultados(Resultados);
                    h.ModificaImagenDisco(Resultados.Last().ID);
                    FormMenuPrincipal.NumResultadosEnTabla = NumResultadosEnTabla;

                    // Notificamos que se han finalizado los cambios
                    h.SetEstadoCargaDatosTabla(EstadoCargaDatostabla.Cargado);
                }

                semafTablaResultados.Release();
                h.Invoke((Action)(() => h.bRecargar.Enabled = true));
            }
            catch (Exception ex)
            {
                if (ex.Message != "Subproceso anulado.\n")
                    aux.AnadirAlarma("Ocurrió un problema en Th_Start_bRecargar: " + ex.Message);
            }
        });
        static Thread Th_bRecargar = new Thread(Th_start_ActualizarTabla);


        public enum EstadoCargaDatostabla
        {
            CargaEnCurso = 1,
            Cargado = 2
        }

        public void SetEstadoCargaDatosTabla(EstadoCargaDatostabla estado)
        {
            switch (estado)
            {
                default:
                    aux.AnadirAlarma("EstadoCargaDatosTabla inválido");
                    break;

                // Notificamos que se inician los cambios
                case EstadoCargaDatostabla.CargaEnCurso:
                    lInfo.Text = "CARGANDO DATOS DE ANÁLISIS";
                    lInfo.BackColor = Color.Tomato;
                    lInfo.Update();
                    tbIntervalo.Enabled = false;
                    bActualizar.Enabled = false;
                    bAva.Enabled = false;
                    bRet.Enabled = false;
                    tResultados.SuspendLayout();
                    break;

                // Notificamos que se han finalizado los cambios
                case EstadoCargaDatostabla.Cargado:
                    tResultados.ResumeLayout();
                    tResultados.HorizontalScroll.Visible = true;
                    lInfo.Text = "DATOS DE ANÁLISIS CARGADOS";
                    lInfo.BackColor = Color.FromArgb(12, 61, 92);
                    lInfo.Update();
                    tbIntervalo.Enabled = true;
                    bActualizar.Enabled = true;
                    bAva.Enabled = true;
                    bRet.Enabled = true;
                    break;
            }
        }

        private void ModificaImagenDisco(int ID)
        {

            defecto[] defCap = f.db.GetDefectosPorIDAnalisisActual(ID);

            if (defCap != null && defCap.Length > 0)
            {
                // Marcamos en la tabla el disco que se visualiza
                for (int i = 0; i < tResultados.Controls.Count; i++)
                {
                    if (tResultados.GetRow(tResultados.Controls[i]) > 0 &&
                        tResultados.GetColumn(tResultados.Controls[i]) == 0)
                    {
                        if (tResultados.Controls[i].Text == ID.ToString())
                        {
                            tResultados.Controls[i].BackColor = Color.FromArgb(4, 41, 68);
                            tResultados.Controls[i].ForeColor = Color.White;
                        }
                        else
                        {
                            tResultados.Controls[i].BackColor = Color.Transparent;
                            tResultados.Controls[i].ForeColor = Color.Black;
                        }
                    }
                }

                // Las banderas para saber lo que dibujar sólo una vez
                // 0 -> no se dibuja
                // 1 -> OK
                // 2 -> NOK
                int[][] banderas = new int[5][];
                banderas[0] = new int[5];
                banderas[1] = new int[2];
                banderas[2] = new int[3];
                banderas[3] = new int[6];
                banderas[4] = new int[3];

                // Marcamos las ImgROI que hay que dibujar
                for (int i = 0; i < defCap.Length; i++)
                {
                    int NumPerf = defCap[i].Perfilometro;
                    int NumROI = defCap[i].ROI;
                    // Si es la 4-7, marcamos la 5-3
                    if (NumPerf == 4 && NumROI == 7)
                    {
                        NumPerf = 5;
                        NumROI = 3;
                    }
                    bool NOK = defCap[i].Valido;
                    int val = banderas[NumPerf - 1][NumROI - 1];

                    // Si es NOK, ponemos un 2
                    if (NOK) val = 2;
                    // Si es OK y no ha sido antes NOK
                    else if (!NOK && val != 2) val = 1;

                    banderas[NumPerf - 1][NumROI - 1] = val;
                }


                // Agrupamos en vectores los cambios entre imagenes para ahorrar recursos
                // nomenclatura imagenes [S/I/C]-[NumPerf]-[NumROI]-[OK/NOK].PNG
                char[] char_zona = { 'S', 'C', 'I' };
                PictureBox[] pb_zona = { pbSuperior, pbCanto, pbInferior };
                int[][] perfilometros_zona = { new int[] { 0, 2 }, new int[] { 1 }, new int[] { 3, 4 } };
                for (int i = 0; i < char_zona.Length; i++)
                {
                    int width = pb_zona[i].Width;
                    int height = pb_zona[i].Height;
                    Rectangle rect = new Rectangle(0, 0, width, height);

                    // generamos la imagen de fondo
                    Bitmap img = new Bitmap(width, height);
                    Graphics g = Graphics.FromImage(img);
                    g.Clear(Color.Transparent);
                    g.DrawImage(new Bitmap(ImgDiscosPath + "\\" + char_zona[i] + ".PNG"), rect);


                    // Recorremos las banderas para dibujar los estados de las ImgROI
                    for (int p = 0; p < banderas.Length; p++)
                    {
                        if (perfilometros_zona[i].Contains(p))
                        {
                            for (int r = 0; r < banderas[p].Length; r++)
                            {
                                if (banderas[p][r] == 2) g.DrawImage(new Bitmap(ImgDiscosPath +
                                    "\\" + char_zona[i] + "-" + (p + 1) + "-" + (r + 1) + "-NOK.PNG"), rect);
                                if (banderas[p][r] == 1) g.DrawImage(new Bitmap(ImgDiscosPath +
                                    "\\" + char_zona[i] + "-" + (p + 1) + "-" + (r + 1) + "-OK.PNG"), rect);
                            }
                        }
                    }

                    // Dibujamos la leyenda
                    g.DrawImage(new Bitmap(ImgDiscosPath +
                        "\\" + char_zona[i] + "-Leyenda.png"), rect);

                    // Establecemos la img modificada en el picture box
                    pb_zona[i].Image = img;
                }
            }
        }
        
        private void ActualizaResultados(List<Resultados> result)
        {
            try
            {
                int ResultadosNoMostrados = result.Count - NumResultadosEnTabla;
                int idxResultadoADibujar = result.Count - ResultadosNoMostrados;
                while (ResultadosNoMostrados != 0 && !FormActivo.IsCancellationRequested)
                {
                    int NumFilasAAnadir = result[idxResultadoADibujar].defectos.Length;
                    if (NumFilasAAnadir < 1) NumFilasAAnadir = 1;
                    for (int i = 0; i < NumFilasAAnadir && !FormActivo.IsCancellationRequested; i++)
                        AnadirFilaArriba(tResultados);
                    AnadeResultado(1,result, idxResultadoADibujar, false);

                    ResultadosNoMostrados = result.Count - NumResultadosEnTabla;
                    idxResultadoADibujar = result.Count - ResultadosNoMostrados;
                }
            }
            catch {}

        }

        private void AnadeResultado(int fila, List<Resultados> result, int idx, bool CrearNuevasFilas)
        {
            try
            {
                NumResultadosEnTabla++;

                // cargamos los datos por columnas
                string texto;

                Label ID = new Label
                {
                    AccessibleDescription = result[idx].ID.ToString(),
                    Text = result[idx].ID.ToString(),
                    TextAlign = ContentAlignment.MiddleCenter,
                    Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                };
                ID.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                Invoke((Action)(() => tResultados.Controls.Add(ID, 0, fila)));

                if (result[idx].DiscoRes != 0)
                    texto = result[idx].DiscoRes.ToString();
                else
                    texto = "";
                Label ResultDisco = new Label
                {
                    AccessibleDescription = result[idx].ID.ToString(),
                    Name = result[idx].ID.ToString(),
                    Text = texto,
                    TextAlign = ContentAlignment.MiddleCenter,
                    Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                };
                ResultDisco.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                ResultDisco.BackColor = result[idx].DiscoRes == resultadoDisco.OK ? Color.GreenYellow : Color.Red;

                Invoke((Action)(() => tResultados.Controls.Add(ResultDisco, 1, fila)));

                // Solo dibujamos los demás si es NOK
                if (result[idx].DiscoRes != resultadoDisco.OK)
                {
                    if (result[idx].DiamIntRes != 0)
                        texto = result[idx].DiamIntRes.ToString();
                    else
                        texto = "";
                    Label DiamIntResult = new Label
                    {
                        AccessibleDescription = result[idx].ID.ToString(),
                        Text = texto,
                        TextAlign = ContentAlignment.MiddleCenter,
                        Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                    };
                    DiamIntResult.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                    DiamIntResult.BackColor = result[idx].DiamIntRes == resultadoDiam.OK ? DiamIntResult.BackColor : Color.Red;
                    Invoke((Action)(() => tResultados.Controls.Add(DiamIntResult, 2, fila)));


                    if (result[idx].DiamExtRes != 0)
                        texto = result[idx].DiamExtRes.ToString();
                    else
                        texto = "";
                    Label DiamExtResult = new Label
                    {
                        AccessibleDescription = result[idx].ID.ToString(),
                        Text = texto,
                        TextAlign = ContentAlignment.MiddleCenter,
                        Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                    };
                    DiamExtResult.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                    DiamExtResult.BackColor = result[idx].DiamExtRes == resultadoDiam.OK ? DiamExtResult.BackColor : Color.Red;
                    Invoke((Action)(() => tResultados.Controls.Add(DiamExtResult, 3, fila)));


                    if (result[idx].TalInf.result != 0)
                        texto = result[idx].TalInf.result.ToString();
                    else
                        texto = "";
                    Label TalInfRes = new Label
                    {
                        AccessibleDescription = result[idx].ID.ToString(),
                        Text = texto,
                        TextAlign = ContentAlignment.MiddleCenter,
                        Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                    };
                    TalInfRes.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                    TalInfRes.BackColor = result[idx].TalInf.result == resultTal.OK ? TalInfRes.BackColor : Color.Red;
                    Invoke((Action)(() => tResultados.Controls.Add(TalInfRes, 4, fila)));

                    if (result[idx].TalSup.result != 0)
                        texto = result[idx].TalSup.result.ToString();
                    else
                        texto = "";
                    Label TalSupRes = new Label
                    {
                        AccessibleDescription = result[idx].ID.ToString(),
                        Text = texto,
                        TextAlign = ContentAlignment.MiddleCenter,
                        Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                    };
                    TalSupRes.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                    TalSupRes.BackColor = result[idx].TalSup.result == resultTal.OK ? TalSupRes.BackColor : Color.Red;
                    Invoke((Action)(() => tResultados.Controls.Add(TalSupRes, 5, fila)));

                    if (result[idx].CantInfRes != 0)
                        texto = result[idx].CantInfRes.ToString();
                    else
                        texto = "";
                    Label CantInfRes = new Label
                    {
                        AccessibleDescription = result[idx].ID.ToString(),
                        Text = texto,
                        TextAlign = ContentAlignment.MiddleCenter,
                        Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                    };
                    CantInfRes.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                    CantInfRes.BackColor = result[idx].CantInfRes == resultadoCantos.OK ? CantInfRes.BackColor : Color.Red;
                    Invoke((Action)(() => tResultados.Controls.Add(CantInfRes, 6, fila)));

                    if (result[idx].CantSupRes != 0)
                        texto = result[idx].CantSupRes.ToString();
                    else
                        texto = "";
                    Label CantSupRes = new Label
                    {
                        AccessibleDescription = result[idx].ID.ToString(),
                        Text = texto,
                        TextAlign = ContentAlignment.MiddleCenter,
                        Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                    };
                    CantSupRes.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                    CantSupRes.BackColor = result[idx].CantSupRes == resultadoCantos.OK ? CantSupRes.BackColor : Color.Red;
                    Invoke((Action)(() => tResultados.Controls.Add(CantSupRes, 7, fila)));

                    if (result[idx].PorosRes != 0)
                        texto = result[idx].PorosRes.ToString();
                    else
                        texto = "";
                    Label PorosRes = new Label
                    {
                        AccessibleDescription = result[idx].ID.ToString(),
                        Text = texto,
                        TextAlign = ContentAlignment.MiddleCenter,
                        Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                    };
                    PorosRes.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                    PorosRes.BackColor = result[idx].PorosRes == resultadoPoros.OK ? PorosRes.BackColor : Color.Red;
                    Invoke((Action)(() => tResultados.Controls.Add(PorosRes, 8, fila)));
                }


                // Los defectos les dibujamos siempre
                for (int j = 0; j < result[idx].defectos.Length; j++)
                {
                    Label NumPerf = new Label
                    {
                        AccessibleDescription = result[idx].ID.ToString(),
                        Text = result[idx].defectos[j].Perfilometro.ToString(),
                        TextAlign = ContentAlignment.MiddleCenter,
                        Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                    };
                    NumPerf.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                    NumPerf.BackColor = !result[idx].defectos[j].Valido ? NumPerf.BackColor : Color.Red;
                    Invoke((Action)(() => tResultados.Controls.Add(NumPerf, 9, fila)));

                    Label NumROI = new Label
                    {
                        AccessibleDescription = result[idx].ID.ToString(),
                        Text = result[idx].defectos[j].ROI.ToString(),
                        TextAlign = ContentAlignment.MiddleCenter,
                        Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                    };
                    NumROI.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                    NumROI.BackColor = !result[idx].defectos[j].Valido ? NumROI.BackColor : Color.Red;
                    Invoke((Action)(() => tResultados.Controls.Add(NumROI, 10, fila)));

                    Label Diam = new Label
                    {
                        AccessibleDescription = result[idx].ID.ToString(),
                        Text = result[idx].defectos[j].diam.ToString("N2"),
                        TextAlign = ContentAlignment.MiddleCenter,
                        Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                    };
                    Diam.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                    Diam.BackColor = !result[idx].defectos[j].Valido ? Diam.BackColor : Color.Red;
                    Invoke((Action)(() => tResultados.Controls.Add(Diam, 11, fila)));

                    Label Prof = new Label
                    {
                        AccessibleDescription = result[idx].ID.ToString(),
                        Text = result[idx].defectos[j].prof.ToString("N2"),
                        TextAlign = ContentAlignment.MiddleCenter,
                        Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Top | AnchorStyles.Bottom,
                    };
                    Prof.MouseClick += new MouseEventHandler(tResultados_Controles_MouseClick);
                    Prof.BackColor = !result[idx].defectos[j].Valido ? Prof.BackColor : Color.Red;
                    Invoke((Action)(() => tResultados.Controls.Add(Prof, 12, fila)));


                    // Si no es el ultimo, creamos nueva fila
                    if (j != result[idx].defectos.Length - 1)
                    {
                        if (CrearNuevasFilas)
                        {
                            Invoke((Action)(() => tResultados.RowCount++));
                            Invoke((Action)(() => tResultados.RowStyles.Add(new RowStyle(SizeType.Absolute, altoFila))));
                        }

                        fila++;
                    }
                }
            }
            catch (Exception ex)
            {
                aux.AnadirAlarma($"Ocurrió un error añadiendo resultado en histórico: {ex.Message}");
                FormMenuPrincipal.tablaResultados = null;
            }
        }

        private void ModificaResultado(int ID, TableLayoutPanel tabla, List<Resultados> result)
        {
            try
            {
                Historico h = Application.OpenForms["Historico"] as Historico;

                // Buscamos el defecto en la lista
                int idxDiscoLista = result.FindIndex(i => i.ID == ID);
                int filasFinales = result[idxDiscoLista].defectos.Length;
                if (filasFinales < 1) filasFinales = 1;
                int filasIniciales = 0;

                // Eliminamos los controles antigüos
                int ultimaFilaEliminada = 0;
                for (int f = tabla.RowCount - 2; f >= 1; f--)
                {
                    for (int c = 0; c < tabla.ColumnCount; c++)
                    {
                        Control control = tabla.GetControlFromPosition(c, f);
                        if (control != null && Convert.ToInt32(control.AccessibleDescription) == ID)
                        {
                            h.Invoke((Action)(() => tabla.Controls.Remove(control)));
                            if (ultimaFilaEliminada != f)
                            {
                                filasIniciales++;
                                ultimaFilaEliminada = f;
                            }
                        }
                        else if (control != null && ultimaFilaEliminada > f && Convert.ToInt32(control.AccessibleDescription) != ID)
                            break;
                    }
                    if (ultimaFilaEliminada > f)
                        break;
                }
                NumResultadosEnTabla--;

                // Añadimos las filas necesarias
                tabla.RowCount += filasFinales - filasIniciales;
                for (int i = 0; i < filasFinales - filasIniciales; i++)
                    h.Invoke((Action)(() => tabla.RowStyles.Add(new RowStyle(SizeType.Absolute, altoFila))));


                // Movemos los controles hacia abajo lo necesario
                for (int f = tabla.RowCount - 3; f >= ultimaFilaEliminada + filasIniciales; f--)
                {
                    for (int c = 0; c < tabla.ColumnCount; c++)
                    {

                        Control control = h.tResultados.GetControlFromPosition(c, f);
                        if (control != null)
                        {
                            h.Invoke((Action)(() => tabla.SetRow(control, f + (filasFinales - filasIniciales))));
                        }
                    }
                }

                // Volver a escribir los datos del disco en su fila
                AnadeResultado(ultimaFilaEliminada, result, idxDiscoLista, false);
            }
            catch (Exception ex)
            {
                aux.AnadirAlarma($"Ocurrió un error modificando resultados en histórico: {ex.Message}");
                FormMenuPrincipal.tablaResultados = null;
            }
        }

        private void ActualizarDisco_Tick(object sender, EventArgs e)
        {
            ActualizarDatos.Stop();
            if(!PrimerTickSuperado)
            {
                ActualizarDatos.Interval = (int)float.Parse(tbIntervalo.Text) * 1000;
                PrimerTickSuperado = true;
            }

            if (!Th_ActualizarTabla.IsAlive)
            {
                Th_ActualizarTabla = new Thread(Th_start_ActualizarTabla);
                Th_ActualizarTabla.Start();
            }

            ActualizarDatos.Start();
        }

        public static void AnadirFilaArriba(TableLayoutPanel tabla)
        {
            Historico h = Application.OpenForms["Historico"] as Historico;

            // add Row and Row Style
            try
            {
                h.Invoke((Action)(() => tabla.RowCount++));
                h.Invoke((Action)(() => tabla.RowStyles.Add(new RowStyle(SizeType.Absolute, altoFila))));

                // move down row controls that comes after row we want to add
                for (int f = tabla.RowCount - 3; f >= 1; f--)
                {
                    for (int c = 0; c < tabla.ColumnCount; c++)
                    {
                        Control control = h.tResultados.GetControlFromPosition(c, f);
                        if (control != null)
                        {
                            h.Invoke((Action)(() => tabla.SetRow(control, f + 1)));
                        }
                    }
                }
            }
            catch { }
        }

        private void tResultados_Controles_MouseClick(object sender, MouseEventArgs e)
        {
            ModificaImagenDisco(Convert.ToInt32((sender as Label).AccessibleDescription));
        }

        private void cbGuardarMatrices_SelectedValueChanged(object sender, EventArgs e)
        {
            switch ((sender as ComboBox).SelectedIndex)
            {
                case 0:
                    lAviso.Text = "SE GUARDARÁN LAS MATRICES DE TODOS LOS DISCOS.";
                    break;
                case 1:
                    lAviso.Text = "SÓLO SE GUARDARÁN LAS MATRICES DE LOS DISCO OK.";
                    break;
                case 2:
                    lAviso.Text = "SÓLO SE GUARDARÁN LAS MATRICES DE LOS DISCO NO OK.";
                    break;
                case 3:
                    lAviso.Text = "NO SE GUARDARÁ LA MATRÍZ DE NINGÚN DISCO.";
                    break;
                default:
                    lAviso.Text = "NO SE RECONOCE EL MODO DE GUARDADO SELECCIONADO.";
                    break;
            }
            pAviso.Visible = true;
            pAviso.Focus();
        }

        private void bAbrirCarpeta_Click(object sender, EventArgs e)
        {
            try
            {
                ProcessStartInfo startInfo = new ProcessStartInfo
                {
                    Arguments = DirectorioGuardado + "\\..",
                    FileName = "explorer.exe"
                };

                Process.Start(startInfo);
            }
            catch (Exception ex)
            {
                aux.AnadirAlarma("Error al abrir carepta (" + DirectorioGuardado + "\\.." + "): " + ex.Message);
            }
        }

        private void bConfirmarModoGuardarMatrices_Click(object sender, EventArgs e)
        {
            ModoGuardadoMatrices = cbGuardarMatrices.SelectedIndex;
            pAviso.Visible = false;
        }

        private void bCancelarModoGuardarMatrices_Click(object sender, EventArgs e)
        {
            cbGuardarMatrices.SelectedIndex = ModoGuardadoMatrices;
            pAviso.Visible = false;
        }

        private void Historico_FormClosing(object sender, FormClosingEventArgs e)
        {
            FormActivo_Source.Cancel();
            Console.WriteLine("Orden de finalizacion al hilo");

            if (Th_ActualizarTabla.IsAlive)
                Th_ActualizarTabla.Abort();

            if (Th_bAva.IsAlive)
                Th_bAva.Abort();

            if (Th_bRet.IsAlive)
                Th_bRet.Abort();

            if (Th_bRecargar.IsAlive)
                Th_bRecargar.Abort();
        }

        private void bAva_MouseEnter(object sender, System.EventArgs e)
        {
            (sender as Button).BackgroundImage = new Bitmap(aux.pathRecursosHMI + "\\FLECHA IZQ 4.png");
        }

        private void bAva_MouseLeave(object sender, System.EventArgs e)
        {
            (sender as Button).BackgroundImage = new Bitmap(aux.pathRecursosHMI + "\\FLECHA IZQ 3.png");
        }

        private void bRet_MouseEnter(object sender, EventArgs e)
        {
            (sender as Button).BackgroundImage = new Bitmap(aux.pathRecursosHMI + "\\FLECHA DCH 4.png");
        }

        private void bRet_MouseLeave(object sender, EventArgs e)
        {
            (sender as Button).BackgroundImage = new Bitmap(aux.pathRecursosHMI + "\\FLECHA DCH 3.png");
        }

        private void bActualizar_Click(object sender, EventArgs e)
        {
            ActualizarDatos.Enabled = !ActualizarDatos.Enabled;
            bActualizar.BackColor = ActualizarDatos.Enabled ? Color.FromArgb(128, 128, 255) : Color.Tomato;
            bActualizar.ForeColor = ActualizarDatos.Enabled ? Color.White : Color.Black;
            bActualizar.Text = ActualizarDatos.Enabled ? "PAUSAR" : "REANUDAR";
        }

        private void tbIntervalo_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label11, 1, 600, out float val))
                ActualizarDatos.Interval = (int)(val * 1000);
        }

        public void EliminarFilasIntermedias()
        {
            try
            {

                // Validamos que haya al menos 3 filas (para que exista una intermedia)
                if (tResultados.RowCount <= 2)
                    return;

                // Recorremos desde la penúltima fila hacia la segunda (índices del medio)
                for (int row = tResultados.RowCount - 2; row > 0; row--)
                {
                    for (int col = 0; col < tResultados.ColumnCount; col++)
                    {
                        var control = tResultados.GetControlFromPosition(col, row);
                        if (control != null)
                        {
                            tResultados.Controls.Remove(control);
                            control.Dispose();
                        }
                    }

                    // Eliminamos también el estilo de la fila si corresponde
                    if (tResultados.RowStyles.Count > row)
                        tResultados.RowStyles.RemoveAt(row);
                }

                // Ajustamos RowCount para reflejar solo la fila 0 y la última
                tResultados.RowCount = 2;
                NumResultadosEnTabla = 0;
            }
            catch (Exception ex)
            {
                aux.AnadirAlarma("Ocurrió una excpeción eliminando filas intermedias: " + ex.Message);
            }
        }

        private void bRet_Click(object sender, EventArgs e)
        {
            // Pausamos la actualizacion automatica
            ActualizarDatos.Enabled = false;
            bActualizar.BackColor = ActualizarDatos.Enabled ? Color.FromArgb(128, 128, 255) : Color.Tomato;
            bActualizar.ForeColor = ActualizarDatos.Enabled ? Color.White : Color.Black;
            bActualizar.Text = ActualizarDatos.Enabled ? "PAUSAR" : "REANUDAR";

            if (!Th_bRet.IsAlive)
            {
                Th_bRet = new Thread(Th_Start_bRet);
                Th_bRet.Start();
            }
        }

        private void bAva_Click(object sender, EventArgs e)
        {
            if (!Th_bAva.IsAlive)
            {
                Th_bAva = new Thread(Th_Start_bAva);
                Th_bAva.Start();
            }
        }

        private void tbNumDatos_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label11, 1, 15, out int val))
                NumeroDatosMostrados = val;
        }

        private void bRecargar_Click(object sender, EventArgs e)
        {
            if (!Th_bRecargar.IsAlive)
            {
                Th_bRecargar = new Thread(Th_Start_bRecargar);
                Th_bRecargar.Start();
            }
        }
    }
}