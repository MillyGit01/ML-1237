namespace Inspeccion_de_poros
{
    partial class Historico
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
            System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle3 = new System.Windows.Forms.DataGridViewCellStyle();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(Historico));
            this.ActualizarDatos = new System.Windows.Forms.Timer(this.components);
            this.panel2 = new System.Windows.Forms.Panel();
            this.bAbrirCarpeta = new System.Windows.Forms.Button();
            this.lAviso = new System.Windows.Forms.Label();
            this.panel5 = new System.Windows.Forms.Panel();
            this.panel4 = new System.Windows.Forms.Panel();
            this.bCancelarModoGuardarMatrices = new System.Windows.Forms.Button();
            this.panel3 = new System.Windows.Forms.Panel();
            this.bConfirmarModoGuardarMatrices = new System.Windows.Forms.Button();
            this.pAviso = new System.Windows.Forms.Panel();
            this.lInfo = new System.Windows.Forms.Label();
            this.label6 = new System.Windows.Forms.Label();
            this.tbIntervalo = new System.Windows.Forms.TextBox();
            this.panel6 = new System.Windows.Forms.Panel();
            this.panel7 = new System.Windows.Forms.Panel();
            this.bAva = new System.Windows.Forms.Button();
            this.label9 = new System.Windows.Forms.Label();
            this.panel8 = new System.Windows.Forms.Panel();
            this.bRet = new System.Windows.Forms.Button();
            this.label17 = new System.Windows.Forms.Label();
            this.bActualizar = new System.Windows.Forms.Button();
            this.panel9 = new System.Windows.Forms.Panel();
            this.tbNumDatos = new System.Windows.Forms.TextBox();
            this.label18 = new System.Windows.Forms.Label();
            this.bRecargar = new System.Windows.Forms.Button();
            this.lPagina = new System.Windows.Forms.Label();
            this.tablaResultados = new System.Windows.Forms.DataGridView();
            this.pbInferior = new System.Windows.Forms.PictureBox();
            this.pbSuperior = new System.Windows.Forms.PictureBox();
            this.pbCanto = new System.Windows.Forms.PictureBox();
            this.panel1 = new System.Windows.Forms.Panel();
            this.label1 = new System.Windows.Forms.Label();
            this.dtInicio = new System.Windows.Forms.DateTimePicker();
            this.dtFin = new System.Windows.Forms.DateTimePicker();
            this.tbID = new System.Windows.Forms.TextBox();
            this.label2 = new System.Windows.Forms.Label();
            this.bFiltrar = new System.Windows.Forms.Button();
            this.label3 = new System.Windows.Forms.Label();
            this.label4 = new System.Windows.Forms.Label();
            this.cbResultado = new System.Windows.Forms.ComboBox();
            this.label5 = new System.Windows.Forms.Label();
            this.panel2.SuspendLayout();
            this.panel5.SuspendLayout();
            this.panel4.SuspendLayout();
            this.panel3.SuspendLayout();
            this.pAviso.SuspendLayout();
            this.panel6.SuspendLayout();
            this.panel7.SuspendLayout();
            this.panel8.SuspendLayout();
            this.panel9.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.tablaResultados)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.pbInferior)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.pbSuperior)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.pbCanto)).BeginInit();
            this.panel1.SuspendLayout();
            this.SuspendLayout();
            // 
            // ActualizarDatos
            // 
            this.ActualizarDatos.Enabled = true;
            this.ActualizarDatos.Interval = 30000;
            this.ActualizarDatos.Tick += new System.EventHandler(this.ActualizarDisco_Tick);
            // 
            // panel2
            // 
            this.panel2.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.panel2.Controls.Add(this.bAbrirCarpeta);
            this.panel2.Location = new System.Drawing.Point(34, 12);
            this.panel2.Name = "panel2";
            this.panel2.Size = new System.Drawing.Size(399, 42);
            this.panel2.TabIndex = 12;
            // 
            // bAbrirCarpeta
            // 
            this.bAbrirCarpeta.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bAbrirCarpeta.FlatAppearance.BorderSize = 0;
            this.bAbrirCarpeta.FlatAppearance.MouseDownBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(33)))), ((int)(((byte)(50)))), ((int)(((byte)(70)))));
            this.bAbrirCarpeta.FlatAppearance.MouseOverBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(33)))), ((int)(((byte)(50)))), ((int)(((byte)(70)))));
            this.bAbrirCarpeta.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bAbrirCarpeta.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bAbrirCarpeta.ForeColor = System.Drawing.Color.Gainsboro;
            this.bAbrirCarpeta.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.bAbrirCarpeta.Location = new System.Drawing.Point(7, 7);
            this.bAbrirCarpeta.Margin = new System.Windows.Forms.Padding(2);
            this.bAbrirCarpeta.Name = "bAbrirCarpeta";
            this.bAbrirCarpeta.Size = new System.Drawing.Size(385, 28);
            this.bAbrirCarpeta.TabIndex = 6;
            this.bAbrirCarpeta.Text = "ABRIR CARPETA DE DATOS";
            this.bAbrirCarpeta.TextImageRelation = System.Windows.Forms.TextImageRelation.ImageBeforeText;
            this.bAbrirCarpeta.UseVisualStyleBackColor = false;
            this.bAbrirCarpeta.Click += new System.EventHandler(this.bAbrirCarpeta_Click);
            // 
            // lAviso
            // 
            this.lAviso.BackColor = System.Drawing.Color.Tomato;
            this.lAviso.Font = new System.Drawing.Font("Microsoft Sans Serif", 15F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.lAviso.ForeColor = System.Drawing.SystemColors.Window;
            this.lAviso.Location = new System.Drawing.Point(0, 10);
            this.lAviso.Name = "lAviso";
            this.lAviso.Size = new System.Drawing.Size(700, 40);
            this.lAviso.TabIndex = 13;
            this.lAviso.Text = "TEXTO DE AVISO";
            this.lAviso.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // panel5
            // 
            this.panel5.BackColor = System.Drawing.Color.Tomato;
            this.panel5.Controls.Add(this.panel4);
            this.panel5.Controls.Add(this.panel3);
            this.panel5.Controls.Add(this.lAviso);
            this.panel5.Location = new System.Drawing.Point(15, 15);
            this.panel5.Name = "panel5";
            this.panel5.Size = new System.Drawing.Size(700, 130);
            this.panel5.TabIndex = 1;
            // 
            // panel4
            // 
            this.panel4.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.panel4.Controls.Add(this.bCancelarModoGuardarMatrices);
            this.panel4.Location = new System.Drawing.Point(495, 65);
            this.panel4.Name = "panel4";
            this.panel4.Size = new System.Drawing.Size(190, 50);
            this.panel4.TabIndex = 14;
            // 
            // bCancelarModoGuardarMatrices
            // 
            this.bCancelarModoGuardarMatrices.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bCancelarModoGuardarMatrices.FlatAppearance.BorderSize = 0;
            this.bCancelarModoGuardarMatrices.FlatAppearance.MouseDownBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(33)))), ((int)(((byte)(50)))), ((int)(((byte)(70)))));
            this.bCancelarModoGuardarMatrices.FlatAppearance.MouseOverBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bCancelarModoGuardarMatrices.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bCancelarModoGuardarMatrices.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bCancelarModoGuardarMatrices.ForeColor = System.Drawing.Color.Gainsboro;
            this.bCancelarModoGuardarMatrices.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.bCancelarModoGuardarMatrices.Location = new System.Drawing.Point(10, 10);
            this.bCancelarModoGuardarMatrices.Margin = new System.Windows.Forms.Padding(2);
            this.bCancelarModoGuardarMatrices.Name = "bCancelarModoGuardarMatrices";
            this.bCancelarModoGuardarMatrices.Size = new System.Drawing.Size(170, 30);
            this.bCancelarModoGuardarMatrices.TabIndex = 6;
            this.bCancelarModoGuardarMatrices.Text = "CANCELAR";
            this.bCancelarModoGuardarMatrices.TextImageRelation = System.Windows.Forms.TextImageRelation.ImageBeforeText;
            this.bCancelarModoGuardarMatrices.UseVisualStyleBackColor = false;
            this.bCancelarModoGuardarMatrices.Click += new System.EventHandler(this.bCancelarModoGuardarMatrices_Click);
            // 
            // panel3
            // 
            this.panel3.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.panel3.Controls.Add(this.bConfirmarModoGuardarMatrices);
            this.panel3.Location = new System.Drawing.Point(15, 65);
            this.panel3.Name = "panel3";
            this.panel3.Size = new System.Drawing.Size(190, 50);
            this.panel3.TabIndex = 14;
            // 
            // bConfirmarModoGuardarMatrices
            // 
            this.bConfirmarModoGuardarMatrices.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bConfirmarModoGuardarMatrices.FlatAppearance.BorderSize = 0;
            this.bConfirmarModoGuardarMatrices.FlatAppearance.MouseDownBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(33)))), ((int)(((byte)(50)))), ((int)(((byte)(70)))));
            this.bConfirmarModoGuardarMatrices.FlatAppearance.MouseOverBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bConfirmarModoGuardarMatrices.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bConfirmarModoGuardarMatrices.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bConfirmarModoGuardarMatrices.ForeColor = System.Drawing.Color.Gainsboro;
            this.bConfirmarModoGuardarMatrices.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.bConfirmarModoGuardarMatrices.Location = new System.Drawing.Point(10, 10);
            this.bConfirmarModoGuardarMatrices.Margin = new System.Windows.Forms.Padding(2);
            this.bConfirmarModoGuardarMatrices.Name = "bConfirmarModoGuardarMatrices";
            this.bConfirmarModoGuardarMatrices.Size = new System.Drawing.Size(170, 30);
            this.bConfirmarModoGuardarMatrices.TabIndex = 6;
            this.bConfirmarModoGuardarMatrices.Text = "CONFIRMAR";
            this.bConfirmarModoGuardarMatrices.TextImageRelation = System.Windows.Forms.TextImageRelation.ImageBeforeText;
            this.bConfirmarModoGuardarMatrices.UseVisualStyleBackColor = false;
            this.bConfirmarModoGuardarMatrices.Click += new System.EventHandler(this.bConfirmarModoGuardarMatrices_Click);
            // 
            // pAviso
            // 
            this.pAviso.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.pAviso.Controls.Add(this.panel5);
            this.pAviso.Location = new System.Drawing.Point(425, 365);
            this.pAviso.Name = "pAviso";
            this.pAviso.Size = new System.Drawing.Size(730, 160);
            this.pAviso.TabIndex = 1;
            // 
            // lInfo
            // 
            this.lInfo.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.lInfo.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.lInfo.ForeColor = System.Drawing.SystemColors.Window;
            this.lInfo.Location = new System.Drawing.Point(34, 68);
            this.lInfo.Name = "lInfo";
            this.lInfo.Size = new System.Drawing.Size(140, 43);
            this.lInfo.TabIndex = 10;
            this.lInfo.Text = "CARGANDO DATOS DE ANÁLISIS";
            this.lInfo.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // label6
            // 
            this.label6.BackColor = System.Drawing.Color.Transparent;
            this.label6.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label6.ForeColor = System.Drawing.SystemColors.Window;
            this.label6.Location = new System.Drawing.Point(3, 10);
            this.label6.Name = "label6";
            this.label6.Size = new System.Drawing.Size(164, 23);
            this.label6.TabIndex = 10;
            this.label6.Text = "Actualizar cada [s]: ";
            this.label6.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // tbIntervalo
            // 
            this.tbIntervalo.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.tbIntervalo.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.tbIntervalo.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.tbIntervalo.ForeColor = System.Drawing.Color.White;
            this.tbIntervalo.Location = new System.Drawing.Point(173, 10);
            this.tbIntervalo.Name = "tbIntervalo";
            this.tbIntervalo.Size = new System.Drawing.Size(47, 23);
            this.tbIntervalo.TabIndex = 37;
            this.tbIntervalo.Text = "1";
            this.tbIntervalo.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            this.tbIntervalo.KeyPress += new System.Windows.Forms.KeyPressEventHandler(this.tbIntervalo_KeyPress);
            // 
            // panel6
            // 
            this.panel6.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(21)))), ((int)(((byte)(108)))), ((int)(((byte)(163)))));
            this.panel6.Controls.Add(this.tbIntervalo);
            this.panel6.Controls.Add(this.label6);
            this.panel6.Location = new System.Drawing.Point(202, 68);
            this.panel6.Name = "panel6";
            this.panel6.Size = new System.Drawing.Size(231, 43);
            this.panel6.TabIndex = 38;
            // 
            // panel7
            // 
            this.panel7.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(21)))), ((int)(((byte)(108)))), ((int)(((byte)(163)))));
            this.panel7.Controls.Add(this.bAva);
            this.panel7.Controls.Add(this.label9);
            this.panel7.Location = new System.Drawing.Point(1004, 125);
            this.panel7.Name = "panel7";
            this.panel7.Size = new System.Drawing.Size(136, 43);
            this.panel7.TabIndex = 38;
            // 
            // bAva
            // 
            this.bAva.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.bAva.BackgroundImage = global::Inspeccion_de_poros.Properties.Resources.FLECHA_DCH_3;
            this.bAva.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Stretch;
            this.bAva.FlatAppearance.BorderSize = 0;
            this.bAva.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bAva.Location = new System.Drawing.Point(88, 6);
            this.bAva.Name = "bAva";
            this.bAva.Size = new System.Drawing.Size(44, 29);
            this.bAva.TabIndex = 36;
            this.bAva.UseVisualStyleBackColor = true;
            this.bAva.Click += new System.EventHandler(this.bAva_Click);
            this.bAva.MouseEnter += new System.EventHandler(this.bAva_MouseEnter);
            this.bAva.MouseLeave += new System.EventHandler(this.bAva_MouseLeave);
            // 
            // label9
            // 
            this.label9.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.label9.BackColor = System.Drawing.Color.Transparent;
            this.label9.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label9.ForeColor = System.Drawing.SystemColors.Window;
            this.label9.Location = new System.Drawing.Point(4, 9);
            this.label9.Name = "label9";
            this.label9.Size = new System.Drawing.Size(78, 23);
            this.label9.TabIndex = 10;
            this.label9.Text = "Avanzar";
            this.label9.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // panel8
            // 
            this.panel8.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(21)))), ((int)(((byte)(108)))), ((int)(((byte)(163)))));
            this.panel8.Controls.Add(this.bRet);
            this.panel8.Controls.Add(this.label17);
            this.panel8.Location = new System.Drawing.Point(34, 125);
            this.panel8.Name = "panel8";
            this.panel8.Size = new System.Drawing.Size(169, 43);
            this.panel8.TabIndex = 38;
            // 
            // bRet
            // 
            this.bRet.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.bRet.BackgroundImage = global::Inspeccion_de_poros.Properties.Resources.FLECHA_IZQ_3;
            this.bRet.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Stretch;
            this.bRet.FlatAppearance.BorderSize = 0;
            this.bRet.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bRet.Location = new System.Drawing.Point(117, 7);
            this.bRet.Name = "bRet";
            this.bRet.Size = new System.Drawing.Size(44, 29);
            this.bRet.TabIndex = 36;
            this.bRet.UseVisualStyleBackColor = true;
            this.bRet.Click += new System.EventHandler(this.bRet_Click);
            this.bRet.MouseEnter += new System.EventHandler(this.bRet_MouseEnter);
            this.bRet.MouseLeave += new System.EventHandler(this.bRet_MouseLeave);
            // 
            // label17
            // 
            this.label17.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.label17.BackColor = System.Drawing.Color.Transparent;
            this.label17.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label17.ForeColor = System.Drawing.SystemColors.Window;
            this.label17.Location = new System.Drawing.Point(7, 9);
            this.label17.Name = "label17";
            this.label17.Size = new System.Drawing.Size(104, 23);
            this.label17.TabIndex = 10;
            this.label17.Text = "Retroceder";
            this.label17.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // bActualizar
            // 
            this.bActualizar.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bActualizar.FlatAppearance.BorderSize = 0;
            this.bActualizar.FlatAppearance.MouseDownBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(33)))), ((int)(((byte)(50)))), ((int)(((byte)(70)))));
            this.bActualizar.FlatAppearance.MouseOverBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(33)))), ((int)(((byte)(50)))), ((int)(((byte)(70)))));
            this.bActualizar.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bActualizar.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bActualizar.ForeColor = System.Drawing.Color.Gainsboro;
            this.bActualizar.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.bActualizar.Location = new System.Drawing.Point(878, 124);
            this.bActualizar.Margin = new System.Windows.Forms.Padding(2);
            this.bActualizar.Name = "bActualizar";
            this.bActualizar.Size = new System.Drawing.Size(108, 43);
            this.bActualizar.TabIndex = 6;
            this.bActualizar.Text = "PAUSAR";
            this.bActualizar.TextImageRelation = System.Windows.Forms.TextImageRelation.ImageBeforeText;
            this.bActualizar.UseVisualStyleBackColor = false;
            this.bActualizar.Click += new System.EventHandler(this.bActualizar_Click);
            // 
            // panel9
            // 
            this.panel9.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(21)))), ((int)(((byte)(108)))), ((int)(((byte)(163)))));
            this.panel9.Controls.Add(this.tbNumDatos);
            this.panel9.Controls.Add(this.label18);
            this.panel9.Location = new System.Drawing.Point(463, 124);
            this.panel9.Name = "panel9";
            this.panel9.Size = new System.Drawing.Size(298, 43);
            this.panel9.TabIndex = 38;
            // 
            // tbNumDatos
            // 
            this.tbNumDatos.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.tbNumDatos.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.tbNumDatos.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.tbNumDatos.ForeColor = System.Drawing.Color.White;
            this.tbNumDatos.Location = new System.Drawing.Point(235, 10);
            this.tbNumDatos.Name = "tbNumDatos";
            this.tbNumDatos.Size = new System.Drawing.Size(47, 23);
            this.tbNumDatos.TabIndex = 37;
            this.tbNumDatos.Text = "10";
            this.tbNumDatos.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            this.tbNumDatos.KeyPress += new System.Windows.Forms.KeyPressEventHandler(this.tbNumDatos_KeyPress);
            // 
            // label18
            // 
            this.label18.BackColor = System.Drawing.Color.Transparent;
            this.label18.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label18.ForeColor = System.Drawing.SystemColors.Window;
            this.label18.Location = new System.Drawing.Point(3, 5);
            this.label18.Name = "label18";
            this.label18.Size = new System.Drawing.Size(234, 33);
            this.label18.TabIndex = 10;
            this.label18.Text = "Nº de análisis mostrados:";
            this.label18.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // bRecargar
            // 
            this.bRecargar.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bRecargar.FlatAppearance.BorderSize = 0;
            this.bRecargar.FlatAppearance.MouseDownBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(33)))), ((int)(((byte)(50)))), ((int)(((byte)(70)))));
            this.bRecargar.FlatAppearance.MouseOverBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(33)))), ((int)(((byte)(50)))), ((int)(((byte)(70)))));
            this.bRecargar.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.bRecargar.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bRecargar.ForeColor = System.Drawing.Color.Gainsboro;
            this.bRecargar.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.bRecargar.Location = new System.Drawing.Point(766, 124);
            this.bRecargar.Margin = new System.Windows.Forms.Padding(2);
            this.bRecargar.Name = "bRecargar";
            this.bRecargar.Size = new System.Drawing.Size(108, 43);
            this.bRecargar.TabIndex = 6;
            this.bRecargar.Text = "RECARGAR";
            this.bRecargar.TextImageRelation = System.Windows.Forms.TextImageRelation.ImageBeforeText;
            this.bRecargar.UseVisualStyleBackColor = false;
            this.bRecargar.Click += new System.EventHandler(this.bRecargar_Click);
            // 
            // lPagina
            // 
            this.lPagina.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            this.lPagina.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.lPagina.ForeColor = System.Drawing.SystemColors.Window;
            this.lPagina.Location = new System.Drawing.Point(222, 124);
            this.lPagina.Name = "lPagina";
            this.lPagina.Padding = new System.Windows.Forms.Padding(10, 0, 0, 0);
            this.lPagina.Size = new System.Drawing.Size(212, 43);
            this.lPagina.TabIndex = 39;
            this.lPagina.Text = "Página 1";
            this.lPagina.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            // 
            // tablaResultados
            // 
            dataGridViewCellStyle3.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleLeft;
            dataGridViewCellStyle3.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            dataGridViewCellStyle3.Font = new System.Drawing.Font("Microsoft Sans Serif", 8.25F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            dataGridViewCellStyle3.ForeColor = System.Drawing.Color.White;
            dataGridViewCellStyle3.SelectionBackColor = System.Drawing.Color.FromArgb(((int)(((byte)(12)))), ((int)(((byte)(61)))), ((int)(((byte)(92)))));
            dataGridViewCellStyle3.SelectionForeColor = System.Drawing.Color.White;
            dataGridViewCellStyle3.WrapMode = System.Windows.Forms.DataGridViewTriState.True;
            this.tablaResultados.ColumnHeadersDefaultCellStyle = dataGridViewCellStyle3;
            this.tablaResultados.ColumnHeadersHeightSizeMode = System.Windows.Forms.DataGridViewColumnHeadersHeightSizeMode.AutoSize;
            this.tablaResultados.Location = new System.Drawing.Point(34, 182);
            this.tablaResultados.MultiSelect = false;
            this.tablaResultados.Name = "tablaResultados";
            this.tablaResultados.RowHeadersVisible = false;
            this.tablaResultados.SelectionMode = System.Windows.Forms.DataGridViewSelectionMode.FullRowSelect;
            this.tablaResultados.Size = new System.Drawing.Size(1106, 530);
            this.tablaResultados.TabIndex = 40;
            this.tablaResultados.CellFormatting += new System.Windows.Forms.DataGridViewCellFormattingEventHandler(this.tablaResultados_CellFormatting);
            this.tablaResultados.SelectionChanged += new System.EventHandler(this.tablaResultados_SelectionChanged);
            // 
            // pbInferior
            // 
            this.pbInferior.BackColor = System.Drawing.Color.Transparent;
            this.pbInferior.Image = ((System.Drawing.Image)(resources.GetObject("pbInferior.Image")));
            this.pbInferior.InitialImage = null;
            this.pbInferior.Location = new System.Drawing.Point(1159, 445);
            this.pbInferior.Name = "pbInferior";
            this.pbInferior.Size = new System.Drawing.Size(378, 267);
            this.pbInferior.SizeMode = System.Windows.Forms.PictureBoxSizeMode.StretchImage;
            this.pbInferior.TabIndex = 2;
            this.pbInferior.TabStop = false;
            // 
            // pbSuperior
            // 
            this.pbSuperior.BackColor = System.Drawing.Color.Transparent;
            this.pbSuperior.Image = ((System.Drawing.Image)(resources.GetObject("pbSuperior.Image")));
            this.pbSuperior.InitialImage = null;
            this.pbSuperior.Location = new System.Drawing.Point(1193, 79);
            this.pbSuperior.Name = "pbSuperior";
            this.pbSuperior.Size = new System.Drawing.Size(305, 253);
            this.pbSuperior.SizeMode = System.Windows.Forms.PictureBoxSizeMode.StretchImage;
            this.pbSuperior.TabIndex = 2;
            this.pbSuperior.TabStop = false;
            // 
            // pbCanto
            // 
            this.pbCanto.BackColor = System.Drawing.Color.Transparent;
            this.pbCanto.Image = ((System.Drawing.Image)(resources.GetObject("pbCanto.Image")));
            this.pbCanto.InitialImage = null;
            this.pbCanto.Location = new System.Drawing.Point(1193, 307);
            this.pbCanto.Name = "pbCanto";
            this.pbCanto.Size = new System.Drawing.Size(305, 185);
            this.pbCanto.SizeMode = System.Windows.Forms.PictureBoxSizeMode.StretchImage;
            this.pbCanto.TabIndex = 2;
            this.pbCanto.TabStop = false;
            // 
            // panel1
            // 
            this.panel1.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(21)))), ((int)(((byte)(108)))), ((int)(((byte)(163)))));
            this.panel1.Controls.Add(this.label5);
            this.panel1.Controls.Add(this.cbResultado);
            this.panel1.Controls.Add(this.label4);
            this.panel1.Controls.Add(this.label3);
            this.panel1.Controls.Add(this.dtInicio);
            this.panel1.Controls.Add(this.bFiltrar);
            this.panel1.Controls.Add(this.dtFin);
            this.panel1.Controls.Add(this.label2);
            this.panel1.Controls.Add(this.tbID);
            this.panel1.Controls.Add(this.label1);
            this.panel1.Location = new System.Drawing.Point(463, 12);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(677, 99);
            this.panel1.TabIndex = 39;
            // 
            // label1
            // 
            this.label1.BackColor = System.Drawing.Color.Transparent;
            this.label1.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label1.ForeColor = System.Drawing.SystemColors.Window;
            this.label1.Location = new System.Drawing.Point(191, 10);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(307, 23);
            this.label1.TabIndex = 10;
            this.label1.Text = "Filtro de resultados";
            this.label1.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // dtInicio
            // 
            this.dtInicio.Format = System.Windows.Forms.DateTimePickerFormat.Short;
            this.dtInicio.Location = new System.Drawing.Point(29, 70);
            this.dtInicio.Name = "dtInicio";
            this.dtInicio.Size = new System.Drawing.Size(101, 20);
            this.dtInicio.TabIndex = 44;
            // 
            // dtFin
            // 
            this.dtFin.Format = System.Windows.Forms.DateTimePickerFormat.Short;
            this.dtFin.Location = new System.Drawing.Point(137, 69);
            this.dtFin.Name = "dtFin";
            this.dtFin.Size = new System.Drawing.Size(100, 20);
            this.dtFin.TabIndex = 43;
            // 
            // tbID
            // 
            this.tbID.Location = new System.Drawing.Point(330, 69);
            this.tbID.Name = "tbID";
            this.tbID.Size = new System.Drawing.Size(100, 20);
            this.tbID.TabIndex = 44;
            // 
            // label2
            // 
            this.label2.BackColor = System.Drawing.Color.Transparent;
            this.label2.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label2.ForeColor = System.Drawing.SystemColors.Window;
            this.label2.Location = new System.Drawing.Point(350, 43);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(61, 23);
            this.label2.TabIndex = 45;
            this.label2.Text = "Id";
            this.label2.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // bFiltrar
            // 
            this.bFiltrar.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(128)))), ((int)(((byte)(128)))), ((int)(((byte)(255)))));
            this.bFiltrar.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.bFiltrar.ForeColor = System.Drawing.Color.White;
            this.bFiltrar.Location = new System.Drawing.Point(575, 44);
            this.bFiltrar.Name = "bFiltrar";
            this.bFiltrar.Size = new System.Drawing.Size(87, 46);
            this.bFiltrar.TabIndex = 46;
            this.bFiltrar.Text = "FILTRAR";
            this.bFiltrar.UseVisualStyleBackColor = false;
            this.bFiltrar.Click += new System.EventHandler(this.bFiltrar_Click);
            // 
            // label3
            // 
            this.label3.BackColor = System.Drawing.Color.Transparent;
            this.label3.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label3.ForeColor = System.Drawing.SystemColors.Window;
            this.label3.Location = new System.Drawing.Point(25, 43);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(107, 23);
            this.label3.TabIndex = 47;
            this.label3.Text = "Inicio";
            this.label3.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // label4
            // 
            this.label4.BackColor = System.Drawing.Color.Transparent;
            this.label4.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label4.ForeColor = System.Drawing.SystemColors.Window;
            this.label4.Location = new System.Drawing.Point(130, 43);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(107, 23);
            this.label4.TabIndex = 48;
            this.label4.Text = "Final";
            this.label4.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // cbResultado
            // 
            this.cbResultado.FormattingEnabled = true;
            this.cbResultado.Items.AddRange(new object[] {
            "Ambos",
            "OK",
            "NOK"});
            this.cbResultado.Location = new System.Drawing.Point(454, 69);
            this.cbResultado.Name = "cbResultado";
            this.cbResultado.Size = new System.Drawing.Size(85, 21);
            this.cbResultado.TabIndex = 49;
            // 
            // label5
            // 
            this.label5.BackColor = System.Drawing.Color.Transparent;
            this.label5.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label5.ForeColor = System.Drawing.SystemColors.Window;
            this.label5.Location = new System.Drawing.Point(450, 43);
            this.label5.Name = "label5";
            this.label5.Size = new System.Drawing.Size(96, 23);
            this.label5.TabIndex = 50;
            this.label5.Text = "Resultado";
            this.label5.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // Historico
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(1588, 880);
            this.Controls.Add(this.panel1);
            this.Controls.Add(this.lPagina);
            this.Controls.Add(this.bRecargar);
            this.Controls.Add(this.bActualizar);
            this.Controls.Add(this.panel8);
            this.Controls.Add(this.panel7);
            this.Controls.Add(this.panel9);
            this.Controls.Add(this.panel6);
            this.Controls.Add(this.lInfo);
            this.Controls.Add(this.pAviso);
            this.Controls.Add(this.panel2);
            this.Controls.Add(this.pbInferior);
            this.Controls.Add(this.pbSuperior);
            this.Controls.Add(this.pbCanto);
            this.Controls.Add(this.tablaResultados);
            this.DoubleBuffered = true;
            this.Name = "Historico";
            this.Text = "Historico";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.Historico_FormClosing);
            this.Load += new System.EventHandler(this.Historico_Load);
            this.panel2.ResumeLayout(false);
            this.panel5.ResumeLayout(false);
            this.panel4.ResumeLayout(false);
            this.panel3.ResumeLayout(false);
            this.pAviso.ResumeLayout(false);
            this.panel6.ResumeLayout(false);
            this.panel6.PerformLayout();
            this.panel7.ResumeLayout(false);
            this.panel8.ResumeLayout(false);
            this.panel9.ResumeLayout(false);
            this.panel9.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.tablaResultados)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.pbInferior)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.pbSuperior)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.pbCanto)).EndInit();
            this.panel1.ResumeLayout(false);
            this.panel1.PerformLayout();
            this.ResumeLayout(false);

        }

        #endregion
        private System.Windows.Forms.PictureBox pbSuperior;
        private System.Windows.Forms.PictureBox pbCanto;
        private System.Windows.Forms.PictureBox pbInferior;
        private System.Windows.Forms.Panel panel2;
        private System.Windows.Forms.Button bAbrirCarpeta;
        private System.Windows.Forms.Label lAviso;
        private System.Windows.Forms.Panel panel5;
        private System.Windows.Forms.Button bCancelarModoGuardarMatrices;
        private System.Windows.Forms.Button bConfirmarModoGuardarMatrices;
        private System.Windows.Forms.Panel panel4;
        private System.Windows.Forms.Panel panel3;
        private System.Windows.Forms.Panel pAviso;
        private System.Windows.Forms.Label lInfo;
        private System.Windows.Forms.Button bAva;
        private System.Windows.Forms.Label label6;
        private System.Windows.Forms.TextBox tbIntervalo;
        private System.Windows.Forms.Panel panel6;
        private System.Windows.Forms.Panel panel7;
        private System.Windows.Forms.Label label9;
        private System.Windows.Forms.Panel panel8;
        private System.Windows.Forms.Button bRet;
        private System.Windows.Forms.Label label17;
        private System.Windows.Forms.Button bActualizar;
        public System.Windows.Forms.Timer ActualizarDatos;
        private System.Windows.Forms.Panel panel9;
        private System.Windows.Forms.TextBox tbNumDatos;
        private System.Windows.Forms.Label label18;
        private System.Windows.Forms.Button bRecargar;
        private System.Windows.Forms.Label lPagina;
        private System.Windows.Forms.DataGridView tablaResultados;
        private System.Windows.Forms.Panel panel1;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.TextBox tbID;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.DateTimePicker dtInicio;
        private System.Windows.Forms.DateTimePicker dtFin;
        private System.Windows.Forms.Button bFiltrar;
        private System.Windows.Forms.Label label4;
        private System.Windows.Forms.Label label3;
        private System.Windows.Forms.Label label5;
        private System.Windows.Forms.ComboBox cbResultado;
    }
}