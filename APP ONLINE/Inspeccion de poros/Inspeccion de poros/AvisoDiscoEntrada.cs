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
    public partial class AvisoDiscoEntrada : Form
    {
        public AvisoDiscoEntrada()
        {
            InitializeComponent();
           
            f = (FormMenuPrincipal)Application.OpenForms["FormMenuPrincipal"];
        }

        FormMenuPrincipal f;


        private void bOK_Click(object sender, EventArgs e)
        {

            f.con.lDatosHMI();
            Estados.CogerDiscoEntrada = true;
            f.con.eDatosHMI();
            f.con.lDatosHMI();
            Estados.CogerDiscoEntrada = false;
            f.con.eDatosHMI();


            Close();
        }

        private void ActualizarDatos_Tick(object sender, EventArgs e)
        {
            ActualizarDatos.Stop();

            f.con.lDatosHMI();
            if (!Estados.DeteccionDiscoEntrada)
                this.Close();
            else
                ActualizarDatos.Start();
        }
    }
}
