using AT.cx.NET;
using EXEN;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Diagnostics;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;
using static EXEN.EXEN_Procesamiento;

namespace Inspeccion_de_poros
{
    public partial class Configuracion : Form
    {
        ConPLC con = new ConPLC();
        public Configuracion()
        {
            InitializeComponent();
            object valor;

            con.lDatosHMI();
            cbReceta.SelectedIndex = cbReceta.FindStringExact(Convert.ToString(Estados.Receta));
            tbTiempoSaturacionRechazo.Text = (Estados.TiempoRechazoSaturado / 1000f).ToString();
            tbTiempoAlarmaDatosDiscos.Text = (Estados.TiempoAlarmaDatosDiscos / 1000f).ToString();

            // Datos Candidatos Polares
            {
                valor = f.db.LeerDato("CandidatosPol", "FiltHampel_NDevTip", "Receta", (int)Estados.Receta);
                tbPol_FiltHampel_NDevTip.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosPol", "FiltBilat", "Receta", (int)Estados.Receta);
                tbPol_FiltBilat.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosPol", "UmbralBin", "Receta", (int)Estados.Receta);
                tbPol_UmbralBin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosPol", "FiltDim_MinArea", "Receta", (int)Estados.Receta);
                tbPol_FiltDim_MinArea.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosPol", "FiltDim_MinProf", "Receta", (int)Estados.Receta);
                tbPol_FiltDim_MinProf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosPol", "FiltExceso_PorcentAreaMin", "Receta", (int)Estados.Receta);
                tbPol_FiltExceso_PorcentAreaMin.Text = valor != null && valor != DBNull.Value ? (Convert.ToSingle(valor) * 100).ToString() : "";
                valor = f.db.LeerDato("CandidatosPol", "FiltExceso_Min", "Receta", (int)Estados.Receta);
                tbPol_FiltExceso_Min.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosPol", "FiltExceso_RelVol", "Receta", (int)Estados.Receta);
                tbPol_FiltExceso_RelVol.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
            }

            // Datos Candidatos Cartesianas
            {
                valor = f.db.LeerDato("CandidatosCart", "FiltHampel_NDevTip", "Receta", (int)Estados.Receta);
                tbCart_FiltHampel_NDevTip.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosCart", "FiltBilat", "Receta", (int)Estados.Receta);
                tbCart_FiltBilat.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosCart", "UmbralBin", "Receta", (int)Estados.Receta);
                tbCart_UmbralBin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosCart", "FiltDim_MinArea", "Receta", (int)Estados.Receta);
                tbCart_FiltDim_MinArea.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosCart", "FiltDim_MinProf", "Receta", (int)Estados.Receta);
                tbCart_FiltDim_MinProf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosCart", "FiltExceso_PorcentAreaMin", "Receta", (int)Estados.Receta);
                tbCart_FiltExceso_PorcentAreaMin.Text = valor != null && valor != DBNull.Value ? (Convert.ToSingle(valor) * 100).ToString() : "";
                valor = f.db.LeerDato("CandidatosCart", "FiltExceso_Min", "Receta", (int)Estados.Receta);
                tbCart_FiltExceso_Min.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosCart", "FiltExceso_RelVol", "Receta", (int)Estados.Receta);
                tbCart_FiltExceso_RelVol.Text = valor != null && valor != DBNull.Value ? Convert.ToInt32(valor).ToString() : "";
                valor = f.db.LeerDato("CandidatosCart", "FiltEquil_RelLargo", "Receta", (int)Estados.Receta);
                tbCart_FiltEquil_RelLargo.Text = valor != null && valor != DBNull.Value ? (Convert.ToSingle(valor) * 100).ToString() : "";
                valor = f.db.LeerDato("CandidatosCart", "FiltEquil_ExcesoMin", "Receta", (int)Estados.Receta);
                tbCart_FiltEquil_ExcesoMin.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }


        }


        // Variables del formulario
        FormMenuPrincipal f = (FormMenuPrincipal)Application.OpenForms["FormMenuPrincipal"];


