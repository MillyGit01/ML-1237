using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Data.SqlClient;
using System.Drawing;
using System.Linq;
using System.Security.Cryptography;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace Inspeccion_de_poros
{
    public partial class GestionUsuarios : Form
    {
        public GestionUsuarios()
        {
            InitializeComponent();
            MaximumSize = Size;
            MinimumSize = Size;
            tbUsuario.Text = FormMenuPrincipal.usuario;
            if (tbUsuario.Text.Length > 0 && !FormMenuPrincipal.login)
                tbContrasena.Focus();
            else if (tbUsuario.Text.Length == 0 && !FormMenuPrincipal.login)
                tbUsuario.Focus();

            f = (FormMenuPrincipal)Application.OpenForms["FormMenuPrincipal"];
        }

        FormMenuPrincipal f;


        public static byte[] GenerarSalt()
        {
            byte[] salt = new byte[16];
            using (RNGCryptoServiceProvider rng = new RNGCryptoServiceProvider())
                rng.GetBytes(salt);
            return salt;
        }

        public static byte[] HashContrasena(string contrasena, byte[] salt)
        {
            using (var sha256 = SHA256.Create())
            {
                byte[] combinedBytes = new byte[salt.Length + contrasena.Length];
                Buffer.BlockCopy(salt, 0, combinedBytes, 0, salt.Length);
                Buffer.BlockCopy(Encoding.UTF8.GetBytes(contrasena), 0, combinedBytes, salt.Length, contrasena.Length);

                return sha256.ComputeHash(combinedBytes);
            }
        }


        private void bSalir_Click(object sender, EventArgs e)
        {
            Close();
        }

        private void pictureBox1_MouseDown(object sender, MouseEventArgs e)
        {
            tbContrasena.UseSystemPasswordChar = false;
        }

        private void pictureBox1_MouseUp(object sender, MouseEventArgs e)
        {
            tbContrasena.UseSystemPasswordChar = true;
        }

        private void bNuevoUsuario_Click(object sender, EventArgs e)
        {
            byte[] salt = GenerarSalt();
            byte[] hash = HashContrasena(tbContrasena.Text, salt);

            SqlCommand cmd = new SqlCommand("INSERT INTO Usuarios (Usuario, Hash, Salt) VALUES (@Usuario, @Hash, @Salt)", f.db.cox);
            cmd.Parameters.AddWithValue("@Usuario", tbUsuario.Text);
            cmd.Parameters.Add("@Hash", SqlDbType.VarBinary, 32).Value = hash;
            cmd.Parameters.Add("@Salt", SqlDbType.VarBinary, 16).Value = salt;

            try
            {
                cmd.ExecuteNonQuery();

                lInfo.Text = "Usuario " + tbUsuario.Text + " creado";
                lInfo.Visible = true;
            }
            catch (SqlException ex)
            {
                if (ex.ErrorCode == -2146232060)
                {
                    lInfo.Text = "Ya existe el usuario " + tbUsuario.Text;
                    lInfo.Visible = true;
                }
                else
                {
                    lInfo.Text = "Ocurrió un error: " + ex.Message;
                    lInfo.Visible = true;
                }
            }
        }

        private void bInicioSesion_Click(object sender, EventArgs e)
        {
            try
            {
                SqlCommand cmd = new SqlCommand("SELECT Hash, Salt FROM Usuarios WHERE Usuario = @u", f.db.cox);

                cmd.Parameters.AddWithValue("@u", tbUsuario.Text);

                SqlDataReader reader = cmd.ExecuteReader();

                if (reader.Read())
                {
                    byte[] hashSQL = (byte[])reader["Hash"];
                    byte[] salt = (byte[])reader["Salt"];

                    byte[] hashAPP = HashContrasena(tbContrasena.Text, salt);

                    FormMenuPrincipal.login = hashSQL.SequenceEqual(hashAPP);
                    if (FormMenuPrincipal.login)
                    {
                        FormMenuPrincipal.usuario = tbUsuario.Text;
                        lInfo.Text = "Sesión iniciada como " + tbUsuario.Text;
                        lInfo.Visible = true;
                    }
                    else
                    {
                        lInfo.Text = "Contraseña incorrecta";
                        lInfo.Visible = true;
                    }
                    return;
                }


                lInfo.Text = "Usuario no encontrado";
                lInfo.Visible = true;
                FormMenuPrincipal.login = false;
            }
            catch (SqlException ex)
            {
                lInfo.Text = "Ocurrió un error: " + ex.Message;
                lInfo.Visible = true;
            }
        }

        private void ActualizarPantalla_Tick(object sender, EventArgs e)
        {
            // bNuevoUsuario
            bNuevoUsuario.Enabled = FormMenuPrincipal.login;

            // bIniciarSesion
            bInicioSesion.Enabled = !FormMenuPrincipal.login;

            // bCerrarSesion
            bCerrarSesion.Enabled = FormMenuPrincipal.login;

            // bBorrarUsuario
            bBorrarUsuario.Enabled = FormMenuPrincipal.login;

            // bCambiarContraseña
            bCambiarContrasena.Enabled = FormMenuPrincipal.login;

        }

        private void bCerrarSesion_Click(object sender, EventArgs e)
        {
            FormMenuPrincipal.login = false;
        }

        private void bBorrarUsuario_Click(object sender, EventArgs e)
        {
            try
            {
                SqlCommand cmd = new SqlCommand("DELETE FROM Usuarios WHERE Usuario = @u", f.db.cox);
                cmd.Parameters.AddWithValue("@u", FormMenuPrincipal.usuario);

                if (cmd.ExecuteNonQuery() > 0)
                {
                    lInfo.Text = "Usuario " + FormMenuPrincipal.usuario + " eliminado";
                    lInfo.Visible = true;

                    FormMenuPrincipal.usuario = "";
                    FormMenuPrincipal.login = false;
                }
                else
                {
                    lInfo.Text = "No se encontró el usuario " + FormMenuPrincipal.usuario;
                    lInfo.Visible = true;
                }
            }
            catch (SqlException ex)
            {
                lInfo.Text = "Ocurrió un error: " + ex.Message;
                lInfo.Visible = true;
            }

        }

        private void tbContrasena_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (e.KeyChar == '\r')
                bInicioSesion.PerformClick();
        }

        private void tbUsuario_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (e.KeyChar == '\r')
                bInicioSesion.PerformClick();
        }

        private void bCambiarContrasena_Click(object sender, EventArgs e)
        {
            try
            {
                byte[] salt = GenerarSalt();
                byte[] hash = HashContrasena(tbContrasena.Text, salt);

                SqlCommand cmd = new SqlCommand("UPDATE Usuarios SET Hash = @h, Salt = @s WHERE Usuario = @u", f.db.cox);

                cmd.Parameters.AddWithValue("@h", hash);
                cmd.Parameters.AddWithValue("@s", salt);
                cmd.Parameters.AddWithValue("@u", FormMenuPrincipal.usuario);


                if (cmd.ExecuteNonQuery() > 0)
                {
                    lInfo.Text = "Contraseña actualizada";
                    lInfo.Visible = true;
                }
                else
                {
                    lInfo.Text = "No se encontró el usuario " + FormMenuPrincipal.usuario;
                    lInfo.Visible = true;
                }
            }
            catch (SqlException ex)
            {
                lInfo.Text = "Ocurrió un error: " + ex.Message;
                lInfo.Visible = true;
            }
        }
    }
}
