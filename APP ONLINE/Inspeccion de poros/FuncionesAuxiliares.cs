using Force.Crc32;
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.IO;
using System.Linq;
using System.Net;
using System.Text;
using System.Text.Json;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Windows.Forms.DataVisualization.Charting;

namespace Inspeccion_de_poros
{
    public class aux
    {
        // Directorios
        public static string pathRecursos = "C:\\Recursos";
        public static string pathImgROI = pathRecursos + "\\CapPerfilometros";
        public static string pathRecursosHMI = pathRecursos + "\\HMI";
        public static string pathResultadosDebug = pathRecursos + "\\01_Laseres\\08_Debug";
        public static string pathConfiguraciones = pathRecursos + "\\01_Laseres\\05_Configuraciones";
        public static string pathConfiguracionesIniciales = pathRecursos + "\\01_Laseres\\05_ConfiguracionesIniciales";
        public static string pathParametrizaciones = pathRecursos + "\\02_Parametrizaciones";
        public static string patLog_BBDD = Environment.MachineName != "DESKTOP-OR2I72T" ? "D:\\000_DBBDD\\03_logs" : "C:\\00_Datos";

        // variables
        public static int EstadoReferenciaCambiada = 0; // 0-> Ref confirmada, 1-> Necesario abrir puerta, 2-> Necesario pulsar en label
        private static Color[] ColoresROIs = {Color.Blue, Color.Green, Color.Red, Color.Black};
        public static bool[] Ensayos = Enumerable.Repeat(true, 26).ToArray();
        

        // funciones
        public static void AnadirAlarma(string mnsj)
        {
            if(!FormMenuPrincipal.TextoAlarmasApp.Contains(mnsj))
            {
                FormMenuPrincipal.semafAlarmasApp.Wait();
                FormMenuPrincipal.TextoAlarmasApp = FormMenuPrincipal.TextoAlarmasApp.Append(mnsj).ToArray();
                FormMenuPrincipal.semafAlarmasApp.Release();
            }
        }

        public static bool CheckLogIn()
        {
            if (FormMenuPrincipal.login)
                return true;
            else
            {
                GestionUsuarios g = new GestionUsuarios();
                g.ShowDialog();
                return false;
            }
        }

        public static TableLayoutPanel ClonarTabla(TableLayoutPanel original)
        {
            // Crear un nuevo TableLayoutPanel con las mismas propiedades básicas
            TableLayoutPanel copia = new TableLayoutPanel
            {
                RowCount = original.RowCount,
                ColumnCount = original.ColumnCount,
                Dock = original.Dock,
                AutoSize = original.AutoSize,
                CellBorderStyle = original.CellBorderStyle,
                Location = original.Location,
                Size = original.Size,
                Padding = original.Padding,
                Margin = original.Margin,
                BackColor = original.BackColor,
                AutoScroll = original.AutoScroll,
            };

            // Copiar estilos de filas y columnas
            foreach (RowStyle style in original.RowStyles)
            {
                copia.RowStyles.Add(new RowStyle(style.SizeType, style.Height));
            }
            foreach (ColumnStyle style in original.ColumnStyles)
            {
                copia.ColumnStyles.Add(new ColumnStyle(style.SizeType, style.Width));
            }

            // Copiar cada Label con sus propiedades de estilo
            foreach (Control control in original.Controls)
            {
                if (control is Label labelOriginal)
                {
                    // Crear un nuevo Label y copiar sus propiedades de estilo
                    Label labelCopia = new Label
                    {
                        Text = labelOriginal.Text,
                        Dock = labelOriginal.Dock,
                        Margin = labelOriginal.Margin,
                        Padding = labelOriginal.Padding,
                        Size = labelOriginal.Size,
                        Name = labelOriginal.Name,
                        TextAlign = labelOriginal.TextAlign,
                        BackColor = labelOriginal.BackColor,
                        ForeColor = labelOriginal.ForeColor,
                        Font = labelOriginal.Font,
                        AutoSize = labelOriginal.AutoSize
                    };

                    // Obtener la posición del Label en el TableLayoutPanel original
                    int row = original.GetRow(labelOriginal);
                    int col = original.GetColumn(labelOriginal);

                    // Agregar el Label copiado en la misma posición en el TableLayoutPanel de destino
                    copia.Controls.Add(labelCopia, col, row);
                }
            }

            return copia;
        }



