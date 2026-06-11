using Emgu.CV;
using Emgu.CV.CvEnum;
using Emgu.CV.Reg;
using Emgu.CV.Structure;
using Emgu.CV.Util;
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using static EXEN.EXEN_Procesamiento;

namespace Inspeccion_de_poros
{
    public class Cantos
    {
        int[] expectedX = new[] { poros0_ROIs[1].X, poros0_ROIs[1].X+ poros0_ROIs[1].Width, poros0_ROIs[2].X, poros0_ROIs[2].X + poros0_ROIs[2].Width };

        // Factor de corrección por inclinación 45º (aprox.): distancia real ≈ px * sqrt(2)
        double scale45 = Math.Sqrt(2.0);

        public resultadoCantos[] CompruebaCantos45(
            Mat src,
            out int[,] medidasCantos,
            out Mat overlay,
            out double[][] coefsPorArista)
            //out double[] A,
            //out double[] phi,
            //out double omega,
            //out double[] offsetsX)
        {
            medidasCantos = new int[2, 2];
            overlay = new Mat();
            //A = new double[4];
            //phi = new double[4];
            //omega = 0.0;
            //offsetsX = new double[4];
            coefsPorArista = new double[4][];

            // --- Conversión a escala de grises y normalización ---
            Mat gray = new Mat();
            if (src.NumberOfChannels == 1) gray = src.Clone();
            else CvInvoke.CvtColor(src, gray, ColorConversion.Bgr2Gray);

            Mat gray8 = new Mat();
            if (gray.Depth != DepthType.Cv8U)
            {
                double min = 0, max = 0; int[] minLoc = new int[2]; int[] maxLoc = new int[2];
                CvInvoke.MinMaxIdx(gray, out min, out max, minLoc, maxLoc);
                if (max <= min) gray8 = new Mat(gray.Size, DepthType.Cv8U, 1);
                else gray.ConvertTo(gray8, DepthType.Cv8U, 255.0 / (max - min), -min * 255.0 / (max - min));
            }
            else gray8 = gray.Clone();

            // --- Filtros para reducción de ruido ---
            CvInvoke.MedianBlur(gray8, gray8, CompCantos_medianaK);
            Mat tmp = new Mat();
            CvInvoke.BilateralFilter(gray8, tmp, CompCantos_bilateralD, CompCantos_sigmaColor, CompCantos_sigmaSpace);
            gray8 = tmp;

            // --- Cálculo del gradiente horizontal (para detectar bordes verticales) ---
            Mat gradX = new Mat();
            try { CvInvoke.Scharr(gray8, gradX, DepthType.Cv32F, 1, 0); }
            catch { CvInvoke.Sobel(gray8, gradX, DepthType.Cv32F, 1, 0, -1); }
            
            var gx = gradX.ToImage<Gray, float>();

            int H = gradX.Rows, W = gradX.Cols;
            int r0 = (int)(H * CompCantos_ROITopFrac);
            int r1 = (int)(H * CompCantos_ROIBotFrac);
            r0 = Math.Max(0, Math.Min(H - 1, r0));
            r1 = Math.Max(0, Math.Min(H, r1));
            if (r1 <= r0) { r0 = 0; r1 = H; }        // por si la ROI venía mal

            // --- Imagen overlay para pintar resultados ---
            CvInvoke.CvtColor(gray8, overlay, ColorConversion.Gray2Bgr);
            MCvScalar[] edgeColors = new[] { new MCvScalar(255, 0, 0), new MCvScalar(0, 255, 0), new MCvScalar(0, 0, 255), new MCvScalar(0, 255, 255) };
            MCvScalar orange = new MCvScalar(0, 165, 255);

            var resultados = new resultadoCantos[4] { resultadoCantos.OK, resultadoCantos.OK, resultadoCantos.OK, resultadoCantos.OK };
            int[] colDetect = new int[4];

            // Listas para almacenar runs y puntos de cada arista
            var runsPorArista = new List<(int y0, int y1, double meanR, int xRef)>[4];
            var xsPorArista = new List<int>[4];
            var ysPorArista = new List<int>[4];
            var ptsPorArista = new List<PointF>[4];

            // --- Bucle por cada arista esperada ---
            for (int edgeIdx = 0; edgeIdx < expectedX.Length; edgeIdx++)
            {
                runsPorArista[edgeIdx] = new List<(int, int, double, int)>();
                xsPorArista[edgeIdx] = new List<int>();
                ysPorArista[edgeIdx] = new List<int>();
                ptsPorArista[edgeIdx] = new List<PointF>();
                int x0 = expectedX[edgeIdx];
                int halfW = CompCantos_anchuraBusqueda + ((edgeIdx == 3) ? 20 : 0);

                //List<PointF> pts = new List<PointF>();
                List<PointF> pts = ptsPorArista[edgeIdx];

                // --- Escaneo vertical por filas ---
                for (int y = r0; y < r1; y++)
                {
                    int xl = Math.Max(0, x0 - halfW);
                    int xr = Math.Min(W - 1, x0 + halfW);

                    // Buscar el pico de gradiente más fuerte en la ventana
                    int bestX = -1;
                    float maxVal = 0f;

                    // 1) máximo en la ventana
                    for (int x = xl; x <= xr; x++)
                    {
                        float v = Math.Abs(gx.Data[y, x, 0]);   // <-- AQUÍ el valor de gradiente real
                        if (v > maxVal) maxVal = v;
                    }

                    // 2) umbral (relaja y pon suelo absoluto)
                    const float minAbsThr = 8f;   // ajusta si hace falta
                    const float relThr = 0.8f;    // antes 0.35
                    float thr = Math.Max(minAbsThr, maxVal * relThr);

                    // 3) búsqueda según arista
                    if (edgeIdx == 0) { for (int x = xl; x <= xr; x++) { if (Math.Abs(gx.Data[y, x, 0]) >= thr) { bestX = x; break; } } }
                    else if (edgeIdx == 3) { for (int x = xr; x >= xl; x--) { if (Math.Abs(gx.Data[y, x, 0]) >= thr) { bestX = x; break; } } }
                    else { for (int x = xl; x <= xr; x++) { if (Math.Abs(gx.Data[y, x, 0]) >= thr) { bestX = x; break; } } }

                    if (bestX >= 0)
                    {
                        pts.Add(new PointF(bestX, y));
                        xsPorArista[edgeIdx].Add(bestX);
                        ysPorArista[edgeIdx].Add(y);
                    }
                }

                // --- Cálculo de la mediana de X y runs de desviación ---
                if (pts.Count >= 10)
                {
                    var xs = pts.Select(p => p.X).OrderBy(v => v).ToArray();
                    double medianX = xs[xs.Length / 2];
                    colDetect[edgeIdx] = (int)Math.Round(medianX);

                    // Residuales: distancia de cada punto a la mediana
                    var residuals = new List<(int y, double r)>(pts.Count);
                    foreach (var p in pts) residuals.Add(((int)p.Y, p.X - medianX));
                    residuals.Sort((p, q) => p.y.CompareTo(q.y));

                    // Runs de desviación consecutiva
                    int i = 0;
                    while (i < residuals.Count)
                    {
                        if (Math.Abs(residuals[i].r) > CompCantos_anchoMinDefecto)
                        {
                            int j = i; double acc = 0; int cnt = 0;
                            while (j < residuals.Count && Math.Abs(residuals[j].r) > CompCantos_anchoMinDefecto) { acc += residuals[j].r; cnt++; j++; }
                            if (cnt >= CompCantos_altoMinDefecto) runsPorArista[edgeIdx].Add((residuals[i].y, residuals[j - 1].y, acc / cnt, colDetect[edgeIdx]));
                            i = j;
                        }
                        else i++;
                    }

                    //Pintamos los puntos de la arista y la línea de mediana
                    var col = edgeColors[edgeIdx % edgeColors.Length];
                    for (int k = 0; k < pts.Count; k += 8) CvInvoke.Circle(overlay, Point.Round(pts[k]), 1, col, -1);
                    CvInvoke.Line(overlay, new Point(colDetect[edgeIdx], 0), new Point(colDetect[edgeIdx], H - 1), col, 2);
                }
                else colDetect[edgeIdx] = Math.Max(0, Math.Min(W - 1, x0));
            }

            // --- Post-procesado: filtrado de equilibrado ---
            var maskEquilibrado = new HashSet<int>[4] { new HashSet<int>(), new HashSet<int>(), new HashSet<int>(), new HashSet<int>() };

            for (int ext = 0; ext <= 3; ext += 3)
            {
                int interior = (ext == 0) ? 1 : 2;
                var runsExt = runsPorArista[ext];
                var runsInt = runsPorArista[interior];

                var filtrados = new List<(int y0, int y1, double meanR, int xRef)>();
                foreach (var re in runsExt)
                {
                    if (ext == 3 && re.meanR < 0) continue; // amarillo: ignora desplazamientos a la izquierda

                    bool esEquilibrado = false;
                    foreach (var ri in runsInt)
                    {
                        int y0i = Math.Max(re.y0, ri.y0);
                        int y1i = Math.Min(re.y1, ri.y1);
                        int solape = Math.Max(0, y1i - y0i + 1);
                        if (solape >= CompCantos_alturaMin && Math.Abs(re.xRef - ri.xRef) <= CompCantos_equilTolX)
                        { esEquilibrado = true; break; }
                    }
                    if (esEquilibrado)
                    {
                        // Marca filas de equilibrado para excluir de estadísticos
                        for (int y = re.y0; y <= re.y1; y++) maskEquilibrado[ext].Add(y);
                    }
                    else filtrados.Add(re);
                }

                // Clasificación según runs filtrados
                if (filtrados.Count > 0)
                {
                    var worst = filtrados.OrderByDescending(r => Math.Abs(r.meanR)).First();
                    if (ext == 0) resultados[ext] = worst.meanR < 0 ? resultadoCantos.Exceso_Material : resultadoCantos.Defecto_Material;
                    else resultados[ext] = worst.meanR > 0 ? resultadoCantos.Exceso_Material : resultadoCantos.Defecto_Material;

                    foreach (var run in filtrados)
                        for (int y = run.y0; y <= run.y1; y += 2)
                            CvInvoke.Circle(overlay, new Point(run.xRef, y), 1, orange, -1);
                }
                else resultados[ext] = resultadoCantos.OK;
            }

            //AjustarModeloSenoidal(
            //    ptsPorArista,
            //    maskEquilibrado,
            //    H,
            //    ref A,
            //    ref phi,
            //    ref omega,
            //    ref offsetsX);

            //// Dibujar la senoidal para cada arista sobre el overlay
            //if(FormMenuPrincipal._pruebas)
            //{
            //    for (int edgeIdx = 0; edgeIdx < 4; edgeIdx++)
            //    {
            //        if (ptsPorArista[edgeIdx] == null || ptsPorArista[edgeIdx].Count == 0)
            //            continue;

            //        var col = edgeColors[edgeIdx % edgeColors.Length];
            //        bool havePrev = false;
            //        Point prev = Point.Empty;

            //        for (int y = r0; y < r1; y += 2)
            //        {
            //            int x = (int)Math.Round(
            //                EvaluaCantoSenoidal(A, phi, omega, offsetsX, edgeIdx, y, H));

            //            if (x < 0 || x >= W) continue;

            //            var p = new Point(x, y);
            //            if (havePrev) CvInvoke.Line(overlay, prev, p, col, 2);
            //            prev = p;
            //            havePrev = true;
            //        }
            //    }
            //}

            AjustarPolinomioPorArista(
                ptsPorArista,
                maskEquilibrado,
                H,
                grado: 4,               // empieza con grado 3; si se queda corto, sube a 4
                ref coefsPorArista);
            // Dibujar la curva para cada arista sobre el overlay
            double yCentro = (H - 1) / 2.0;
            double escala = yCentro;

            for (int edgeIdx = 0; edgeIdx < 4; edgeIdx++)
            {
                var c = coefsPorArista[edgeIdx];
                if (c == null) continue;

                var col = edgeColors[edgeIdx % edgeColors.Length];
                bool havePrev = false;
                Point prev = Point.Empty;

                for (int y = 0; y < H; y += 2)
                {
                    double t = (y - yCentro) / escala;
                    double xf = EvalPoly(c, t);
                    int x = (int)Math.Round(xf);

                    if (x < 0 || x >= W) continue;

                    Point p = new Point(x, y);
                    if (havePrev) CvInvoke.Line(overlay, prev, p, col, 2);
                    prev = p;
                    havePrev = true;
                }
            }

            // --- Estadísticos: diámetro y varianza de superficies ---
            // Construimos diccionarios y->x excluyendo equilibrado
            var mapLeft = new Dictionary<int, int>();
            var mapRight = new Dictionary<int, int>();
            for (int k = 0; k < ysPorArista[0].Count; k++) { int y = ysPorArista[0][k]; if (!maskEquilibrado[0].Contains(y)) mapLeft[y] = xsPorArista[0][k]; }
            for (int k = 0; k < ysPorArista[3].Count; k++) { int y = ysPorArista[3][k]; if (!maskEquilibrado[3].Contains(y)) mapRight[y] = xsPorArista[3][k]; }

            // Intersección de filas válidas para diámetro
            var filas = mapLeft.Keys.Intersect(mapRight.Keys).OrderBy(v => v).ToList();
            var diametros = new List<double>(filas.Count);
            foreach (var y in filas)
            {
                double d = (mapRight[y] - mapLeft[y]) * scale45; // compensa inclinación
                diametros.Add(d);
            }
            double meanDiam = (diametros.Count > 0) ? diametros.Average() : 0.0;
            double varDiam = 0.0;
            if (diametros.Count > 1)
            {
                double m = meanDiam; double acc = 0; foreach (var d in diametros) { double e = d - m; acc += e * e; }
                varDiam = acc / (diametros.Count - 1);
            }

            // Varianza de cada superficie exterior respecto a su mediana
            double varSuperfLeft = 0.0, varSuperfRight = 0.0;
            if (ysPorArista[0].Count > 1)
            {
                double xm = colDetect[0];
                var vals = new List<double>();
                for (int k = 0; k < ysPorArista[0].Count; k++)
                {
                    int y = ysPorArista[0][k]; if (maskEquilibrado[0].Contains(y)) continue;
                    vals.Add((xsPorArista[0][k] - xm) * scale45);
                }
                if (vals.Count > 1) { double m = vals.Average(); double acc = 0; foreach (var v in vals) { double e = v - m; acc += e * e; } varSuperfLeft = acc / (vals.Count - 1); }
            }
            if (ysPorArista[3].Count > 1)
            {
                double xm = colDetect[3];
                var vals = new List<double>();
                for (int k = 0; k < ysPorArista[3].Count; k++)
                {
                    int y = ysPorArista[3][k]; if (maskEquilibrado[3].Contains(y)) continue;
                    vals.Add((xsPorArista[3][k] - xm) * scale45);
                }
                if (vals.Count > 1) { double m = vals.Average(); double acc = 0; foreach (var v in vals) { double e = v - m; acc += e * e; } varSuperfRight = acc / (vals.Count - 1); }
            }

            // --- Escribir resultados sobre la imagen ---
            string txt = $"Diam medio ext: {meanDiam:F2} px_eq  | Var(diam): {varDiam:F2}\n" +
                         $"Var superficie izq: {varSuperfLeft:F2}  | der: {varSuperfRight:F2}";
            CvInvoke.PutText(overlay, txt, new Point(20, 30), FontFace.HersheySimplex, 0.6, new MCvScalar(255, 255, 255), 2);

            // Devolver medidas de cantos detectados
            medidasCantos[0, 0] = colDetect[0];
            medidasCantos[0, 1] = colDetect[1];
            medidasCantos[1, 0] = colDetect[2];
            medidasCantos[1, 1] = colDetect[3];

            return resultados;
        }

