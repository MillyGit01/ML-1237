#pragma once

#include <QSqlDatabase>

#include "PartSupport.h"

/**
 * @brief
 * Devuelve la fecha de hoy, siendo la hora 00:00:00
 * @return
 */
inline QDateTime currentDateTimeTodayStart() {
	return QDateTime::fromString(QDateTime::currentDateTime().toString("yyyy-MM-dd") + " 00:00:00", "yyyy-MM-dd hh:mm:ss");
}

/**
 * @brief
 * Clase para gestionar las consultas a la bbdd
 */
class DbManager
{
public:
	/**
	 * @brief
	 * Establece la bbdd en la que se realizarán las consultas.
	 * DbManager no gestiona la memoria db.
	 * @param db
	 */
	static void setDatabase(QSqlDatabase *db);
	/**
	 * @brief
	 * Carga de la bbdd la pieza con el id especificado.
	 * @param partId
	 * @return
	 */
	static Part readPart(const int partId);
	/**
	 * @brief
	 * Lee el último disco patrón del lote, o último de la historia si no se especifica lote.
	 * @param currentLotId
	 * @return
	 */
	static Part readLastPatternPart(const int currentLotId = -1);
	/**
	 * @brief
	 * Lee los discos patrón del lote, o todos los que haya presentes en la bbdd.
	 * @param lotId
	 * @return
	 */
	static QList<Part> readPatternParts(const int lotId = -1);
	/**
	 * @brief
	 * Devuelve la variable de producción guardada en la tabla
	 * ProductionVariable de la bbdd
	 * @param variableName
	 * @return
	 */
	static QString readProductionVariable(const QString variableName);
	/**
	 * @brief
	 * Escribe la variable de producción en la tabla prodcution_variables.
	 * Si no está presente se escribe. Si ya lo está se sobreescribe.
	 * de la bbdd.
	 * @param variableName
	 * @param value
	 */
	static void writeProductionVariable(const QString variableName, const QString value);
	/**
	 * @brief
	 * Carga las piezas del lote especificado.
	 * Descarta piezas patrón.
	 * @param lotId
	 * @param lastPart
	 * @param limit
	 * @return Última pieza del lote, se pasa para asignarlo. Ya se le cargan todos los defectos que pueda tener.
	 */
	static QList<Part> readLot(const int lotId, Part &lastPart = nullPart, const int limit = -1);
	static Part nullPart;  // Apaño para no tener que sobrecargar los métodos readLot
	/**
	 * @brief
	 * Carga de la bbdd la lista histórica de lotes
	 * @param begin
	 * @param end
	 * @return
	 */
	static QList<Lot> readLots(const QDateTime begin = QDateTime::currentDateTime().addYears(-100), const QDateTime end = QDateTime::currentDateTime());
	/**
	 * @brief
	 * Mira en la bbbdd el nombre del lote indicado.
	 * @param lotId
	 * @return
	 */
	static QString readLotName(const int lotId);
	/**
	 * @brief
	 * Lee los logs en la franja horaria especificada.
	 * Si no se especifica la franja, devuelve los logs del último mes.
	 * @param begin
	 * @param end
	 * @return
	 */
	static QList<Log> readLogs(const QDateTime begin = QDateTime::currentDateTime().addMonths(-1), const QDateTime end = QDateTime::currentDateTime());
	/**
	 * @brief
	 * Devuelve el número de discos OK del día especificado. Cuenta desde las 00:00
	 * @param begin
	 * @param end
	 * @return
	 */
	static int readOkFromDateTimeInterval(const QDateTime begin = currentDateTimeTodayStart(),
										  const QDateTime end = QDateTime::currentDateTime());
	/**
	 * @brief
	 * Devuelve el número de discos NOK del día especificado. Cuenta desde las 00:00
	 * @param begin
	 * @param end
	 * @return
	 */
	static int readNokFromDateTimeInterval(const QDateTime begin = currentDateTimeTodayStart(),
										   const QDateTime end = QDateTime::currentDateTime());
	/**
	 * @brief
	 * Devuelve el número de discos inspeccionados total del día especificado. Cuenta desde las 00:00
	 * @param begin
	 * @param end
	 * @return
	 */
	static int readTotalFromDateTimeInterval(const QDateTime begin = currentDateTimeTodayStart(),
											 const QDateTime end = QDateTime::currentDateTime());
	/**
	 * @brief
	 * Devuelve el número de discos abortados del día especificado. Cuenta desde las 00:00
	 * @param begin
	 * @param end
	 * @return
	 */
	static int readAbortedFromDateTimeInterval(const QDateTime begin = currentDateTimeTodayStart(),
											   const QDateTime end = QDateTime::currentDateTime());
	/**
	 * @brief
	 * Devuelve el número de piezas OK del lote especificado
	 * @param lotId
	 * @return
	 */
	static int readOkFromLot(const int lotId);
	/**
	 * @brief
	 * Devuelve el número de piezas NOK del lote especificado
	 * @param lotId
	 * @return
	 */
	static int readNokFromLot(const int lotId);
	/**
	 * @brief
	 * Devuelve el número de piezas total del lote especificado
	 * @param lotId
	 * @return
	 */
	static int readTotalFromLot(const int lotId);
	/**
	 * @brief
	 * Devuelve el número de piezas abortadas del lote especificado
	 * @param lotId
	 * @return
	 */
	static int readAbortedFromLot(const int lotId);
	/**
	 * @brief
	 * Escribe la pieza en la bbdd.
	 * Lo asocia al lote actual de producción.
	 * @param part
	 * @return
	 */
	static int writePart(const Part &part);
	/**
	 * @brief
	 * Escribe nuevo log en la bbdd.
	 * @param log
	 */
	static void writeLog(Log log);
	/**
	 * @brief
	 * Inserta nuevo lote en la bbdd. Devuelve el id del lote insertado.
	 * @param lotName Idealmente único, aunque no es obligatorio.
	 * @return Id de lote insertado. Negativo si falla en insertar. -2 si ya había lote con el mismo nombre.
	 */
	static int insertNewLot(const QString lotName);
	/**
	 * @brief
	 * Actualiza el criterio en la bbdd. Busca y sobreescribe.
	 * @param criterion
	 */
	static void updateCriterion(const Criterion &criterion);
	/**
	 * @brief
	 * Lee los criterios para las zonas de escaneo.
	 * @return
	 */
	static QList<Criterion> readCriterions();
	/**
	 * @brief
	 * Genera filas para un informe CSV de piezas y defectos
	 * @param lotId
	 * @return
	 */
	static QStringList generateCsvReportOfPartsAndDefects(const int lotId);

private:
	static QSqlDatabase *db;
	DbManager();
	/**
	 * @brief
	 * Carga de la bbdd la lista de defectos que tiene la pieza con el id especificado.
	 * @param partId
	 * @return
	 */
	static QList<Defect> readDefects(const int partId);
	/**
	 * @brief
	 * Carga de la bbdd la lista de medidas que tiene la pieza con el id especificado.
	 * @param partId
	 * @return
	 */
	static QList<Measurement> readMeasures(const int partId);
	/**
	 * @brief
	 * Actualiza la fecha de inicio y fin del lote especificado.
	 * No actualiza fecha de inicio si ya está escrita.
	 * @param lotId
	 * @param datetime
	 */
	static void updateLotBeginAndEnd(const int lotId, const QDateTime datetime);
	/**
	 * @brief
	 * Escribe los defectos asociados a la pieza indicada.
	 * Asume que la conexión con la bbdd está establecida.
	 * @param partId
	 * @param defects
	 * @return Devuelve el mismo partId si la escritura fue exitosa. -1 si no pudo escribir.
	 */
	static int writePartDefects(int partId, const QList<Defect> &defects);
	/**
	 * @brief
	 * Escribe las medidas asociadas a la pieza indicada
	 * Asume que la conexión con la bbdd está establecida.
	 * @param partId
	 * @param measures
	 * @return Devuelve el mismo partId si la escritura fue exitosa. -1 si no pudo escribir.
	 */
	static int writePartMeasures(int partId, const QList<Measurement> &measures);
};