        // Funciones generales del formulario
        private void QuitarOrdenPatronaje()
        {
            new Thread(() =>
            {
                while (Estados.OrdenPatronaje && Application.OpenForms.Count > 0)
                {
                    switch (Estados.Receta)
                    {
                        default:
                            break;
                        case 320:
                            if (Estados.DeteccionDiscoParkingArriba &&
                            Estados.infoDisco_ParkingArriba.ID_Disco != 0 &&
                            Estados.infoDisco_ParkingArriba.Trabajado_Puesto1 &&
                            Estados.infoDisco_ParkingArriba.Trabajado_Puesto2)
                            {
                                con.lDatosHMI();
                                Estados.OrdenPatronaje = false;
                                con.eDatosHMI();
                            }
                            break;
                        case 350:
                            if (Estados.DeteccionDiscoParkingAbajo &&
                            Estados.infoDisco_ParkingAbajo.ID_Disco != 0 &&
                            Estados.infoDisco_ParkingAbajo.Trabajado_Puesto1 &&
                            Estados.infoDisco_ParkingAbajo.Trabajado_Puesto2)
                            {
                                con.lDatosHMI();
                                Estados.OrdenPatronaje = false;
                                con.eDatosHMI();
                            }
                            break;
                    }
                }
            }).Start();
        }

        private void ActualizarDatos_Tick(object sender, EventArgs e)
        {
            ActualizarDatos.Stop();
            SuspendLayout();

            //
            // Comprobar receta cargada en PLC
            //
            if (cbReceta.SelectedItem != null && Estados.Receta != (ushort)Convert.ToInt16(cbReceta.SelectedItem))
            {
                con.lDatosHMI();
                Estados.Receta = (ushort)Convert.ToInt16(cbReceta.SelectedItem);
                con.eDatosHMI();
            }

            //
            // cbReceta
            cbReceta.Enabled = !Estados.Confirmacion_PS;


            ResumeLayout();
            PerformLayout();
            ActualizarDatos.Start();
        }

        private void bOrdenPatronaje_Click(object sender, EventArgs e)
        {
            con.lDatosHMI();
            Estados.OrdenPatronaje = !Estados.OrdenPatronaje;
            con.eDatosHMI();

            QuitarOrdenPatronaje();
        }

