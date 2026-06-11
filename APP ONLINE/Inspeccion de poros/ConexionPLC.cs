using S7.Net;
using System;
using System.Collections;
using System.Data.SqlTypes;
using System.Linq;
using System.Threading;
using System.Windows.Forms;

namespace Inspeccion_de_poros
{


    public enum ConnectionStates
    {
        Offline,
        Connecting,
        Online
    }
    public class HMIAlarmas
    {
        static public ushort[] Alarma { get; set; }
        static public ushort[] Warnings { get; set; }
    }
    //public class InfoEstacion : ICloneable
    //{
    //    public ushort ID_Disco { get; set; }
    //    public bool Trabajado_Puesto1 { get; set; }
    //    public bool Trabajado_Puesto2 { get; set; }
    //    public byte Resultado_Puesto1 { get; set; }
    //    public byte Resultado_Puesto2 { get; set; }
    //    public short Tipo { get; set; }
    //    public ushort Receta { get; set; }

    //    public object Clone()
    //    {
    //        return this.MemberwiseClone();
    //    }
    //}
    public class Estados
    {
        static public bool MANAUTO { get; set; }
        static public int ModoRechazo { get; set; }
        //static public InfoEstacion infoDisco_Entrada = new InfoEstacion();
        //static public InfoEstacion infoDisco_Puesto1 = new InfoEstacion();
        //static public InfoEstacion infoDisco_Puesto2 = new InfoEstacion();
        //static public InfoEstacion infoDisco_Salida = new InfoEstacion();
        //static public InfoEstacion infoDisco_Rechazo = new InfoEstacion();
        //static public InfoEstacion infoDisco_Garra1 = new InfoEstacion();
        //static public InfoEstacion infoDisco_Garra2 = new InfoEstacion();
        static public bool Reset { get; set; }
        static public bool Paro { get; set; }
        static public bool PuestaServicio { get; set; }
        static public bool ReinicioNecesario { get; set; }
        static public bool Reiniciar { get; set; }
        static public bool FalloComE1 { get; set; }
        static public bool FalloComE2 { get; set; }
        static public bool ErrorE1 { get; set; }
        static public bool ErrorE2 { get; set; }
        static public short tipoDisco { get; set; }
        static public ushort Receta { get; set; }
        static public short EtapaEntrada { get; set; }
        static public short EtapaEstacion1 { get; set; }
        static public short EtapaInspeccion2 { get; set; }
        static public short EtapaSalida { get; set; }
        static public short EtapaTransporte { get; set; }
        static public bool HabOrigen { get; set; }
        static public bool APP1_Libre { get; set; }
        static public bool APP1_TimeOut { get; set; }
        static public bool APP1_error { get; set; }
        static public bool APP2_Libre { get; set; }
        static public bool APP2_TimeOut { get; set; }
        static public bool APP2_error { get; set; }
        static public bool Robot_btn_IrHome { get; set; }
        static public bool Robot_btn_IrLimpieza { get; set; }
        static public bool Robot_btn_IrMantenimiento { get; set; }
        static public bool Robot_btn_ActivarProgramasEspeciales { get; set; }
        static public bool DesactivarSalida { get; set; }
        static public bool DesactivarRechazo { get; set; }
        static public bool Validar_PosEspecial { get; set; }
        static public bool Reset_ContadorE1 { get; set; }
        static public bool Reset_ContadorE2 { get; set; }
        static public short TipoSalida { get; set; }
        static public short VelocidadGiroE1_man { get; set; }
        static public short VelocidadGiroE2_man { get; set; }
        static public short VelocidadGiroE1_auto { get; set; }
        static public short VelocidadGiroE2_auto { get; set; }
        static public bool Confirmacion_PS { get; set; }
        static public bool DeteccionDiscoPretope { get; set; }
        static public bool DeteccionDiscoTope { get; set; }
        static public bool DeteccionDiscoPuesto1 { get; set; }
        static public bool DeteccionDiscoPuesto2 { get; set; }
        static public bool DeteccionDiscoGarra1 { get; set; }
        static public bool DeteccionDiscoGarra2 { get; set; }
        static public bool DeteccionDiscoSalida { get; set; }
        static public bool DeteccionDiscoRechazo { get; set; }
        static public bool PECerrojo { get; set; }
        static public bool PERobot { get; set; }
        static public bool PEArmario { get; set; }
        static public bool PuertaAbierta { get; set; }
        static public bool BalizaVerde { get; set; }
        static public bool BalizaAmarilla { get; set; }
        static public bool BalizaRoja { get; set; }
        static public bool LineaAnteriorSaturada { get; set; }
        static public bool LineaPosteriorSaturada { get; set; }
        static public bool BypassEstacion1 { get; set; }
        static public bool BypassEstacion2 { get; set; }
        static public bool DeteccionDiscoParkingArriba { get; set; }
        static public bool DeteccionDiscoParkingAbajo { get; set; }
        static public bool Robot_TeachON { get; set; }
        static public bool Robot_Auto { get; set; }
        static public bool Robot_T1 { get; set; }
        static public bool Robot_T2 { get; set; }
        static public bool Robot_ProgEjec { get; set; }
        static public bool Robot_ProgPaus { get; set; }
        static public bool Robot_CmdEnable { get; set; }
        static public bool Robot_SysReady { get; set; }
        static public bool Robot_Busy { get; set; }
        static public bool Robot_EnHome { get; set; }
        static public ushort TiempoRechazoSaturado { get; set; }
        static public byte NumProgEjecucion { get; set; }
        static public byte NumCodTrabajoRobot { get; set; }
        static public byte NumEstadoRobot { get; set; }
        static public bool Robot_Held { get; set; }
        static public bool Robot_Fallo { get; set; }
        static public bool Robot_PEExterna { get; set; }
        static public bool Robot_Fence { get; set; }
        static public bool Robot_PosEspera1 { get; set; }
        static public bool Robot_PosEspera2 { get; set; }
        static public bool Robot_PosEspera3 { get; set; }
        static public bool BitVidaPCPLC { get; set; }
        static public bool BitVidaPLCPC { get; set; }
        static public bool Reset_MarcaPiezaSalida { get; set; }
        static public bool Reset_PiezaMarcaRechazo { get; set; }
        static public bool MarcaPieza_Salida { get; set; }
        static public bool Marca_PiezaRechazo { get; set; }
        static public bool Reset_PiezaEntrada { get; set; }
        static public bool Marca_PiezaEntrada { get; set; }
        static public bool Reserva_14 { get; set; }
        static public bool OrdenPatronaje { get; set; }
        static public bool ActualizarDatosDiscos { get; set; }
        static public bool ResetContadorIdDiscos { get; set; }
        static public bool LineaRechazoSaturada { get; set; }
        static public bool DeteccionDiscoEntrada { get; set; }
        static public bool Reserva { get; set; }
        static public bool AbrirPinza1Robot { get; set; }
        static public bool AbrirPinza2Robot { get; set; }
        //static public InfoEstacion infoDisco_ParkingArriba = new InfoEstacion();
        //static public InfoEstacion infoDisco_ParkingAbajo = new InfoEstacion();
        static public bool Reserva_3 { get; set; }
        static public bool Reserva_4 { get; set; }
        static public bool Reserva_5 { get; set; }
        static public bool Reserva_6 { get; set; }
        static public bool Reserva_7 { get; set; }
        static public bool Reserva_8 { get; set; }
        static public bool Reserva_9 { get; set; }
        static public bool Reserva_10 { get; set; }
        static public bool cgds_Isla { get; set; }
        static public bool defGen_Isla { get; set; }
        static public bool ParoControlado { get; set; }
        static public bool PeticionParoControladoActiva { get; set; }
        static public bool VaciarIsla { get; set; }
        static public bool ResetDesdePLC { get; set; }
        static public bool CogerDiscoEntrada { get; set; }
        static public bool Reserva8 { get; set; }
        static public ushort TiempoAlarmaDatosDiscos { get; set; }

    }
    public class Actuadores
    {
        public bool OrdenAvance { get; set; }
        public bool OrdenRetroceso { get; set; }
        public bool EnAvance { get; set; }
        public bool EnRetroceso { get; set; }
        public bool FCAvance { get; set; }
        public bool FCRetroceso { get; set; }
        public bool HabAvance { get; set; }
        public bool HabRetroceso { get; set; }
    }
    public class HMIMovimientos
    {
        static public Actuadores Pretope = new Actuadores();
        static public Actuadores Tope = new Actuadores();
        static public Actuadores PinzaE1 = new Actuadores();
        static public Actuadores GiroE1 = new Actuadores();
        static public Actuadores PinzaE2 = new Actuadores();
        static public Actuadores GiroE2 = new Actuadores();
    }
    public class PCPLC
    {
        public bool Estado { get; set; }
        public bool Midiendo { get; set; }      //1-Midiendo; 0-No midiendo
        public bool Finalizado { get; set; }    //1-Finalizadas todas las capturas 0-Capturando
        public bool NuevaPos { get; set; }      //1-Bandera nueva posición cámara; 0
        public bool Reset { get; set; }         //1-Reset; 0-No reset
        public bool Abortar { get; set; }       //1-Abortar; 0-No abortar
        public bool Calculado { get; set; }     //1-Bandera calculado; 0
        public bool APPInicio { get; set; }     //Al iniciar la APP, se pone a 1 y se resetea a 0 al recibir ResInicioAPP del PLC
        public bool ResetContador { get; set; } //1-Bandera reset contador; 0
        public bool Giro { get; set; }          //1-Bandera inicio giro; 0
        public bool bReserva1 { get; set; }
        public bool bReserva2 { get; set; }
        public bool bReserva3 { get; set; }
        public bool bReserva4 { get; set; }
        public int IDCalculado { get; set; }    //ID del disco calculado por la APP, se envía al PLC para que lo almacene en el disco
        public byte Resultado { get; set; }     //Resultado de la inspección del disco, 1-NOK, 3-OK, 2/0-No valido
        public byte Error { get; set; }         //Codigo de error
        public float PosX { get; set; }         //Posición X objetivo de la cámara
        public float PosY { get; set; }         //Posición Y objetivo de la cámara
        public float PosZ { get; set; }         //Posición Z objetivo de la cámara 
        public ushort VelGiro { get; set; }       //Velocidad de giro del disco en porcentaje 0-100
        public ushort iReserva1 { get; set; }
        public ushort iReserva2 { get; set; }
        public ushort iReserva3 { get; set; }
        public ushort iReserva4 { get; set; }
    }
    public class PLCPC
    {
        public bool IniciarMedida { get; set; } //1-Bandera iniciar ciclo de medida; 0
        public bool CamPos { get; set; }        //1-Cámara en posición; 0-Espera
        public bool Giro { get; set; }          //1-Girando; 0-Parado
        public bool Reset { get; set; }         //1-Reset; 0-No reset
        public bool Abortar { get; set; }       //1-Abortar; 0-No abortar
        public bool ResetContador { get; set; } //1-Reset; 0-No reset
        public bool ResInicioAPP { get; set; }  //1-Reset; 0-No reset
        public bool PosGuardado { get; set; }   //1-Bandera posición guardada; 0
        public bool Repetido { get; set; }      //1-Repetido; 0-No repetido
        public bool Patron { get; set; }        //1-Patron; 0-No patron
        public bool DatosGuardados { get; set; }//1-Bandera resultado guardado; 0
        public bool EcoPos { get; set; }        //1-Bandera para lectura ECO posición XYZ; 0
        public bool bReserva1 { get; set; }
        public bool bReserva2 { get; set; }
        public int IDDisco { get; set; }
        public short Receta { get; set; }
        public float PosObjX { get; set; }         //Posición X objetivo de la cámara
        public float PosObjY { get; set; }         //Posición Y objetivo de la cámara
        public float PosObjZ { get; set; }         //Posición Z objetivo de la cámara
        public float PosX { get; set; }            //Posición X alcanzada de la cámara
        public float PosY { get; set; }            //Posición Y alcanzada de la cámara
        public float PosZ { get; set; }            //Posición Z alcanzada de la cámara
        public uint iReserva1 { get; set; }
        public uint iReserva2 { get; set; }
    }
    public class Estaciones
    {
        static public PLCPC eEstacion1 = new PLCPC();
        static public PCPLC sEstacion1 = new PCPLC();
        static public PLCPC eEstacion2 = new PLCPC();
        static public PCPLC sEstacion2 = new PCPLC();
        public bool EstadoPLC { get; set; } //Espejo al PC
        public bool EstadoAPP { get; set; } //Espejo al PLC
        public bool AlarmaPLC { get; set; } //1-Alarma; 0-OK
        public bool AlarmaPC { get; set; } //1-Alarma; 0-OK
        public static bool ResetCiclo1 { get; set; }
        public static bool ResetCiclo2 { get; set; }
    }

        
    public class ConPLC
    {
        private SemaphoreSlim semafHMI = new SemaphoreSlim(1);
        public static bool EstadoPLC { get; set; }
        public static bool EstadoAPP { get; set; }
        public static bool AlarmaPLC { get; set; }
        public static bool AlarmaPC { get; set; }

