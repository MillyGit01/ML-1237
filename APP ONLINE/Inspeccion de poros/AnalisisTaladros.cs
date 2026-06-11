using Emgu.CV;
using Emgu.CV.CvEnum;
using Emgu.CV.Structure;
using Emgu.CV.Util;
using Inspeccion_de_poros;
using System;
using System.Collections.Generic;
using System.Data.Entity.Core.Common.CommandTrees.ExpressionBuilder;
using System.Drawing;
using System.Linq;
using System.Runtime.InteropServices;
using System.Windows.Controls.Primitives;
using static EXEN.EXEN_Procesamiento;
using static Inspeccion_de_poros.AnalisisTaladros;

namespace Inspeccion_de_poros
{
    public class AnalisisTaladros
    {
        #region Models

        public class AnalysisParams
        {
            // Geometría de la imagen polar
            public int RowsPerRev { get; set; } = 5000;         // 5000 filas = 360°
            public int ColStart { get; set; } = 0;              // columna inicial (incluida)
            public int ColEnd { get; set; } = -1;               // columna final (incluida). -1 = hasta fin

            // Filtrado por distancia (para ignorar lo que hay por debajo del disco)
            // Si la imagen es 16U, píxeles < MinDistanceValue16U se ponen a 0
            public ushort? MinDistanceValue16U { get; set; } = 48000;

            // Segmentación de taladros
            public int MinAreaPx { get; set; } = 200;           // área mínima de componente
            public int MorphOpenSize { get; set; } = 3;         // kernel de apertura

            // Clasificación por DIÁMETRO en columnas
            public bool UseDiameterCountersink { get; set; } = true; // activa la regla por diámetro
            public double? CountersinkDiameterColsThreshold { get; set; } = 300.0; // ej.: normales ~350, avellanados ~250
            public double CountersinkDiameterColsFactor { get; set; } = 0.8; // si Threshold==null => umbral = factor*mediana
            public double? CountersinkDiameterMmThreshold { get; set; } = null; // opcional si trabajas en mm

            // Salida en mm (opcional)
            public double? RadialMmPerPx { get; set; } = null;  // mm/px en columnas
            public double? CenterOffsetMm { get; set; } = 0.0;  // desfase centro-imagen a centro-disco (mm)
            public double? ExpectedRingDiameterMm { get; set; } = null; // diámetro real en mm del círculo de centros

            // Número esperado de taladros
            public int ExpectedHoles { get; set; } = 7;

            // Padding de filas para manejar taladros que cruzan el extremo superior/inferior (wrap)
            public int WrapPadRows { get; set; } = 200;
            public double SeamMergeColTolerance { get; set; } = 20.0; // tolerancia radial (px columnas)
            public double SeamMergeAngleTolDeg { get; set; } = 10.0;   // tolerancia angular (grados)

            // Si los taladros son claros sobre fondo oscuro
            public bool InvertThreshold { get; set; } = false;

            // Guardado del overlay (opcional)
            public string DebugOverlaySavePath { get; set; } = null;
        }

        public class HoleMeasurement
        {
            public int HoleId { get; set; }
            public double AngleDeg { get; set; }        // fila -> ángulo
            public double RadiusPx { get; set; }        // columna (radio)
            public double CentroidRow { get; set; }     // en px
            public double CentroidCol { get; set; }     // en px
            public double DiameterColsEst { get; set; } // diámetro equivalente (px columnas)
            public double? DiameterMm { get; set; }     // opcional
            public double Circularity { get; set; }     // 4πA/P² en (x,y) reconstruido
            public bool Countersunk { get; set; }       // clasificación por diámetro
            public double EdgeWidthCols { get; set; }   // reservado (0)

            // Ajuste elíptico en píxeles (sobre el contorno en imagen polar)
            public double EllipseMajorPx { get; set; }  // eje mayor
            public double EllipseMinorPx { get; set; }  // eje menor
            public double EllipseAngleDeg { get; set; } // ángulo de la elipse (OpenCV)

            // Coordenadas cartesianas (opcional, en mm si hay calibración)
            public double? Xmm { get; set; }
            public double? Ymm { get; set; }
        }

        public class AnalysisResult
        {
            public List<HoleMeasurement> Holes { get; set; } = new List<HoleMeasurement>();
            public int DetectedCount => Holes?.Count ?? 0;
            public int MostIsolatedHoleId { get; set; } = -1;   // mayor separación angular (en filas/px) a vecinos
            public int MaxVerticalGapPx { get; set; } = 0;
            public Mat DebugOverlay { get; set; } = null;

