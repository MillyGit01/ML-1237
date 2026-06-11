namespace Inspeccion_de_poros
{
    partial class GestionUsuarios
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.components = new System.ComponentModel.Container();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(GestionUsuarios));
            this.panel1 = new System.Windows.Forms.Panel();
            this.pictureBox1 = new System.Windows.Forms.PictureBox();
            this.tbContrasena = new System.Windows.Forms.TextBox();
            this.tbUsuario = new System.Windows.Forms.TextBox();
            this.label1 = new System.Windows.Forms.Label();
            this.label10 = new System.Windows.Forms.Label();
            this.panel2 = new System.Windows.Forms.Panel();
            this.bSalir = new System.Windows.Forms.Button();
            this.bNuevoUsuario = new System.Windows.Forms.Button();
            this.bCerrarSesion = new System.Windows.Forms.Button();
            this.bInicioSesion = new System.Windows.Forms.Button();
            this.ActualizarPantalla = new System.Windows.Forms.Timer(this.components);
            this.lInfo = new System.Windows.Forms.Label();
            this.bCambiarContrasena = new System.Windows.Forms.Button();
            this.bBorrarUsuario = new System.Windows.Forms.Button();
            this.panel1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox1)).BeginInit();
            this.panel2.SuspendLayout();
            this.SuspendLayout();
            // 
            // panel1
            // 
            this.panel1.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(21)))), ((int)(((byte)(108)))), ((int)(((byte)(163)))));
            this.panel1.Controls.Add(this.pictureBox1);
            this.panel1.Controls.Add(this.tbContrasena);
            this.panel1.Controls.Add(this.tbUsuario);
            this.panel1.Controls.Add(this.label1);
            this.panel1.Controls.Add(this.label10);
            this.panel1.Location = new System.Drawing.Point(125, 20);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(418, 96);
            this.panel1.TabIndex = 6;
            // 
            // pictureBox1
            // 
            this.pictureBox1.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.pictureBox1.Cursor = System.Windows.Forms.Cursors.Hand;
            this.pictureBox1.Image = ((System.Drawing.Image)(resources.GetObject("pictureBox1.Image")));
            this.pictureBox1.Location = new System.Drawing.Point(375, 59);
            this.pictureBox1.Name = "pictureBox1";
            this.pictureBox1.Size = new System.Drawing.Size(35, 16);
            this.pictureBox1.SizeMode = System.Windows.Forms.PictureBoxSizeMode.StretchImage;
            this.pictureBox1.TabIndex = 4;
            this.pictureBox1.TabStop = false;
            this.pictureBox1.MouseDown += new System.Windows.Forms.MouseEventHandler(this.pictureBox1_MouseDown);
            this.pictureBox1.MouseUp += new System.Windows.Forms.MouseEventHandler(this.pictureBox1_MouseUp);
            // 
            // tbContrasena
            // 
            this.tbContrasena.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.tbContrasena.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.tbContrasena.ForeColor = System.Drawing.Color.White;
            this.tbContrasena.Location = new System.Drawing.Point(141, 52);
            this.tbContrasena.Name = "tbContrasena";
            this.tbContrasena.Size = new System.Drawing.Size(226, 30);
            this.tbContrasena.TabIndex = 1;
            this.tbContrasena.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            this.tbContrasena.UseSystemPasswordChar = true;
            this.tbContrasena.KeyPress += new System.Windows.Forms.KeyPressEventHandler(this.tbContrasena_KeyPress);
            // 
            // tbUsuario
            // 
            this.tbUsuario.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.tbUsuario.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.tbUsuario.ForeColor = System.Drawing.Color.White;
            this.tbUsuario.Location = new System.Drawing.Point(141, 11);
            this.tbUsuario.Name = "tbUsuario";
            this.tbUsuario.Size = new System.Drawing.Size(226, 30);
            this.tbUsuario.TabIndex = 0;
            this.tbUsuario.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            this.tbUsuario.KeyPress += new System.Windows.Forms.KeyPressEventHandler(this.tbUsuario_KeyPress);
            // 
            // label1
            // 
            this.label1.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label1.ForeColor = System.Drawing.SystemColors.Window;
            this.label1.Location = new System.Drawing.Point(6, 53);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(132, 26);
            this.label1.TabIndex = 2;
            this.label1.Text = "Contraseña:";
            this.label1.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // label10
            // 
            this.label10.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label10.ForeColor = System.Drawing.SystemColors.Window;
            this.label10.Location = new System.Drawing.Point(7, 12);
            this.label10.Name = "label10";
            this.label10.Size = new System.Drawing.Size(130, 26);
            this.label10.TabIndex = 2;
            this.label10.Text = "Usuario:";
            this.label10.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // panel2
            // 
            this.panel2.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(21)))), ((int)(((byte)(108)))), ((int)(((byte)(163)))));
            this.panel2.Controls.Add(this.bCambiarContrasena);
            this.panel2.Controls.Add(this.bSalir);
            this.panel2.Controls.Add(this.bBorrarUsuario);
            this.panel2.Controls.Add(this.bNuevoUsuario);
            this.panel2.Controls.Add(this.bCerrarSesion);
            this.panel2.Controls.Add(this.bInicioSesion);
            this.panel2.Location = new System.Drawing.Point(20, 163);
            this.panel2.Name = "panel2";
            this.panel2.Size = new System.Drawing.Size(628, 178);
            this.panel2.TabIndex = 6;
            // 
            // bSalir
            // 
            this.bSalir.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bSalir.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bSalir.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bSalir.ForeColor = System.Drawing.Color.White;
            this.bSalir.Location = new System.Drawing.Point(434, 24);
            this.bSalir.Name = "bSalir";
            this.bSalir.Size = new System.Drawing.Size(166, 40);
            this.bSalir.TabIndex = 20;
            this.bSalir.Text = "Salir";
            this.bSalir.UseVisualStyleBackColor = false;
            this.bSalir.Click += new System.EventHandler(this.bSalir_Click);
            // 
            // bNuevoUsuario
            // 
            this.bNuevoUsuario.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bNuevoUsuario.Enabled = false;
            this.bNuevoUsuario.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bNuevoUsuario.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bNuevoUsuario.ForeColor = System.Drawing.Color.White;
            this.bNuevoUsuario.Location = new System.Drawing.Point(28, 92);
            this.bNuevoUsuario.Name = "bNuevoUsuario";
            this.bNuevoUsuario.Size = new System.Drawing.Size(166, 62);
            this.bNuevoUsuario.TabIndex = 20;
            this.bNuevoUsuario.Text = "Nuevo usuario";
            this.bNuevoUsuario.UseVisualStyleBackColor = false;
            this.bNuevoUsuario.Click += new System.EventHandler(this.bNuevoUsuario_Click);
            // 
            // bCerrarSesion
            // 
            this.bCerrarSesion.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bCerrarSesion.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bCerrarSesion.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bCerrarSesion.ForeColor = System.Drawing.Color.White;
            this.bCerrarSesion.Location = new System.Drawing.Point(231, 24);
            this.bCerrarSesion.Name = "bCerrarSesion";
            this.bCerrarSesion.Size = new System.Drawing.Size(166, 40);
            this.bCerrarSesion.TabIndex = 20;
            this.bCerrarSesion.Text = "Cerrar sesión";
            this.bCerrarSesion.UseVisualStyleBackColor = false;
            this.bCerrarSesion.Click += new System.EventHandler(this.bCerrarSesion_Click);
            // 
            // bInicioSesion
            // 
            this.bInicioSesion.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bInicioSesion.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bInicioSesion.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bInicioSesion.ForeColor = System.Drawing.Color.White;
            this.bInicioSesion.Location = new System.Drawing.Point(28, 24);
            this.bInicioSesion.Name = "bInicioSesion";
            this.bInicioSesion.Size = new System.Drawing.Size(166, 40);
            this.bInicioSesion.TabIndex = 2;
            this.bInicioSesion.Text = "Iniciar sesión";
            this.bInicioSesion.UseVisualStyleBackColor = false;
            this.bInicioSesion.Click += new System.EventHandler(this.bInicioSesion_Click);
            // 
            // ActualizarPantalla
            // 
            this.ActualizarPantalla.Enabled = true;
            this.ActualizarPantalla.Interval = 500;
            this.ActualizarPantalla.Tick += new System.EventHandler(this.ActualizarPantalla_Tick);
            // 
            // lInfo
            // 
            this.lInfo.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.lInfo.ForeColor = System.Drawing.SystemColors.Window;
            this.lInfo.Location = new System.Drawing.Point(127, 127);
            this.lInfo.Name = "lInfo";
            this.lInfo.Size = new System.Drawing.Size(415, 26);
            this.lInfo.TabIndex = 2;
            this.lInfo.Text = "Contraseña incorrecta";
            this.lInfo.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            this.lInfo.Visible = false;
            // 
            // bCambiarContrasena
            // 
            this.bCambiarContrasena.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bCambiarContrasena.Enabled = false;
            this.bCambiarContrasena.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bCambiarContrasena.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bCambiarContrasena.ForeColor = System.Drawing.Color.White;
            this.bCambiarContrasena.Location = new System.Drawing.Point(434, 92);
            this.bCambiarContrasena.Name = "bCambiarContrasena";
            this.bCambiarContrasena.Size = new System.Drawing.Size(166, 62);
            this.bCambiarContrasena.TabIndex = 20;
            this.bCambiarContrasena.Text = "Cambiar contraseña";
            this.bCambiarContrasena.UseVisualStyleBackColor = false;
            this.bCambiarContrasena.Click += new System.EventHandler(this.bCambiarContrasena_Click);
            // 
            // bBorrarUsuario
            // 
            this.bBorrarUsuario.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bBorrarUsuario.Enabled = false;
            this.bBorrarUsuario.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bBorrarUsuario.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bBorrarUsuario.ForeColor = System.Drawing.Color.White;
            this.bBorrarUsuario.Location = new System.Drawing.Point(231, 92);
            this.bBorrarUsuario.Name = "bBorrarUsuario";
            this.bBorrarUsuario.Size = new System.Drawing.Size(166, 62);
            this.bBorrarUsuario.TabIndex = 20;
            this.bBorrarUsuario.Text = "Borrar usuario actual";
            this.bBorrarUsuario.UseVisualStyleBackColor = false;
            this.bBorrarUsuario.Click += new System.EventHandler(this.bBorrarUsuario_Click);
            // 
            // GestionUsuarios
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(37)))), ((int)(((byte)(54)))), ((int)(((byte)(75)))));
            this.ClientSize = new System.Drawing.Size(668, 363);
            this.ControlBox = false;
            this.Controls.Add(this.panel2);
            this.Controls.Add(this.panel1);
            this.Controls.Add(this.lInfo);
            this.Font = new System.Drawing.Font("Microsoft Sans Serif", 8.25F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.Name = "GestionUsuarios";
            this.Text = "GESTIÓN DE USUARIOS";
            this.panel1.ResumeLayout(false);
            this.panel1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox1)).EndInit();
            this.panel2.ResumeLayout(false);
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.Panel panel1;
        private System.Windows.Forms.Label label10;
        private System.Windows.Forms.TextBox tbUsuario;
        private System.Windows.Forms.TextBox tbContrasena;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.Panel panel2;
        private System.Windows.Forms.Button bInicioSesion;
        private System.Windows.Forms.Button bNuevoUsuario;
        private System.Windows.Forms.Button bCerrarSesion;
        private System.Windows.Forms.Button bSalir;
        private System.Windows.Forms.PictureBox pictureBox1;
        private System.Windows.Forms.Timer ActualizarPantalla;
        private System.Windows.Forms.Label lInfo;
        private System.Windows.Forms.Button bCambiarContrasena;
        private System.Windows.Forms.Button bBorrarUsuario;
    }
}