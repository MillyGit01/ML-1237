using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Inspeccion_de_poros
{
    public class DefectoPruebas
    {
        public int ROI { get; set; }              // índice X del primer eje
        public int PosicionX { get; set; }        
        public int PosicionY { get; set; }        
        public int Altura { get; set; }           
        public int Anchura { get; set; }          
        public double Diametro { get; set; }         
        public double Profundidad { get; set; }
    }
}
