using System;
using System.Collections.Generic;
using System.Data;
using System.Data.SqlClient;
using System.Linq;
using System.Threading.Tasks;
using System.Windows.Forms;
using Emgu.CV.Linemod;
using EXEN;
using OpenCvSharp;
using static EXEN.EXEN_Procesamiento;

namespace Inspeccion_de_poros
{
    public class BBDD
    {
        string pathConexion = Environment.MachineName == "DESKTOP-OR2I72T" ?
            "Server=localhost\\SQLEXPRESS;Database=NissanPoros;Trusted_Connection=true;MultipleActiveResultSets=true;TrustServerCertificate=true"
            : 
            "Server=localhost;Database=NissanPoros;Trusted_Connection=true;MultipleActiveResultSets=true;TrustServerCertificate=true";
        public SqlConnection cox;

        public BBDD() { }

        public bool AbrirConexion()
        {
            try
            {
                cox = new SqlConnection(pathConexion);
                cox.Open();
                return true;
            }
            catch
            {
                return false;
            }

        }

#if !OFFLINE
        public void LeerEstadoMaquina()
        {
            if (cox.State == System.Data.ConnectionState.Open)
            {

                FormMenuPrincipal f = Application.OpenForms["FormMenuPrincipal"] as FormMenuPrincipal;

                SqlCommand cmd = new SqlCommand("SELECT BypassE1, FechaResetContadorE1, ContadorDiscosE1, ContadorRechazosE1, " +
                    "BypassE2, FechaResetContadorE2, ContadorDiscosE2, ContadorRechazosE2, VelGiroManE1, VelGiroManE2, " +
                    "ModoGuardadoMatrices, RecetaActual, TiempoSatRechazo FROM EstadoMaquina WHERE Id = 1", cox);

                try
                {
                    SqlDataReader reader = cmd.ExecuteReader();
                    if (reader.Read())
                    {
                        f.con.lDatosHMI();

                        Estados.BypassEstacion1 = (bool)reader["BypassE1"];
                        FechaResetContador_E1 = (DateTime)reader["FechaResetContadorE1"];
                        NumDiscosAnalizados_E1 = (int)reader["ContadorDiscosE1"];
                        NumDiscosRechazados_E1 = (int)reader["ContadorRechazosE1"];

                        Estados.BypassEstacion2 = (bool)reader["BypassE2"];
                        FechaResetContador_E2 = (DateTime)reader["FechaResetContadorE2"];
                        NumDiscosAnalizados_E2 = (int)reader["ContadorDiscosE2"];
                        NumDiscosRechazados_E2 = (int)reader["ContadorRechazosE2"];

                        Estados.VelocidadGiroE1_man = Convert.ToInt16(reader["VelGiroManE1"]);
                        Estados.VelocidadGiroE2_man = Convert.ToInt16(reader["VelGiroManE2"]);

                        ModoGuardadoMatrices = (int)reader["ModoGuardadoMatrices"];
                        Estados.Receta = Convert.ToUInt16(reader["RecetaActual"]);
                        Estados.TiempoRechazoSaturado = Convert.ToUInt16(reader["TiempoSatRechazo"]);

                        f.con.eDatosHMI();
                    }
                }
                catch (SqlException ex)
                {
                    aux.AnadirAlarma("Ocurrió un problema leyendo el estado de la máquina de la BBDD: " + ex.Message);
                }
            }
            else
                AbrirConexion();
        }

