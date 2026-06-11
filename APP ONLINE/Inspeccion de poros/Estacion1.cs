using EXEN;
using System;
using System.Collections.Generic;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Web.UI.WebControls;
using System.Windows.Forms;

namespace Inspeccion_de_poros
{
    public partial class Estacion1 : Form
    {
        private readonly ApplicationDBContext _context;

        public Estacion1(ApplicationDBContext context)
        {
            InitializeComponent();
            _context = context;
        }

        private void ActualizarDatos_Tick(object sender, EventArgs e)
        {
            ActualizarDatos.Stop();
            SuspendLayout();
            
            if (!EXEN_Conexion.EstadoPerfilometros[0])
            {
                lP1.ForeColor = Color.White;
                lP1.BackColor = Color.Tomato;
                lP1.Text = "COMUNICACIÓN NOK";
            }
            else
            {
                lP1.ForeColor = Color.Black;
                lP1.BackColor = Color.GreenYellow;
                lP1.Text = "COMUNICACIÓN OK";
            }

            ResumeLayout();
            PerformLayout();
            ActualizarDatos.Start();
            
        }

        private void Estacion1_Shown(object sender, EventArgs e)
        {
            var DatosGuardados = _context.Posiciones.Where(x => x.Receta == (int)Estados.Receta && x.Estacion == 1).OrderBy(y => y.NumeroCaptura).ToList();
            if (DatosGuardados != null)
            {
                List<EstacionView> Posiciones = new List<EstacionView> { };

                int i = 1;
                foreach(var dato in DatosGuardados)
                {
                    EstacionView datoView = new EstacionView();
                    datoView.Zona = "Zona " + i;
                    datoView.Enabled = dato.Enabled;
                    datoView.VelGiro=dato.VelGiro;
                    datoView.PosX=dato.PosX;
                    datoView.PosY=dato.PosY;
                    datoView.PosZ=dato.PosZ;
                    Posiciones.Add(datoView);
                    i++;
                }
                
                tablaPosiciones.DataSource = Posiciones;
                
            }
            FormatoTabla();
        }

        private void tablaPosiciones_CellValueChanged(object sender, DataGridViewCellEventArgs e)
        {
            if (e.RowIndex < 0 || e.ColumnIndex < 0) return;

            // Obtener el objeto de datos asociado a la fila
            var posView = tablaPosiciones.Rows[e.RowIndex].DataBoundItem as EstacionView;

            if (posView != null)
            {
                var item =_context.Posiciones.Where(r => r.Receta==Estados.Receta && r.NumeroCaptura==(e.RowIndex+1) && r.Estacion==1).FirstOrDefault();
                item.Enabled = posView.Enabled;
                item.VelGiro = posView.VelGiro;
                item.PosX = posView.PosX;
                item.PosY = posView.PosY;
                item.PosZ = posView.PosZ;

                _context.SaveChanges();

                Ciclos.PosicionesE1 = _context.Posiciones
                        .Where(r => r.Receta == Estados.Receta && r.Estacion == 1)
                        .OrderBy(s => s.NumeroCaptura)
                        .AsEnumerable()
                        .Select(t => new[] { t.PosX ?? 0, t.PosY ?? 0, t.PosZ ?? 0 })
                        .ToArray();
                Ciclos.VelGiroE1 = _context.Posiciones
                        .Where(r => r.Receta == Estados.Receta && r.Estacion == 1)
                        .OrderBy(s => s.NumeroCaptura)
                        .AsEnumerable()
                        .Select(t => t.VelGiro ?? 0)
                        .ToArray();
                Ciclos.ZonasEstacion1 = _context.Posiciones
                        .Where(r => r.Receta == Estados.Receta && r.Estacion == 1)
                        .OrderBy(s => s.NumeroCaptura)
                        .AsEnumerable()
                        .Select(t => t.Enabled)
                        .ToArray();
            }
        }

        //DAR FORMATO A LA TABLA DE POSICIONES
        private void FormatoTabla()
        {
            tablaPosiciones.Width = 803 + tablaPosiciones.Columns["Zona"].Width + tablaPosiciones.Columns["Enabled"].Width;
            tablaPosiciones.Height = 252;

            tablaPosiciones.RowTemplate.Height = 50; // altura en píxeles
            tablaPosiciones.AutoSizeRowsMode = DataGridViewAutoSizeRowsMode.None;

            tablaPosiciones.Columns["Zona"].ReadOnly = true;
            tablaPosiciones.EnableHeadersVisualStyles = false;
            tablaPosiciones.ColumnHeadersDefaultCellStyle.BackColor = Color.FromArgb(255, 12, 61, 92);
            tablaPosiciones.ColumnHeadersDefaultCellStyle.ForeColor = Color.White;
            tablaPosiciones.ColumnHeadersDefaultCellStyle.Font = new Font("Microsoft Sans Serif", 18F, FontStyle.Regular);
            tablaPosiciones.ColumnHeadersDefaultCellStyle.Alignment = DataGridViewContentAlignment.MiddleCenter;
            tablaPosiciones.ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode.DisableResizing;
            tablaPosiciones.ColumnHeadersHeight = 50;

            tablaPosiciones.Columns["Enabled"].HeaderText = "Activa";
            tablaPosiciones.Columns["VelGiro"].HeaderText = "Velocidad (%)";
            tablaPosiciones.Columns["VelGiro"].Width = 200;
            tablaPosiciones.Columns["PosX"].HeaderText = "Posición X (mm)";
            tablaPosiciones.Columns["PosX"].Width = 200;
            tablaPosiciones.Columns["PosY"].HeaderText = "Posición Y (mm)";
            tablaPosiciones.Columns["PosY"].Width = 200;
            tablaPosiciones.Columns["PosZ"].HeaderText = "Posición Z (º)";
            tablaPosiciones.Columns["PosZ"].Width = 200;

            tablaPosiciones.DefaultCellStyle.Font = new Font("Microsoft Sans Serif", 15F, FontStyle.Regular);
            tablaPosiciones.DefaultCellStyle.Alignment = DataGridViewContentAlignment.MiddleCenter;

            tablaPosiciones.RowHeadersVisible = false; // Oculta la columna de la izquierda

            foreach (DataGridViewRow row in tablaPosiciones.Rows)
            {
                row.Cells[0].Style.BackColor = Color.FromArgb(255, 12, 61, 92); // Primera columna
                row.Cells[0].Style.ForeColor = Color.White;
                row.Height = 50;
            }
        }
    }

    //Clase de visualizacion de posiciones
    public class EstacionView
    {
        public string Zona {  get; set; }
        public bool Enabled { get; set; }
        public int? VelGiro {  get; set; }
        public float? PosX { get; set; }
        public float? PosY { get; set; }
        public float? PosZ { get; set; }
    }
}
