using System;
using System.Collections.Generic;
using System.Data;
using System.Data.Entity;
using System.Diagnostics;
using System.Drawing;
using System.Linq;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;
using static EXEN.EXEN_Procesamiento;
using static Microsoft.EntityFrameworkCore.DbLoggerCategory;

namespace Inspeccion_de_poros
{
    public partial class Historico : Form
    {
        FormMenuPrincipal f = (FormMenuPrincipal)Application.OpenForms["FormMenuPrincipal"];
        static string ImgDiscosPath = aux.pathRecursos + "\\RenderDisco\\350";
        static public int perfilometro = 0;
        static public int ROI = 0;
        static public Resultados UltimoRes;
        public static int NumResultadosEnTabla = 0;
        static SemaphoreSlim semafTablaResultados = new SemaphoreSlim(1);
        static CancellationTokenSource FormActivo_Source = new CancellationTokenSource();
        static CancellationToken FormActivo = FormActivo_Source.Token;
        public TableLayoutPanel TablaEnBlanco = new TableLayoutPanel();

        static int tamanoPagina = 5;
        public static List<Resultados> Resultados = new List<Resultados>();
        private static int paginaActual = 0;
        private static bool hayMasPaginas = false;

        //Filtrado
        private bool _filtroActivo;
        private DateTime _filtroDesde;
        private DateTime _filtroHasta;
        private int? _filtroId;
        private short? _filtroOK; // 0=Ambos,1=OK,2=NOK

        // Parpadeo
        private System.Windows.Forms.Timer _blinkTimer;
        private bool _blinkOn;
        private (int perf, int roi)? _blinkTarget; // índices base 0
        private ulong _currentDiskId;
        private struct GridSelIndexOnly
        {
            public int SelectedRowIndex;           // índice de la fila seleccionada
            public int FirstDisplayedRowIndex;     // para scroll
            public int FirstDisplayedColumnIndex;  // opcional
        }

        // Controlar reentradas al refrescar la tabla
        private bool _suspendSelectionChanged;

        // --- Cache fondos para no recargar del disco cada vez ---
        private Bitmap _bgSuperior, _bgCanto, _bgInferior;

        //Constructor del formulario
        public Historico()
        {
            InitializeComponent();
            if (result.Count > 0) ModificaImagenDisco(result.Last().ID);


            //if (cbGuardarMatrices.SelectedIndex < 0)
            //    cbGuardarMatrices.SelectedIndex = ModoGuardadoMatrices;

            pAviso.Visible = false;
            FormActivo_Source = new CancellationTokenSource();
            tbNumDatos.Text = tamanoPagina.ToString("N0");
            ActualizarDatos.Interval = 1000;
            tbIntervalo.Text = (ActualizarDatos.Interval / 1000).ToString("N1");
            semafTablaResultados = new SemaphoreSlim(1);

            //Dar formato a la tabla de datos
            ConfigurarTablaResultados();
            //this.Load += Historico_Load; //Carga los datos en la tabla al abrir el formulario
        }

        private async Task ActualizarTablaAsync()
        {
            List<Inspeccion> Datos = new List<Inspeccion>();

            try
            {
                using (var context = new ApplicationDBContext())
                {
                    if(!_filtroActivo)
                        Datos = await context.Inspecciones
                            .OrderByDescending(x => x.Fecha)
                            .Skip(paginaActual * tamanoPagina)
                            .Take(tamanoPagina + 1)
                            .ToListAsync()
                            .ConfigureAwait(true); // volver al hilo UI
                    else
                    {
                        DateTime fechaBase = new DateTime(2000, 1, 1);
                        IQueryable<Inspeccion> query = context.Inspecciones;

                        if (_filtroDesde != fechaBase && _filtroHasta != fechaBase)
                            query = query
                                .Where(x => x.Fecha >= _filtroDesde && x.Fecha < _filtroHasta);

                        if (_filtroId.HasValue)
                            query = query.Where(x => x.Id == _filtroId.Value.ToString());
                        
                        if (_filtroOK == 1)
                            query = query.Where(x => x.Resultado == true);
                        else if (_filtroOK == 2)
                            query = query.Where(x => x.Resultado == false);

                        Datos = await query
                                .OrderByDescending(x => x.Fecha)
                                .Skip(paginaActual * tamanoPagina)
                                .Take(tamanoPagina + 1)
                                .ToListAsync()
                                .ConfigureAwait(true); // volver al hilo UI
                    }

                        hayMasPaginas = Datos.Count > tamanoPagina;

                    if (hayMasPaginas)
                        Datos.RemoveAt(Datos.Count - 1);

                    bRet.Enabled = paginaActual > 0;
                    bAva.Enabled = hayMasPaginas;
                    lPagina.Text = "Página " + (paginaActual + 1).ToString();

                    tablaResultados.DataSource = ConvertirTabla(Datos);
                }
            }
            catch (Exception ex)
            {
                if (ex.Message != "Subproceso anulado.\n")
                    aux.AnadirAlarma("Ocurrió un problema en ActualizarTablaAsync" + ex.Message);
            }
        }

