using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Inspeccion_de_poros
{
    public class HistoricoView
    {
        public string Id { get; set; }
        public DateTime? Fecha { get; set; }
        public string Resultado { get; set; }
        public string PorosRes { get; set; }
        public string Perf { get; set; }
        public string RegionOfInt { get; set; }
        public string DiamPoro { get; set; }
        public string ProfPoro { get; set; }
        public string PoroOK { get; set; }
        public string TalSupRes { get; set; }
        public string TalInfRes { get; set; }
        public string DiamExtRes { get; set; }
        //public string DiamIntRes { get; set; }
        public string Alabeo { get; set; }
        //public string CantoInfRes { get; set; }
        //public string CantoSupRes { get; set; }
    }
}