        public void ActualizarEstadoMaquina()
        {
            if (cox.State == System.Data.ConnectionState.Open)
            {
                try
                {
                    FormMenuPrincipal f = Application.OpenForms["FormMenuPrincipal"] as FormMenuPrincipal;

                    SqlCommand cmd = new SqlCommand("SELECT BypassE1 FROM EstadoMaquina WHERE Id = 1", cox);


                    SqlDataReader reader = cmd.ExecuteReader();
                    f.con.lDatosHMI();
                    // Existe la entrada
                    if (reader.Read())
                    {
                        cmd = new SqlCommand("UPDATE EstadoMaquina SET BypassE1 = @2, FechaResetContadorE1 = @3, " +
                            "ContadorDiscosE1 = @4, ContadorRechazosE1 = @5, BypassE2 = @6, FechaResetContadorE2 = @7, " +
                            "ContadorDiscosE2 = @8, ContadorRechazosE2 = @9, VelGiroManE1 = @10, VelGiroManE2 = @11, " +
                            "ModoGuardadoMatrices = @12, RecetaActual = @13, TiempoSatRechazo = @14 WHERE Id = 1", cox);

                        cmd.Parameters.AddWithValue("@2", Estados.BypassEstacion1);
                        if (FechaResetContador_E1 == new DateTime())
                            FechaResetContador_E1 = DateTime.Now;
                        cmd.Parameters.AddWithValue("@3", FechaResetContador_E1);
                        cmd.Parameters.AddWithValue("@4", NumDiscosAnalizados_E1);
                        cmd.Parameters.AddWithValue("@5", NumDiscosRechazados_E1);
                        cmd.Parameters.AddWithValue("@6", Estados.BypassEstacion2);
                        if (FechaResetContador_E2 == new DateTime())
                            FechaResetContador_E2 = DateTime.Now;
                        cmd.Parameters.AddWithValue("@7", FechaResetContador_E2);
                        cmd.Parameters.AddWithValue("@8", NumDiscosAnalizados_E2);
                        cmd.Parameters.AddWithValue("@9", NumDiscosRechazados_E2);
                        cmd.Parameters.AddWithValue("@10", Estados.VelocidadGiroE1_man);
                        cmd.Parameters.AddWithValue("@11", Estados.VelocidadGiroE2_man);
                        cmd.Parameters.AddWithValue("@12", ModoGuardadoMatrices);
                        cmd.Parameters.AddWithValue("@13", (int)Estados.Receta);
                        if (Estados.TiempoRechazoSaturado < 3500)
                        {
                            f.con.lDatosHMI();
                            Estados.TiempoRechazoSaturado = 3500;
                            f.con.eDatosHMI();
                        }
                        cmd.Parameters.AddWithValue("@14", (int)Estados.TiempoRechazoSaturado);

                        cmd.ExecuteNonQuery();
                    }
                    // No existe la enarda
                    else
                    {
                        cmd = new SqlCommand("INSERT INTO EstadoMaquina (BypassE1, FechaResetContadorE1, ContadorDiscosE1, " +
                            "ContadorRechazosE1, BypassE2, FechaResetContadorE2, ContadorDiscosE2, ContadorRechazosE2, " +
                            "VelGiroManE1, VelGiroAutoE1, VelGiroManE2, VelGiroAutoE2, ModoGuardadoMatrices, RecetaActual, TiempoSatRechazo) VALUES " +
                            "(@2, @3, @4, @5, @6, @7, @8, @9, @10, @11, @12, @13, @14, @15, @16)", cox);

                        cmd.Parameters.AddWithValue("@2", Estados.BypassEstacion1);
                        if (FechaResetContador_E1 == new DateTime())
                            FechaResetContador_E1 = DateTime.Now;
                        cmd.Parameters.AddWithValue("@3", FechaResetContador_E1);
                        cmd.Parameters.AddWithValue("@4", NumDiscosAnalizados_E1);
                        cmd.Parameters.AddWithValue("@5", NumDiscosRechazados_E1);
                        cmd.Parameters.AddWithValue("@6", Estados.BypassEstacion2);
                        if (FechaResetContador_E2 == new DateTime())
                            FechaResetContador_E2 = DateTime.Now;
                        cmd.Parameters.AddWithValue("@7", FechaResetContador_E2);
                        cmd.Parameters.AddWithValue("@8", NumDiscosAnalizados_E2);
                        cmd.Parameters.AddWithValue("@9", NumDiscosRechazados_E2);
                        cmd.Parameters.AddWithValue("@10", Estados.VelocidadGiroE1_man);
                        cmd.Parameters.AddWithValue("@11", Estados.VelocidadGiroE1_auto);
                        cmd.Parameters.AddWithValue("@12", Estados.VelocidadGiroE2_man);
                        cmd.Parameters.AddWithValue("@13", Estados.VelocidadGiroE2_auto);
                        cmd.Parameters.AddWithValue("@14", ModoGuardadoMatrices);
                        cmd.Parameters.AddWithValue("@15", (int)Estados.Receta);
                        if (Estados.TiempoRechazoSaturado < 3500)
                        {
                            f.con.lDatosHMI();
                            Estados.TiempoRechazoSaturado = 3500;
                            f.con.eDatosHMI();
                        }
                        cmd.Parameters.AddWithValue("@16", (int)Estados.TiempoRechazoSaturado);

                        cmd.ExecuteNonQuery();
                    }
                }
                catch (SqlException ex)
                {
                    aux.AnadirAlarma("Ocurrió un problema actualizando datos de la máquina en la BBDD: " + ex.Message);
                }
                catch (InvalidOperationException ex)
                {
                    aux.AnadirAlarma("Ocurrió un problema actualizando datos de la máquina en la BBDD: " + ex.Message);
                }
            }
            else
                AbrirConexion();
        }

#endif