        /*
         * CONVERTIR FORMATO DATOS BBDD
         * Esta función convierte los datos obtenidos de la BBDD en bruto a un formato que se puede mostrar en la tabla de resultados del histórico.
         * Convierte bool en string OK NOK
         * Deserializa los defectos de los poros y los añade como una fila de resultados.
        */
        public static List<HistoricoView> ConvertirTabla(List<Inspeccion> resultados)
        {
            var lista = new List<HistoricoView>();
            foreach (Inspeccion res in resultados)
            {
                if (res == null) continue;
                var hist = new HistoricoView
                {
                    Id = res.Id.ToString(),
                    Fecha = res.Fecha,
                    Resultado = res.Resultado != null && res.Resultado == true ? "OK" : "NOK",
                    DiamExtRes = res.DiamExt_resultado,
                    //DiamIntRes = res.DiamInt_resultado,
                    TalInfRes = res.TalInf_resultado,
                    TalSupRes = res.TalSup_resultado,
                    Alabeo = res.Alabeo?.ToString("N2"),
                    //CantoInfRes = res.CantoInf_resultado != null && res.CantoInf_resultado == true ? "OK" : "NOK",
                    //CantoSupRes = res.CantoSup_resultado != null && res.CantoSup_resultado == true ? "OK" : "NOK",
                    PorosRes = res.Poros_resultado != null && res.Poros_resultado == true ? "OK" : "NOK"
                };
                lista.Add(hist);

                if (!string.IsNullOrEmpty(res.Poros))
                {

                    Defecto[] defectos = BBDD.DeserializarDefectos(res.Poros);
                    foreach (Defecto def in defectos)
                    {
                        var poro = new HistoricoView
                        {
                            Id = res.Id.ToString(),
                            Perf = def.Perfilometro.ToString(),
                            RegionOfInt = def.ROI.ToString(),
                            DiamPoro = def.diam.ToString("N2"),
                            ProfPoro = def.prof.ToString("N2"),
                            PoroOK = def.Valido == true ? "NOK" : "OK",
                        };
                        lista.Add(poro);
                    }
                }
            }
            return (lista);
        }

