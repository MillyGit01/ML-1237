namespace Inspeccion_de_poros
{
    partial class AvisoDiscoEntrada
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
            this.panel2 = new System.Windows.Forms.Panel();
            this.lAviso = new System.Windows.Forms.Label();
            this.bOK = new System.Windows.Forms.Button();
            this.ActualizarDatos = new System.Windows.Forms.Timer(this.components);
            this.label1 = new System.Windows.Forms.Label();
            this.panel2.SuspendLayout();
            this.SuspendLayout();
            // 
            // panel2
            // 
            this.panel2.BackColor = System.Drawing.Color.Tomato;
            this.panel2.Controls.Add(this.label1);
            this.panel2.Controls.Add(this.lAviso);
            this.panel2.Controls.Add(this.bOK);
            this.panel2.Location = new System.Drawing.Point(23, 22);
            this.panel2.Name = "panel2";
            this.panel2.Size = new System.Drawing.Size(1071, 603);
            this.panel2.TabIndex = 6;
            // 
            // lAviso
            // 
            this.lAviso.BackColor = System.Drawing.Color.Tomato;
            this.lAviso.Font = new System.Drawing.Font("Microsoft Sans Serif", 25F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.lAviso.ForeColor = System.Drawing.SystemColors.Window;
            this.lAviso.Location = new System.Drawing.Point(118, 139);
            this.lAviso.Name = "lAviso";
            this.lAviso.Size = new System.Drawing.Size(834, 269);
            this.lAviso.TabIndex = 21;
            this.lAviso.Text = "SE DETECTA DISCO EN LA ZONA DE COGIDA PERO NO HA ENTRADO POR LA MANUTENCIÓN.\r\n\r\nS" +
    "ACA EL DISCO DE LA ZONA DE COGIDA O CONFIRMA SU POSICIÓN";
            this.lAviso.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // bOK
            // 
            this.bOK.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bOK.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bOK.Font = new System.Drawing.Font("Microsoft Sans Serif", 25F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bOK.ForeColor = System.Drawing.Color.White;
            this.bOK.Location = new System.Drawing.Point(215, 437);
            this.bOK.Name = "bOK";
            this.bOK.Size = new System.Drawing.Size(640, 117);
            this.bOK.TabIndex = 20;
            this.bOK.Text = "EL DISCO ESTÁ BIEN COLOCADO EN LA ZONA DE COGIDA";
            this.bOK.UseVisualStyleBackColor = false;
            this.bOK.Click += new System.EventHandler(this.bOK_Click);
            // 
            // ActualizarDatos
            // 
            this.ActualizarDatos.Enabled = true;
            this.ActualizarDatos.Interval = 500;
            this.ActualizarDatos.Tick += new System.EventHandler(this.ActualizarDatos_Tick);
            // 
            // label1
            // 
            this.label1.BackColor = System.Drawing.Color.Tomato;
            this.label1.Font = new System.Drawing.Font("Microsoft Sans Serif", 40F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label1.ForeColor = System.Drawing.SystemColors.Window;
            this.label1.Location = new System.Drawing.Point(118, 49);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(834, 61);
            this.label1.TabIndex = 21;
            this.label1.Text = "RIESGO DE COLISIÓN";
            this.label1.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // AvisoDiscoEntrada
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.ClientSize = new System.Drawing.Size(1117, 646);
            this.ControlBox = false;
            this.Controls.Add(this.panel2);
            this.Font = new System.Drawing.Font("Microsoft Sans Serif", 8.25F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.Name = "AvisoDiscoEntrada";
            this.panel2.ResumeLayout(false);
            this.ResumeLayout(false);

        }

        #endregion
        private System.Windows.Forms.Panel panel2;
        private System.Windows.Forms.Button bOK;
        private System.Windows.Forms.Label lAviso;
        private System.Windows.Forms.Timer ActualizarDatos;
        private System.Windows.Forms.Label label1;
    }
}