        public object LeerDato(string tabla, string columna, string identificador, object valorIdentificador)
        {
            if (cox.State == System.Data.ConnectionState.Open)
            {
                try
                {
                    SqlCommand cmd = new SqlCommand("SELECT " + columna + " FROM " + tabla + " WHERE " +
                        identificador + " = " + valorIdentificador.ToString(), cox);
                    SqlDataReader reader = cmd.ExecuteReader();

                    if (reader.Read())
                    {
                        return reader[columna];
                    }

                    aux.AnadirAlarma("No se encontró el dato de tabla = " + tabla + ", col = " + columna +
                        ", identif = " + identificador + ", valorIdent = " + valorIdentificador.ToString());

                    return null;
                }
                catch (SqlException ex)
                {
                    aux.AnadirAlarma("Ocurrió un problema leyendo de la BBDD (tabla = " + tabla + 
                        ", col = " + columna + ": " + ex.Message);
                    return null;
                }
            }
            else
                return null;
        }
        
        public object LeerDato(string tabla, string columna, string[] identificador, object[] valorIdentificador)
        {
            if (cox.State == System.Data.ConnectionState.Open)
            {
                try
                {
                    string comando = "SELECT " + columna + " FROM " + tabla + " WHERE " +
                            identificador[0] + " = " + valorIdentificador[0].ToString();
                    for (int i = 1; i < identificador.Length && i < valorIdentificador.Length; i++)
                        comando += " AND " + identificador[i] + " = " + valorIdentificador[i].ToString();


                    SqlCommand cmd = new SqlCommand(comando, cox);

                    SqlDataReader reader = cmd.ExecuteReader();

                    if (reader.Read())
                    {
                        return reader[columna];
                    }


                    string texto = "No se encontró el dato de tabla = " + tabla + ", col = " + columna +
                        ", identif = {";
                    for (int i = 0; i < identificador.Length; i++)
                        texto += identificador[i] + ", ";
                    texto = texto.Remove(texto.Length - 2, 2);
                    texto += " }, valorIdent = {";
                    for (int i = 0; i < valorIdentificador.Length; i++)
                        texto += valorIdentificador[i] + ", ";
                    texto = texto.Remove(texto.Length - 2, 2);
                    texto += " }";
                    aux.AnadirAlarma(texto);

                    return null;
                }
                catch (SqlException ex)
                {
                    string texto = "Ocurrió un problema leyendo en la BBDD: tabla = " + tabla + ", col = " + columna +
                        ", identif = {";
                    for (int i = 0; i < identificador.Length; i++)
                        texto += identificador[i] + ", ";
                    texto = texto.Remove(texto.Length - 2, 2);
                    texto += " }, valorIdent = {";
                    for (int i = 0; i < valorIdentificador.Length; i++)
                        texto += valorIdentificador[i] + ", ";
                    texto = texto.Remove(texto.Length - 2, 2);
                    texto += " }: " + ex.Message;
                    aux.AnadirAlarma(texto);

                    return null;
                }
            }
            else
                return null;
        }