        private void ModificaImagenDisco(ulong ID)
        {

            _currentDiskId = ID;

            Defecto[] defCap = f.db.GetDefectosPorIDAnalisisActual((long)ID);

            // Si no hay defectos -> solo fondos y salimos
            if (defCap == null || defCap.Length == 0)
            {
                pbSuperior.Image = new Bitmap(_bgSuperior);
                pbCanto.Image = new Bitmap(_bgCanto);
                pbInferior.Image = new Bitmap(_bgInferior);
                return;
            }

            // banderas como ya haces
            int[][] banderas = new int[8][];
            banderas[0] = new int[2];
            banderas[1] = new int[2];
            banderas[2] = new int[3];
            banderas[3] = new int[3];
            banderas[4] = new int[3];
            banderas[5] = new int[3];
            banderas[6] = new int[4];
            banderas[7] = new int[4];

            for (int i = 0; i < defCap.Length; i++)
            {
                int NumPerf = defCap[i].Perfilometro - 1;
                int NumROI = defCap[i].ROI - 1;

                if (NumPerf < 0) NumPerf = 0;
                if (NumROI < 0) NumROI = 0;

                // Mapa especial 4-7 -> 5-3
                if (NumPerf == 4 && NumROI == 7)
                {
                    NumPerf = 5;
                    NumROI = 3;
                }

                bool NOK = defCap[i].Valido;
                int val = banderas[NumPerf][NumROI];

                if (NOK) val = 2;
                else if (!NOK && val != 2) val = 1;

                banderas[NumPerf][NumROI] = val;
            }

            char[] char_zona = { 'S', 'C', 'I' };
            PictureBox[] pb_zona = { pbSuperior, pbCanto, pbInferior };
            int[][] perfilometros_zona = { new int[] { 1, 2, 3 }, new int[] { 0 }, new int[] { 4, 5, 6, 7 } };

            // Fondos cacheados para cada zona
            Bitmap[] fondos = { _bgSuperior, _bgCanto, _bgInferior };

            for (int i = 0; i < char_zona.Length; i++)
            {
                int width = pb_zona[i].Width;
                int height = pb_zona[i].Height;
                Rectangle rect = new Rectangle(0, 0, width, height);

                // Base transparente + fondo cacheado
                Bitmap img = new Bitmap(width, height);
                using (Graphics g = Graphics.FromImage(img))
                {
                    g.Clear(Color.Transparent);
                    g.DrawImage(fondos[i], rect);

                    // Recorremos y dibujamos
                    for (int p = 0; p < banderas.Length; p++)
                    {
                        if (!perfilometros_zona[i].Contains(p)) continue;

                        for (int r = 0; r < banderas[p].Length; r++)
                        {
                            int flag = banderas[p][r];
                            if (flag == 0) continue;

                            // --- Parpadeo: omitir esta ROI si es el objetivo y estamos en "apagado"
                            if (_blinkTarget.HasValue && !_blinkOn)
                            {
                                var bt = _blinkTarget.Value; // (perf, roi)
                                if (bt.perf == p && bt.roi == r)
                                {
                                    // saltamos el dibujado en este tick
                                    continue;
                                }
                            }

                            if (flag == 2)
                            {
                                using (var ov = new Bitmap(System.IO.Path.Combine(
                                    ImgDiscosPath, $"{char_zona[i]}-{(p + 1)}-{(r + 1)}-NOK.PNG")))
                                {
                                    g.DrawImage(ov, rect);
                                }
                            }
                            else if (flag == 1)
                            {
                                using (var ov = new Bitmap(System.IO.Path.Combine(
                                    ImgDiscosPath, $"{char_zona[i]}-{(p + 1)}-{(r + 1)}-OK.PNG")))
                                {
                                    g.DrawImage(ov, rect);
                                }
                            }
                        }
                    }
                }

                // Asignamos al PictureBox
                var old = pb_zona[i].Image;
                pb_zona[i].Image = img;
                old?.Dispose();
            }
        }

        private async void ActualizarDisco_Tick(object sender, EventArgs e)
        {
            ActualizarDatos.Stop();
            var st = CaptureByIndex();
            _suspendSelectionChanged = true;
            try { await ActualizarTablaAsync(); }
            finally { _suspendSelectionChanged = false; }

            RestoreByIndex(st);

            ActualizarDatos.Start();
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
            //ModoGuardadoMatrices = cbGuardarMatrices.SelectedIndex;
            //pAviso.Visible = false;
        }

        private void bCancelarModoGuardarMatrices_Click(object sender, EventArgs e)
        {
            //cbGuardarMatrices.SelectedIndex = ModoGuardadoMatrices;
            //pAviso.Visible = false;
        }

        private void Historico_FormClosing(object sender, FormClosingEventArgs e)
        {
            FormActivo_Source.Cancel();
            Console.WriteLine("Orden de finalizacion al hilo");
        }

        private void bAva_MouseEnter(object sender, System.EventArgs e)
        {
            (sender as Button).BackgroundImage = new Bitmap(aux.pathRecursosHMI + "\\FLECHA DCH 4.png");
        }

        private void bAva_MouseLeave(object sender, System.EventArgs e)
        {
            (sender as Button).BackgroundImage = new Bitmap(aux.pathRecursosHMI + "\\FLECHA DCH 3.png");
        }

        private void bRet_MouseEnter(object sender, EventArgs e)
        {
            (sender as Button).BackgroundImage = new Bitmap(aux.pathRecursosHMI + "\\FLECHA IZQ 4.png");
        }

        private void bRet_MouseLeave(object sender, EventArgs e)
        {
            (sender as Button).BackgroundImage = new Bitmap(aux.pathRecursosHMI + "\\FLECHA IZQ 3.png");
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
            if (aux.ParseFloat(sender, e, label6, 1, 600, out float val))
                ActualizarDatos.Interval = (int)(val * 1000);
        }

        

