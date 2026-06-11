using System;
using System.Drawing;
using System.Linq;
using System.Windows.Forms;
using static EXEN.EXEN_Procesamiento;

namespace Inspeccion_de_poros
{
    public partial class Configuracion2 : Form
    {
        public Configuracion2()
        {
            InitializeComponent();
            object valor;

            // Tolerancias aceptación de patrón
            {
                valor = Convert.ToInt32(f.db.LeerDato("ToleranciasPatron", "refNumTal", "Receta", (int)Estados.Receta));
                tbNumTal.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "posXref_TalSup", "Receta", (int)Estados.Receta));
                tbRefExcentTalSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDistTalSupGrande", "Receta", (int)Estados.Receta));
                tbRefDistTalSup_Grande.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDistTalSupPeque", "Receta", (int)Estados.Receta));
                tbRefDistTalSup_Peque.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefCirculTalSup", "Receta", (int)Estados.Receta));
                tbRefCirculTalSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDiamTalSup", "Receta", (int)Estados.Receta));
                tbRefDiamTalSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "posXref_TalInf", "Receta", (int)Estados.Receta));
                tbRefExcentTalInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDistTalInfGrande", "Receta", (int)Estados.Receta));
                tbRefDistTalInf_Grande.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDistTalInfPeque", "Receta", (int)Estados.Receta));
                tbRefDistTalInf_Peque.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefCirculTalInf", "Receta", (int)Estados.Receta));
                tbRefCirculTalInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDiamTalInf_Grande", "Receta", (int)Estados.Receta));
                tbRefDiamTalInf_Grande.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDiamTalInf_Peque", "Receta", (int)Estados.Receta));
                tbRefDiamTalInf_Peque.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDiamTalInf_Peque", "Receta", (int)Estados.Receta));
                tbTolerDiamTalInf_Peque.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";


                valor = Convert.ToInt32(f.db.LeerDato("ToleranciasPatron", "TolerExcentTalSup", "Receta", (int)Estados.Receta));
                tbTolerExcentTalSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDistTalSup", "Receta", (int)Estados.Receta));
                tbTolerDistTalSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerCirculTalSup", "Receta", (int)Estados.Receta));
                tbTolerCirculTalSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDiamTalSup", "Receta", (int)Estados.Receta));
                tbTolerDiamTalSup.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";

                valor = Convert.ToInt32(f.db.LeerDato("ToleranciasPatron", "TolerExcentTalInf", "Receta", (int)Estados.Receta));
                tbTolerExcentTalInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDistTalInf", "Receta", (int)Estados.Receta));
                tbTolerDistTalInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerCirculTalInf", "Receta", (int)Estados.Receta));
                tbTolerCirculTalInf.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDiamTalInf_Grande", "Receta", (int)Estados.Receta));
                tbTolerDiamTalInf_Grande.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";

                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDiamExt", "Receta", (int)Estados.Receta));
                tbRefDiamExt.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDiamExt", "Receta", (int)Estados.Receta));
                tbTolerDiamExt.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "ExcentDiamExt", "Receta", (int)Estados.Receta));
                tbExcentDiamExt.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";

                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "RefDiamInt", "Receta", (int)Estados.Receta));
                tbRefDiamInt.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "TolerDiamInt", "Receta", (int)Estados.Receta));
                tbTolerDiamInt.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = Convert.ToSingle(f.db.LeerDato("ToleranciasPatron", "ExcentDiamInt", "Receta", (int)Estados.Receta));
                tbExcentDiamInt.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }

            // Variables dimensionales
            {
                valor = f.db.LeerDato("PosicionesPerfilometros", "P1_ang", "Receta", (int)Estados.Receta);
                tbP1_ang.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("PosicionesPerfilometros", "P1_dX", "Receta", (int)Estados.Receta);
                tbP1_dX.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("PosicionesPerfilometros", "P1_dist", "Receta", (int)Estados.Receta);
                tbP1_perfDist.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("PosicionesPerfilometros", "P2_ang", "Receta", (int)Estados.Receta);
                tbP2_ang.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("PosicionesPerfilometros", "P2_dX", "Receta", (int)Estados.Receta);
                tbP2_dX.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
                valor = f.db.LeerDato("PosicionesPerfilometros", "P2_dist", "Receta", (int)Estados.Receta);
                tbP2_perfDist.Text = valor != null && valor != DBNull.Value ? Convert.ToSingle(valor).ToString() : "";
            }

            // Ensayos a realizar
            {
                for (int i = 0; i < aux.Ensayos.Length; i ++)
                {
                    Control ControlBoton = Controls["tcConfig2"].Controls["tpEnsayos"].Controls["pEnsayosBack"].Controls["panel4"].Controls["bOp" + (i + 1)];
                    (ControlBoton as Button).BackColor = aux.Ensayos[i] ? Color.GreenYellow : Color.Tomato;
                }
            }
        }


        // Variables del formulario
        FormMenuPrincipal f = (FormMenuPrincipal)Application.OpenForms["FormMenuPrincipal"];


        private void ActualizarDatos_Tick(object sender, EventArgs e)
        {
            ActualizarDatos.Stop();
            
            ActualizarDatos.Start();
        }

        private void bPagina1_Click(object sender, System.EventArgs e)
        {
            FormMenuPrincipal f = (FormMenuPrincipal)Application.OpenForms["FormMenuPrincipal"];

            if (f.formabierto != "Configuracion")
            {
                f.cerrarForm();
                f.AbrirFormulario(new Configuracion());
            }

            f.bConfigGral.BackColor = Color.FromArgb(12, 61, 92);
        }

        private void bPagina1_MouseEnter(object sender, System.EventArgs e)
        {
            (sender as Button).BackgroundImage = new Bitmap(aux.pathRecursosHMI + "\\FLECHA IZQ 4.png");
        }

        private void bPagina1_MouseLeave(object sender, System.EventArgs e)
        {
            (sender as Button).BackgroundImage = new Bitmap(aux.pathRecursosHMI + "\\FLECHA IZQ 3.png");
        }

        private void tbP_dX_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, -150, 150, out float val))
            {
                int NumPerfilometro = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[3]) - '0';

                f.db.EscribirDato("PosicionesPerfilometros", "P" + NumPerfilometro + "_dX", "Receta", (int)Estados.Receta, val);

                switch (NumPerfilometro)
                {
                    default:
                        break;
                    case 1:
                        dstXPerf_centDisc_P1 = val;
                        break;
                    case 2:
                        dstXPerf_centDisc_P2 = val;
                        break;
                }
            }
        }

        private void tbP_ang_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, -90, 90, out float val))
            {
                int NumPerfilometro = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[3]) - '0';

                f.db.EscribirDato("PosicionesPerfilometros", "P" + NumPerfilometro + "_ang", "Receta", (int)Estados.Receta, val);

                switch (NumPerfilometro)
                {
                    default:
                        break;
                    case 1:
                        angPerf_P1 = val;
                        break;
                    case 2:
                        angPerf_P2 = val;
                        break;
                }
            }
        }
        private void tbP_perfDist_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, -90, 90, out float val))
            {
                int NumPerfilometro = Convert.ToInt32((sender as TextBox).Name.ToCharArray()[3]) - '0';

                f.db.EscribirDato("PosicionesPerfilometros", "P" + NumPerfilometro + "_dist", "Receta", (int)Estados.Receta, val);

                switch (NumPerfilometro)
                {
                    default:
                        break;
                    case 1:
                        dstPerf_ejePerf_P1 = val;
                        break;
                    case 2:
                        dstPerf_ejePerf_P2 = val;
                        break;
                }
            }
        }

        private void tbTolerDiamExt_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.1f, 20, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "TolerDiamExt", "Receta", (int)Estados.Receta, val);
                patron_TolerDiamExt = val;
            }
        }

        private void tbTolerDiamInt_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.1f, 20, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "TolerDiamInt", "Receta", (int)Estados.Receta, val);
                patron_TolerDiamInt = val;
            }
        }

        private void tbExcentDiamExt_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.1f, 20, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "ExcentDiamExt", "Receta", (int)Estados.Receta, val);
                patron_ExcentDiamExt = val;
            }
        }

        private void tbExcentDiamInt_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.1f, 20, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "ExcentDiamInt", "Receta", (int)Estados.Receta, val);
                patron_ExcentDiamInt = val;
            }
        }

        private void tbTolerExcentTalSup_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label58, 1, 20, out int val))
            {
                f.db.EscribirDato("ToleranciasPatron", "TolerExcentTalSup", "Receta", (int)Estados.Receta, val);
                patron_ExcentMaxTalSup = val;
            }
        }

        private void tbTolerExcentTalInf_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label58, 1, 20, out int val))
            {
                f.db.EscribirDato("ToleranciasPatron", "TolerExcentTalInf", "Receta", (int)Estados.Receta, val);
                patron_ExcentMaxTalInf = val;
            }
        }

        private void tbTolerDistTalSup_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 1, 500, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "TolerDistTalSup", "Receta", (int)Estados.Receta, val);
                patron_TolerDistTalSup = val;
            }
        }

        private void tbTolerDistTalInf_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 1, 500, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "TolerDistTalInf", "Receta", (int)Estados.Receta, val);
                patron_TolerDistTalInf = val;
            }
        }

        private void tbTolerCirculTalSup_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.01f, 0.5f, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "TolerCirculTalSup", "Receta", (int)Estados.Receta, val);
                patron_TolerCirculTalSup = val;
            }
        }

        private void tbTolerCirculTalInf_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.01f, 0.5f, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "TolerCirculTalInf", "Receta", (int)Estados.Receta, val);
                patron_TolerCirculTalInf = val;
            }
        }

        private void tbTolerDiamTalSup_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.1f, 40f, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "TolerDiamTalSup", "Receta", (int)Estados.Receta, val);
                patron_TolerDiamTalSup = val;
            }
        }

        private void tbTolerDiamTalInf_Grande_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.1f, 40f, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "TolerDiamTalInf_Grande", "Receta", (int)Estados.Receta, val);
                patron_TolerDiamTalInf_Grande = val;
            }
        }

        private void tbRefExcentTalSup_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label58, 1, 2048, out int val))
            {
                f.db.EscribirDato("ToleranciasPatron", "posXref_TalSup", "Receta", (int)Estados.Receta, val);
                patron_posXref_TalSup = val;
            }
        }

        private void tbNumTal_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label58, 1, 10, out int val))
            {
                f.db.EscribirDato("ToleranciasPatron", "refNumTal", "Receta", (int)Estados.Receta, val);
                patron_refNumTal = val;
            }
        }

        private void tbRefDistTalSup_Grande_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 1, 5000, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "RefDistTalSupGrande", "Receta", (int)Estados.Receta, val);
                patron_RefDistTalSupGrande = val;
            }
        }

        private void tbRefDistTalSup_Peque_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 1, 5000, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "RefDistTalSupPeque", "Receta", (int)Estados.Receta, val);
                patron_RefDistTalSupPeque = val;
            }
        }

        private void tbRefCirculTalSup_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.01f, 1f, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "RefCirculTalSup", "Receta", (int)Estados.Receta, val);
                patron_RefCirculTalSup = val;
            }
        }

        private void tbRefDiamTalSup_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.01f, 60f, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "RefDiamTalSup", "Receta", (int)Estados.Receta, val);
                patron_RefDiamTalSup = val;
            }
        }

        private void tbRefExcentTalInf_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseInt(sender, e, label58, 1, 2048, out int val))
            {
                f.db.EscribirDato("ToleranciasPatron", "posXref_TalInf", "Receta", (int)Estados.Receta, val);
                patron_posXref_TalInf = val;
            }
        }

        private void tbRefDistTalInf_Grande_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 1, 5000, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "RefDistTalInfGrande", "Receta", (int)Estados.Receta, val);
                patron_RefDistTalInfGrande = val;
            }
        }

        private void tbRefDistTalInf_Peque_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 1, 5000, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "RefDistTalInfPeque", "Receta", (int)Estados.Receta, val);
                patron_RefDistTalInfPeque = val;
            }
        }

        private void tbRefCirculTalInf_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.01f, 1f, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "RefCirculTalInf", "Receta", (int)Estados.Receta, val);
                patron_RefCirculTalInf = val;
            }
        }

        private void tbRefDiamTalInf_Grande_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.01f, 60f, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "RefDiamTalInf_Grande", "Receta", (int)Estados.Receta, val);
                patron_RefDiamTalInf_Grande = val;
            }
        }

        private void tbRefDiamTalInf_Peque_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.01f, 60f, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "RefDiamTalInf_Peque", "Receta", (int)Estados.Receta, val);
                patron_RefDiamTalInf_Peque = val;
            }
        }

        private void tbTolerDiamTalInf_Peque_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0.1f, 40f, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "TolerDiamTalInf_Peque", "Receta", (int)Estados.Receta, val);
                patron_TolerDiamTalInf_Peque = val;
            }
        }

        private void tcConfig2_DrawItem(object sender, DrawItemEventArgs e)
        {

           SuspendLayout();

            TabPage CurrentTab = (sender as TabControl).TabPages[e.Index];
            Rectangle ItemRect = (sender as TabControl).GetTabRect(e.Index);
            SolidBrush FillBrush = new SolidBrush(Color.FromArgb(4, 41, 68));
            SolidBrush TextBrush = new SolidBrush(Color.White);
            StringFormat sf = new StringFormat();
            sf.Alignment = StringAlignment.Center;
            sf.LineAlignment = StringAlignment.Center;

            //If we are currently painting the Selected TabItem we'll
            //change the brush colors and inflate the rectangle.
            if (Convert.ToBoolean(e.State & DrawItemState.Selected))
            {
                FillBrush.Color = Color.FromArgb(12, 61, 92);
                TextBrush.Color = Color.White;
                ItemRect.Inflate(2, 2);
            }

            //Set up rotation for left and right aligned tabs
            if ((sender as TabControl).Alignment == TabAlignment.Left || (sender as TabControl).Alignment == TabAlignment.Right)
            {
                float RotateAngle = 90;
                if ((sender as TabControl).Alignment == TabAlignment.Left)
                    RotateAngle = 270;
                PointF cp = new PointF(ItemRect.Left + (ItemRect.Width / 2), ItemRect.Top + (ItemRect.Height / 2));
                e.Graphics.TranslateTransform(cp.X, cp.Y);
                e.Graphics.RotateTransform(RotateAngle);
                ItemRect = new Rectangle(-(ItemRect.Height / 2), -(ItemRect.Width / 2), ItemRect.Height, ItemRect.Width);
            }

            //Next we'll paint the TabItem with our Fill Brush
            e.Graphics.FillRectangle(FillBrush, ItemRect);


            //Now draw the text.
            e.Graphics.DrawString(CurrentTab.Text, e.Font, TextBrush, (RectangleF)ItemRect, sf);

            //Reset any Graphics rotation
            e.Graphics.ResetTransform();

            //Finally, we should Dispose of our brushes.
            FillBrush.Dispose();
            TextBrush.Dispose();


            //GC.Collect();
            ResumeLayout();
            PerformLayout();
        }

        private void tbRefDiamExt_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 300, 400f, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "RefDiamExt", "Receta", (int)Estados.Receta, val);
                patron_RefDiamExt = val;
            }
        }

        private void tbRefDiamInt_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (aux.ParseFloat(sender, e, label58, 0, 100, out float val))
            {
                f.db.EscribirDato("ToleranciasPatron", "RefDiamInt", "Receta", (int)Estados.Receta, val);
                patron_RefDiamInt = val;
            }
        }

        private void bOp_Click(object sender, EventArgs e)
        {
            // Sacamos numero de operacion del nombre del boton
            int NumOp = Convert.ToInt32(String.Concat((sender as Button).Name.ToCharArray().Skip(3)));

            // Actualizamso el vector de ensayos a realziar
            aux.Ensayos[NumOp - 1] = !aux.Ensayos[NumOp - 1];

            if (aux.Ensayos[4] == false)
            {
                aux.Ensayos[3] = false;
                bOp4.BackColor  = Color.Tomato;
                bOp5.BackColor = Color.Tomato;
            }

            // Actualizamos visualziación del botón en función de esatdo nuevo
            (sender as Button).BackColor = aux.Ensayos[NumOp - 1] ? Color.GreenYellow : Color.Tomato;

            // Cargamos en la base de datos el nuevo estado
            f.db.EscribirDato("Ensayos", "bOp" + NumOp, "Receta", (int)Estados.Receta, aux.Ensayos[NumOp - 1]);
        }
    }
}