        public void EscribirDato(string tabla, string columna, string[] identificador, object[] valorIdentificador, object valor)
        {
            if (cox.State == System.Data.ConnectionState.Open)
            {
                new Task(() =>
                {
                    try
                    {
                        string comando = "UPDATE " + tabla + " SET " + columna + " = @p WHERE " +
                            identificador[0] + " = " + valorIdentificador[0].ToString();
                        for (int i = 1; i < identificador.Length && i < valorIdentificador.Length; i++)
                            comando += " AND " + identificador[i] + " = " + valorIdentificador[i].ToString();

                        SqlCommand cmd = new SqlCommand(comando, cox);

                        cmd.Parameters.AddWithValue("@p", valor);

                        cmd.ExecuteNonQuery();
                    }
                    catch (SqlException ex)
                    {
                        string texto = "Ocurrió un problema escribiendo en la BBDD: tabla = " + tabla + ", col = " + columna +
                            ", identif = {";
                        for (int i = 0; i < identificador.Length; i++)
                            texto += identificador[i] + ", ";
                        texto.Remove(texto.Length - 2, 2);
                        texto += " }, valorIdent = {";
                        for (int i = 0; i < valorIdentificador.Length; i++)
                            texto += valorIdentificador[i] + ", ";
                        texto.Remove(texto.Length - 2, 2);
                        texto += " }: " + ex.Message;
                        aux.AnadirAlarma(texto);
                    }
                }).Start();
            }
        }
        
        public void EscribirDato(string tabla, string columna, string identificador, object valorIdentificador, object valor)
        {
            if (cox.State == System.Data.ConnectionState.Open)
            {
                new Task(() =>
            {
                try
                {
                    SqlCommand cmd = new SqlCommand("UPDATE " + tabla + " SET " + columna + " = @p WHERE " +
                        identificador + " = " + valorIdentificador.ToString(), cox);

                    cmd.Parameters.AddWithValue("@p", valor);

                    cmd.ExecuteNonQuery();
                }
                catch (SqlException ex)
                {
                    aux.AnadirAlarma("Ocurrió un problema escribiendo en la BBDD (tabla = " + tabla + ", col = " + columna +
                        ", identif = " + identificador + ", valorIdent = " + valorIdentificador.ToString() + ": " + ex.Message);
                }
            }).Start();
            }
        }

        public string SerializarDatos(double[] array)
        {
            if (array == null)
                return "";
            else
                return string.Join(";", array);
        }

        public string SerializarDefectos(defecto[] array)
        {
            if (array == null)
                return "";
            else
            {
                string[] mnsj = new string[array.Length];
                for (int i = 0; i < array.Length; i++)
                {
                    mnsj[i] += array[i].Perfilometro.ToString();
                    mnsj[i] += ";";
                    mnsj[i] += array[i].ROI.ToString();
                    mnsj[i] += ";";
                    mnsj[i] += array[i].Valido.ToString();
                    mnsj[i] += ";";
                    mnsj[i] += array[i].diam.ToString();
                    mnsj[i] += ";";
                    mnsj[i] += array[i].prof.ToString();
                }
                return string.Join("|", mnsj);
            }
        }

        public double[] DeserializarDatos(string str)
        {
            if (str == null)
                return new double[0];
            else
                return str.Split(';').Select(double.Parse).ToArray();
        }

        public defecto[] DeserializarDefectos(string str)
        {
            if (str == null || str == "")
                return new defecto[0];
            else
            {
                defecto[] def = new defecto[0];
                string[] mnsj = str.Split('|').ToArray();
                for (int i = 0; i < mnsj.Length; i++)
                {
                    def = def.Append(new defecto()).ToArray();
                    string[] data = mnsj[i].Split(';').ToArray();
                    def[i].Perfilometro = Convert.ToInt32(data[0]);
                    def[i].ROI = Convert.ToInt32(data[1]);
                    def[i].Valido = data[2] == "True" ? true : false;
                    def[i].diam = Convert.ToSingle(data[3]);
                    def[i].prof = Convert.ToSingle(data[4]);
                }
                return def;
            }
        }

