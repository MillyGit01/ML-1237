using System;
using System.Collections.Generic;
using System.ComponentModel.DataAnnotations;
using System.ComponentModel.DataAnnotations.Schema;
using System.Data.Entity;
using System.Linq;
using System.Reflection.Emit;
using System.Text;
using System.Threading.Tasks;

namespace Inspeccion_de_poros
{
    public class ApplicationDBContext : DbContext
    {
        public ApplicationDBContext() : base("name=ConexionBBDD") { }
        public DbSet<Inspeccion> Inspecciones { get; set; }
        public DbSet<Posicion> Posiciones { get; set; }
        public DbSet<PerfDB> Perfilometros { get; set; }

        protected override void OnModelCreating(DbModelBuilder modelBuilder)
        {
            modelBuilder.Entity<Posicion>()
                .HasKey(p => new { p.Receta, p.Estacion, p.NumeroCaptura });
            modelBuilder.Entity<PerfDB>()
                .HasKey(p => new { p.NumPerf, p.Receta, p.NumCaptura });
        }
    }

    [Table("Inspecciones")]
    public class Inspeccion
    {
        [Key]
        public string Id { get; set; }
        public DateTime? Fecha { get; set; }
        public bool? Resultado { get; set; }
        public string DiamInt_resultado { get; set; }
        public double? DiamInt_medida { get; set; }
        public double? DiamInt_excentricidad { get; set; }
        public string DiamExt_resultado { get; set; }
        public double? DiamExt_medida { get; set; }
        public double? DiamExt_excentricidad { get; set; }
        public string TalSup_resultado { get; set; }
        public short? TalSup_numTaladros { get; set; }
        public short? TalSup_numAvellanados { get; set; }
        public string TalSup_circularidad { get; set; }
        public string TalSup_diametro { get; set; }
        public string TalSup_posX { get; set; }
        public string TalSup_posY { get; set; }
        public string TalInf_resultado { get; set; }
        public short? TalInf_numTaladros { get; set; }
        public string TalInf_circularidad { get; set; }
        public string TalInf_diametro { get; set; }
        public string TalInf_posX { get; set; }
        public string TalInf_posY { get; set; }
        public double? Alabeo { get; set; }
        public bool? CantoInf_resultado { get; set; }
        public double? CantoInf_min { get; set; }
        public double? CantoInf_max { get; set; }
        public bool? CantoSup_resultado { get; set; }
        public double? CantoSup_min { get; set; }
        public double? CantoSup_max { get; set; }
        public bool? Poros_resultado { get; set; }
        public string Poros { get; set; }
        public string RutaCarpetaDatos { get; set; }
    }
    [Table("Posiciones")]
    public class Posicion
    {
        public int Receta { get; set; }
        public bool Enabled { get; set; }
        public int? VelGiro { get; set; }
        public float? PosX { get; set; }
        public float? PosY { get;set; }
        public float? PosZ { get;set;}
        public byte Estacion { get; set; }
        public byte NumeroCaptura { get; set; }
    }

    [Table("Perfilometros")]
    public class PerfDB
    {
        public int Receta { get; set; }
        public int NumPerf { get; set; }
        public byte? NumCaptura { get; set; }
        public int? TiempoExposicion { get; set; }
        public int? LightBrightness { get; set; }
        public int? AoiHeight { get; set; }
        public int? AoiOffsetY { get; set; }
        public int? FramePeriod { get; set; }
    }
}