        private async void bRet_Click(object sender, EventArgs e)
        {
            if (paginaActual > 0)
            {
                paginaActual--;
                await ActualizarTablaAsync();
            }
            else
            {
                aux.AnadirAlarma("No hay más páginas que mostrar");
                return;
            }
        }

        private async void bAva_Click(object sender, EventArgs e)
        {
            // Pausamos la actualizacion automatica
            ActualizarDatos.Enabled = false;
            bActualizar.BackColor = Color.Tomato;
            bActualizar.ForeColor =Color.Black;
            bActualizar.Text = "REANUDAR";

            if (hayMasPaginas)
            {
                paginaActual++;
                await ActualizarTablaAsync();
            }
            else
            {
                aux.AnadirAlarma("No hay más páginas que mostrar");
                return;
            }
        }

        private void tbNumDatos_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label6, 1, 15, out int val))
                tamanoPagina = val;
        }

        private async void bRecargar_Click(object sender, EventArgs e)
        {
            _filtroActivo = false;
            ActualizarDatos.Enabled = true;
            await ActualizarTablaAsync();
            //Volvemos a la página inicial
            paginaActual = 0;

            dtInicio.Value = new DateTime(2000, 1, 1);
            dtFin.Value = new DateTime(2000, 1, 1);
        }

        /*
         * FORMATO ENCABEZADOS TABLA
         * Oculta la columna de la izquierda
         */
        private void ConfigurarTablaResultados()
        {
            tablaResultados.EnableHeadersVisualStyles = false;
            tablaResultados.ColumnHeadersDefaultCellStyle.Font = new Font("Microsoft Sans Serif", 10F, FontStyle.Regular);
            tablaResultados.ColumnHeadersDefaultCellStyle.Alignment = DataGridViewContentAlignment.MiddleCenter;
            tablaResultados.ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode.DisableResizing;
            tablaResultados.ColumnHeadersHeight = 40;

            //Al pinchar una celda se selecciona la fila
            tablaResultados.SelectionMode = DataGridViewSelectionMode.FullRowSelect;
            tablaResultados.MultiSelect = false;
            tablaResultados.AllowUserToResizeRows = false;
            tablaResultados.ReadOnly = true;

            //tablaResultados.CellBorderStyle = DataGridViewCellBorderStyle.SingleHorizontal;
            tablaResultados.GridColor = Color.White;
        }

        private async void Historico_Load(object sender, EventArgs e)
        {
            // Configuramos el timer de parpadeo
            _blinkTimer = new System.Windows.Forms.Timer { Interval = 500 };
            _blinkTimer.Tick += (s, ev) =>
            {
                _blinkOn = !_blinkOn;
                if (_blinkTarget.HasValue && _currentDiskId != 0UL)
                    ModificaImagenDisco(_currentDiskId);
            };

            // Cachea los fondos para cada zona
            _bgSuperior = new Bitmap(System.IO.Path.Combine(ImgDiscosPath, "S.PNG"));
            _bgCanto = new Bitmap(System.IO.Path.Combine(ImgDiscosPath, "C.PNG"));
            _bgInferior = new Bitmap(System.IO.Path.Combine(ImgDiscosPath, "I.PNG"));

            //Carga inicial de la tabla
            _suspendSelectionChanged = true;
            try { await ActualizarTablaAsync(); }
            finally { _suspendSelectionChanged = false; }

            // Dibujo inicial si hay fila seleccionada
            if (tablaResultados.SelectedRows.Count > 0)
            {
                var hv = tablaResultados.SelectedRows[0].DataBoundItem as HistoricoView;
                if (hv != null && ulong.TryParse(hv.Id, out var id))
                {
                    _currentDiskId = id;
                    ModificaImagenDisco(id);
                }
            }

            //Inicializa fecha de los filtros
            dtInicio.Value = new DateTime(2000, 1, 1);
            dtFin.Value = new DateTime(2000, 1, 1);
        }

        //Mostrar imégenes de poros al seleccionar una fila de la tabla
        private void tablaResultados_SelectionChanged(object sender, EventArgs e)
        {
            if (_suspendSelectionChanged) return;

            if (tablaResultados.SelectedRows.Count > 0)
            {
                var fila = tablaResultados.SelectedRows[0];
                var dato = fila?.DataBoundItem as HistoricoView;
                if (dato == null) return;

                if (!ulong.TryParse(dato.Id, out var id)) return;

                // Parpadeo exacto si la fila es poro
                bool esPoro = dato.DiamPoro != null;

                if (esPoro)
                {

                    int p = Math.Max(0, int.Parse(dato.Perf) - 1);
                    int r = Math.Max(0, int.Parse(dato.RegionOfInt) - 1);
                    _blinkTarget = (p, r);
                    _blinkOn = true;
                    _blinkTimer.Start();
                }
                else
                {
                    _blinkTimer.Stop();
                    _blinkTarget = null;
                }

                _currentDiskId = id;
                ModificaImagenDisco(id);
            }
        }

        // Captura el estado actual de selección y scroll de la tabla
        private GridSelIndexOnly CaptureByIndex()
        {
            return new GridSelIndexOnly
            {
                SelectedRowIndex = (tablaResultados.SelectedRows.Count > 0)
                    ? tablaResultados.SelectedRows[0].Index
                    : Math.Max(0, tablaResultados.CurrentCell?.RowIndex ?? 0),
                FirstDisplayedRowIndex = tablaResultados.FirstDisplayedScrollingRowIndex >= 0
                    ? tablaResultados.FirstDisplayedScrollingRowIndex : 0,
                FirstDisplayedColumnIndex = tablaResultados.FirstDisplayedScrollingColumnIndex >= 0
                    ? tablaResultados.FirstDisplayedScrollingColumnIndex : 0
            };
        }

        private async void bFiltrar_Click(object sender, EventArgs e)
        {
            // Guardamos los valores del filtro
            _filtroDesde = dtInicio.Value.Date;
            _filtroHasta = dtFin.Value.Date.AddDays(1); // Hasta fin del día

            if (int.TryParse(tbID.Text.Trim(), out int id))
                _filtroId = id;
            else
                _filtroId = null;

            _filtroOK = (short)cbResultado.SelectedIndex;

            _filtroActivo = true;

            ActualizarDatos.Enabled = false;
            bActualizar.BackColor = Color.Tomato;
            bActualizar.ForeColor = Color.Black;
            bActualizar.Text = "REANUDAR";

            paginaActual = 0;           // al aplicar filtro, volvemos a la página 1

            await ActualizarTablaAsync();   // refrescamos con el filtro aplicado
        }

        //Restaura la selección y scroll de la tabla según el estado capturado para evitar que se pierda al actualizar
        private void RestoreByIndex(GridSelIndexOnly st)
        {
            _suspendSelectionChanged = true;
            try
            {
                int rowCount = tablaResultados.RowCount;
                if (rowCount == 0) return;

                int idx = Math.Max(0, Math.Min(st.SelectedRowIndex, rowCount - 1));
                var row = tablaResultados.Rows[idx];

                tablaResultados.ClearSelection();
                row.Selected = true;
                tablaResultados.CurrentCell = row.Cells[
                    Math.Max(0, Math.Min(st.FirstDisplayedColumnIndex, tablaResultados.ColumnCount - 1))
                ];

                tablaResultados.FirstDisplayedScrollingRowIndex =
                    Math.Max(0, Math.Min(st.FirstDisplayedRowIndex, rowCount - 1));
                tablaResultados.FirstDisplayedScrollingColumnIndex =
                    Math.Max(0, Math.Min(st.FirstDisplayedColumnIndex, Math.Max(0, tablaResultados.ColumnCount - 1)));
            }
            finally
            {
                _suspendSelectionChanged = false;
            }
        }

        /*
         * FORMATO DE CELDAS
         * Esta funcion se encarga de dar formato a las celdas de la tabla de resultados en verde si el texto es Ok y en rojo si es NOk
        */
        private void tablaResultados_CellFormatting(object sender, DataGridViewCellFormattingEventArgs e)
        {
            if (e.Value is string texto)
            {
                if (texto == "OK")
                {
                    e.CellStyle.BackColor = Color.LightGreen;
                    e.CellStyle.ForeColor = Color.Black;
                }
                else if (texto == "NOK")
                {
                    e.CellStyle.BackColor = Color.IndianRed;
                    e.CellStyle.ForeColor = Color.White;
                }
                else
                {
                    // Opcional: estilo neutro para otros valores
                    e.CellStyle.BackColor = Color.White;
                    e.CellStyle.ForeColor = Color.Black;
                }
            }
        }
    }
}