        /// <summary>
        /// Ajusta un modelo senoidal independiente para cada arista:
        ///   x_i(y) = B_i + A_i * sin(omega * yNorm + phi_i)
        /// donde:
        ///   - yNorm = yGlobal / (Hfull-1)  (onda completa en toda la altura)
        ///   - A_i, phi_i y B_i son específicos por arista
        ///   - omega es común (normalmente 2π)
        /// </summary>
        public static void AjustarModeloSenoidal(
            List<PointF>[] ptsPorArista,      // 4 listas de puntos (x,y) por arista, en coords globales o coherentes
            HashSet<int>[] maskEquilibrado,   // puede ser null; por arista, filas-y a ignorar
            int Hfull,                        // altura total de la imagen del canto (5000 en tu caso)
            ref double[] A,                   // amplitud por arista
            ref double[] phi,                 // fase por arista
            ref double omega,                 // frecuencia común
            ref double[] offsetsX)            // B_i por arista
        {
            int nEdges = 4;
            A = new double[nEdges];
            phi = new double[nEdges];
            offsetsX = new double[nEdges];
            omega = 2.0 * Math.PI;       // una vuelta completa en toda la altura

            if (ptsPorArista == null || ptsPorArista.Length < nEdges || Hfull <= 1)
                return;

            for (int edgeIdx = 0; edgeIdx < nEdges; edgeIdx++)
            {
                var pts = ptsPorArista[edgeIdx];
                if (pts == null || pts.Count < 6) continue;

                // Construimos las muestras solo con puntos "sanos" (sin equilibrado)
                var muestras = new List<(double x, double yNorm)>();
                var maskEq = maskEquilibrado != null && maskEquilibrado.Length > edgeIdx
                             ? maskEquilibrado[edgeIdx]
                             : null;

                foreach (var p in pts)
                {
                    int y = (int)p.Y;
                    if (y < 0 || y >= Hfull) continue;

                    if (maskEq != null && maskEq.Contains(y))
                        continue;   // ignorar filas marcadas como equilibrado

                    double yNorm = y / (Hfull - 1.0);   // [0,1]
                    muestras.Add((p.X, yNorm));
                }

                int N = muestras.Count;
                if (N < 6) continue;   // muy pocos puntos útiles

                // Ajuste lineal: x = U_i * sin(ω y) + V_i * cos(ω y) + B_i
                var A_mat = new Emgu.CV.Matrix<double>(N, 3);
                var b_mat = new Emgu.CV.Matrix<double>(N, 1);

                for (int i = 0; i < N; i++)
                {
                    double x = muestras[i].x;
                    double yN = muestras[i].yNorm;
                    double s = Math.Sin(omega * yN);
                    double c = Math.Cos(omega * yN);

                    A_mat[i, 0] = s;       // coeficiente de U_i
                    A_mat[i, 1] = c;       // coeficiente de V_i
                    A_mat[i, 2] = 1.0;     // coeficiente de B_i
                    b_mat[i, 0] = x;
                }

                var theta = new Emgu.CV.Matrix<double>(3, 1);   // [U_i, V_i, B_i]
                try
                {
                    CvInvoke.Solve(A_mat, b_mat, theta, DecompMethod.Svd);

                    double Ui = theta[0, 0];
                    double Vi = theta[1, 0];
                    double Bi = theta[2, 0];

                    double Ai = Math.Sqrt(Ui * Ui + Vi * Vi);
                    double phii = Math.Atan2(Vi, Ui);

                    A[edgeIdx] = Ai;
                    phi[edgeIdx] = phii;
                    offsetsX[edgeIdx] = Bi;
                }
                catch
                {
                    // Si algo peta, dejamos A/phi/B a 0 para esta arista
                    A[edgeIdx] = 0;
                    phi[edgeIdx] = 0;
                    offsetsX[edgeIdx] = 0;
                }
            }
        }