        public List<Resultados> ObtenerEntradasRecientes(string tableName, int inicio, int cantidad)
        {
            if (cox.State == ConnectionState.Open)
            {
                try
                {
                    List <Resultados> resultados = new List<Resultados>();
                    SqlCommand cmd = new SqlCommand($@"
                        SELECT *
                        FROM [{tableName}]
                        ORDER BY [Fecha] DESC
                        OFFSET @inicio ROWS
                        FETCH NEXT @cantidad ROWS ONLY", cox);
                    cmd.Parameters.AddWithValue("@inicio", inicio);
                    cmd.Parameters.AddWithValue("@cantidad", cantidad);
                    SqlDataReader reader = cmd.ExecuteReader();

                    int i = -1;
                    for (i = 0; reader.Read() == true && i < cantidad; i++)
                    {
                        Resultados res_aux = new Resultados
                        {
                            ID = Convert.ToInt32(reader["ID"]),
                            fecha = (DateTime)reader["Fecha"],
                            DiscoRes = reader["Resultado"] != DBNull.Value ? (string)reader["Resultado"] == "OK" ? resultadoDisco.OK : resultadoDisco.NOK : 0,
                            DiamIntRes = reader["DiamInt_resultado"] != DBNull.Value ? (string)reader["DiamInt_resultado"] == "OK" ? resultadoDiam.OK : (string)reader["DiamInt_resultado"] == "DiamNOK" ? resultadoDiam.DiamNOK : (string)reader["DiamInt_resultado"] == "Excentrico" ? resultadoDiam.Excentrico : resultadoDiam.DiamNOK_y_Excent: 0,
                            DiamExtRes = reader["DiamExt_resultado"] != DBNull.Value ? (string)reader["DiamExt_resultado"] == "OK" ? resultadoDiam.OK : (string)reader["DiamExt_resultado"] == "DiamNOK" ? resultadoDiam.DiamNOK : (string)reader["DiamExt_resultado"] == "Excentrico" ? resultadoDiam.Excentrico : resultadoDiam.DiamNOK_y_Excent: 0,
                            CantInfRes = reader["CantoInf_resultado"] != DBNull.Value ? (string)reader["CantoInf_resultado"] == "OK" ? resultadoCantos.OK : (string)reader["CantoInf_resultado"] == "Exceso_Material" ? resultadoCantos.Exceso_Material : resultadoCantos.Defecto_Material: 0,
                            CantSupRes = reader["CantoSup_resultado"] != DBNull.Value ? (string)reader["CantoSup_resultado"] == "OK" ? resultadoCantos.OK : (string)reader["CantoSup_resultado"] == "Exceso_Material" ? resultadoCantos.Exceso_Material : resultadoCantos.Defecto_Material: 0,
                            PorosRes = reader["Poros_resultado"] != DBNull.Value ? (string)reader["Poros_resultado"] == "OK" ? resultadoPoros.OK : (string)reader["Poros_resultado"] == "NOK" ? resultadoPoros.NOK : (string)reader["Poros_resultado"] == "NumDefectosExcedido" ? resultadoPoros.NumDefectosExcedido : resultadoPoros.DefectosCerca: 0,
                            
                        };
                        if (reader["Poros"] != DBNull.Value)
                            res_aux.defectos = DeserializarDefectos((string)reader["Poros"]);
                        res_aux.TalInf.result = reader["TalInf_resultado"] != DBNull.Value ? (string)reader["TalInf_resultado"] == "OK" ? resultTal.OK : (string)reader["TalInf_resultado"] == "Numero_NOK" ? resultTal.Numero_NOK : (string)reader["TalInf_resultado"] == "Excentricidad_NOK" ? resultTal.Excentricidad_NOK : (string)reader["TalInf_resultado"] == "Distancia_NOK" ? resultTal.Distancia_NOK : (string)reader["TalInf_resultado"] == "Circularidad_NOK" ? resultTal.Circularidad_NOK : (string)reader["TalInf_resultado"] == "Diametro_NOK" ? resultTal.Diametro_NOK : resultTal.Avellanado_NOK: 0;
                        res_aux.TalSup.result = reader["TalSup_resultado"] != DBNull.Value ? (string)reader["TalSup_resultado"] == "OK" ? resultTal.OK : (string)reader["TalInf_resultado"] == "Numero_NOK" ? resultTal.Numero_NOK : (string)reader["TalInf_resultado"] == "Excentricidad_NOK" ? resultTal.Excentricidad_NOK : (string)reader["TalInf_resultado"] == "Distancia_NOK" ? resultTal.Distancia_NOK : (string)reader["TalInf_resultado"] == "Circularidad_NOK" ? resultTal.Circularidad_NOK : (string)reader["TalInf_resultado"] == "Diametro_NOK" ? resultTal.Diametro_NOK : resultTal.Avellanado_NOK: 0;

                        resultados.Add(res_aux);                
                    }

                    if (resultados.Count == 0)
                    {
                        aux.AnadirAlarma("No se encontraron datos recientes en la BBDD (tabla = " + tableName + ")");
                        return null;
                    }
                    else
                    {
                        resultados.Reverse();
                        return resultados;
                    }
                }
                catch (Exception ex)
                {
                    aux.AnadirAlarma("Ocurrió un problema leyendo datos recientes de la BBDD (tabla = " + tableName +
                        "): " + ex.Message);
                    return null;
                }
            }
            else
                return null;
        }
        
        public List<Resultados> ObtenerEntradasRecientes(string tableName, int cantidad)
        {
            return ObtenerEntradasRecientes(tableName, 0, cantidad);
        }

        public void ExportarBBDD()
        {
            try
            {
                string path = aux.pathParametrizaciones + "\\Exportacion_"
                        + DateTime.Now.Year.ToString("0000") + DateTime.Now.Month.ToString("00") + DateTime.Now.Day.ToString("00") + "_"
                        + DateTime.Now.Hour.ToString("00") + DateTime.Now.Minute.ToString("00") + DateTime.Now.Second.ToString("00") + ".bak";

                // Comando SQL para realizar el respaldo
                string backupQuery = $@"
                        BACKUP DATABASE [NissanPoros] 
                        TO DISK = '{path}'";

                // Ejecutar el comando SQL
                using (SqlCommand command = new SqlCommand(backupQuery, cox))
                {
                    command.ExecuteNonQuery();
                }

                aux.AnadirAlarma("Exportación realizada con éxito.");
            }
            catch (Exception ex)
            {
                aux.AnadirAlarma($"Ocurrió un error durante la exportación: {ex.Message}");
            }
        }

        public void ImportarBBDD()
        {
            try
            {
                aux.AnadirAlarma("Se inicia la importación de parámetros, la apliación se bloquerá.");


                // Configurar OpenFileDialog
                using (OpenFileDialog openFileDialog = new OpenFileDialog())
                {
                    openFileDialog.InitialDirectory = aux.pathParametrizaciones;
                    openFileDialog.Filter = "Archivo de respaldo SQL|*.bak";
                    openFileDialog.Title = "Seleccionar Respaldo de la Base de Datos";

                    if (openFileDialog.ShowDialog() == DialogResult.OK)
                    {
                        // Obtener la ruta del archivo seleccionado por el usuario
                        string backupFilePath = openFileDialog.FileName;

                        // Nombre de la base de datos que se va a restaurar
                        string databaseName = "NissanPoros";

                        // Comando SQL para restaurar la base de datos
                        string restoreQuery = $@"
                            USE master;
                            ALTER DATABASE [{databaseName}] SET SINGLE_USER WITH ROLLBACK IMMEDIATE;
                            RESTORE DATABASE [{databaseName}] FROM DISK = '{backupFilePath}' WITH REPLACE;
                            ALTER DATABASE [{databaseName}] SET MULTI_USER;";

                        // Ejecutar el comando SQL
                        using (SqlCommand command = new SqlCommand(restoreQuery, cox))
                        {
                            command.ExecuteNonQuery();
                        }

                        aux.AnadirAlarma("Importación completada con éxito.");
                    }
                }
            }
            catch (Exception ex)
            {
                aux.AnadirAlarma($"Ocurrió un error durante la importación: {ex.Message}");
            }
        }

        public int ContarFilasEnTabla(string tableName)
        {
            // Validar nombre de tabla para evitar inyección SQL
            if (string.IsNullOrWhiteSpace(tableName))
                aux.AnadirAlarma("Nombre de tabla no válido consultando filas: " + tableName);

            string query = $"SELECT COUNT(*) FROM [{tableName}]";

            SqlCommand cmd = new SqlCommand(query, cox);

            int count = (int)cmd.ExecuteScalar();

            return count;
        }

        public defecto[] GetDefectosPorIDAnalisisActual(int id)
        {
            SqlCommand cmd = new SqlCommand(@"
                SELECT Poros 
                FROM AnalisisActual 
                WHERE ID = @ID", cox);
            cmd.Parameters.AddWithValue("@ID", id);
            object resultado = cmd.ExecuteScalar();

            // Si no se encuentra o es NULL en SQL, devolvemos null
            if (resultado == null || resultado == DBNull.Value)
                return null;

            return DeserializarDefectos((string)resultado);
        }
    }
}