            // Datos del taladro más grande (por diámetro estimado)
            public int LargestHoleId { get; set; } = -1;
            public double LargestEllipseMajorPx { get; set; } = 0.0;
            public double LargestEllipseMinorPx { get; set; } = 0.0;
            public double LargestEllipseAngleDeg { get; set; } = 0.0;
        }

        #endregion

        public static AnalysisResult MideTaladros(Mat polarImage, AnalysisParams p)
        {
            if (polarImage == null || polarImage.IsEmpty)
                throw new ArgumentException("Imagen vacía.");

            var res = new AnalysisResult();

            // --- Validaciones y ROI radial (colStart..colEnd) ---
            int rows = polarImage.Rows;
            int cols = polarImage.Cols;
            int cStart = Math.Max(0, p.ColStart);
            int cEnd = (p.ColEnd < 0 ? cols - 1 : Math.Min(cols - 1, p.ColEnd));
            if (cStart > cEnd) throw new ArgumentException("ColStart > ColEnd.");

            Rectangle roi = new Rectangle(cStart, 0, cEnd - cStart + 1, rows);
            Mat roiMat = new Mat(polarImage, roi);

            // --- Construir imagen extendida con padding de filas (wrap) usando CvInvoke.VConcat ---
            int pad = Math.Max(0, Math.Min(p.WrapPadRows, rows / 4));
            Mat extended;
            if (pad > 0)
            {
                Rectangle roiTop = new Rectangle(0, 0, roiMat.Cols, Math.Min(pad, roiMat.Rows));
                Rectangle roiBottom = new Rectangle(0, Math.Max(0, roiMat.Rows - pad), roiMat.Cols, Math.Min(pad, roiMat.Rows));

                using (Mat topPart = new Mat(roiMat, roiTop))
                using (Mat bottomPart = new Mat(roiMat, roiBottom))
                {
                    Mat tmp = new Mat();
                    CvInvoke.VConcat(bottomPart, roiMat, tmp);
                    extended = new Mat();
                    CvInvoke.VConcat(tmp, topPart, extended);
                    tmp.Dispose();
                }
            }
            else
            {
                extended = roiMat.Clone();
            }

            // --- Filtrado por distancia (16U): valores < MinDistanceValue16U -> 0 (TOZERO), sin máscaras ---
            if (extended.Depth == DepthType.Cv16U && p.MinDistanceValue16U.HasValue)
            {
                using (Mat ext16 = new Mat())
                {
                    extended.ConvertTo(ext16, DepthType.Cv16U);
                    Mat filtered16 = new Mat();
                    CvInvoke.Threshold(ext16, filtered16, p.MinDistanceValue16U.Value - 0.5, 0, ThresholdType.ToZero);
                    extended = filtered16;
                }
            }

            // --- Normalización a 8-bit para segmentación ---
            Mat ext8 = new Mat();
            if (extended.Depth == DepthType.Cv8U)
            {
                ext8 = extended.Clone();
            }
            else
            {
                double minV, maxV; int[] minIdx = new int[2]; int[] maxIdx = new int[2];
                CvInvoke.MinMaxIdx(extended, out minV, out maxV, minIdx, maxIdx, null);
                if (Math.Abs(maxV - minV) < 1e-9)
                {
                    ext8 = new Mat(extended.Size, DepthType.Cv8U, 1);
                    ext8.SetTo(new MCvScalar(0));
                }
                else
                {
                    extended.ConvertTo(ext8, DepthType.Cv8U, 255.0 / (maxV - minV), -minV * 255.0 / (maxV - minV));
                }
            }

            // --- Suavizado y umbral ---
            Mat blur = new Mat();
            CvInvoke.MedianBlur(ext8, blur, 3);

            Mat thr = new Mat();
            var threshType = p.InvertThreshold ? ThresholdType.Binary : ThresholdType.BinaryInv;
            CvInvoke.Threshold(blur, thr, 0, 255, ThresholdType.Otsu | threshType);

            if (p.MorphOpenSize > 1)
            {
                var k = CvInvoke.GetStructuringElement(ElementShape.Ellipse, new Size(p.MorphOpenSize, p.MorphOpenSize), new Point(-1, -1));
                CvInvoke.MorphologyEx(thr, thr, MorphOp.Open, k, new Point(-1, -1), 1, BorderType.Reflect, default(MCvScalar));
            }

            // Antes del bucle:
            var wrapMeta = new Dictionary<HoleMeasurement, (Rectangle BrExt, double Overlap, double RowExt)>();

            // --- Contornos (taladros) ---
            using (var contours = new VectorOfVectorOfPoint())
            using (var hier = new Mat())
            {
                CvInvoke.FindContours(thr, contours, hier, RetrType.External, ChainApproxMethod.ChainApproxSimple);

                // Overlay BGR
                res.DebugOverlay = new Mat(ext8.Size, DepthType.Cv8U, 3);
                CvInvoke.CvtColor(ext8, res.DebugOverlay, ColorConversion.Gray2Bgr);

                var list = new List<HoleMeasurement>();

                for (int i = 0; i < contours.Size; i++)
                {
                    var cnt = contours[i];
                    double area = CvInvoke.ContourArea(cnt);
                    if (area < p.MinAreaPx) continue;

                    var M = CvInvoke.Moments(cnt);
                    if (Math.Abs(M.M00) < 1e-9) continue;

                    double cCol_local = M.M10 / M.M00;  // x (col) en extended-ROI
                    double cRow_ext = M.M01 / M.M00;   // y (fila) en extended
                    Rectangle brExt = CvInvoke.BoundingRectangle(cnt);

                    int origTop = pad;
                    int origBottom = pad + rows;
                    int o0 = Math.Max(brExt.Y, origTop);
                    int o1 = Math.Min(brExt.Bottom, origBottom);
                    int ovH = Math.Max(0, o1 - o0);
                    double overlapFrac = (brExt.Height > 0) ? (double)ovH / brExt.Height : 0.0;

                    // Ajuste de filas por padding (mapear a [0, rows))
                    double cRow_local = cRow_ext - pad;
                    if (cRow_local < 0) cRow_local += rows;
                    if (cRow_local >= rows) cRow_local -= rows;

                    double angleDeg = (cRow_local % p.RowsPerRev) * (360.0 / p.RowsPerRev);
                    double radiusPx = cStart + cCol_local; // ROI empieza en cStart

                    // Métricas
                    double circ = CircularityFromContour(cnt, cStart, p.RowsPerRev, rows, pad);
                    double Dcols = EstimateDiameterCols(cnt, cStart, cCol_local, p.RowsPerRev);

                    // Ajuste elíptico en el contorno (en px del espacio extendido)
                    double ellMaj = 0, ellMin = 0, ellAng = 0;
                    if (cnt.Size >= 5)
                    {
                        var rr = CvInvoke.FitEllipse(cnt);
                        ellMaj = Math.Max(rr.Size.Width, rr.Size.Height);
                        ellMin = Math.Min(rr.Size.Width, rr.Size.Height);
                        ellAng = rr.Angle;
                    }

                    var h = (new HoleMeasurement
                    {
                        HoleId = -1,
                        AngleDeg = angleDeg,
                        RadiusPx = radiusPx,
                        CentroidRow = cRow_local,
                        CentroidCol = radiusPx,
                        DiameterColsEst = Dcols,
                        DiameterMm = null,
                        Circularity = circ,
                        Countersunk = false,
                        EdgeWidthCols = 0,
                        EllipseMajorPx = ellMaj,
                        EllipseMinorPx = ellMin,
                        EllipseAngleDeg = ellAng,
                    });

                    list.Add(h);

                    wrapMeta[h] = (brExt, overlapFrac, cRow_ext);
                }

                // FUSIÓN POR WRAP: une duplicados
                list = MergeWrapDuplicates(list, rows, p.SeamMergeColTolerance, p.SeamMergeAngleTolDeg, wrapMeta);

                // Selección y ordenado
                var selected = list.OrderBy(h => h.AngleDeg).ToList(); //

                // Clasificación por diámetro (en columnas o mm)
                if (p.UseDiameterCountersink && selected.Count > 0)
                {
                    if (p.CountersinkDiameterMmThreshold.HasValue)
                    {
                        // Necesitamos mm/px para poder comparar en mm: si no hay, lo intentamos calcular con ExpectedRingDiameterMm
                        double? mmPerPx = p.RadialMmPerPx;
                        if (!mmPerPx.HasValue && p.ExpectedRingDiameterMm.HasValue)
                        {
                            double medianRpx = selected.Select(h => h.CentroidCol).OrderBy(v => v).ElementAt(selected.Count / 2);
                            mmPerPx = (p.ExpectedRingDiameterMm.Value * 0.5) / Math.Max(1e-6, medianRpx);
                        }
                        if (mmPerPx.HasValue)
                        {
                            foreach (var h in selected)
                                h.Countersunk = (h.DiameterColsEst * mmPerPx.Value <= p.CountersinkDiameterMmThreshold.Value);
                        }
                    }
                    else
                    {
                        double thrCols;
                        if (p.CountersinkDiameterColsThreshold.HasValue)
                            thrCols = p.CountersinkDiameterColsThreshold.Value; // fijo (p.ej. 300)
                        else
                        {
                            var diams = selected.Select(h => h.DiameterColsEst).OrderBy(v => v).ToList();
                            double median = diams[diams.Count / 2];
                            thrCols = p.CountersinkDiameterColsFactor * median; // dinámico
                        }
                        foreach (var h in selected)
                            h.Countersunk = (h.DiameterColsEst <= thrCols);
                    }
                }

                // Etiquetado overlay
                for (int i = 0; i < selected.Count; i++)
                {
                    selected[i].HoleId = i;
                    var pt = new Point((int)Math.Round(selected[i].CentroidCol - cStart), (int)Math.Round(selected[i].CentroidRow + pad));
                    CvInvoke.Circle(res.DebugOverlay, pt, 2, selected[i].Countersunk ? new MCvScalar(255, 0, 255) : new MCvScalar(0, 255, 0), -1);
                    CvInvoke.PutText(res.DebugOverlay, $"{selected[i].HoleId}", new Point(pt.X + 4, pt.Y - 2),
                                     FontFace.HersheySimplex, 0.4, new MCvScalar(255, 255, 255), 1);
                }

                // Taladro más grande por diámetro estimado
                if (selected.Count > 0)
                {
                    var largest = selected.OrderByDescending(h => h.DiameterColsEst).First();
                    res.LargestHoleId = largest.HoleId;
                    res.LargestEllipseMajorPx = largest.EllipseMajorPx;
                    res.LargestEllipseMinorPx = largest.EllipseMinorPx;
                    res.LargestEllipseAngleDeg = largest.EllipseAngleDeg;
                }

                // Asigna a resultado
                res.Holes = selected;
            }

            // Calibración mm/px si hace falta (fuera del using)
            if (!p.RadialMmPerPx.HasValue && p.ExpectedRingDiameterMm.HasValue && res.Holes.Count > 0)
            {
                double medianRpx = res.Holes.Select(h => h.CentroidCol).OrderBy(v => v).ElementAt(res.Holes.Count / 2);
                double mmPerPx = (p.ExpectedRingDiameterMm.Value * 0.5) / Math.Max(1e-6, medianRpx);
                foreach (var h in res.Holes)
                {
                    double Rmm = h.CentroidCol * mmPerPx + (p.CenterOffsetMm ?? 0.0);
                    double theta = h.AngleDeg * Math.PI / 180.0;
                    h.Xmm = Rmm * Math.Cos(theta);
                    h.Ymm = Rmm * Math.Sin(theta);
                    h.DiameterMm = h.DiameterColsEst * mmPerPx;
                }
            }
            else if (p.RadialMmPerPx.HasValue)
            {
                foreach (var h in res.Holes)
                {
                    double Rmm = h.CentroidCol * p.RadialMmPerPx.Value + (p.CenterOffsetMm ?? 0.0);
                    double theta = h.AngleDeg * Math.PI / 180.0;
                    h.Xmm = Rmm * Math.Cos(theta);
                    h.Ymm = Rmm * Math.Sin(theta);
                    h.DiameterMm = h.DiameterColsEst * p.RadialMmPerPx.Value;
                }
            }

            // Cálculo de la cota vertical (px) del taladro más distanciado de sus vecinos
            if (res.Holes.Count > 0)
            {
                var byRow = res.Holes.OrderBy(h => h.CentroidRow).ToList();
                int n = byRow.Count;
                double maxGap = -1; int idxMax = -1;
                int totalRows = rows; // 5000

                for (int i = 0; i < n; i++)
                {
                    int iPrev = (i - 1 + n) % n;
                    int iNext = (i + 1) % n;

                    double row = byRow[i].CentroidRow;
                    double prevRow = byRow[iPrev].CentroidRow;
                    double nextRow = byRow[iNext].CentroidRow;

                    double gapUp = row - prevRow; if (gapUp < 0) gapUp += totalRows;
                    double gapDown = nextRow - row; if (gapDown < 0) gapDown += totalRows;

                    double minNeighbor = Math.Min(gapUp, gapDown);
                    if (minNeighbor > maxGap) { maxGap = minNeighbor; idxMax = i; }
                }

                res.MostIsolatedHoleId = byRow[idxMax].HoleId;
                res.MaxVerticalGapPx = (int)Math.Round(maxGap);
            }

            // Guardar overlay si se pide
            if (!string.IsNullOrEmpty(p.DebugOverlaySavePath) && res.DebugOverlay != null)
            {
                res.DebugOverlay.Save(p.DebugOverlaySavePath);
            }

            return res;
        }