        private void tbTiempoSaturacionRechazo_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 3.5f, 15, out float val))
            {
                con.lDatosHMI();
                Estados.TiempoRechazoSaturado = (ushort)(val * 1000);
                con.eDatosHMI();
            }
        }

        private void tbTiempoAlarmaDatosDiscos_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0f, 25, out float val))
            {
                con.lDatosHMI();
                Estados.TiempoAlarmaDatosDiscos = (ushort)(val * 1000);
                con.eDatosHMI();
            }
        }

        private void cbReceta_SelectedIndexChanged(object sender, EventArgs e)
        {
            if (cbReceta.SelectedItem != null && Application.OpenForms["Configuracion"] != null)
            {
                con.lDatosHMI();
                Estados.Receta = Convert.ToUInt16(cbReceta.SelectedItem);
                aux.EstadoReferenciaCambiada = 1;
                con.eDatosHMI();

                new Task(() => ActualizarParametrosDesdeBBDD()).Start();

                new Thread(() =>
                {
                    Thread[] ActualizarConfigPerf = new Thread[5];
                    for (int i = 0; i < ActualizarConfigPerf.Length; i++)
                    {
                        int indiceLocal = i;
                        ActualizarConfigPerf[i] = new Thread(() =>
                        {
                            try
                            {
                                EXEN_Configuracion.ActualizarConfiguracionPerfilometros(indiceLocal + 1);
                            }
                            catch (Exception ex)
                            {
                                aux.AnadirAlarma("Excepción capturada actualizando configuracion de perfilómetro " + (indiceLocal + 1) + ": " + ex.Message);
                            };
                        });
                    }
                    string mnsj = "Se inicia la reconfiguración de los perfilómetros para nueva receta";
                    aux.AnadirAlarma(mnsj);

                    for (int i = 0; i < ActualizarConfigPerf.Length; i++) ActualizarConfigPerf[i].Start();
                    for (int i = 0; i < ActualizarConfigPerf.Length; i++) ActualizarConfigPerf[i].Join();

                    aux.AnadirAlarma("Reconfiguración terminada. Pulsar Reset para eliminar mensajes");

                }).Start();
                
            }
        }


        // Funciones parámetros candidatos
        private void tb_FiltHampel_NDevTip_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0.1f, 3, out float val))
            {
                char Zona = (sender as TextBox).Name.ToCharArray()[2];

                switch (Zona)
                {
                    default:
                        break;
                    case 'P':
                        f.db.EscribirDato("CandidatosPol", "FiltHampel_NDevTip", "Receta", (int)Estados.Receta, val);
                        AnalisCandPol_Hampel_nDevTip = val;
                        break;
                    case 'C':
                        f.db.EscribirDato("CandidatosCart", "FiltHampel_NDevTip", "Receta", (int)Estados.Receta, val);
                        AnalisCandCart_Hampel_nDevTip = val;
                        break;
                }
            }
        }

        private void tb_FiltBilat_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 200, out int val))
            {
                char Zona = (sender as TextBox).Name.ToCharArray()[2];

                switch (Zona)
                {
                    default:
                        break;
                    case 'P':
                        f.db.EscribirDato("CandidatosPol", "FiltBilat", "Receta", (int)Estados.Receta, val);
                        AnalisCandPol_Bilat_sigma = val;
                        break;
                    case 'C':
                        f.db.EscribirDato("CandidatosCart", "FiltBilat", "Receta", (int)Estados.Receta, val);
                        AnalisCandCart_Bilat_sigma = val;
                        break;
                }
            }
        }

        private void tb_UmbralBin_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0.05f, 1, out float val))
            {
                char Zona = (sender as TextBox).Name.ToCharArray()[2];

                switch (Zona)
                {
                    default:
                        break;
                    case 'P':
                        f.db.EscribirDato("CandidatosPol", "UmbralBin", "Receta", (int)Estados.Receta, val);
                        AnalisCandPol_umbralBin = val;
                        break;
                    case 'C':
                        f.db.EscribirDato("CandidatosCart", "UmbralBin", "Receta", (int)Estados.Receta, val);
                        AnalisCandCart_umbralBin = val;
                        break;
                }
            }
        }

        private void tb_FiltDim_MinArea_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 1, out float val))
            {
                char Zona = (sender as TextBox).Name.ToCharArray()[2];

                switch (Zona)
                {
                    default:
                        break;
                    case 'P':
                        f.db.EscribirDato("CandidatosPol", "FiltDim_MinArea", "Receta", (int)Estados.Receta, val);
                        rechazoCandidPol_minArea = val;
                        break;
                    case 'C':
                        f.db.EscribirDato("CandidatosCart", "FiltDim_MinArea", "Receta", (int)Estados.Receta, val);
                        rechazoCandidCart_minArea = val;
                        break;
                }
            }
        }

        private void tb_FiltDim_MinProf_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 1, out float val))
            {
                char Zona = (sender as TextBox).Name.ToCharArray()[2];

                switch (Zona)
                {
                    default:
                        break;
                    case 'P':
                        f.db.EscribirDato("CandidatosPol", "FiltDim_MinProf", "Receta", (int)Estados.Receta, val);
                        rechazoCandidPol_minProf = val;
                        break;
                    case 'C':
                        f.db.EscribirDato("CandidatosCart", "FiltDim_MinProf", "Receta", (int)Estados.Receta, val);
                        rechazoCandidCart_minProf = val;
                        break;
                }
            }
        }

        private void tb_FiltExceso_PorcentAreaMin_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label7, 0, 100, out int val))
            {
                char Zona = (sender as TextBox).Name.ToCharArray()[2];

                switch (Zona)
                {
                    default:
                        break;
                    case 'P':
                        f.db.EscribirDato("CandidatosPol", "FiltExceso_PorcentAreaMin", "Receta", (int)Estados.Receta, val / 100f);
                        rechazoCandidPol_relAreaRebaba = val / 100f;
                        break;
                    case 'C':
                        f.db.EscribirDato("CandidatosCart", "FiltExceso_PorcentAreaMin", "Receta", (int)Estados.Receta, val / 100f);
                        rechazoCandidCart_relAreaRebaba = val / 100f;
                        break;
                }
            }
        }

        private void tb_FiltExceso_Min_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 5, out float val))
            {
                char Zona = (sender as TextBox).Name.ToCharArray()[2];

                switch (Zona)
                {
                    default:
                        break;
                    case 'P':
                        f.db.EscribirDato("CandidatosPol", "FiltExceso_Min", "Receta", (int)Estados.Receta, val);
                        rechazoCandidPol_alturaRebaba = val;
                        break;
                    case 'C':
                        f.db.EscribirDato("CandidatosCart", "FiltExceso_Min", "Receta", (int)Estados.Receta, val);
                        rechazoCandidCart_alturaRebaba = val;
                        break;
                }
            }
        }

        private void tb_FiltExceso_RelVol_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 50, out float val))
            {
                char Zona = (sender as TextBox).Name.ToCharArray()[2];

                switch (Zona)
                {
                    default:
                        break;
                    case 'P':
                        f.db.EscribirDato("CandidatosPol", "FiltExceso_RelVol", "Receta", (int)Estados.Receta, val);
                        rechazoCandidPol_MaxRelVol = val;
                        break;
                    case 'C':
                        f.db.EscribirDato("CandidatosCart", "FiltExceso_RelVol", "Receta", (int)Estados.Receta, val);
                        rechazoCandidCart_MaxRelVol = val;
                        break;
                }
            }
        }

        private void tb_FiltEquil_RelLargo_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 100, out float val))
            {
                char Zona = (sender as TextBox).Name.ToCharArray()[2];

                f.db.EscribirDato("CandidatosCart", "FiltEquil_RelLargo", "Receta", (int)Estados.Receta, val / 100);
                rechazoCandidCart_proporcionLargoEquil = val / 100;
            }
        }

        private void tb_FiltEquil_ExcesoMin_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label7, 0, 5, out float val))
            {
                char Zona = (sender as TextBox).Name.ToCharArray()[2];

                f.db.EscribirDato("CandidatosCart", "FiltEquil_ExcesoMin", "Receta", (int)Estados.Receta, val);
                rechazoCandidCart_alturaMinEquil = val;
            }
        }

        private void bPagina2_Click(object sender, EventArgs e)
        {
            FormMenuPrincipal f = (FormMenuPrincipal)Application.OpenForms["FormMenuPrincipal"];

            if (f.formabierto != "Configuracion2")
            {
                f.cerrarForm();
                f.AbrirFormulario<Configuracion2>();
            }
        }

        private void bPagina2_MouseEnter(object sender, System.EventArgs e)
        {
            (sender as Button).BackgroundImage = new Bitmap(aux.pathRecursosHMI + "\\FLECHA DCH 4.png");
        }

        private void bPagina2_MouseLeave(object sender, System.EventArgs e)
        {
            (sender as Button).BackgroundImage = new Bitmap(aux.pathRecursosHMI + "\\FLECHA DCH 3.png");
        }

        private void bExportar_Click(object sender, EventArgs e) { f.db.ExportarBBDD(); }

        private void bImportar_Click(object sender, EventArgs e) { f.db.ImportarBBDD(); }

        private void bAbrirCarpeta_Click(object sender, EventArgs e)
        {
            try
            {
                ProcessStartInfo startInfo = new ProcessStartInfo
                {
                    Arguments = aux.pathParametrizaciones,
                    FileName = "explorer.exe"
                };

                Process.Start(startInfo);
            }
            catch (Exception ex)
            {
                aux.AnadirAlarma("Error al abrir la ruta (" + aux.pathParametrizaciones + "): " + ex.Message);
            }
        }
    }
}