        public void lecturaPLC(byte[] datosPLCleidos)
        {
            EstadoPLC = datosPLCleidos[0].SelectBit(0);
            AlarmaPLC = datosPLCleidos[0].SelectBit(1);
            Estaciones.eEstacion1.IniciarMedida = datosPLCleidos[0].SelectBit(2);
            Estaciones.eEstacion1.CamPos = datosPLCleidos[0].SelectBit(3);
            Estaciones.eEstacion1.Giro = datosPLCleidos[0].SelectBit(4);
            Estaciones.eEstacion1.Reset = datosPLCleidos[0].SelectBit(5);
            Estaciones.eEstacion1.Abortar = datosPLCleidos[0].SelectBit(6);
            Estaciones.eEstacion1.ResetContador = datosPLCleidos[0].SelectBit(7);
            Estaciones.eEstacion1.ResInicioAPP = datosPLCleidos[1].SelectBit(0);
            Estaciones.eEstacion1.PosGuardado = datosPLCleidos[1].SelectBit(1);
            Estaciones.eEstacion1.Repetido = datosPLCleidos[1].SelectBit(2);
            Estaciones.eEstacion1.Patron = datosPLCleidos[1].SelectBit(3);
            Estaciones.eEstacion1.DatosGuardados = datosPLCleidos[1].SelectBit(4);
            Estaciones.eEstacion1.EcoPos = datosPLCleidos[1].SelectBit(5);
            Estaciones.eEstacion1.bReserva1 = datosPLCleidos[1].SelectBit(6);
            Estaciones.eEstacion1.bReserva2 = datosPLCleidos[1].SelectBit(7);
            Estaciones.eEstacion1.IDDisco = S7.Net.Types.DInt.FromByteArray(datosPLCleidos.Skip(4).Take(4).ToArray());
            Estaciones.eEstacion1.Receta = S7.Net.Types.Int.FromByteArray(datosPLCleidos.Skip(8).Take(2).ToArray());
            Estaciones.eEstacion1.PosX = S7.Net.Types.Real.FromByteArray(datosPLCleidos.Skip(10).Take(4).ToArray());
            Estaciones.eEstacion1.PosY = S7.Net.Types.Real.FromByteArray(datosPLCleidos.Skip(14).Take(4).ToArray());
            Estaciones.eEstacion1.PosZ = S7.Net.Types.Real.FromByteArray(datosPLCleidos.Skip(18).Take(4).ToArray());
            Estaciones.eEstacion1.PosObjX = S7.Net.Types.Real.FromByteArray(datosPLCleidos.Skip(40).Take(4).ToArray());
            Estaciones.eEstacion1.PosObjY = S7.Net.Types.Real.FromByteArray(datosPLCleidos.Skip(44).Take(4).ToArray());
            Estaciones.eEstacion1.PosObjZ = S7.Net.Types.Real.FromByteArray(datosPLCleidos.Skip(48).Take(4).ToArray());
            Estaciones.eEstacion1.iReserva1 = S7.Net.Types.DInt.FromByteArray(datosPLCleidos.Skip(52).Take(4).ToArray()).ConvertToUInt();
            Estaciones.eEstacion1.iReserva2 = S7.Net.Types.DInt.FromByteArray(datosPLCleidos.Skip(54).Take(4).ToArray()).ConvertToUInt();
            Estaciones.eEstacion2.IniciarMedida = datosPLCleidos[2].SelectBit(2);
            Estaciones.eEstacion2.CamPos = datosPLCleidos[2].SelectBit(3);
            Estaciones.eEstacion2.Giro = datosPLCleidos[2].SelectBit(4);
            Estaciones.eEstacion2.Reset = datosPLCleidos[2].SelectBit(5);
            Estaciones.eEstacion2.Abortar = datosPLCleidos[2].SelectBit(6);
            Estaciones.eEstacion2.ResetContador = datosPLCleidos[2].SelectBit(7);
            Estaciones.eEstacion2.ResInicioAPP = datosPLCleidos[3].SelectBit(0);
            Estaciones.eEstacion2.PosGuardado = datosPLCleidos[3].SelectBit(1);
            Estaciones.eEstacion2.Repetido = datosPLCleidos[3].SelectBit(2);
            Estaciones.eEstacion2.Patron = datosPLCleidos[3].SelectBit(3);
            Estaciones.eEstacion2.DatosGuardados = datosPLCleidos[3].SelectBit(4);
            Estaciones.eEstacion2.EcoPos = datosPLCleidos[3].SelectBit(5);
            Estaciones.eEstacion2.bReserva1 = datosPLCleidos[3].SelectBit(6);
            Estaciones.eEstacion2.bReserva2 = datosPLCleidos[3].SelectBit(7);
            Estaciones.eEstacion2.IDDisco = S7.Net.Types.DInt.FromByteArray(datosPLCleidos.Skip(22).Take(4).ToArray());
            Estaciones.eEstacion2.Receta = S7.Net.Types.Int.FromByteArray(datosPLCleidos.Skip(26).Take(2).ToArray());
            Estaciones.eEstacion2.PosX = S7.Net.Types.Real.FromByteArray(datosPLCleidos.Skip(28).Take(4).ToArray());
            Estaciones.eEstacion2.PosY = S7.Net.Types.Real.FromByteArray(datosPLCleidos.Skip(32).Take(4).ToArray());
            Estaciones.eEstacion2.PosZ = S7.Net.Types.Real.FromByteArray(datosPLCleidos.Skip(36).Take(4).ToArray());
            Estaciones.eEstacion2.PosObjX = S7.Net.Types.Real.FromByteArray(datosPLCleidos.Skip(56).Take(4).ToArray());
            Estaciones.eEstacion2.PosObjY = S7.Net.Types.Real.FromByteArray(datosPLCleidos.Skip(60).Take(4).ToArray());
            Estaciones.eEstacion2.PosObjZ = S7.Net.Types.Real.FromByteArray(datosPLCleidos.Skip(64).Take(4).ToArray());
            //Estaciones.eEstacion2.iReserva1 = S7.Net.Types.DInt.FromByteArray(datosPLCleidos.Skip(68).Take(4).ToArray()).ConvertToUInt();
            //Estaciones.eEstacion2.iReserva2 = S7.Net.Types.DInt.FromByteArray(datosPLCleidos.Skip(70).Take(4).ToArray()).ConvertToUInt();
        }
        public void escrituraPLC()
        {
            if (FormMenuPrincipal.PLC_Poros.IsConnected)
            {
                try
                {
                    byte[] datos1 = new byte[4];

                    datos1[0] |= (byte)(EstadoAPP                            ? 1 << 0 : 0);
                    datos1[0] |= (byte)(AlarmaPC                             ? 1 << 1 : 0);
                    datos1[0] |= (byte)(Estaciones.sEstacion1.Estado         ? 1 << 2 : 0);
                    datos1[0] |= (byte)(Estaciones.sEstacion1.Midiendo       ? 1 << 3 : 0);
                    datos1[0] |= (byte)(Estaciones.sEstacion1.Finalizado     ? 1 << 4 : 0);
                    datos1[0] |= (byte)(Estaciones.sEstacion1.NuevaPos       ? 1 << 5 : 0);
                    datos1[0] |= (byte)(Estaciones.sEstacion1.Reset          ? 1 << 6 : 0);
                    datos1[0] |= (byte)(Estaciones.sEstacion1.Abortar        ? 1 << 7 : 0);
                    
                    datos1[1] |= (byte)(Estaciones.sEstacion1.Calculado      ? 1 << 0 : 0);
                    datos1[1] |= (byte)(Estaciones.sEstacion1.APPInicio      ? 1 << 1 : 0);
                    datos1[1] |= (byte)(Estaciones.sEstacion1.ResetContador  ? 1 << 2 : 0);
                    datos1[1] |= (byte)(Estaciones.sEstacion1.Giro           ? 1 << 3 : 0);
                    datos1[1] |= (byte)(Estaciones.sEstacion1.bReserva1      ? 1 << 4 : 0);
                    datos1[1] |= (byte)(Estaciones.sEstacion1.bReserva2      ? 1 << 5 : 0);
                    datos1[1] |= (byte)(Estaciones.sEstacion1.bReserva3      ? 1 << 6 : 0);
                    datos1[1] |= (byte)(Estaciones.sEstacion1.bReserva4      ? 1 << 7 : 0);

                    datos1[2] |= (byte)(EstadoAPP                            ? 1 << 0 : 0);
                    datos1[2] |= (byte)(AlarmaPC                             ? 1 << 1 : 0);
                    datos1[2] |= (byte)(Estaciones.sEstacion2.Estado         ? 1 << 2 : 0);
                    datos1[2] |= (byte)(Estaciones.sEstacion2.Midiendo       ? 1 << 3 : 0);
                    datos1[2] |= (byte)(Estaciones.sEstacion2.Finalizado     ? 1 << 4 : 0);
                    datos1[2] |= (byte)(Estaciones.sEstacion2.NuevaPos       ? 1 << 5 : 0);
                    datos1[2] |= (byte)(Estaciones.sEstacion2.Reset          ? 1 << 6 : 0);
                    datos1[2] |= (byte)(Estaciones.sEstacion2.Abortar        ? 1 << 7 : 0);

                    datos1[3] |= (byte)(Estaciones.sEstacion2.Calculado      ? 1 << 0 : 0);
                    datos1[3] |= (byte)(Estaciones.sEstacion2.APPInicio      ? 1 << 1 : 0);
                    datos1[3] |= (byte)(Estaciones.sEstacion2.ResetContador  ? 1 << 2 : 0);
                    datos1[3] |= (byte)(Estaciones.sEstacion2.Giro           ? 1 << 3 : 0);
                    datos1[3] |= (byte)(Estaciones.sEstacion2.bReserva1      ? 1 << 4 : 0);
                    datos1[3] |= (byte)(Estaciones.sEstacion2.bReserva2      ? 1 << 5 : 0);
                    datos1[3] |= (byte)(Estaciones.sEstacion2.bReserva3      ? 1 << 6 : 0);
                    datos1[3] |= (byte)(Estaciones.sEstacion2.bReserva4      ? 1 << 7 : 0);


                    byte[] datos2 = new byte[0], datos3 = new byte[0];
                    byte[] datosE1 = datos2
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion1.IDCalculado).Reverse().ToArray())
                        .Concat(new byte[]
                        {
                            Estaciones.sEstacion1.Resultado,
                            Estaciones.sEstacion1.Error
                        })
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion1.PosX).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion1.PosY).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion1.PosZ).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion1.VelGiro).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion1.iReserva1).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion1.iReserva2).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion1.iReserva3).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion1.iReserva4).Reverse().ToArray())
                        .ToArray();

                    byte[] datosE2 = datos3
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion2.IDCalculado).Reverse().ToArray())
                        .Concat(new byte[]
                        {
                            Estaciones.sEstacion2.Resultado,
                            Estaciones.sEstacion2.Error
                        })
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion2.PosX).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion2.PosY).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion2.PosZ).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion2.VelGiro).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion2.iReserva1).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion2.iReserva2).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion2.iReserva3).Reverse().ToArray())
                        .Concat(BitConverter.GetBytes(Estaciones.sEstacion2.iReserva4).Reverse().ToArray())
                        .ToArray();

                    // Escribir al PLC
                    FormMenuPrincipal.PLC_Poros.WriteBytes(DataType.DataBlock, 150, 0, datos1);
                    FormMenuPrincipal.PLC_Poros.WriteBytes(DataType.DataBlock, 150, 4, datosE1);
                    FormMenuPrincipal.PLC_Poros.WriteBytes(DataType.DataBlock, 150, 32, datosE2);

                }
                catch { }
            }
        }

        public void lActuadoresHMI()
        {
        //    if (FormMenuPrincipal.PLC_Poros.IsConnected)
        //    {
        //        semafHMI.Wait(5000);

        //        byte[] datosHMILeidos = FormMenuPrincipal.PLC_Poros.ReadBytes(DataType.DataBlock, 99, 20, 12);

        //        HMIMovimientos.Pretope.OrdenAvance = datosHMILeidos[0].SelectBit(0);
        //        HMIMovimientos.Pretope.OrdenRetroceso = datosHMILeidos[0].SelectBit(1);
        //        HMIMovimientos.Pretope.EnAvance = datosHMILeidos[0].SelectBit(2);
        //        HMIMovimientos.Pretope.EnRetroceso = datosHMILeidos[0].SelectBit(3);
        //        HMIMovimientos.Pretope.FCAvance = datosHMILeidos[0].SelectBit(4);
        //        HMIMovimientos.Pretope.FCRetroceso = datosHMILeidos[0].SelectBit(5);
        //        HMIMovimientos.Pretope.HabAvance = datosHMILeidos[0].SelectBit(6);
        //        HMIMovimientos.Pretope.HabRetroceso = datosHMILeidos[0].SelectBit(7);

        //        HMIMovimientos.Tope.OrdenAvance = datosHMILeidos[2].SelectBit(0);
        //        HMIMovimientos.Tope.OrdenRetroceso = datosHMILeidos[2].SelectBit(1);
        //        HMIMovimientos.Tope.EnAvance = datosHMILeidos[2].SelectBit(2);
        //        HMIMovimientos.Tope.EnRetroceso = datosHMILeidos[2].SelectBit(3);
        //        HMIMovimientos.Tope.FCAvance = datosHMILeidos[2].SelectBit(4);
        //        HMIMovimientos.Tope.FCRetroceso = datosHMILeidos[2].SelectBit(5);
        //        HMIMovimientos.Tope.HabAvance = datosHMILeidos[2].SelectBit(6);
        //        HMIMovimientos.Tope.HabRetroceso = datosHMILeidos[2].SelectBit(7);

        //        HMIMovimientos.PinzaE1.OrdenAvance = datosHMILeidos[4].SelectBit(0);
        //        HMIMovimientos.PinzaE1.OrdenRetroceso = datosHMILeidos[4].SelectBit(1);
        //        HMIMovimientos.PinzaE1.EnAvance = datosHMILeidos[4].SelectBit(2);
        //        HMIMovimientos.PinzaE1.EnRetroceso = datosHMILeidos[4].SelectBit(3);
        //        HMIMovimientos.PinzaE1.FCAvance = datosHMILeidos[4].SelectBit(4);
        //        HMIMovimientos.PinzaE1.FCRetroceso = datosHMILeidos[4].SelectBit(5);
        //        HMIMovimientos.PinzaE1.HabAvance = datosHMILeidos[4].SelectBit(6);
        //        HMIMovimientos.PinzaE1.HabRetroceso = datosHMILeidos[4].SelectBit(7);

        //        HMIMovimientos.GiroE1.OrdenAvance = datosHMILeidos[6].SelectBit(0);
        //        HMIMovimientos.GiroE1.OrdenRetroceso = datosHMILeidos[6].SelectBit(1);
        //        HMIMovimientos.GiroE1.EnAvance = datosHMILeidos[6].SelectBit(2);
        //        HMIMovimientos.GiroE1.EnRetroceso = datosHMILeidos[6].SelectBit(3);
        //        HMIMovimientos.GiroE1.FCAvance = datosHMILeidos[6].SelectBit(4);
        //        HMIMovimientos.GiroE1.FCRetroceso = datosHMILeidos[6].SelectBit(5);
        //        HMIMovimientos.GiroE1.HabAvance = datosHMILeidos[6].SelectBit(6);
        //        HMIMovimientos.GiroE1.HabRetroceso = datosHMILeidos[6].SelectBit(7);

        //        HMIMovimientos.PinzaE2.OrdenAvance = datosHMILeidos[8].SelectBit(0);
        //        HMIMovimientos.PinzaE2.OrdenRetroceso = datosHMILeidos[8].SelectBit(1);
        //        HMIMovimientos.PinzaE2.EnAvance = datosHMILeidos[8].SelectBit(2);
        //        HMIMovimientos.PinzaE2.EnRetroceso = datosHMILeidos[8].SelectBit(3);
        //        HMIMovimientos.PinzaE2.FCAvance = datosHMILeidos[8].SelectBit(4);
        //        HMIMovimientos.PinzaE2.FCRetroceso = datosHMILeidos[8].SelectBit(5);
        //        HMIMovimientos.PinzaE2.HabAvance = datosHMILeidos[8].SelectBit(6);
        //        HMIMovimientos.PinzaE2.HabRetroceso = datosHMILeidos[8].SelectBit(7);

        //        HMIMovimientos.GiroE2.OrdenAvance = datosHMILeidos[10].SelectBit(0);
        //        HMIMovimientos.GiroE2.OrdenRetroceso = datosHMILeidos[10].SelectBit(1);
        //        HMIMovimientos.GiroE2.EnAvance = datosHMILeidos[10].SelectBit(2);
        //        HMIMovimientos.GiroE2.EnRetroceso = datosHMILeidos[10].SelectBit(3);
        //        HMIMovimientos.GiroE2.FCAvance = datosHMILeidos[10].SelectBit(4);
        //        HMIMovimientos.GiroE2.FCRetroceso = datosHMILeidos[10].SelectBit(5);
        //        HMIMovimientos.GiroE2.HabAvance = datosHMILeidos[10].SelectBit(6);
        //        HMIMovimientos.GiroE2.HabRetroceso = datosHMILeidos[10].SelectBit(7);

        //        semafHMI.Release();
        //    }
        }
        public void eActuadoresHMI()
        {
        //    if (FormMenuPrincipal.PLC_Poros.IsConnected)
        //    {
        //        semafHMI.Wait(5000);

        //        BitArray estado = new BitArray(8);
        //        byte[] datos = new byte[12];


        //        estado[0] = HMIMovimientos.Pretope.OrdenAvance;
        //        estado[1] = HMIMovimientos.Pretope.OrdenRetroceso;
        //        estado[2] = HMIMovimientos.Pretope.EnAvance;
        //        estado[3] = HMIMovimientos.Pretope.EnRetroceso;
        //        estado[4] = HMIMovimientos.Pretope.FCAvance;
        //        estado[5] = HMIMovimientos.Pretope.FCRetroceso;
        //        estado[6] = HMIMovimientos.Pretope.HabAvance;
        //        estado[7] = HMIMovimientos.Pretope.HabRetroceso;
        //        datos[0] = GetByte(estado);
        //        estado = new BitArray(8);

        //        estado[0] = HMIMovimientos.Tope.OrdenAvance;
        //        estado[1] = HMIMovimientos.Tope.OrdenRetroceso;
        //        estado[2] = HMIMovimientos.Tope.EnAvance;
        //        estado[3] = HMIMovimientos.Tope.EnRetroceso;
        //        estado[4] = HMIMovimientos.Tope.FCAvance;
        //        estado[5] = HMIMovimientos.Tope.FCRetroceso;
        //        estado[6] = HMIMovimientos.Tope.HabAvance;
        //        estado[7] = HMIMovimientos.Tope.HabRetroceso;
        //        datos[2] = GetByte(estado);
        //        estado = new BitArray(8);

        //        estado[0] = HMIMovimientos.PinzaE1.OrdenAvance;
        //        estado[1] = HMIMovimientos.PinzaE1.OrdenRetroceso;
        //        estado[2] = HMIMovimientos.PinzaE1.EnAvance;
        //        estado[3] = HMIMovimientos.PinzaE1.EnRetroceso;
        //        estado[4] = HMIMovimientos.PinzaE1.FCAvance;
        //        estado[5] = HMIMovimientos.PinzaE1.FCRetroceso;
        //        estado[6] = HMIMovimientos.PinzaE1.HabAvance;
        //        estado[7] = HMIMovimientos.PinzaE1.HabRetroceso;
        //        datos[4] = GetByte(estado);
        //        estado = new BitArray(8);

        //        estado[0] = HMIMovimientos.GiroE1.OrdenAvance;
        //        estado[1] = HMIMovimientos.GiroE1.OrdenRetroceso;
        //        estado[2] = HMIMovimientos.GiroE1.EnAvance;
        //        estado[3] = HMIMovimientos.GiroE1.EnRetroceso;
        //        estado[4] = HMIMovimientos.GiroE1.FCAvance;
        //        estado[5] = HMIMovimientos.GiroE1.FCRetroceso;
        //        estado[6] = HMIMovimientos.GiroE1.HabAvance;
        //        estado[7] = HMIMovimientos.GiroE1.HabRetroceso;
        //        datos[6] = GetByte(estado);
        //        estado = new BitArray(8);

        //        estado[0] = HMIMovimientos.PinzaE2.OrdenAvance;
        //        estado[1] = HMIMovimientos.PinzaE2.OrdenRetroceso;
        //        estado[2] = HMIMovimientos.PinzaE2.EnAvance;
        //        estado[3] = HMIMovimientos.PinzaE2.EnRetroceso;
        //        estado[4] = HMIMovimientos.PinzaE2.FCAvance;
        //        estado[5] = HMIMovimientos.PinzaE2.FCRetroceso;
        //        estado[6] = HMIMovimientos.PinzaE2.HabAvance;
        //        estado[7] = HMIMovimientos.PinzaE2.HabRetroceso;
        //        datos[8] = GetByte(estado);
        //        estado = new BitArray(8);

        //        estado[0] = HMIMovimientos.GiroE2.OrdenAvance;
        //        estado[1] = HMIMovimientos.GiroE2.OrdenRetroceso;
        //        estado[2] = HMIMovimientos.GiroE2.EnAvance;
        //        estado[3] = HMIMovimientos.GiroE2.EnRetroceso;
        //        estado[4] = HMIMovimientos.GiroE2.FCAvance;
        //        estado[5] = HMIMovimientos.GiroE2.FCRetroceso;
        //        estado[6] = HMIMovimientos.GiroE2.HabAvance;
        //        estado[7] = HMIMovimientos.GiroE2.HabRetroceso;
        //        datos[10] = GetByte(estado);
        //        estado = new BitArray(8);

        //        FormMenuPrincipal.PLC_Poros.WriteBytes(DataType.DataBlock, 99, 20, datos);

        //        semafHMI.Release();
        //    }
        }


        public void lDatosHMI()
        {
        //    try
        //    {
        //        if (FormMenuPrincipal.PLC_Poros.IsConnected)
        //        {
        //            semafHMI.Wait(5000);

        //            byte[] datosHMILeidos = FormMenuPrincipal.PLC_Poros.ReadBytes(DataType.DataBlock, 99, 0, 166);

        //            for (int i = 0; i < HMIAlarmas.Alarma.Length; i++)
        //            {
        //                HMIAlarmas.Alarma[i] = S7.Net.Types.Word.FromBytes(datosHMILeidos[i * 2], datosHMILeidos[i * 2 + 1]);
        //            }
        //            for (int i = 0; i < HMIAlarmas.Warnings.Length; i++)
        //            {
        //                HMIAlarmas.Warnings[i] = S7.Net.Types.Word.FromBytes(datosHMILeidos[i * 2 + 12], datosHMILeidos[i * 2 + 13]);
        //            }

        //            Estados.MANAUTO = datosHMILeidos[16].SelectBit(0);
        //            Estados.ModoRechazo = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(18).Take(2).ToArray());

        //            HMIMovimientos.Pretope.OrdenAvance = datosHMILeidos[20].SelectBit(0);
        //            HMIMovimientos.Pretope.OrdenRetroceso = datosHMILeidos[20].SelectBit(1);
        //            HMIMovimientos.Pretope.EnAvance = datosHMILeidos[20].SelectBit(2);
        //            HMIMovimientos.Pretope.EnRetroceso = datosHMILeidos[20].SelectBit(3);
        //            HMIMovimientos.Pretope.FCAvance = datosHMILeidos[20].SelectBit(4);
        //            HMIMovimientos.Pretope.FCRetroceso = datosHMILeidos[20].SelectBit(5);
        //            HMIMovimientos.Pretope.HabAvance = datosHMILeidos[20].SelectBit(6);
        //            HMIMovimientos.Pretope.HabRetroceso = datosHMILeidos[20].SelectBit(7);

        //            HMIMovimientos.Tope.OrdenAvance = datosHMILeidos[22].SelectBit(0);
        //            HMIMovimientos.Tope.OrdenRetroceso = datosHMILeidos[22].SelectBit(1);
        //            HMIMovimientos.Tope.EnAvance = datosHMILeidos[22].SelectBit(2);
        //            HMIMovimientos.Tope.EnRetroceso = datosHMILeidos[22].SelectBit(3);
        //            HMIMovimientos.Tope.FCAvance = datosHMILeidos[22].SelectBit(4);
        //            HMIMovimientos.Tope.FCRetroceso = datosHMILeidos[22].SelectBit(5);
        //            HMIMovimientos.Tope.HabAvance = datosHMILeidos[22].SelectBit(6);
        //            HMIMovimientos.Tope.HabRetroceso = datosHMILeidos[22].SelectBit(7);

        //            HMIMovimientos.PinzaE1.OrdenAvance = datosHMILeidos[24].SelectBit(0);
        //            HMIMovimientos.PinzaE1.OrdenRetroceso = datosHMILeidos[24].SelectBit(1);
        //            HMIMovimientos.PinzaE1.EnAvance = datosHMILeidos[24].SelectBit(2);
        //            HMIMovimientos.PinzaE1.EnRetroceso = datosHMILeidos[24].SelectBit(3);
        //            HMIMovimientos.PinzaE1.FCAvance = datosHMILeidos[24].SelectBit(4);
        //            HMIMovimientos.PinzaE1.FCRetroceso = datosHMILeidos[24].SelectBit(5);
        //            HMIMovimientos.PinzaE1.HabAvance = datosHMILeidos[24].SelectBit(6);
        //            HMIMovimientos.PinzaE1.HabRetroceso = datosHMILeidos[24].SelectBit(7);

        //            HMIMovimientos.GiroE1.OrdenAvance = datosHMILeidos[26].SelectBit(0);
        //            HMIMovimientos.GiroE1.OrdenRetroceso = datosHMILeidos[26].SelectBit(1);
        //            HMIMovimientos.GiroE1.EnAvance = datosHMILeidos[26].SelectBit(2);
        //            HMIMovimientos.GiroE1.EnRetroceso = datosHMILeidos[26].SelectBit(3);
        //            HMIMovimientos.GiroE1.FCAvance = datosHMILeidos[26].SelectBit(4);
        //            HMIMovimientos.GiroE1.FCRetroceso = datosHMILeidos[26].SelectBit(5);
        //            HMIMovimientos.GiroE1.HabAvance = datosHMILeidos[26].SelectBit(6);
        //            HMIMovimientos.GiroE1.HabRetroceso = datosHMILeidos[26].SelectBit(7);

        //            HMIMovimientos.PinzaE2.OrdenAvance = datosHMILeidos[28].SelectBit(0);
        //            HMIMovimientos.PinzaE2.OrdenRetroceso = datosHMILeidos[28].SelectBit(1);
        //            HMIMovimientos.PinzaE2.EnAvance = datosHMILeidos[28].SelectBit(2);
        //            HMIMovimientos.PinzaE2.EnRetroceso = datosHMILeidos[28].SelectBit(3);
        //            HMIMovimientos.PinzaE2.FCAvance = datosHMILeidos[28].SelectBit(4);
        //            HMIMovimientos.PinzaE2.FCRetroceso = datosHMILeidos[28].SelectBit(5);
        //            HMIMovimientos.PinzaE2.HabAvance = datosHMILeidos[28].SelectBit(6);
        //            HMIMovimientos.PinzaE2.HabRetroceso = datosHMILeidos[28].SelectBit(7);

        //            HMIMovimientos.GiroE2.OrdenAvance = datosHMILeidos[30].SelectBit(0);
        //            HMIMovimientos.GiroE2.OrdenRetroceso = datosHMILeidos[30].SelectBit(1);
        //            HMIMovimientos.GiroE2.EnAvance = datosHMILeidos[30].SelectBit(2);
        //            HMIMovimientos.GiroE2.EnRetroceso = datosHMILeidos[30].SelectBit(3);
        //            HMIMovimientos.GiroE2.FCAvance = datosHMILeidos[30].SelectBit(4);
        //            HMIMovimientos.GiroE2.FCRetroceso = datosHMILeidos[30].SelectBit(5);
        //            HMIMovimientos.GiroE2.HabAvance = datosHMILeidos[30].SelectBit(6);
        //            HMIMovimientos.GiroE2.HabRetroceso = datosHMILeidos[30].SelectBit(7);

        //            Estados.infoDisco_Entrada.ID_Disco = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(32).Take(2).ToArray());
        //            Estados.infoDisco_Entrada.Trabajado_Puesto1 = datosHMILeidos[34].SelectBit(0);
        //            Estados.infoDisco_Entrada.Trabajado_Puesto2 = datosHMILeidos[34].SelectBit(1);
        //            Estados.infoDisco_Entrada.Resultado_Puesto1 = datosHMILeidos[35];
        //            Estados.infoDisco_Entrada.Resultado_Puesto2 = datosHMILeidos[36];
        //            Estados.infoDisco_Entrada.Tipo = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(38).Take(2).ToArray());
        //            Estados.infoDisco_Entrada.Receta = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(40).Take(2).ToArray());

        //            Estados.infoDisco_Puesto1.ID_Disco = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(42).Take(2).ToArray());
        //            Estados.infoDisco_Puesto1.Trabajado_Puesto1 = datosHMILeidos[44].SelectBit(0);
        //            Estados.infoDisco_Puesto1.Trabajado_Puesto2 = datosHMILeidos[44].SelectBit(1);
        //            Estados.infoDisco_Puesto1.Resultado_Puesto1 = datosHMILeidos[45];
        //            Estados.infoDisco_Puesto1.Resultado_Puesto2 = datosHMILeidos[46];
        //            Estados.infoDisco_Puesto1.Tipo = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(48).Take(2).ToArray());
        //            Estados.infoDisco_Puesto1.Receta = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(50).Take(2).ToArray());

        //            Estados.infoDisco_Puesto2.ID_Disco = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(52).Take(2).ToArray());
        //            Estados.infoDisco_Puesto2.Trabajado_Puesto1 = datosHMILeidos[54].SelectBit(0);
        //            Estados.infoDisco_Puesto2.Trabajado_Puesto2 = datosHMILeidos[54].SelectBit(1);
        //            Estados.infoDisco_Puesto2.Resultado_Puesto1 = datosHMILeidos[55];
        //            Estados.infoDisco_Puesto2.Resultado_Puesto2 = datosHMILeidos[56];
        //            Estados.infoDisco_Puesto2.Tipo = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(58).Take(2).ToArray());
        //            Estados.infoDisco_Puesto2.Receta = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(60).Take(2).ToArray());

        //            Estados.infoDisco_Salida.ID_Disco = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(62).Take(2).ToArray());
        //            Estados.infoDisco_Salida.Trabajado_Puesto1 = datosHMILeidos[64].SelectBit(0);
        //            Estados.infoDisco_Salida.Trabajado_Puesto2 = datosHMILeidos[64].SelectBit(1);
        //            Estados.infoDisco_Salida.Resultado_Puesto1 = datosHMILeidos[65];
        //            Estados.infoDisco_Salida.Resultado_Puesto2 = datosHMILeidos[66];
        //            Estados.infoDisco_Salida.Tipo = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(68).Take(2).ToArray());
        //            Estados.infoDisco_Salida.Receta = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(70).Take(2).ToArray());

        //            Estados.infoDisco_Rechazo.ID_Disco = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(72).Take(2).ToArray());
        //            Estados.infoDisco_Rechazo.Trabajado_Puesto1 = datosHMILeidos[74].SelectBit(0);
        //            Estados.infoDisco_Rechazo.Trabajado_Puesto2 = datosHMILeidos[74].SelectBit(1);
        //            Estados.infoDisco_Rechazo.Resultado_Puesto1 = datosHMILeidos[75];
        //            Estados.infoDisco_Rechazo.Resultado_Puesto2 = datosHMILeidos[76];
        //            Estados.infoDisco_Rechazo.Tipo = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(78).Take(2).ToArray());
        //            Estados.infoDisco_Rechazo.Receta = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(80).Take(2).ToArray());

        //            Estados.infoDisco_Garra1.ID_Disco = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(82).Take(2).ToArray());
        //            Estados.infoDisco_Garra1.Trabajado_Puesto1 = datosHMILeidos[84].SelectBit(0);
        //            Estados.infoDisco_Garra1.Trabajado_Puesto2 = datosHMILeidos[84].SelectBit(1);
        //            Estados.infoDisco_Garra1.Resultado_Puesto1 = datosHMILeidos[85];
        //            Estados.infoDisco_Garra1.Resultado_Puesto2 = datosHMILeidos[86];
        //            Estados.infoDisco_Garra1.Tipo = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(88).Take(2).ToArray());
        //            Estados.infoDisco_Garra1.Receta = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(90).Take(2).ToArray());

        //            Estados.infoDisco_Garra2.ID_Disco = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(92).Take(2).ToArray());
        //            Estados.infoDisco_Garra2.Trabajado_Puesto1 = datosHMILeidos[94].SelectBit(0);
        //            Estados.infoDisco_Garra2.Trabajado_Puesto2 = datosHMILeidos[94].SelectBit(1);
        //            Estados.infoDisco_Garra2.Resultado_Puesto1 = datosHMILeidos[95];
        //            Estados.infoDisco_Garra2.Resultado_Puesto2 = datosHMILeidos[96];
        //            Estados.infoDisco_Garra2.Tipo = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(98).Take(2).ToArray());
        //            Estados.infoDisco_Garra2.Receta = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(100).Take(2).ToArray());

        //            Estados.Reset = datosHMILeidos[102].SelectBit(0);
        //            Estados.Paro = datosHMILeidos[102].SelectBit(1);
        //            Estados.PuestaServicio = datosHMILeidos[102].SelectBit(2);
        //            Estados.ReinicioNecesario = datosHMILeidos[102].SelectBit(3);
        //            Estados.Reiniciar = datosHMILeidos[102].SelectBit(4);
        //            Estados.FalloComE1 = datosHMILeidos[102].SelectBit(5);
        //            Estados.FalloComE2 = datosHMILeidos[102].SelectBit(6);
        //            Estados.ErrorE1 = datosHMILeidos[102].SelectBit(7);
        //            Estados.ErrorE2 = datosHMILeidos[103].SelectBit(0);
        //            Estados.tipoDisco = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(104).Take(2).ToArray());
        //            Estados.Receta = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(106).Take(2).ToArray());
        //            Estados.EtapaEntrada = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(108).Take(2).ToArray());
        //            Estados.EtapaEstacion1 = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(110).Take(2).ToArray());
        //            Estados.EtapaInspeccion2 = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(112).Take(2).ToArray());
        //            Estados.EtapaSalida = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(114).Take(2).ToArray());
        //            Estados.EtapaTransporte = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(116).Take(2).ToArray());
        //            Estados.HabOrigen = datosHMILeidos[118].SelectBit(0);
        //            Estados.APP1_Libre = datosHMILeidos[118].SelectBit(1);
        //            Estados.APP1_TimeOut = datosHMILeidos[118].SelectBit(2);
        //            Estados.APP1_error = datosHMILeidos[118].SelectBit(3);
        //            Estados.APP2_Libre = datosHMILeidos[118].SelectBit(4);
        //            Estados.APP2_TimeOut = datosHMILeidos[118].SelectBit(5);
        //            Estados.APP2_error = datosHMILeidos[118].SelectBit(6);
        //            Estados.Robot_btn_IrHome = datosHMILeidos[118].SelectBit(7);
        //            Estados.Robot_btn_IrLimpieza = datosHMILeidos[119].SelectBit(0);
        //            Estados.Robot_btn_IrMantenimiento = datosHMILeidos[119].SelectBit(1);
        //            Estados.Robot_btn_ActivarProgramasEspeciales = datosHMILeidos[119].SelectBit(2);
        //            Estados.DesactivarSalida = datosHMILeidos[119].SelectBit(3);
        //            Estados.DesactivarRechazo = datosHMILeidos[119].SelectBit(4);
        //            Estados.Validar_PosEspecial = datosHMILeidos[119].SelectBit(5);
        //            Estados.Reset_ContadorE1 = datosHMILeidos[119].SelectBit(6);
        //            Estados.Reset_ContadorE2 = datosHMILeidos[119].SelectBit(7);
        //            Estados.TipoSalida = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(120).Take(2).ToArray());
        //            Estados.VelocidadGiroE1_man = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(122).Take(2).ToArray());
        //            Estados.VelocidadGiroE2_man = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(124).Take(2).ToArray());
        //            Estados.VelocidadGiroE1_auto = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(126).Take(2).ToArray());
        //            Estados.VelocidadGiroE2_auto = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(128).Take(2).ToArray());
        //            Estados.Confirmacion_PS = datosHMILeidos[130].SelectBit(0);
        //            Estados.DeteccionDiscoPretope = datosHMILeidos[130].SelectBit(1);
        //            Estados.DeteccionDiscoTope = datosHMILeidos[130].SelectBit(2);
        //            Estados.DeteccionDiscoPuesto1 = datosHMILeidos[130].SelectBit(3);
        //            Estados.DeteccionDiscoPuesto2 = datosHMILeidos[130].SelectBit(4);
        //            Estados.DeteccionDiscoGarra1 = datosHMILeidos[130].SelectBit(5);
        //            Estados.DeteccionDiscoGarra2 = datosHMILeidos[130].SelectBit(6);
        //            Estados.DeteccionDiscoSalida = datosHMILeidos[130].SelectBit(7);
        //            Estados.DeteccionDiscoRechazo = datosHMILeidos[131].SelectBit(0);
        //            Estados.PECerrojo = datosHMILeidos[131].SelectBit(1);
        //            Estados.PERobot = datosHMILeidos[131].SelectBit(2);
        //            Estados.PEArmario = datosHMILeidos[131].SelectBit(3);
        //            Estados.PuertaAbierta = datosHMILeidos[131].SelectBit(4);
        //            Estados.BalizaVerde = datosHMILeidos[131].SelectBit(5);
        //            Estados.BalizaAmarilla = datosHMILeidos[131].SelectBit(6);
        //            Estados.BalizaRoja = datosHMILeidos[131].SelectBit(7);
        //            Estados.LineaAnteriorSaturada = datosHMILeidos[132].SelectBit(0);
        //            Estados.LineaPosteriorSaturada = datosHMILeidos[132].SelectBit(1);
        //            Estados.BypassEstacion1 = datosHMILeidos[132].SelectBit(2);
        //            Estados.BypassEstacion2 = datosHMILeidos[132].SelectBit(3);
        //            Estados.DeteccionDiscoParkingArriba = datosHMILeidos[132].SelectBit(4);
        //            Estados.DeteccionDiscoParkingAbajo = datosHMILeidos[132].SelectBit(5);
        //            Estados.Robot_TeachON = datosHMILeidos[132].SelectBit(6);
        //            Estados.Robot_Auto = datosHMILeidos[132].SelectBit(7);
        //            Estados.Robot_T1 = datosHMILeidos[133].SelectBit(0);
        //            Estados.Robot_T2 = datosHMILeidos[133].SelectBit(1);
        //            Estados.Robot_ProgEjec = datosHMILeidos[133].SelectBit(2);
        //            Estados.Robot_ProgPaus = datosHMILeidos[133].SelectBit(3);
        //            Estados.Robot_CmdEnable = datosHMILeidos[133].SelectBit(4);
        //            Estados.Robot_SysReady = datosHMILeidos[133].SelectBit(5);
        //            Estados.Robot_Busy = datosHMILeidos[133].SelectBit(6);
        //            Estados.Robot_EnHome = datosHMILeidos[133].SelectBit(7);

        //            Estados.TiempoRechazoSaturado = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(134).Take(2).ToArray());
        //            Estados.NumProgEjecucion = S7.Net.Types.Byte.FromByteArray(datosHMILeidos.Skip(136).Take(1).ToArray());
        //            Estados.NumCodTrabajoRobot = S7.Net.Types.Byte.FromByteArray(datosHMILeidos.Skip(137).Take(1).ToArray());
        //            Estados.NumEstadoRobot = S7.Net.Types.Byte.FromByteArray(datosHMILeidos.Skip(138).Take(1).ToArray());

        //            Estados.Robot_Held = datosHMILeidos[139].SelectBit(0);
        //            Estados.Robot_Fallo = datosHMILeidos[139].SelectBit(1);
        //            Estados.Robot_PEExterna = datosHMILeidos[139].SelectBit(2);
        //            Estados.Robot_Fence = datosHMILeidos[139].SelectBit(3);
        //            Estados.Robot_PosEspera1 = datosHMILeidos[139].SelectBit(4);
        //            Estados.Robot_PosEspera2 = datosHMILeidos[139].SelectBit(5);
        //            Estados.Robot_PosEspera3 = datosHMILeidos[139].SelectBit(6);
        //            Estados.BitVidaPCPLC = datosHMILeidos[139].SelectBit(7);
        //            Estados.BitVidaPLCPC = datosHMILeidos[140].SelectBit(0);
        //            Estados.Reset_MarcaPiezaSalida = datosHMILeidos[140].SelectBit(1);
        //            Estados.Reset_PiezaMarcaRechazo = datosHMILeidos[140].SelectBit(2);
        //            Estados.MarcaPieza_Salida = datosHMILeidos[140].SelectBit(3);
        //            Estados.Marca_PiezaRechazo = datosHMILeidos[140].SelectBit(4);
        //            Estados.Reset_PiezaEntrada = datosHMILeidos[140].SelectBit(5);
        //            Estados.Marca_PiezaEntrada = datosHMILeidos[140].SelectBit(6);
        //            Estados.Reserva_14 = datosHMILeidos[140].SelectBit(7);
        //            Estados.OrdenPatronaje = datosHMILeidos[141].SelectBit(0);
        //            Estados.ActualizarDatosDiscos = datosHMILeidos[141].SelectBit(1);
        //            Estados.ResetContadorIdDiscos = datosHMILeidos[141].SelectBit(2);
        //            Estados.LineaRechazoSaturada = datosHMILeidos[141].SelectBit(3);
        //            Estados.DeteccionDiscoEntrada = datosHMILeidos[141].SelectBit(4);
        //            Estados.Reserva = datosHMILeidos[141].SelectBit(5);
        //            Estados.AbrirPinza1Robot = datosHMILeidos[141].SelectBit(6);
        //            Estados.AbrirPinza2Robot = datosHMILeidos[141].SelectBit(7);


        //            Estados.infoDisco_ParkingArriba.ID_Disco = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(142).Take(2).ToArray());
        //            Estados.infoDisco_ParkingArriba.Trabajado_Puesto1 = datosHMILeidos[144].SelectBit(0);
        //            Estados.infoDisco_ParkingArriba.Trabajado_Puesto2 = datosHMILeidos[144].SelectBit(1);
        //            Estados.infoDisco_ParkingArriba.Resultado_Puesto1 = datosHMILeidos[145];
        //            Estados.infoDisco_ParkingArriba.Resultado_Puesto2 = datosHMILeidos[146];
        //            Estados.infoDisco_ParkingArriba.Tipo = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(148).Take(2).ToArray());
        //            Estados.infoDisco_ParkingArriba.Receta = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(150).Take(2).ToArray());

        //            Estados.infoDisco_ParkingAbajo.ID_Disco = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(152).Take(2).ToArray());
        //            Estados.infoDisco_ParkingAbajo.Trabajado_Puesto1 = datosHMILeidos[154].SelectBit(0);
        //            Estados.infoDisco_ParkingAbajo.Trabajado_Puesto2 = datosHMILeidos[154].SelectBit(1);
        //            Estados.infoDisco_ParkingAbajo.Resultado_Puesto1 = datosHMILeidos[155];
        //            Estados.infoDisco_ParkingAbajo.Resultado_Puesto2 = datosHMILeidos[156];
        //            Estados.infoDisco_ParkingAbajo.Tipo = S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(158).Take(2).ToArray());
        //            Estados.infoDisco_ParkingAbajo.Receta = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(160).Take(2).ToArray());

        //            Estados.Reserva_3 = datosHMILeidos[162].SelectBit(0);
        //            Estados.Reserva_4 = datosHMILeidos[162].SelectBit(1);
        //            Estados.Reserva_5 = datosHMILeidos[162].SelectBit(2);
        //            Estados.Reserva_6 = datosHMILeidos[162].SelectBit(3);
        //            Estados.Reserva_7 = datosHMILeidos[162].SelectBit(4);
        //            Estados.Reserva_8 = datosHMILeidos[162].SelectBit(5);
        //            Estados.Reserva_9 = datosHMILeidos[162].SelectBit(6);
        //            Estados.Reserva_10 = datosHMILeidos[162].SelectBit(7);
        //            Estados.cgds_Isla = datosHMILeidos[163].SelectBit(0);
        //            Estados.defGen_Isla = datosHMILeidos[163].SelectBit(1);
        //            Estados.ParoControlado = datosHMILeidos[163].SelectBit(2);
        //            Estados.PeticionParoControladoActiva = datosHMILeidos[163].SelectBit(3);
        //            Estados.VaciarIsla = datosHMILeidos[163].SelectBit(4);
        //            Estados.ResetDesdePLC = datosHMILeidos[163].SelectBit(5);
        //            Estados.CogerDiscoEntrada = datosHMILeidos[163].SelectBit(6);
        //            Estados.Reserva8 = datosHMILeidos[163].SelectBit(7);

        //            Estados.TiempoAlarmaDatosDiscos = (ushort)S7.Net.Types.Int.FromByteArray(datosHMILeidos.Skip(164).Take(2).ToArray());

        //            semafHMI.Release();
        //        }
        //    }
        //    catch (PlcException ex)
        //    {
        //        if (ex.Message != "Plc is not connected")
        //            aux.AnadirAlarma("Excpecion capturada leyendo la DB HMI del PLC: " + ex.Message);
        //    }
        //    catch (Exception ex)
        //    {
        //        aux.AnadirAlarma("Excpecion capturada leyendo la DB HMI del PLC: " + ex.Message);
        //    }
        }
        public void eDatosHMI()
        {
        //    try
        //    { 
        //        if (FormMenuPrincipal.PLC_Poros.IsConnected)
        //    {
        //        semafHMI.Wait(5000);

        //        byte[] datos = new byte[166];
        //        byte[] datos_temp = new byte[0];
        //        BitArray dataByte = new BitArray(8);

        //        for (int i = 0; i < HMIAlarmas.Alarma.Length; i++)
        //        {
        //            datos_temp = S7.Net.Types.Word.ToByteArray(HMIAlarmas.Alarma[i]);
        //            datos[i * 2] = datos_temp[0];
        //            datos[i * 2 + 1] = datos_temp[1];
        //        }
        //        for (int i = 0; i < HMIAlarmas.Warnings.Length; i++)
        //        {
        //            datos_temp = S7.Net.Types.Word.ToByteArray(HMIAlarmas.Warnings[i]);
        //            datos[i * 2 * 12] = datos_temp[0];
        //            datos[i * 2 + 13] = datos_temp[1];
        //        }

        //        dataByte[0] = Estados.MANAUTO;
        //        datos[16] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.ModoRechazo);
        //        datos[18] = datos_temp[0];
        //        datos[19] = datos_temp[1];


        //        dataByte[0] = HMIMovimientos.Pretope.OrdenAvance;
        //        dataByte[1] = HMIMovimientos.Pretope.OrdenRetroceso;
        //        dataByte[2] = HMIMovimientos.Pretope.EnAvance;
        //        dataByte[3] = HMIMovimientos.Pretope.EnRetroceso;
        //        dataByte[4] = HMIMovimientos.Pretope.FCAvance;
        //        dataByte[5] = HMIMovimientos.Pretope.FCRetroceso;
        //        dataByte[6] = HMIMovimientos.Pretope.HabAvance;
        //        dataByte[7] = HMIMovimientos.Pretope.HabRetroceso;
        //        datos[20] = GetByte(dataByte);
        //        dataByte = new BitArray(8);

        //        dataByte[0] = HMIMovimientos.Tope.OrdenAvance;
        //        dataByte[1] = HMIMovimientos.Tope.OrdenRetroceso;
        //        dataByte[2] = HMIMovimientos.Tope.EnAvance;
        //        dataByte[3] = HMIMovimientos.Tope.EnRetroceso;
        //        dataByte[4] = HMIMovimientos.Tope.FCAvance;
        //        dataByte[5] = HMIMovimientos.Tope.FCRetroceso;
        //        dataByte[6] = HMIMovimientos.Tope.HabAvance;
        //        dataByte[7] = HMIMovimientos.Tope.HabRetroceso;
        //        datos[22] = GetByte(dataByte);
        //        dataByte = new BitArray(8);

        //        dataByte[0] = HMIMovimientos.PinzaE1.OrdenAvance;
        //        dataByte[1] = HMIMovimientos.PinzaE1.OrdenRetroceso;
        //        dataByte[2] = HMIMovimientos.PinzaE1.EnAvance;
        //        dataByte[3] = HMIMovimientos.PinzaE1.EnRetroceso;
        //        dataByte[4] = HMIMovimientos.PinzaE1.FCAvance;
        //        dataByte[5] = HMIMovimientos.PinzaE1.FCRetroceso;
        //        dataByte[6] = HMIMovimientos.PinzaE1.HabAvance;
        //        dataByte[7] = HMIMovimientos.PinzaE1.HabRetroceso;
        //        datos[24] = GetByte(dataByte);
        //        dataByte = new BitArray(8);

        //        dataByte[0] = HMIMovimientos.GiroE1.OrdenAvance;
        //        dataByte[1] = HMIMovimientos.GiroE1.OrdenRetroceso;
        //        dataByte[2] = HMIMovimientos.GiroE1.EnAvance;
        //        dataByte[3] = HMIMovimientos.GiroE1.EnRetroceso;
        //        dataByte[4] = HMIMovimientos.GiroE1.FCAvance;
        //        dataByte[5] = HMIMovimientos.GiroE1.FCRetroceso;
        //        dataByte[6] = HMIMovimientos.GiroE1.HabAvance;
        //        dataByte[7] = HMIMovimientos.GiroE1.HabRetroceso;
        //        datos[26] = GetByte(dataByte);
        //        dataByte = new BitArray(8);

        //        dataByte[0] = HMIMovimientos.PinzaE2.OrdenAvance;
        //        dataByte[1] = HMIMovimientos.PinzaE2.OrdenRetroceso;
        //        dataByte[2] = HMIMovimientos.PinzaE2.EnAvance;
        //        dataByte[3] = HMIMovimientos.PinzaE2.EnRetroceso;
        //        dataByte[4] = HMIMovimientos.PinzaE2.FCAvance;
        //        dataByte[5] = HMIMovimientos.PinzaE2.FCRetroceso;
        //        dataByte[6] = HMIMovimientos.PinzaE2.HabAvance;
        //        dataByte[7] = HMIMovimientos.PinzaE2.HabRetroceso;
        //        datos[28] = GetByte(dataByte);
        //        dataByte = new BitArray(8);

        //        dataByte[0] = HMIMovimientos.GiroE2.OrdenAvance;
        //        dataByte[1] = HMIMovimientos.GiroE2.OrdenRetroceso;
        //        dataByte[2] = HMIMovimientos.GiroE2.EnAvance;
        //        dataByte[3] = HMIMovimientos.GiroE2.EnRetroceso;
        //        dataByte[4] = HMIMovimientos.GiroE2.FCAvance;
        //        dataByte[5] = HMIMovimientos.GiroE2.FCRetroceso;
        //        dataByte[6] = HMIMovimientos.GiroE2.HabAvance;
        //        dataByte[7] = HMIMovimientos.GiroE2.HabRetroceso;
        //        datos[30] = GetByte(dataByte);
        //        dataByte = new BitArray(8);


        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Entrada.ID_Disco);
        //        datos[32] = datos_temp[0];
        //        datos[33] = datos_temp[1];
        //        dataByte[0] = Estados.infoDisco_Entrada.Trabajado_Puesto1;
        //        dataByte[1] = Estados.infoDisco_Entrada.Trabajado_Puesto2;
        //        datos[34] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        datos[35] = Estados.infoDisco_Entrada.Resultado_Puesto1;
        //        datos[36] = Estados.infoDisco_Entrada.Resultado_Puesto2;
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.infoDisco_Entrada.Tipo);
        //        datos[38] = datos_temp[0];
        //        datos[39] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Entrada.Receta);
        //        datos[40] = datos_temp[0];
        //        datos[41] = datos_temp[1];

        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Puesto1.ID_Disco);
        //        datos[42] = datos_temp[0];
        //        datos[43] = datos_temp[1];
        //        dataByte[0] = Estados.infoDisco_Puesto1.Trabajado_Puesto1;
        //        dataByte[1] = Estados.infoDisco_Puesto1.Trabajado_Puesto2;
        //        datos[44] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        datos[45] = Estados.infoDisco_Puesto1.Resultado_Puesto1;
        //        datos[46] = Estados.infoDisco_Puesto1.Resultado_Puesto2;
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.infoDisco_Puesto1.Tipo);
        //        datos[48] = datos_temp[0];
        //        datos[49] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Puesto1.Receta);
        //        datos[50] = datos_temp[0];
        //        datos[51] = datos_temp[1];

        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Puesto2.ID_Disco);
        //        datos[52] = datos_temp[0];
        //        datos[53] = datos_temp[1];
        //        dataByte[0] = Estados.infoDisco_Puesto2.Trabajado_Puesto1;
        //        dataByte[1] = Estados.infoDisco_Puesto2.Trabajado_Puesto2;
        //        datos[54] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        datos[55] = Estados.infoDisco_Puesto2.Resultado_Puesto1;
        //        datos[56] = Estados.infoDisco_Puesto2.Resultado_Puesto2;
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.infoDisco_Puesto2.Tipo);
        //        datos[58] = datos_temp[0];
        //        datos[59] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Puesto2.Receta);
        //        datos[60] = datos_temp[0];
        //        datos[61] = datos_temp[1];

        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Salida.ID_Disco);
        //        datos[62] = datos_temp[0];
        //        datos[63] = datos_temp[1];
        //        dataByte[0] = Estados.infoDisco_Salida.Trabajado_Puesto1;
        //        dataByte[1] = Estados.infoDisco_Salida.Trabajado_Puesto2;
        //        datos[64] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        datos[65] = Estados.infoDisco_Salida.Resultado_Puesto1;
        //        datos[66] = Estados.infoDisco_Salida.Resultado_Puesto2;
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.infoDisco_Salida.Tipo);
        //        datos[68] = datos_temp[0];
        //        datos[69] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Salida.Receta);
        //        datos[70] = datos_temp[0];
        //        datos[71] = datos_temp[1];

        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Rechazo.ID_Disco);
        //        datos[72] = datos_temp[0];
        //        datos[73] = datos_temp[1];
        //        dataByte[0] = Estados.infoDisco_Rechazo.Trabajado_Puesto1;
        //        dataByte[1] = Estados.infoDisco_Rechazo.Trabajado_Puesto2;
        //        datos[74] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        datos[75] = Estados.infoDisco_Rechazo.Resultado_Puesto1;
        //        datos[76] = Estados.infoDisco_Rechazo.Resultado_Puesto2;
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.infoDisco_Rechazo.Tipo);
        //        datos[78] = datos_temp[0];
        //        datos[79] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Rechazo.Receta);
        //        datos[80] = datos_temp[0];
        //        datos[81] = datos_temp[1];

        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Garra1.ID_Disco);
        //        datos[82] = datos_temp[0];
        //        datos[83] = datos_temp[1];
        //        dataByte[0] = Estados.infoDisco_Garra1.Trabajado_Puesto1;
        //        dataByte[1] = Estados.infoDisco_Garra1.Trabajado_Puesto2;
        //        datos[84] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        datos[85] = Estados.infoDisco_Garra1.Resultado_Puesto1;
        //        datos[86] = Estados.infoDisco_Garra1.Resultado_Puesto2;
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.infoDisco_Garra1.Tipo);
        //        datos[88] = datos_temp[0];
        //        datos[89] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Garra1.Receta);
        //        datos[90] = datos_temp[0];
        //        datos[91] = datos_temp[1];

        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Garra2.ID_Disco);
        //        datos[92] = datos_temp[0];
        //        datos[93] = datos_temp[1];
        //        dataByte[0] = Estados.infoDisco_Garra2.Trabajado_Puesto1;
        //        dataByte[1] = Estados.infoDisco_Garra2.Trabajado_Puesto2;
        //        datos[94] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        datos[95] = Estados.infoDisco_Garra2.Resultado_Puesto1;
        //        datos[96] = Estados.infoDisco_Garra2.Resultado_Puesto2;
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.infoDisco_Garra2.Tipo);
        //        datos[98] = datos_temp[0];
        //        datos[99] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_Garra2.Receta);
        //        datos[100] = datos_temp[0];
        //        datos[101] = datos_temp[1];

        //        dataByte[0] = Estados.Reset;
        //        dataByte[1] = Estados.Paro;
        //        dataByte[2] = Estados.PuestaServicio;
        //        dataByte[3] = Estados.ReinicioNecesario;
        //        dataByte[4] = Estados.Reiniciar;
        //        dataByte[5] = Estados.FalloComE1;
        //        dataByte[6] = Estados.FalloComE2;
        //        dataByte[7] = Estados.ErrorE1;
        //        datos[102] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        dataByte[0] = Estados.ErrorE2;
        //        datos[103] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.tipoDisco);
        //        datos[104] = datos_temp[0];
        //        datos[105] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.Receta);
        //        datos[106] = datos_temp[0];
        //        datos[107] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.EtapaEntrada);
        //        datos[108] = datos_temp[0];
        //        datos[109] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.EtapaEstacion1);
        //        datos[110] = datos_temp[0];
        //        datos[111] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.EtapaInspeccion2);
        //        datos[112] = datos_temp[0];
        //        datos[113] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.EtapaSalida);
        //        datos[114] = datos_temp[0];
        //        datos[115] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.EtapaTransporte);
        //        datos[116] = datos_temp[0];
        //        datos[117] = datos_temp[1];
        //        dataByte[0] = Estados.HabOrigen;
        //        dataByte[1] = Estados.APP1_Libre;
        //        dataByte[2] = Estados.APP1_TimeOut;
        //        dataByte[3] = Estados.APP1_error;
        //        dataByte[4] = Estados.APP2_Libre;
        //        dataByte[5] = Estados.APP2_TimeOut;
        //        dataByte[6] = Estados.APP2_error;
        //        dataByte[7] = Estados.Robot_btn_IrHome;
        //        datos[118] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        dataByte[0] = Estados.Robot_btn_IrLimpieza;
        //        dataByte[1] = Estados.Robot_btn_IrMantenimiento;
        //        dataByte[2] = Estados.Robot_btn_ActivarProgramasEspeciales;
        //        dataByte[3] = Estados.DesactivarSalida;
        //        dataByte[4] = Estados.DesactivarRechazo;
        //        dataByte[5] = Estados.Validar_PosEspecial;
        //        dataByte[6] = Estados.Reset_ContadorE1;
        //        dataByte[7] = Estados.Reset_ContadorE2;
        //        datos[119] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.TipoSalida);
        //        datos[120] = datos_temp[0];
        //        datos[121] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.VelocidadGiroE1_man);
        //        datos[122] = datos_temp[0];
        //        datos[123] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.VelocidadGiroE2_man);
        //        datos[124] = datos_temp[0];
        //        datos[125] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.VelocidadGiroE1_auto);
        //        datos[126] = datos_temp[0];
        //        datos[127] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.VelocidadGiroE2_auto);
        //        datos[128] = datos_temp[0];
        //        datos[129] = datos_temp[1];
        //        dataByte[0] = Estados.Confirmacion_PS;
        //        dataByte[1] = Estados.DeteccionDiscoPretope;
        //        dataByte[2] = Estados.DeteccionDiscoTope;
        //        dataByte[3] = Estados.DeteccionDiscoPuesto1;
        //        dataByte[4] = Estados.DeteccionDiscoPuesto2;
        //        dataByte[5] = Estados.DeteccionDiscoGarra1;
        //        dataByte[6] = Estados.DeteccionDiscoGarra2;
        //        dataByte[7] = Estados.DeteccionDiscoSalida;
        //        datos[130] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        dataByte[0] = Estados.DeteccionDiscoRechazo;
        //        dataByte[1] = Estados.PECerrojo;
        //        dataByte[2] = Estados.PERobot;
        //        dataByte[3] = Estados.PEArmario;
        //        dataByte[4] = Estados.PuertaAbierta;
        //        dataByte[5] = Estados.BalizaVerde;
        //        dataByte[6] = Estados.BalizaAmarilla;
        //        dataByte[7] = Estados.BalizaRoja;
        //        datos[131] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        dataByte[0] = Estados.LineaAnteriorSaturada;
        //        dataByte[1] = Estados.LineaPosteriorSaturada;
        //        dataByte[2] = Estados.BypassEstacion1;
        //        dataByte[3] = Estados.BypassEstacion2;
        //        dataByte[4] = Estados.DeteccionDiscoParkingArriba;
        //        dataByte[5] = Estados.DeteccionDiscoParkingAbajo;
        //        dataByte[6] = Estados.Robot_TeachON;
        //        dataByte[7] = Estados.Robot_Auto;
        //        datos[132] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        dataByte[0] = Estados.Robot_T1;
        //        dataByte[1] = Estados.Robot_T2;
        //        dataByte[2] = Estados.Robot_ProgEjec;
        //        dataByte[3] = Estados.Robot_ProgPaus;
        //        dataByte[4] = Estados.Robot_CmdEnable;
        //        dataByte[5] = Estados.Robot_SysReady;
        //        dataByte[6] = Estados.Robot_Busy;
        //        dataByte[7] = Estados.Robot_EnHome;
        //        datos[133] = GetByte(dataByte);
        //        dataByte = new BitArray(8);

        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.TiempoRechazoSaturado);
        //        datos[134] = datos_temp[0];
        //        datos[135] = datos_temp[1];
        //        datos[136] = Estados.NumProgEjecucion;
        //        datos[137] = Estados.NumCodTrabajoRobot;
        //        datos[138] = Estados.NumEstadoRobot;

        //        dataByte[0] = Estados.Robot_Held;
        //        dataByte[1] = Estados.Robot_Fallo;
        //        dataByte[2] = Estados.Robot_PEExterna;
        //        dataByte[3] = Estados.Robot_Fence;
        //        dataByte[4] = Estados.Robot_PosEspera1;
        //        dataByte[5] = Estados.Robot_PosEspera2;
        //        dataByte[6] = Estados.Robot_PosEspera3;
        //        dataByte[7] = Estados.BitVidaPCPLC;
        //        datos[139] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        dataByte[0] = Estados.BitVidaPLCPC;
        //        dataByte[1] = Estados.Reset_MarcaPiezaSalida;
        //        dataByte[2] = Estados.Reset_PiezaMarcaRechazo;
        //        dataByte[3] = Estados.MarcaPieza_Salida;
        //        dataByte[4] = Estados.Marca_PiezaRechazo;
        //        dataByte[5] = Estados.Reset_PiezaEntrada;
        //        dataByte[6] = Estados.Marca_PiezaEntrada;
        //        dataByte[7] = Estados.Reserva_14;
        //        datos[140] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        dataByte[0] = Estados.OrdenPatronaje;
        //        dataByte[1] = Estados.ActualizarDatosDiscos;
        //        dataByte[2] = Estados.ResetContadorIdDiscos;
        //        dataByte[3] = Estados.LineaRechazoSaturada;
        //        dataByte[4] = Estados.DeteccionDiscoEntrada;
        //        dataByte[5] = Estados.Reserva;
        //        dataByte[6] = Estados.AbrirPinza1Robot;
        //        dataByte[7] = Estados.AbrirPinza2Robot;
        //        datos[141] = GetByte(dataByte);
        //        dataByte = new BitArray(8);

        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_ParkingArriba.ID_Disco);
        //        datos[142] = datos_temp[0];
        //        datos[143] = datos_temp[1];
        //        dataByte[0] = Estados.infoDisco_ParkingArriba.Trabajado_Puesto1;
        //        dataByte[1] = Estados.infoDisco_ParkingArriba.Trabajado_Puesto2;
        //        datos[144] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        datos[145] = Estados.infoDisco_ParkingArriba.Resultado_Puesto1;
        //        datos[146] = Estados.infoDisco_ParkingArriba.Resultado_Puesto2;
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.infoDisco_ParkingArriba.Tipo);
        //        datos[148] = datos_temp[0];
        //        datos[149] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_ParkingArriba.Receta);
        //        datos[150] = datos_temp[0];
        //        datos[151] = datos_temp[1];

        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_ParkingAbajo.ID_Disco);
        //        datos[152] = datos_temp[0];
        //        datos[153] = datos_temp[1];
        //        dataByte[0] = Estados.infoDisco_ParkingAbajo.Trabajado_Puesto1;
        //        dataByte[1] = Estados.infoDisco_ParkingAbajo.Trabajado_Puesto2;
        //        datos[154] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        datos[155] = Estados.infoDisco_ParkingAbajo.Resultado_Puesto1;
        //        datos[156] = Estados.infoDisco_ParkingAbajo.Resultado_Puesto2;
        //        datos_temp = S7.Net.Types.Int.ToByteArray(Estados.infoDisco_ParkingAbajo.Tipo);
        //        datos[158] = datos_temp[0];
        //        datos[159] = datos_temp[1];
        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.infoDisco_ParkingAbajo.Receta);
        //        datos[160] = datos_temp[0];
        //        datos[161] = datos_temp[1];


        //        dataByte[0] = Estados.Reserva_3;
        //        dataByte[1] = Estados.Reserva_4;
        //        dataByte[2] = Estados.Reserva_5;
        //        dataByte[3] = Estados.Reserva_6;
        //        dataByte[4] = Estados.Reserva_7;
        //        dataByte[5] = Estados.Reserva_8;
        //        dataByte[6] = Estados.Reserva_9;
        //        dataByte[7] = Estados.Reserva_10;
        //        datos[162] = GetByte(dataByte);
        //        dataByte = new BitArray(8);
        //        dataByte[0] = Estados.cgds_Isla;
        //        dataByte[1] = Estados.defGen_Isla;
        //        dataByte[2] = Estados.ParoControlado;
        //        dataByte[3] = Estados.PeticionParoControladoActiva;
        //        dataByte[4] = Estados.VaciarIsla;
        //        dataByte[5] = Estados.ResetDesdePLC;
        //        dataByte[6] = Estados.CogerDiscoEntrada;
        //        dataByte[7] = Estados.Reserva8;
        //        datos[163] = GetByte(dataByte);
        //        dataByte = new BitArray(8);

        //        datos_temp = S7.Net.Types.Int.ToByteArray((short)Estados.TiempoAlarmaDatosDiscos);
        //        datos[164] = datos_temp[0];
        //        datos[165] = datos_temp[1];


        //            FormMenuPrincipal.PLC_Poros.WriteBytes(DataType.DataBlock, 99, 0, datos);
        //        semafHMI.Release();
        //    }
        //    }
        //    catch (PlcException ex)
        //    {
        //        if (ex.Message != "Plc is not connected")
        //            aux.AnadirAlarma("Excpecion capturada escribiendo en la DB HMI del PLC: " + ex.Message);
        //    }
        //    catch (Exception ex)
        //    {
        //        aux.AnadirAlarma("Excpecion capturada escribiendo en la DB HMI del PLC: " + ex.Message);
        //    }
        }

        
        byte GetByte(BitArray input)
        {
            int len = input.Length;
            if (len > 8)
                len = 8;
            int output = 0;
            for (int i = 0; i < len; i++)
                if (input.Get(i))
                    //output += (1 << (len - 1 - i));
                    output += (1 << i);
            return (byte)output;
        }
    }
}
/*public class Conexion
    {
        public string LeerIP()
        {
            string IPLeida = "";
            string comando = "SELECT * FROM AsignacionIP WHERE Dispositivo='PLC'";
            try
            {
                string con = ConfigurationManager.ConnectionStrings["connection"].ConnectionString;
                using (SqlConnection connection = new SqlConnection(con))
                {
                    connection.Open();
                    SqlCommand command = new SqlCommand(comando, connection);
                    SqlDataReader reader = command.ExecuteReader();
                    while (reader.Read())
                    {

                        IPLeida = reader["IP"].ToString().Trim(' ');

                    }
                    connection.Close();
                }
            }
            catch (Exception ex)
            {
                Console.WriteLine(ex.ToString());
            }
            return IPLeida;


        }
        public int UpdateIP(string nuevaIPPLC)
        {
            string con = ConfigurationManager.ConnectionStrings["connection"].ConnectionString;
            string comando = "UPDATE AsignacionIP SET IP=@valor WHERE Dispositivo=@disp ";
            using (SqlConnection connection = new SqlConnection(con))
            {
                using (SqlCommand command = new SqlCommand(comando, connection))
                {
                    try
                    {
                        connection.Open();
                        command.Parameters.AddWithValue("@disp", "PLC");
                        command.Parameters.AddWithValue("@valor", nuevaIPPLC);
                        command.ExecuteNonQuery();
                        command.Parameters.Clear();
                        connection.Close();
                        return 0;
                    }
                    catch
                    {
                        return -1;
                    }
                }
            }


        }

        DatosPLCAV memPlcAv1 = new DatosPLCAV();
        DatosPLCAR memPlcAr1 = new DatosPLCAR();
        BaseDeDatos bd = new BaseDeDatos();

        internal bool RegistrarAV(DatosPLCAV reg)
        {
            string modeloAv, nomOp, numOp;
            System.Data.DataRow[] busqModAv = bd.SelectDataTable("select NombreModelo from ModeloAV where Codigo = " + reg.modeloAv.ToString()).Select();
            if (busqModAv.Count() > 0)
            {
                modeloAv = busqModAv[0].ItemArray[0].ToString();
            }
            else
            {
                modeloAv = reg.modeloAv.ToString();
            }
            System.Data.DataRow[] busqOpAv = bd.SelectDataTable("select  NumeroOperario, Nombre from ListaOperarios where Alta = 1").Select();
            if (busqOpAv.Count() > 0)
            {
                numOp = busqOpAv[0].ItemArray[0].ToString();
                nomOp = busqOpAv[0].ItemArray[1].ToString();
            }
            else
            {
                numOp = "Sin Alta";
                nomOp = "Sin Alta";
            }
            string fecha = DateTime.Now.ToString("yyyy-MM-dd HH:mm:ss");
            System.Data.DataRow[] a = bd.SelectDataTable("select * from ParagolpesAV where AVPJI = " + reg.pjiAv.ToString()).Select();
            int intentos = a.Count() + 1;

            string agregar = "insert into ParagolpesAV values ('" + fecha + "'," + reg.resTestAv.ToString() +
                ",'" + modeloAv + "'," + reg.radar1Av.ToString() + "," + reg.dradar1Av.ToString() + "," + reg.radar2Av.ToString() + ","
                + reg.dradar2Av.ToString() + "," + reg.radar3Av.ToString() + "," + reg.dradar3Av.ToString() + "," + reg.radar4Av.ToString() + ","
                + reg.dradar4Av.ToString() + "," + reg.radar5Av.ToString() + "," + reg.dradar5Av.ToString() + "," + reg.radar6Av.ToString() + ","
                + reg.dradar6Av.ToString() + "," + reg.antiIzqAv.ToString() + "," + reg.antiDchAv.ToString() + "," + reg.interIzqAv.ToString() + ","
                + reg.interDchAv.ToString() + "," + reg.flagIzqAv.ToString() + "," + reg.flagDchAv.ToString() + "," + reg.tempAv.ToString() + ","
                + reg.velAv.ToString() + ",'" + reg.pjiAv.ToString() + "',0,0," + intentos.ToString() + ",'" + nomOp + "','" + numOp + "','','','" + "')";


            if (!bd.executecommand(agregar))
            {
                MessageBox.Show("Error al agregar a la base de datos en la tabla ParagolpesAV");
            }
            return true;
        }
        internal bool RegistrarAR(DatosPLCAR reg)
        {
            string modeloAr, nomOp, numOp;
            System.Data.DataRow[] busqModAr = bd.SelectDataTable("select NombreModelo from ModeloAR where Codigo = " + reg.modeloAr.ToString()).Select();
            if (busqModAr.Count() > 0)
            {
                modeloAr = busqModAr[0].ItemArray[0].ToString();
            }
            else
            {
                modeloAr = reg.modeloAr.ToString();
            }
            System.Data.DataRow[] busqOpAr = bd.SelectDataTable("select  NumeroOperario, Nombre from ListaOperarios where Alta = 2").Select();
            if (busqOpAr.Count() > 0)
            {
                numOp = busqOpAr[0].ItemArray[0].ToString();
                nomOp = busqOpAr[0].ItemArray[1].ToString();
            }
            else
            {
                numOp = "Sin Alta";
                nomOp = "Sin Alta";
            }
            string fecha = DateTime.Now.ToString("yyyy-MM-dd HH:mm:ss");
            System.Data.DataRow[] a = bd.SelectDataTable("select * from ParagolpesAR where ARPJI = " + reg.pjiAr.ToString()).Select();
            int intentos = a.Count() + 1;

            string agregar = "insert into ParagolpesAR values ('" + fecha + "'," + reg.resTestAr.ToString() +
                ",'" + modeloAr + "'," + reg.radar1Ar.ToString() + "," + reg.dradar1Ar.ToString() + "," + reg.radar2Ar.ToString() + ","
                + reg.dradar2Ar.ToString() + "," + reg.radar3Ar.ToString() + "," + reg.dradar3Ar.ToString() + "," + reg.radar4Ar.ToString() + ","
                + reg.dradar4Ar.ToString() + "," + reg.radar5Ar.ToString() + "," + reg.dradar5Ar.ToString() + "," + reg.radar6Ar.ToString() + ","
                + reg.dradar6Ar.ToString() + "," + reg.antiIzqAr.ToString() + "," + reg.antiDchAr.ToString() + "," + reg.marAtIzqr.ToString() + ","
                + reg.marAtDchAr.ToString() + "," + reg.placMatIzqAr.ToString() + "," + reg.placMatDchAr.ToString() + "," + reg.tempAr.ToString() + ","
                + reg.velAr.ToString() + ",'" + reg.pjiAr.ToString() + "',0,0," + reg.antenaHfeAr.ToString() + "," + intentos.ToString() + ",'" + nomOp + "','" + numOp + "','','','" + "')";


            if (!bd.executecommand(agregar))
            {
                MessageBox.Show("Error al agregar a la base de datos en la tabla ParagolpesAR");
            }
            return true;
        }

        internal System.Data.DataRow[] BuscarPjiAv(string busquedaPJI)
        {
            System.Data.DataRow[] a = bd.SelectDataTable("select * from DatosParagAV where PJI = " + busquedaPJI).Select();
            return a;
        }
        internal System.Data.DataTable TablaPjiAv(string busquedaPJI)
        {
            System.Data.DataTable a = bd.SelectDataTable("select * from DatosParagAV where PJI = " + busquedaPJI);
            return a;
        }
        internal System.Data.DataRow[] BuscarPjiAr(string busquedaPJI)
        {
            System.Data.DataRow[] a = bd.SelectDataTable("select * from DatosParagAR where PJI = " + busquedaPJI).Select();
            return a;
        }
        internal System.Data.DataTable TablaPjiAr(string busquedaPJI)
        {
            System.Data.DataTable a = bd.SelectDataTable("select * from DatosParagAR where PJI = " + busquedaPJI);
            return a;
        }
        internal System.Data.DataTable mostrarAV(string fechaIni, string fechaFin)
        {
            System.Data.DataTable a = bd.SelectDataTable("select* from DatosParagAV where FechaHora between '" + fechaIni + " 00:00' and '" + fechaFin + " 23:59:59.999'");
            return a;
        }
        internal System.Data.DataTable mostrarAR(string fechaIni, string fechaFin)
        {
            System.Data.DataTable a = bd.SelectDataTable("select* from DatosParagAR where FechaHora between '" + fechaIni + " 00:00' and '" + fechaFin + " 23:59:59.999'");
            return a;
        }
        internal System.Data.DataTable mostrarModAV()
        {
            System.Data.DataTable a = bd.SelectDataTable("select * from ModelosAV");
            return a;
        }
        internal System.Data.DataTable mostrarModAR()
        {
            System.Data.DataTable a = bd.SelectDataTable("select * from ModelosAR");
            return a;
        }
        internal void borrarAV(string fechaIni, string fechaFin)
        {
            bd.executecommand("delete from DatosParagAV where FechaHora between '" + fechaIni + " 00:00' and '" + fechaFin + " 23:59:59.999'");
        }
        internal void borrarAR(string fechaIni, string fechaFin)
        {
            bd.executecommand("delete from DatosParagAR where FechaHora between '" + fechaIni + " 00:00' and '" + fechaFin + " 23:59:59.999'");
        }
    }*/