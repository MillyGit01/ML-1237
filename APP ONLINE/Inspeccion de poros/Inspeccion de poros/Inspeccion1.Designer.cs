namespace Inspeccion_de_poros
{
    partial class Inspeccion1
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
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(Inspeccion1));
            this.pictureBox1 = new System.Windows.Forms.PictureBox();
            this.panel1 = new System.Windows.Forms.Panel();
            this.tbVelocidad1 = new System.Windows.Forms.TextBox();
            this.bGiro1 = new System.Windows.Forms.Button();
            this.label5 = new System.Windows.Forms.Label();
            this.label2 = new System.Windows.Forms.Label();
            this.label3 = new System.Windows.Forms.Label();
            this.panel3 = new System.Windows.Forms.Panel();
            this.panel4 = new System.Windows.Forms.Panel();
            this.lP1 = new System.Windows.Forms.Label();
            this.label4 = new System.Windows.Forms.Label();
            this.panel5 = new System.Windows.Forms.Panel();
            this.lP2 = new System.Windows.Forms.Label();
            this.label6 = new System.Windows.Forms.Label();
            this.panel6 = new System.Windows.Forms.Panel();
            this.lP3 = new System.Windows.Forms.Label();
            this.label8 = new System.Windows.Forms.Label();
            this.ActualizarDatos = new System.Windows.Forms.Timer(this.components);
            this.panel7 = new System.Windows.Forms.Panel();
            this.lDetectorDiscoINS1 = new System.Windows.Forms.Label();
            this.label7 = new System.Windows.Forms.Label();
            this.bPinzaE1 = new System.Windows.Forms.Button();
            this.label1 = new System.Windows.Forms.Label();
            this.panel2 = new System.Windows.Forms.Panel();
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox1)).BeginInit();
            this.panel1.SuspendLayout();
            this.panel3.SuspendLayout();
            this.panel4.SuspendLayout();
            this.panel5.SuspendLayout();
            this.panel6.SuspendLayout();
            this.panel7.SuspendLayout();
            this.panel2.SuspendLayout();
            this.SuspendLayout();
            // 
            // pictureBox1
            // 
            this.pictureBox1.Image = ((System.Drawing.Image)(resources.GetObject("pictureBox1.Image")));
            this.pictureBox1.Location = new System.Drawing.Point(436, 12);
            this.pictureBox1.Name = "pictureBox1";
            this.pictureBox1.Size = new System.Drawing.Size(1140, 756);
            this.pictureBox1.SizeMode = System.Windows.Forms.PictureBoxSizeMode.AutoSize;
            this.pictureBox1.TabIndex = 0;
            this.pictureBox1.TabStop = false;
            // 
            // panel1
            // 
            this.panel1.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.panel1.Controls.Add(this.tbVelocidad1);
            this.panel1.Controls.Add(this.bGiro1);
            this.panel1.Controls.Add(this.label5);
            this.panel1.Controls.Add(this.label2);
            this.panel1.Location = new System.Drawing.Point(12, 199);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(407, 141);
            this.panel1.TabIndex = 7;
            // 
            // tbVelocidad1
            // 
            this.tbVelocidad1.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(21)))), ((int)(((byte)(108)))), ((int)(((byte)(163)))));
            this.tbVelocidad1.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.tbVelocidad1.Font = new System.Drawing.Font("Microsoft Sans Serif", 20.25F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.tbVelocidad1.ForeColor = System.Drawing.SystemColors.Window;
            this.tbVelocidad1.Location = new System.Drawing.Point(229, 40);
            this.tbVelocidad1.Name = "tbVelocidad1";
            this.tbVelocidad1.Size = new System.Drawing.Size(167, 31);
            this.tbVelocidad1.TabIndex = 7;
            this.tbVelocidad1.Text = "40";
            this.tbVelocidad1.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            this.tbVelocidad1.KeyPress += new System.Windows.Forms.KeyPressEventHandler(this.tbVelocidad1_KeyPress);
            // 
            // bGiro1
            // 
            this.bGiro1.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bGiro1.FlatAppearance.BorderSize = 0;
            this.bGiro1.FlatAppearance.MouseDownBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(33)))), ((int)(((byte)(50)))), ((int)(((byte)(70)))));
            this.bGiro1.FlatAppearance.MouseOverBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bGiro1.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bGiro1.Font = new System.Drawing.Font("Microsoft Sans Serif", 15.75F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bGiro1.ForeColor = System.Drawing.Color.Gainsboro;
            this.bGiro1.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.bGiro1.Location = new System.Drawing.Point(11, 87);
            this.bGiro1.Margin = new System.Windows.Forms.Padding(2);
            this.bGiro1.Name = "bGiro1";
            this.bGiro1.Size = new System.Drawing.Size(385, 42);
            this.bGiro1.TabIndex = 6;
            this.bGiro1.Text = "ARRANQUE";
            this.bGiro1.TextImageRelation = System.Windows.Forms.TextImageRelation.ImageBeforeText;
            this.bGiro1.UseVisualStyleBackColor = false;
            this.bGiro1.MouseDown += new System.Windows.Forms.MouseEventHandler(this.bGiro1_MouseDown);
            this.bGiro1.MouseUp += new System.Windows.Forms.MouseEventHandler(this.bGiro1_MouseUp);
            // 
            // label5
            // 
            this.label5.Font = new System.Drawing.Font("Microsoft Sans Serif", 15.75F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label5.ForeColor = System.Drawing.SystemColors.Window;
            this.label5.Location = new System.Drawing.Point(12, 40);
            this.label5.Name = "label5";
            this.label5.Size = new System.Drawing.Size(211, 31);
            this.label5.TabIndex = 2;
            this.label5.Text = "VELOCIDAD [%]";
            this.label5.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // label2
            // 
            this.label2.Font = new System.Drawing.Font("Microsoft Sans Serif", 15.75F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label2.ForeColor = System.Drawing.SystemColors.Window;
            this.label2.Location = new System.Drawing.Point(0, 1);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(407, 36);
            this.label2.TabIndex = 2;
            this.label2.Text = "GIRO DISCO";
            this.label2.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // label3
            // 
            this.label3.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.label3.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.label3.Font = new System.Drawing.Font("Microsoft Sans Serif", 20.25F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label3.ForeColor = System.Drawing.SystemColors.Window;
            this.label3.Location = new System.Drawing.Point(0, 0);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(407, 69);
            this.label3.TabIndex = 7;
            this.label3.Text = "ESTACIÓN 1";
            this.label3.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // panel3
            // 
            this.panel3.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.panel3.Controls.Add(this.label3);
            this.panel3.Location = new System.Drawing.Point(12, 12);
            this.panel3.Name = "panel3";
            this.panel3.Size = new System.Drawing.Size(407, 69);
            this.panel3.TabIndex = 8;
            // 
            // panel4
            // 
            this.panel4.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.panel4.Controls.Add(this.lP1);
            this.panel4.Controls.Add(this.label4);
            this.panel4.Location = new System.Drawing.Point(12, 453);
            this.panel4.Name = "panel4";
            this.panel4.Size = new System.Drawing.Size(407, 101);
            this.panel4.TabIndex = 7;
            // 
            // lP1
            // 
            this.lP1.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.lP1.BackColor = System.Drawing.Color.Tomato;
            this.lP1.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold);
            this.lP1.ForeColor = System.Drawing.SystemColors.Window;
            this.lP1.Location = new System.Drawing.Point(12, 45);
            this.lP1.Name = "lP1";
            this.lP1.Size = new System.Drawing.Size(385, 47);
            this.lP1.TabIndex = 5;
            this.lP1.Text = "COMUNICACIÓN NOK";
            this.lP1.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // label4
            // 
            this.label4.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.label4.Font = new System.Drawing.Font("Microsoft Sans Serif", 15.75F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label4.ForeColor = System.Drawing.SystemColors.Window;
            this.label4.Location = new System.Drawing.Point(0, 0);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(407, 44);
            this.label4.TabIndex = 2;
            this.label4.Text = "PERFILÓMETRO 1";
            this.label4.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // panel5
            // 
            this.panel5.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.panel5.Controls.Add(this.lP2);
            this.panel5.Controls.Add(this.label6);
            this.panel5.Location = new System.Drawing.Point(12, 560);
            this.panel5.Name = "panel5";
            this.panel5.Size = new System.Drawing.Size(407, 101);
            this.panel5.TabIndex = 8;
            // 
            // lP2
            // 
            this.lP2.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.lP2.BackColor = System.Drawing.Color.Tomato;
            this.lP2.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold);
            this.lP2.ForeColor = System.Drawing.SystemColors.Window;
            this.lP2.Location = new System.Drawing.Point(12, 45);
            this.lP2.Name = "lP2";
            this.lP2.Size = new System.Drawing.Size(385, 47);
            this.lP2.TabIndex = 5;
            this.lP2.Text = "COMUNICACIÓN NOK";
            this.lP2.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // label6
            // 
            this.label6.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.label6.Font = new System.Drawing.Font("Microsoft Sans Serif", 15.75F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label6.ForeColor = System.Drawing.SystemColors.Window;
            this.label6.Location = new System.Drawing.Point(0, 0);
            this.label6.Name = "label6";
            this.label6.Size = new System.Drawing.Size(407, 44);
            this.label6.TabIndex = 2;
            this.label6.Text = "PERFILÓMETRO 2";
            this.label6.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // panel6
            // 
            this.panel6.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.panel6.Controls.Add(this.lP3);
            this.panel6.Controls.Add(this.label8);
            this.panel6.Location = new System.Drawing.Point(12, 667);
            this.panel6.Name = "panel6";
            this.panel6.Size = new System.Drawing.Size(407, 101);
            this.panel6.TabIndex = 8;
            // 
            // lP3
            // 
            this.lP3.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.lP3.BackColor = System.Drawing.Color.Tomato;
            this.lP3.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold);
            this.lP3.ForeColor = System.Drawing.SystemColors.Window;
            this.lP3.Location = new System.Drawing.Point(12, 45);
            this.lP3.Name = "lP3";
            this.lP3.Size = new System.Drawing.Size(385, 47);
            this.lP3.TabIndex = 5;
            this.lP3.Text = "COMUNICACIÓN NOK";
            this.lP3.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // label8
            // 
            this.label8.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.label8.Font = new System.Drawing.Font("Microsoft Sans Serif", 15.75F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label8.ForeColor = System.Drawing.SystemColors.Window;
            this.label8.Location = new System.Drawing.Point(0, 0);
            this.label8.Name = "label8";
            this.label8.Size = new System.Drawing.Size(407, 44);
            this.label8.TabIndex = 2;
            this.label8.Text = "PERFILÓMETRO 3";
            this.label8.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // ActualizarDatos
            // 
            this.ActualizarDatos.Enabled = true;
            this.ActualizarDatos.Interval = 1000;
            this.ActualizarDatos.Tick += new System.EventHandler(this.ActualizarDatos_Tick);
            // 
            // panel7
            // 
            this.panel7.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.panel7.Controls.Add(this.lDetectorDiscoINS1);
            this.panel7.Controls.Add(this.label7);
            this.panel7.Location = new System.Drawing.Point(12, 346);
            this.panel7.Name = "panel7";
            this.panel7.Size = new System.Drawing.Size(407, 101);
            this.panel7.TabIndex = 9;
            // 
            // lDetectorDiscoINS1
            // 
            this.lDetectorDiscoINS1.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.lDetectorDiscoINS1.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(21)))), ((int)(((byte)(108)))), ((int)(((byte)(163)))));
            this.lDetectorDiscoINS1.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold);
            this.lDetectorDiscoINS1.ForeColor = System.Drawing.SystemColors.Window;
            this.lDetectorDiscoINS1.Location = new System.Drawing.Point(12, 45);
            this.lDetectorDiscoINS1.Name = "lDetectorDiscoINS1";
            this.lDetectorDiscoINS1.Size = new System.Drawing.Size(385, 47);
            this.lDetectorDiscoINS1.TabIndex = 5;
            this.lDetectorDiscoINS1.Text = "SIN DISCO";
            this.lDetectorDiscoINS1.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // label7
            // 
            this.label7.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.label7.Font = new System.Drawing.Font("Microsoft Sans Serif", 15.75F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label7.ForeColor = System.Drawing.SystemColors.Window;
            this.label7.Location = new System.Drawing.Point(0, 0);
            this.label7.Name = "label7";
            this.label7.Size = new System.Drawing.Size(407, 44);
            this.label7.TabIndex = 2;
            this.label7.Text = "DETECCIÓN DE DISCO";
            this.label7.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // bPinzaE1
            // 
            this.bPinzaE1.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.bPinzaE1.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bPinzaE1.FlatAppearance.BorderSize = 0;
            this.bPinzaE1.FlatAppearance.MouseDownBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(33)))), ((int)(((byte)(50)))), ((int)(((byte)(70)))));
            this.bPinzaE1.FlatAppearance.MouseOverBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bPinzaE1.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bPinzaE1.Font = new System.Drawing.Font("Microsoft Sans Serif", 15.75F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bPinzaE1.ForeColor = System.Drawing.Color.Gainsboro;
            this.bPinzaE1.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.bPinzaE1.Location = new System.Drawing.Point(11, 52);
            this.bPinzaE1.Margin = new System.Windows.Forms.Padding(2);
            this.bPinzaE1.Name = "bPinzaE1";
            this.bPinzaE1.Size = new System.Drawing.Size(385, 42);
            this.bPinzaE1.TabIndex = 6;
            this.bPinzaE1.Text = "DISCO BLOQUEADO";
            this.bPinzaE1.TextImageRelation = System.Windows.Forms.TextImageRelation.ImageBeforeText;
            this.bPinzaE1.UseVisualStyleBackColor = false;
            this.bPinzaE1.MouseDown += new System.Windows.Forms.MouseEventHandler(this.bPinza1_MouseDown);
            this.bPinzaE1.MouseUp += new System.Windows.Forms.MouseEventHandler(this.bPinza1_MouseUp);
            // 
            // label1
            // 
            this.label1.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.label1.Font = new System.Drawing.Font("Microsoft Sans Serif", 15.75F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label1.ForeColor = System.Drawing.SystemColors.Window;
            this.label1.Location = new System.Drawing.Point(0, 2);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(407, 44);
            this.label1.TabIndex = 2;
            this.label1.Text = "PINZA DISCO";
            this.label1.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // panel2
            // 
            this.panel2.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.panel2.Controls.Add(this.bPinzaE1);
            this.panel2.Controls.Add(this.label1);
            this.panel2.Location = new System.Drawing.Point(12, 88);
            this.panel2.Name = "panel2";
            this.panel2.Size = new System.Drawing.Size(407, 105);
            this.panel2.TabIndex = 2;
            // 
            // Inspeccion1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(1588, 880);
            this.Controls.Add(this.panel7);
            this.Controls.Add(this.panel6);
            this.Controls.Add(this.panel5);
            this.Controls.Add(this.panel4);
            this.Controls.Add(this.panel3);
            this.Controls.Add(this.panel1);
            this.Controls.Add(this.panel2);
            this.Controls.Add(this.pictureBox1);
            this.DoubleBuffered = true;
            this.Name = "Inspeccion1";
            this.Text = "Inspeccion1";
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox1)).EndInit();
            this.panel1.ResumeLayout(false);
            this.panel1.PerformLayout();
            this.panel3.ResumeLayout(false);
            this.panel4.ResumeLayout(false);
            this.panel5.ResumeLayout(false);
            this.panel6.ResumeLayout(false);
            this.panel7.ResumeLayout(false);
            this.panel2.ResumeLayout(false);
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.PictureBox pictureBox1;
        private System.Windows.Forms.Panel panel1;
        private System.Windows.Forms.Button bGiro1;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.TextBox tbVelocidad1;
        private System.Windows.Forms.Label label3;
        private System.Windows.Forms.Panel panel3;
        private System.Windows.Forms.Panel panel4;
        private System.Windows.Forms.Label label4;
        private System.Windows.Forms.Label lP1;
        private System.Windows.Forms.Panel panel5;
        private System.Windows.Forms.Label lP2;
        private System.Windows.Forms.Label label6;
        private System.Windows.Forms.Panel panel6;
        private System.Windows.Forms.Label lP3;
        private System.Windows.Forms.Label label8;
        private System.Windows.Forms.Timer ActualizarDatos;
        private System.Windows.Forms.Panel panel7;
        private System.Windows.Forms.Label lDetectorDiscoINS1;
        private System.Windows.Forms.Label label7;
        private System.Windows.Forms.Button bPinzaE1;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.Panel panel2;
        private System.Windows.Forms.Label label5;
    }
}