        public static bool ParseInt(object sender, KeyPressEventArgs e, Label l, int min, int max, out int val)
        {
            if (e.KeyChar == '\r')
            {
                string a = (sender as TextBox).Text;
                try
                {
                    val = Int32.Parse(a);
                    if (val < min) { val = min; }
                    else if (val > max) { val = max; }

                    (sender as TextBox).Text = val.ToString();
                    l.Focus();

                    return true;
                }
                catch (Exception)
                {
                    val = 0;
                    return false;
                }
            }

            val = 0;
            return false;
        }
        
        public static bool ParseIntCompruebaMax(object sender, KeyPressEventArgs e, TextBox tbMax, Label l, int min, int max, out int val)
        {
            if (e.KeyChar == '\r')
            {
                string a = (sender as TextBox).Text;
                try
                {
                    val = Int32.Parse(a);
                    val = (int)ComprobarMaximo(val, tbMax);
                    if (val < min) { val = min; }
                    else if (val > max) { val = max; }

                    (sender as TextBox).Text = val.ToString();
                    l.Focus();

                    return true;
                }
                catch (Exception)
                {
                    val = 0;
                    return false;
                }
            }

            val = 0;
            return false;
        }

        public static bool ParseIntCompruebaMin(object sender, KeyPressEventArgs e, TextBox tbMin, Label l, int min, int max, out int val)
        {
            if (e.KeyChar == '\r')
            {
                string a = (sender as TextBox).Text;
                try
                {
                    val = Int32.Parse(a);
                    val = (int)ComprobarMinimo(val, tbMin);
                    if (val < min) { val = min; }
                    else if (val > max) { val = max; }

                    (sender as TextBox).Text = val.ToString();
                    l.Focus();

                    return true;
                }
                catch (Exception)
                {
                    val = 0;
                    return false;
                }
            }

            val = 0;
            return false;
        }

        public static bool ParseFloat(object sender, KeyPressEventArgs e, Label l, float min, float max, out float val)
        {

            (sender as TextBox).Text = (sender as TextBox).Text.Replace('.', ',');
            (sender as TextBox).SelectionStart = (sender as TextBox).Text.Length;

            if (e.KeyChar == '\r')
            {
                string a = (sender as TextBox).Text;
                try
                {
                    
                    val = float.Parse(a);
                    if (val < min) { val = min; }
                    else if (val > max) { val = max; }

                    (sender as TextBox).Text = val.ToString();
                    l.Focus();

                    return true;
                }
                catch (Exception)
                {
                    val = 0;
                    return false;
                }
            }

            val = 0;
            return false;
        }

        public static bool ParseFloatCompruebaMin(object sender, KeyPressEventArgs e, TextBox tbMin, Label l, float min, float max, out float val)
        {

            (sender as TextBox).Text = (sender as TextBox).Text.Replace('.', ',');
            (sender as TextBox).SelectionStart = (sender as TextBox).Text.Length;

            if (e.KeyChar == '\r')
            {
                string a = (sender as TextBox).Text;
                try
                {
                    val = float.Parse(a);
                    val = (float)ComprobarMinimo(val, tbMin);
                    if (val < min) { val = min; }
                    else if (val > max) { val = max; }

                    (sender as TextBox).Text = val.ToString();
                    l.Focus();

                    return true;
                }
                catch (Exception)
                {
                    val = 0;
                    return false;
                }
            }

            val = 0;
            return false;
        }
        
        public static bool ParseFloatCompruebaMax(object sender, KeyPressEventArgs e, TextBox tbMax, Label l, float min, float max, out float val)
        {

            (sender as TextBox).Text = (sender as TextBox).Text.Replace('.', ',');
            (sender as TextBox).SelectionStart = (sender as TextBox).Text.Length;

            if (e.KeyChar == '\r')
            {
                string a = (sender as TextBox).Text;
                try
                {
                    val = float.Parse(a);
                    val = (float)ComprobarMaximo(val, tbMax);
                    if (val < min) { val = min; }
                    else if (val > max) { val = max; }

                    (sender as TextBox).Text = val.ToString();
                    l.Focus();

                    return true;
                }
                catch (Exception)
                {
                    val = 0;
                    return false;
                }
            }

            val = 0;
            return false;
        }

        public static float ComprobarMinimo(float valor, TextBox tbMin)
        {
            try
            {
                float valMin = float.Parse(tbMin.Text);
                if(valor < valMin) { valor = valMin; }
            }
            catch { }

            return valor;
        }

        public static float ComprobarMaximo(float valor, TextBox tbMax)
        {
            try
            {
                float valMax = float.Parse(tbMax.Text);
                if(valor > valMax) { valor = valMax; }
            }
            catch { }

            return valor;
        }