        #region Helpers

        private static double CircularityFromContour(VectorOfPoint cnt, int colOffset, int rowsPerRev, int rows, int pad)
        {
            var pts = cnt.ToArray();
            if (pts.Length < 3) return 0.0;

            var ptsXY = new VectorOfPointF();
            ptsXY.Push(pts.Select(pt =>
            {
                double rowLocal = pt.Y - pad;
                if (rowLocal < 0) rowLocal += rows;
                if (rowLocal >= rows) rowLocal -= rows;

                double theta = rowLocal * (2.0 * Math.PI / rowsPerRev);
                double R = colOffset + pt.X; // col global
                float x = (float)(R * Math.Cos(theta));
                float y = (float)(R * Math.Sin(theta));
                return new PointF(x, y);
            }).ToArray());

            double area = Math.Abs(CvInvoke.ContourArea(ptsXY));
            double perim = CvInvoke.ArcLength(ptsXY, true);
            if (perim <= 1e-6) return 0.0;
            return 4.0 * Math.PI * area / (perim * perim);
        }

        private static double EstimateDiameterCols(VectorOfPoint cnt, int colOffset, double cColLocal, int rowsPerRev)
        {
            Rectangle r = CvInvoke.BoundingRectangle(cnt);
            double D_rad_cols = r.Width;

            double R_cols = colOffset + cColLocal; // radio en columnas
            double dthetaPerRow = 2.0 * Math.PI / rowsPerRev;
            double arcPerRow_cols = R_cols * dthetaPerRow;
            double D_tan_cols = r.Height * arcPerRow_cols;

            if (arcPerRow_cols < 1e-6) return D_rad_cols;
            return 0.5 * (D_rad_cols + D_tan_cols);
        }
        private static double AngularDistanceDeg(double a, double b)
        {
            double d = Math.Abs(a - b) % 360.0;
            return (d > 180.0) ? 360.0 - d : d;
        }