        /// <summary>
        /// Evalúa la posición X de una arista con el modelo senoidal ajustado.
        /// y es la fila de imagen; r0/r1 definen el rango vertical usado en el ajuste.
        /// </summary>
        public static double EvaluaCantoSenoidal(
            double[] A,
            double[] phi,
            double omega,
            double[] offsetsX,
            int edgeIdx,
            int y,
            int Hfull)
        {
            if (edgeIdx < 0 || edgeIdx >= A.Length || Hfull <= 1)
                return 0.0;

            double yNorm = y / (Hfull - 1.0);
            return offsetsX[edgeIdx] + A[edgeIdx] * Math.Sin(omega * yNorm + phi[edgeIdx]);
        }

        /// <summary>
        /// Ajusta un polinomio x = f(y) por cada arista:
        ///   t = (y - yCentro) / escala,   x = sum a_k * t^k
        /// con ajuste robusto (IRLS + Huber) e ignorando filas de equilibrado.
        /// </summary>
        public static void AjustarPolinomioPorArista(
            List<PointF>[] ptsPorArista,      // 4 listas de puntos (x,y) por arista, coords globales
            HashSet<int>[] maskEquilibrado,   // puede ser null; por arista, filas-y a ignorar
            int Hfull,                        // altura total de la imagen (5000)
            int grado,                        // grado del polinomio (p.ej. 3 o 4)
            ref double[][] coefsPorArista)    // coefs[edgeIdx][k] = a_k
        {
            int nEdges = 4;
            coefsPorArista = new double[nEdges][];

            if (ptsPorArista == null || ptsPorArista.Length < nEdges || Hfull <= 1)
                return;

            double yCentro = (Hfull - 1) / 2.0;
            double escala = yCentro;               // así t ≈ [-1,1]

            for (int edgeIdx = 0; edgeIdx < nEdges; edgeIdx++)
            {
                var pts = ptsPorArista[edgeIdx];
                if (pts == null || pts.Count < grado + 2)
                {
                    coefsPorArista[edgeIdx] = null;
                    continue;
                }

                // Construimos muestras válidas
                var muestras = new List<(double x, double t)>();
                var maskEq = (maskEquilibrado != null && maskEquilibrado.Length > edgeIdx)
                             ? maskEquilibrado[edgeIdx]
                             : null;

                foreach (var p in pts)
                {
                    int yInt = (int)p.Y;
                    if (yInt < 0 || yInt >= Hfull) continue;

                    if (maskEq != null && maskEq.Contains(yInt))
                        continue;   // ignorar filas marcadas como equilibrado

                    double t = (p.Y - yCentro) / escala;
                    muestras.Add((p.X, t));
                }

                int N = muestras.Count;
                int P = grado + 1;
                if (N < P + 2)
                {
                    coefsPorArista[edgeIdx] = null;
                    continue;
                }

                // Matrices para IRLS
                var A = new Emgu.CV.Matrix<double>(N, P);
                var b = new Emgu.CV.Matrix<double>(N, 1);
                var w = new double[N];

                for (int i = 0; i < N; i++) w[i] = 1.0;

                // IRLS
                const int iterMax = 6;
                const double huberK = 1.5;
                const double lambda = 1e-3;

                var coefs = new Emgu.CV.Matrix<double>(P, 1);

                for (int it = 0; it < iterMax; it++)
                {
                    // Rellenar A y b con pesos w (en la práctica, multiplicamos fuera)
                    for (int i = 0; i < N; i++)
                    {
                        double t = muestras[i].t;
                        double x = muestras[i].x;

                        double pow = 1.0;
                        for (int k = 0; k < P; k++)
                        {
                            A[i, k] = pow;
                            pow *= t;
                        }
                        b[i, 0] = x;
                    }

                    // Construimos sistema normal con Huber: A_w^T A_w + λI
                    // Para no liarnos, hacemos pseudo-ponderación simple:
                    var Aw = new Emgu.CV.Matrix<double>(N + P, P);
                    var bw = new Emgu.CV.Matrix<double>(N + P, 1);

                    for (int i = 0; i < N; i++)
                    {
                        double s = Math.Sqrt(Math.Max(1e-9, w[i]));
                        for (int k = 0; k < P; k++)
                            Aw[i, k] = A[i, k] * s;
                        bw[i, 0] = b[i, 0] * s;
                    }

                    // Regularización Tikhonov: λI
                    for (int k = 0; k < P; k++)
                    {
                        for (int j = 0; j < P; j++)
                            Aw[N + k, j] = (k == j) ? Math.Sqrt(lambda) : 0.0;
                        bw[N + k, 0] = 0.0;
                    }

                    CvInvoke.Solve(Aw, bw, coefs, DecompMethod.Svd);

                    // Actualizar pesos w con Huber
                    double[] r = new double[N];
                    for (int i = 0; i < N; i++)
                    {
                        double t = muestras[i].t;
                        double xf = EvalPoly(coefs, t);
                        r[i] = muestras[i].x - xf;
                    }

                    double mad = MedianAbsoluteDeviation(r);
                    double sRob = Math.Max(1e-6, 1.4826 * mad);
                    double T = huberK * sRob;

                    for (int i = 0; i < N; i++)
                    {
                        double a = Math.Abs(r[i]);
                        w[i] = (a <= T) ? 1.0 : (T / a);
                    }
                }

                // Guardar coeficientes
                double[] c = new double[P];
                for (int k = 0; k < P; k++)
                    c[k] = coefs[k, 0];
                coefsPorArista[edgeIdx] = c;
            }
        }

        // Evalúa x(t) dado un Mat de coeficientes
        public static double EvalPoly(Emgu.CV.Matrix<double> c, double t)
        {
            int P = c.Rows;
            double s = 0.0;
            for (int k = P - 1; k >= 0; k--)
                s = s * t + c[k, 0];
            return s;
        }
        // Versión sobre array
        public static double EvalPoly(double[] c, double t)
        {
            double s = 0.0;
            for (int k = c.Length - 1; k >= 0; k--)
                s = s * t + c[k];
            return s;
        }

        private static double MedianAbsoluteDeviation(double[] r)
        {
            if (r.Length == 0) return 0;
            double med = Median(r);
            var dev = r.Select(v => Math.Abs(v - med)).ToArray();
            return Median(dev);
        }

        private static double Median(double[] v)
        {
            var a = (double[])v.Clone();
            Array.Sort(a);
            int n = a.Length;
            return (n % 2 == 1) ? a[n / 2] : 0.5 * (a[n / 2 - 1] + a[n / 2]);
        }


    }
}