        public static void ActualizarDatosGraficoAlturasPerfilometro(Form form, Chart chart, float[] datos, int Numperfilometro)
        {
            form.SuspendLayout();

            // Borramos datos
            chart.Series.Clear();
            chart.Series.Add(new Series
            {
                Name = "Seccion",
                Color = Color.Black,
                IsVisibleInLegend = false,
                IsXValueIndexed = true,
                ChartType = SeriesChartType.FastLine,
                BorderWidth = 1,
            });

            // Si no están cargados los datos de alturas los cargamos
            if (datos == null)
            {
                datos = new float[0];
                using (StreamReader sr = new StreamReader(pathImgROI + "\\" + Numperfilometro.ToString() + ".dat"))
                {
                    string line;
                    while ((line = sr.ReadLine()) != null)
                        datos = datos.Append(float.Parse(line)).ToArray();
                }
            }

            // Volcamos los datos de alturas al gráfico
            for (int i = 0; i < datos.Length; i++)
                chart.Series["Seccion"].Points.AddXY(i, datos[i]);

            chart.Invalidate();

            form.ResumeLayout();
            form.PerformLayout();
        }

        public static void DibujarROIsEnGrafico(Form form, Chart chart, PaintEventArgs e, Rectangle[] ROIs)
        {

            form.SuspendLayout();

            for(int i = 1; i < ROIs.Length;i++)
            {
                Color color = ColoresROIs[(i - 1) % ColoresROIs.Length];
                SolidBrush brRect = new SolidBrush(Color.FromArgb(80, color));
                SolidBrush brTxt = new SolidBrush(color);
                Pen pen = new Pen(color);
                Font f = new Font(FontFamily.GenericSansSerif, 10);


                float l = (float)chart.ChartAreas[0].AxisX.ValueToPixelPosition(ROIs[i].X);
                float t = (float)chart.ChartAreas[0].AxisY.ValueToPixelPosition(chart.ChartAreas[0].AxisY.Maximum);
                float r = (float)chart.ChartAreas[0].AxisX.ValueToPixelPosition(ROIs[i].Right);
                float b = (float)chart.ChartAreas[0].AxisY.ValueToPixelPosition(chart.ChartAreas[0].AxisY.Minimum);
                RectangleF rect = RectangleF.FromLTRB(l, t, r, b);
                e.Graphics.FillRectangle(brRect, rect.X, rect.Y, rect.Width, rect.Height);
                e.Graphics.DrawRectangle(pen, rect.X, rect.Y, rect.Width, rect.Height);

                e.Graphics.DrawString(i.ToString(), f, brTxt, (l + r) / 2 - f.Size / 2, t - f.Size * 1.5f);

                brRect.Dispose();
                brTxt.Dispose();
                pen.Dispose();
                f.Dispose();
            }

            form.ResumeLayout();
            form.PerformLayout();
            
        }

        public static void DibujarROIsEnGrafico(Form form, Chart chart, PaintEventArgs e, int[] ROIsSinDibujar, Rectangle[] ROIs)
        {

            form.SuspendLayout();

            for (int i = 1; i < ROIs.Length; i++)
            {
                if (ROIsSinDibujar.Contains(i))
                    continue;

                Color color = ColoresROIs[(i - 1) % ColoresROIs.Length];
                SolidBrush brRect = new SolidBrush(Color.FromArgb(80, color));
                SolidBrush brTxt = new SolidBrush(color);
                Pen pen = new Pen(color);
                Font f = new Font(FontFamily.GenericSansSerif, 10);


                float l = (float)chart.ChartAreas[0].AxisX.ValueToPixelPosition(ROIs[i].X);
                float t = (float)chart.ChartAreas[0].AxisY.ValueToPixelPosition(chart.ChartAreas[0].AxisY.Maximum);
                float r = (float)chart.ChartAreas[0].AxisX.ValueToPixelPosition(ROIs[i].Right);
                float b = (float)chart.ChartAreas[0].AxisY.ValueToPixelPosition(chart.ChartAreas[0].AxisY.Minimum);
                RectangleF rect = RectangleF.FromLTRB(l, t, r, b);
                e.Graphics.FillRectangle(brRect, rect.X, rect.Y, rect.Width, rect.Height);
                e.Graphics.DrawRectangle(pen, rect.X, rect.Y, rect.Width, rect.Height);

                e.Graphics.DrawString(i.ToString(), f, brTxt, (l + r) / 2 - f.Size / 2, t - f.Size * 1.5f);

                brRect.Dispose();
                brTxt.Dispose();
                pen.Dispose();
                f.Dispose();
            }

            form.ResumeLayout();
            form.PerformLayout();

        }