        private static List<HoleMeasurement> MergeWrapDuplicates(
            List<HoleMeasurement> holes,
            int rows,
            double colTolPx,
            double angleTolDeg,
            Dictionary<HoleMeasurement, (Rectangle BrExt, double Overlap, double RowExt)> meta)
        {
            if (holes == null || holes.Count < 2) return holes;

            var a = holes.OrderBy(h => h.AngleDeg).ToList();
            var used = new bool[a.Count];
            var merged = new List<HoleMeasurement>();

            for (int i = 0; i < a.Count; i++)
            {
                if (used[i]) continue;

                int j = (i + 1) % a.Count; // vecino angular (incluye wrap)
                bool fused = false;

                if (!used[j])
                {
                    double dAng = AngularDistanceDeg(a[i].AngleDeg, a[j].AngleDeg);
                    double dCol = Math.Abs(a[i].CentroidCol - a[j].CentroidCol);

                    if (dAng <= angleTolDeg && dCol <= colTolPx)
                    {
                        // Elegir el que más pertenece a la banda original
                        double ov1 = meta.TryGetValue(a[i], out var m1) ? m1.Overlap : 0.0;
                        double ov2 = meta.TryGetValue(a[j], out var m2) ? m2.Overlap : 0.0;

                        HoleMeasurement keep;
                        if (ov1 > ov2) keep = a[i];
                        else if (ov2 > ov1) keep = a[j];
                        else
                        {
                            // Empate: desempata por diámetro y luego circularidad
                            if (a[i].DiameterColsEst > a[j].DiameterColsEst) keep = a[i];
                            else if (a[j].DiameterColsEst > a[i].DiameterColsEst) keep = a[j];
                            else keep = (a[i].Circularity >= a[j].Circularity) ? a[i] : a[j];
                        }

                        merged.Add(keep);
                        used[i] = used[j] = true;
                        fused = true;
                    }
                }

                if (!fused)
                {
                    merged.Add(a[i]);
                    used[i] = true;
                }
            }

            return merged.OrderBy(h => h.AngleDeg).ToList();
        }

        #endregion

    }
}