        public static uint CalcularCRC<T>(T obj)
        {
            var options = new JsonSerializerOptions
            {
                WriteIndented = false,
                PropertyNamingPolicy = JsonNamingPolicy.CamelCase,
                DefaultIgnoreCondition = System.Text.Json.Serialization.JsonIgnoreCondition.Never
            };

            string json = JsonSerializer.Serialize(obj, options);
            byte[] bytes = Encoding.UTF8.GetBytes(json);
            uint crc = Crc32CAlgorithm.Compute(bytes);
            return crc;
        }
    }

    public class ChartSeccion
    {
        public Chart chart;
        public bool Grande;
        Point LOrig;
        Size SOrig;
        Control POrig;
        Point LGrande;
        Size SGrande;
        Control PGrande;

        public ChartSeccion(Chart chart, Point LGrande, Size SGrande, Control PGrande)
        {
            this.chart = chart;
            Grande = false;
            LOrig = chart.Location;
            SOrig = chart.Size;
            POrig = chart.Parent;
            this.LGrande = LGrande;
            this.SGrande = SGrande;
            this.PGrande = PGrande;
        }


        public void Reset()
        {
            chart.Location = LOrig;
            chart.Size = SOrig;
            chart.Parent = POrig;

            Grande = false;
        }

        public void CambiarTamano()
        {
            if (!Grande)
            {
                chart.Location = LGrande;
                chart.Size = SGrande;
                chart.Parent = PGrande;
                chart.BringToFront();

                Grande = true;
            }
            else { Reset(); }
        }

    }

    public class ImgROI
    {
        public PictureBox pb;
        public bool Modificando;
        public bool Grande;
        Point LOrig;
        Size SOrig;
        Control POrig;
        Point LGrande;
        Size SGrande;
        Control PGrande;

        public ImgROI(PictureBox pb, Point LGrande, Size SGrande, Control PGrande)
        {
            this.pb = pb;
            Modificando = false;
            Grande = false;
            LOrig = pb.Location;
            SOrig = pb.Size;
            POrig = pb.Parent;
            this.LGrande = LGrande;
            this.SGrande = SGrande;
            this.PGrande = PGrande;
        }


        public void Reset()
        {
            pb.Location = LOrig;
            pb.Size = SOrig;
            pb.Parent = POrig;

            Grande = false;
        }

        public void CambiarTamano()
        {
            if (!Grande)
            {
                pb.Location = LGrande;
                pb.Size = SGrande;
                pb.Parent = PGrande;
                pb.BringToFront();

                Grande = true;
            }
            else { Reset(); }
        }

    }

    public class ToggleSwitch : CheckBox
    {
        public ToggleSwitch()
        {
            this.MinimumSize = new Size(45, 22);
            this.AutoSize = false;
            this.Text = string.Empty;
            this.DoubleBuffered = true;
        }

        protected override void OnPaint(PaintEventArgs pevent)
        {
            pevent.Graphics.SmoothingMode = SmoothingMode.AntiAlias;
            pevent.Graphics.Clear(this.Parent?.BackColor ?? SystemColors.Control);

            // Colores de fondo
            Color backColor = this.Checked ? Color.MediumSeaGreen : Color.LightGray;
            Color circleColor = Color.White;

            // Dibuja fondo redondeado
            Rectangle rect = new Rectangle(0, 0, this.Width - 1, this.Height - 1);
            using (Brush b = new SolidBrush(backColor))
                pevent.Graphics.FillRoundedRectangle(b, rect, rect.Height);

            // Dibuja círculo
            int circleDiameter = this.Height - 4;
            int circleX = this.Checked ? this.Width - circleDiameter - 2 : 2;
            Rectangle circleRect = new Rectangle(circleX, 2, circleDiameter, circleDiameter);
            using (Brush b = new SolidBrush(circleColor))
                pevent.Graphics.FillEllipse(b, circleRect);
        }
    }

    public static class GraphicsExtensions
    {
        public static void FillRoundedRectangle(this Graphics g, Brush brush, Rectangle rect, int radius)
        {
            using (GraphicsPath path = new GraphicsPath())
            {
                path.AddArc(rect.X, rect.Y, radius, radius, 180, 90);
                path.AddArc(rect.Right - radius, rect.Y, radius, radius, 270, 90);
                path.AddArc(rect.Right - radius, rect.Bottom - radius, radius, radius, 0, 90);
                path.AddArc(rect.X, rect.Bottom - radius, radius, radius, 90, 90);
                path.CloseFigure();
                g.FillPath(brush, path);
            }
        }
    }
}
