#include "DbManager.h"

#include <QSqlQuery>
#include <QSqlError>

#include <03-DSIplusUtil/LogCompose.h>

#include "RemoteInterfaceNissanSupport.h"

QSqlDatabase *DbManager::db = nullptr;
Part DbManager::nullPart = Part();
constexpr auto defaultDateTimeText = "-";

void DbManager::setDatabase(QSqlDatabase *db)
{
	DbManager::db = db;
}

Part DbManager::readPart(const int partId)
{
	Part part;
	if (DbManager::db->open()) {
		QSqlQuery qPart (*DbManager::db);
		qPart.prepare("SELECT "
						"part_id,"
						"part_datetime,"
						"lot_name,"
						"part_reference_name,"
						"part_description,"
						"part_repeated,"
						"part_aborted,"
						"part_result,"
						"part_pattern "
					  "FROM Part "
					  "INNER JOIN Lot USING (lot_id) "
					  "WHERE part_id = :part_id");
		qPart.bindValue(":part_id", partId);
		if (qPart.exec()) {
			if (qPart.next()) {
				part.partId = qPart.value("part_id").toInt();
				part.datetime = qPart.value("part_datetime").toDateTime();
				part.reference = qPart.value("part_reference_name").toString();
				part.description = qPart.value("part_description").toString();
				part.lotName = qPart.value("lot_name").toString();
				part.ok = qPart.value("part_result").toBool();
				part.repeated = qPart.value("part_repeated").toBool();
				part.aborted = qPart.value("part_aborted").toBool();
				part.pattern = qPart.value("part_pattern").toBool();
				part.defects = DbManager::readDefects(partId);
				part.measurements = DbManager::readMeasures(partId);

				/*if (part.pattern == false)*/ {
					// Cargamos el número de pieza dentro del lote
					QSqlQuery qNumber (*DbManager::db);
					qNumber.prepare("SELECT part_number FROM PartView WHERE part_id = :part_id");
					qNumber.bindValue(":part_id", partId);
					if (qNumber.exec()) {
						if (qNumber.next()) {
							part.number = qNumber.value("part_number").toInt();
						} else {
							DSI_LOG_ERROR(TR("Se debería haber encontrado un número para la pieza con id '%1'").arg(partId));
						}
					} else {
						DSI_LOG_ERROR(TR("No se pudo seleccionar el número de la pieza con id '%1'").arg(partId));
						qDebug() << qNumber.lastError();
					}
				}
			} else {
				DSI_LOG_ERROR(TR("No se pudo seleccionar la pieza con id '%1'").arg(partId));
				qDebug() << qPart.lastError();
			}
		} else {
			DSI_LOG_ERROR(TR("No se puede leer la pieza con part_id '%1'").arg(partId));
			qDebug() << qPart.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
	return part;
}

Part DbManager::readLastPatternPart(const int currentLotId)
{
	Part part;
	if (DbManager::db->open()) {
		QSqlQuery qPartId (*DbManager::db);
		if (currentLotId > 0) {
			qPartId.prepare("SELECT "
							"part_id "
							"FROM Part "
							"WHERE lot_id = :lot_id AND part_pattern = 1 "
							"ORDER BY part_datetime DESC "
							"LIMIT 1");
			qPartId.bindValue(":lot_id", currentLotId);
		} else {
			qPartId.prepare("SELECT "
							"part_id "
							"FROM Part "
							"WHERE part_pattern = 1 "
							"ORDER BY part_datetime DESC "
							"LIMIT 1");
		}

		if (qPartId.exec()) {
			if (qPartId.next()) {
				const int partId = qPartId.value("part_id").toInt();
				part = DbManager::readPart(partId);
			} else {
				// No existe una pieza pattern dentro del lote o del histórico de piezas.
			}
		} else {
			DSI_LOG_ERROR(TR("No se puede ver el último part_id de las piezas pattern. currentLotId: '%1'").arg(currentLotId));
			qDebug() << qPartId.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
	return part;
}

QList<Part> DbManager::readPatternParts(const int lotId)
{
	QList<Part> parts;

	if (DbManager::db->open()) {
		QSqlQuery qSelect (*DbManager::db);
		if (lotId > 0) {
			qSelect.prepare("SELECT "
								"part_id,"
								"part_datetime,"
								"lot_name,"
								"part_reference_name,"
								"part_description,"
								"part_repeated,"
								"part_aborted,"
								"part_result "
							"FROM PartView "
							"INNER JOIN Lot USING (lot_id) "
							"WHERE lot_id = :lot_id AND part_pattern = 1 "
							"ORDER BY part_datetime DESC");
			qSelect.bindValue(":lot_id", lotId);
		} else {
			qSelect.prepare("SELECT "
								"part_id,"
								"part_datetime,"
								"lot_name,"
								"part_reference_name,"
								"part_description,"
								"part_repeated,"
								"part_aborted,"
								"part_result "
							"FROM Part "
							"INNER JOIN Lot USING (lot_id) "
							"WHERE part_pattern = 1 "
							"ORDER BY part_datetime DESC");
		}
		if (qSelect.exec()) {
			while (qSelect.next()) {
				Part part;
				part.partId = qSelect.value("part_id").toInt();
				part.number = 0;  // Pieza patrón no debería tener número
				part.datetime = qSelect.value("part_datetime").toDateTime();
				part.lotName = qSelect.value("lot_name").toString();
				part.reference = qSelect.value("part_reference_name").toString();
				part.description = qSelect.value("part_description").toString();
				part.repeated = qSelect.value("part_repeated").toBool();
				part.aborted = qSelect.value("part_aborted").toBool();
				part.ok = qSelect.value("part_result").toBool();

				parts << part;
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudieron seleccionar las piezas patrón con el lot_id '%1'").arg(lotId));
			qDebug() << qSelect.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}

	return parts;
}

QString DbManager::readProductionVariable(const QString variableName)
{
	if (DbManager::db->open()) {
		QSqlQuery q1 (*DbManager::db);
		q1.prepare("SELECT value "
				   "FROM ProductionVariable "
				   "WHERE variable=:variable");
		q1.bindValue(":variable", variableName);
		q1.exec();
		if (q1.next()) {
			return q1.value("value").toString();
		} else {
			DSI_LOG_ERROR(TR("No se pudo leer la variable de producción %1").arg(variableName));
			qDebug() << q1.lastError();
			return "";
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
		return "";
	}
}

void DbManager::writeProductionVariable(const QString variableName, const QString value)
{
	if (DbManager::db->open()) {
		QSqlQuery qUpdate (*DbManager::db);
		qUpdate.prepare("UPDATE ProductionVariable "
						"SET value = :value "
						"WHERE variable = :variable");
		qUpdate.bindValue(":value", value);
		qUpdate.bindValue(":variable", variableName);
		if (!qUpdate.exec()) {
			DSI_LOG_ERROR(TR("No se pudo actualizar la variable %1 = %2 en la tabla ProductionVariable").arg(variableName, value));
			qDebug() << qUpdate.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
}

QList<Part> DbManager::readLot(const int lotId, Part &lastPart, const int limit)
{
	QList<Part> parts;

	if (DbManager::db->open()) {
		QSqlQuery qSelect (*DbManager::db);
		qSelect.prepare("SELECT "
							"part_id,"
							"part_datetime,"
							"lot_name,"
							"part_number,"
							"part_reference_name,"
							"part_description,"
							"part_repeated,"
							"part_aborted,"
							"part_result,"
							"part_pattern "
						"FROM PartView "
						"INNER JOIN Lot USING (lot_id) "
						"WHERE lot_id = :lot_id "
//						"AND part_pattern = 0 "  // 20220307 Miguel: Queda comentado, se leen todas las piezas
						"ORDER BY part_number ASC");
		qSelect.bindValue(":lot_id", lotId);
		if (qSelect.exec()) {
			while (qSelect.next()) {
				Part part;
				part.partId = qSelect.value("part_id").toInt();
				part.number = qSelect.value("part_number").toInt();
				part.datetime = qSelect.value("part_datetime").toDateTime();
				part.lotName = qSelect.value("lot_name").toString();
				part.reference = qSelect.value("part_reference_name").toString();
				part.description = qSelect.value("part_description").toString();
				part.repeated = qSelect.value("part_repeated").toBool();
				part.aborted = qSelect.value("part_aborted").toBool();
				part.ok = qSelect.value("part_result").toBool();
				part.pattern = qSelect.value("part_pattern").toBool();

				parts << part;
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudieron seleccionar las piezas del lote con lot_id %1").arg(lotId));
			qDebug() << qSelect.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}

	// Asignamos la última pieza del lote, ya con los defectos cargados
	lastPart = parts.isEmpty() ? Part() : DbManager::readPart(parts.last().partId);
	if (limit != -1)
	{
		if (parts.size() < limit)
		{
			return parts;
		}
		else
		{
			return parts.mid(parts.size() - limit);  // Optimización para no enviar tantas piezas
		}
	}
	return parts;
}

QList<Lot> DbManager::readLots(const QDateTime begin, const QDateTime end)
{
	QList<Lot> lots;

	if (DbManager::db->open()) {
		QSqlQuery qSelect (*DbManager::db);
		// Con la siguiente consulta no se muestran los lotes sin piezas
		qSelect.prepare("SELECT "
							"lot_id,"
							"lot_name,"
							"lot_description,"
							"lot_begin,"
							"lot_end,"
							"SUM (CASE Part.part_result WHEN 0 THEN 1 ELSE 0 END) AS TotalNOK,"
							"SUM (CASE Part.part_result WHEN 1 THEN 1 ELSE 0 END) AS TotalOK,"
							"SUM (CASE Part.part_aborted WHEN 1 THEN 1 ELSE 0 END) AS TotalAborted,"
							"COUNT (Part.part_id) AS Total "
						"FROM Lot "
						"INNER JOIN Part USING (lot_id) "
						"WHERE lot_begin BETWEEN :begin AND :end "
						"GROUP BY lot_id "
						"ORDER BY Part.part_datetime DESC");
		qSelect.bindValue(":begin", begin.toString(DATETIME_FORMAT));
		qSelect.bindValue(":end", end.toString(DATETIME_FORMAT));

		if (qSelect.exec()) {
			while (qSelect.next()) {
				Lot lot;
				lot.lotId = qSelect.value("lot_id").toInt();
				lot.lotName = qSelect.value("lot_name").toString();
				lot.lotDescription = qSelect.value("lot_description").toString();
				lot.lotBeginDatetime = qSelect.value("lot_begin").toDateTime();
				lot.lotEndDatetime = qSelect.value("lot_end").toDateTime();
				lot.totalNOK = qSelect.value("TotalNOK").toInt();
				lot.totalOK = qSelect.value("TotalOK").toInt();
				lot.totalAborted = qSelect.value("TotalAborted").toInt();
				lot.total = qSelect.value("Total").toInt();

				lots << lot;
			}
		} else {
			DSI_LOG_ERROR(TR("No se han podido leer los lotes de la bbdd"));
			qDebug() << qSelect.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}

	return lots;
}

QString DbManager::readLotName(const int lotId)
{
	QString lotName = "";
	if (DbManager::db->open()) {
		QSqlQuery q (*DbManager::db);
		q.prepare("SELECT lot_name FROM Lot WHERE lot_id=:lot_id");
		q.bindValue(":lot_id", lotId);
		q.exec();
		if (q.next()) {
			lotName = q.value("lot_name").toString();
		} else {
			DSI_LOG_ERROR(TR("No se pudo encontrar el lot_name para el lote con lot_id %1").arg(lotId));
			qDebug() << q.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
	return lotName;
}

QList<Log> DbManager::readLogs(const QDateTime begin, const QDateTime end)
{
	const QString beginStr = begin.toString(DATETIME_FORMAT);
	const QString endStr = end.toString(DATETIME_FORMAT);
	QList<Log> logs;

	if (DbManager::db->open()) {
		QSqlQuery qSelect (*DbManager::db);
		qSelect.prepare("SELECT "
							"log_register_name,"
							"log_line,"
							"log_datetime "
						"FROM Log "
						"INNER JOIN LogRegister USING (log_register_id) "
						"WHERE log_datetime BETWEEN :begin AND :end "
						"ORDER BY log_datetime ASC");
		qSelect.bindValue(":begin", beginStr);
		qSelect.bindValue(":end", endStr);

		if (qSelect.exec()) {
			while (qSelect.next()) {
				Log log;
				log.type = qSelect.value("log_register_name").toString();
				log.logMessage = qSelect.value("log_line").toString();
				log.datetime = qSelect.value("log_datetime").toDateTime();
				logs << log;
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudieron seleccionar los últimos logs entre '%1' y '%2'").arg(beginStr, endStr));
			qDebug() << qSelect.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}

	return logs;
}

int DbManager::readOkFromDateTimeInterval(const QDateTime begin, const QDateTime end)
{
	int totalOk = 0;

	if (begin > end) {
		DSI_LOG_ERROR(__PRETTY_FUNCTION__ + TR(" begin > end"));
		return 0;
	}

	const QString beginStr = begin.toString(DATETIME_FORMAT);
	const QString endStr = end.toString(DATETIME_FORMAT);

	if (DbManager::db->open()) {
		QSqlQuery qCountOk (*DbManager::db);
		qCountOk.prepare("SELECT COUNT(*) FROM PartView WHERE part_datetime BETWEEN :begin AND :end AND part_result = 1");
		qCountOk.bindValue(":begin", beginStr);
		qCountOk.bindValue(":end", endStr);
		if (qCountOk.exec()) {
			if (qCountOk.next()) {
				totalOk = qCountOk.value("COUNT(*)").toInt();
			} else {
				DSI_LOG_ERROR(TR("El total de piezas OK del intervalo '%1'--'%2' está vacío").arg(beginStr).arg(endStr));
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudo leer el total de piezas OK del intervalo '%1'--'%2'").arg(beginStr).arg(endStr));
			qDebug() << qCountOk.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
	return totalOk;
}

int DbManager::readNokFromDateTimeInterval(const QDateTime begin, const QDateTime end)
{
	int totalNok = 0;

	if (begin > end) {
		DSI_LOG_ERROR(__PRETTY_FUNCTION__ + TR(" begin > end"));
		return 0;
	}

	const QString beginStr = begin.toString(DATETIME_FORMAT);
	const QString endStr = end.toString(DATETIME_FORMAT);

	if (DbManager::db->open()) {
		QSqlQuery qCountNok (*DbManager::db);
		qCountNok.prepare("SELECT COUNT(*) FROM PartView WHERE part_datetime BETWEEN :begin AND :end AND part_result = 0");
		qCountNok.bindValue(":begin", beginStr);
		qCountNok.bindValue(":end", endStr);
		if (qCountNok.exec()) {
			if (qCountNok.next()) {
				totalNok = qCountNok.value("COUNT(*)").toInt();
			} else {
				DSI_LOG_ERROR(TR("El total de piezas NOK del intervalo '%1'--'%2' está vacío").arg(beginStr).arg(endStr));
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudo leer el total de piezas NOK del intervalo '%1'--'%2'").arg(beginStr).arg(endStr));
			qDebug() << qCountNok.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
	return totalNok;
}

int DbManager::readTotalFromDateTimeInterval(const QDateTime begin, const QDateTime end)
{
	int total = 0;

	if (begin > end) {
		DSI_LOG_ERROR(__PRETTY_FUNCTION__ + TR(" begin > end"));
		return 0;
	}

	const QString beginStr = begin.toString(DATETIME_FORMAT);
	const QString endStr = end.toString(DATETIME_FORMAT);

	if (DbManager::db->open()) {
		QSqlQuery qCount (*DbManager::db);
		qCount.prepare("SELECT COUNT(*) FROM PartView WHERE part_datetime BETWEEN :begin AND :end");
		qCount.bindValue(":begin", beginStr);
		qCount.bindValue(":end", endStr);
		if (qCount.exec()) {
			if (qCount.next()) {
				total = qCount.value("COUNT(*)").toInt();
			} else {
				DSI_LOG_ERROR(TR("El total de piezas Total del intervalo '%1'--'%2' está vacío").arg(beginStr).arg(endStr));
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudo leer el total de piezas Total del intervalo '%1'--'%2'").arg(beginStr).arg(endStr));
			qDebug() << qCount.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
	return total;
}

int DbManager::readAbortedFromDateTimeInterval(const QDateTime begin, const QDateTime end)
{
	int totalAborted = 0;

	if (begin > end) {
		DSI_LOG_ERROR(__PRETTY_FUNCTION__ + TR(" begin > end"));
		return 0;
	}

	const QString beginStr = begin.toString(DATETIME_FORMAT);
	const QString endStr = end.toString(DATETIME_FORMAT);

	if (DbManager::db->open()) {
		QSqlQuery qCountAborted (*DbManager::db);
		qCountAborted.prepare("SELECT COUNT(*) FROM PartView WHERE part_datetime BETWEEN :begin AND :end AND part_aborted = 1");
		qCountAborted.bindValue(":begin", beginStr);
		qCountAborted.bindValue(":end", endStr);
		if (qCountAborted.exec()) {
			if (qCountAborted.next()) {
				totalAborted = qCountAborted.value("COUNT(*)").toInt();
			} else {
				DSI_LOG_ERROR(TR("El total de piezas Aborted del intervalo '%1'--'%2' está vacío").arg(beginStr).arg(endStr));
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudo leer el total de piezas Aborted del intervalo '%1'--'%2'").arg(beginStr).arg(endStr));
			qDebug() << qCountAborted.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
	return totalAborted;
}

int DbManager::readOkFromLot(const int lotId)
{
	int totalOk = 0;

	if (DbManager::db->open()) {
		QSqlQuery qCountOk (*DbManager::db);
		qCountOk.prepare("SELECT COUNT(*) FROM Part WHERE lot_id=:lot_id AND part_result = 1");
		qCountOk.bindValue(":lot_id", lotId);
		if (qCountOk.exec()) {
			if (qCountOk.next()) {
				totalOk = qCountOk.value("COUNT(*)").toInt();
			} else {
				DSI_LOG_ERROR(TR("El total de piezas OK del lote %1 está vacío").arg(lotId));
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudo leer el total de piezas OK del lote %1").arg(lotId));
			DSI_LOG_2(qCountOk.lastError().text());
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		DSI_LOG_2(__PRETTY_FUNCTION__ << "unable to open database");
	}
	return totalOk;
}

int DbManager::readNokFromLot(const int lotId)
{
	int totalNok = 0;

	if (DbManager::db->open()) {
		QSqlQuery qCountNok (*DbManager::db);
		qCountNok.prepare("SELECT COUNT(*) FROM Part WHERE lot_id=:lot_id AND part_result = 0");
		qCountNok.bindValue(":lot_id", lotId);
		if (qCountNok.exec()) {
			if (qCountNok.next()) {
				totalNok = qCountNok.value("COUNT(*)").toInt();
			} else {
				DSI_LOG_ERROR(TR("El total de piezas NOK del lote %1 está vacío").arg(lotId));
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudo leer el total de piezas NOK del lote %1").arg(lotId));
			DSI_LOG_2(qCountNok.lastError().text());
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		DSI_LOG_2(__PRETTY_FUNCTION__ << "unable to open database");
	}
	return totalNok;
}

int DbManager::readTotalFromLot(const int lotId)
{
	int total = 0;

	if (DbManager::db->open()) {
		QSqlQuery qCount (*DbManager::db);
		qCount.prepare("SELECT COUNT(*) FROM Part WHERE lot_id=:lot_id");
		qCount.bindValue(":lot_id", lotId);
		if (qCount.exec()) {
			if (qCount.next()) {
				total = qCount.value("COUNT(*)").toInt();
			} else {
				DSI_LOG_ERROR(TR("El total de piezas Total del lote %1 está vacío").arg(lotId));
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudo leer el total de piezas Total del lote %1").arg(lotId));
			DSI_LOG_2(qCount.lastError().text());
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		DSI_LOG_2(__PRETTY_FUNCTION__ << "unable to open database");
	}
	return total;
}

int DbManager::readAbortedFromLot(const int lotId)
{
	int totalAborted = 0;

	if (DbManager::db->open()) {
		QSqlQuery qCountAborted (*DbManager::db);
		qCountAborted.prepare("SELECT COUNT(*) FROM Part WHERE lot_id=:lot_id AND part_aborted = 1");
		qCountAborted.bindValue(":lot_id", lotId);
		if (qCountAborted.exec()) {
			if (qCountAborted.next()) {
				totalAborted = qCountAborted.value("COUNT(*)").toInt();
			} else {
				DSI_LOG_ERROR(TR("El total de piezas Aborted del lote %1 está vacío").arg(lotId));
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudo leer el total de piezas Aborted del lote %1").arg(lotId));
			DSI_LOG_2(qCountAborted.lastError().text());
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		DSI_LOG_2(__PRETTY_FUNCTION__ << "unable to open database");
	}
	return totalAborted;
}

int DbManager::writePart(const Part &part)
{
	int partId = -1;
	const int currentLotId = DbManager::readProductionVariable(current_lot_id).toInt();

	if (DbManager::db->open()) {
		// Insertamos la pieza en la tabla Part
		QSqlQuery qInsertPart (*DbManager::db);
		qInsertPart.prepare("INSERT INTO Part ("
								"lot_id,"
								"part_datetime,"
								"part_reference_name,"
								"part_description,"
								"part_repeated,"
								"part_aborted,"
								"part_result,"
								"part_pattern"
							") VALUES ("
								":lot_id,"
								":part_datetime,"
								":part_reference_name,"
								":part_description,"
								":part_repeated,"
								":part_aborted,"
								":part_result,"
								":part_pattern"
							")");
		qInsertPart.bindValue(":lot_id", currentLotId);
		qInsertPart.bindValue(":part_datetime", part.datetime.toString(DATETIME_FORMAT));
		qInsertPart.bindValue(":part_reference_name", part.reference);
		qInsertPart.bindValue(":part_description", part.description);
		qInsertPart.bindValue(":part_repeated", part.repeated ? 1 : 0);
		qInsertPart.bindValue(":part_aborted", part.aborted ? 1 : 0);
		qInsertPart.bindValue(":part_result", part.ok ? 1 : 0);
		qInsertPart.bindValue(":part_pattern", part.pattern ? 1 : 0);

		if (qInsertPart.exec()) {
			partId = qInsertPart.lastInsertId().toInt();
			partId = DbManager::writePartDefects(partId, part.defects);
			partId = DbManager::writePartMeasures(partId, part.measurements);
			// Actualizamos fecha fin del lote. También fecha de inicio si fuera la primera pieza.
			// Tal vez se pudiera hacer de otra manera con triggers sql. Pero esto es lo más sencillo y rápido por ahora.
			DbManager::updateLotBeginAndEnd(currentLotId, part.datetime);
		} else {
			DSI_LOG_ERROR(TR("No se pudo insertar una pieza con lot_id %1 en la tabla Part").arg(currentLotId));
			qDebug() << qInsertPart.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
	return partId;
}

void DbManager::writeLog(Log log)
{
	if (DbManager::db->open()) {
		// Primero vemos si el logRegister está presente en LogType
		QSqlQuery q0 (*DbManager::db);
		q0.prepare("SELECT log_register_id "
				   "FROM LogRegister WHERE log_register_name=:log_register_name");
		q0.bindValue(":log_register_name", log.type);
		if (!q0.exec()) {
			DSI_LOG_ERROR(TR("Consulta fallida al tratar de escribir el log '%1': %2").arg(log.type, log.logMessage));
			qDebug() << q0.lastError();
		}
		// Si está presente cogemos el log_register_id
		if (q0.next()) {
			log.registerId = q0.value("log_register_id").toInt();

			// Insertamos el log
			QSqlQuery qInsertLog (*DbManager::db);
			qInsertLog.prepare("INSERT INTO Log (log_register_id, log_line, log_datetime) "
							   "VALUES (:log_register_id, :log_line, :log_datetime)");
			qInsertLog.bindValue(":log_register_id", log.registerId);
			qInsertLog.bindValue(":log_line", log.logMessage);
			qInsertLog.bindValue(":log_datetime", log.datetime.toString(DATETIME_FORMAT));
			if (!qInsertLog.exec()) {
				DSI_LOG_ERROR(TR("No se pudo insertar el log '%1': %2. log_register_id: %3").arg(
					log.type,
					log.logMessage,
					QString::number(log.registerId)
				));
				qDebug() << qInsertLog.lastError();
			}
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
}

int DbManager::insertNewLot(const QString lotName)
{
	int lotId = -1;
	if (DbManager::db->open()) {

		QSqlQuery qCheckLotNames;
		qCheckLotNames.prepare("SELECT * FROM Lot WHERE lot_name=:lot_name");
		qCheckLotNames.bindValue(":lot_name", lotName);
		qCheckLotNames.exec();
		if (qCheckLotNames.next()) {
			return -2;
		}

		QSqlQuery qInsert (*DbManager::db);
		qInsert.prepare("INSERT INTO Lot ("
							"lot_name, "
							"lot_description, "
							"lot_begin, "
							"lot_end"
						") VALUES ("
							":lot_name, "
							":lot_description, "
							":lot_begin, "
							":lot_end"
						")");
		qInsert.bindValue(":lot_name", lotName);
		qInsert.bindValue(":lot_description", "");  // Por ahora no ponemos descripción
		qInsert.bindValue(":lot_begin", defaultDateTimeText);
		qInsert.bindValue(":lot_end", defaultDateTimeText);

		if (qInsert.exec()) {
			lotId = qInsert.lastInsertId().toInt();
		} else {
			DSI_LOG_ERROR(TR("No se pudo insertar nuevo lote con lot_name %1 en la tabla Lot").arg(lotName));
			qDebug() << qInsert.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
	return lotId;
}

void DbManager::updateCriterion(const Criterion &criterion)
{
	if (DbManager::db->open()) {
		QSqlQuery qUpdate (*DbManager::db);
		qUpdate.prepare("UPDATE ScanLocationConfig SET "
							"scan_location_enabled = :scan_location_enabled, "
							"scan_location_diameter = :scan_location_diameter, "
							"scan_location_depth = :scan_location_depth "
						"WHERE scan_location_name = :scan_location_name");
		qUpdate.bindValue(":scan_location_name", criterion.name.toLower());
		qUpdate.bindValue(":scan_location_enabled", criterion.enabled);
		qUpdate.bindValue(":scan_location_diameter", criterion.diameter);
		qUpdate.bindValue(":scan_location_depth", criterion.depth);

		if (!qUpdate.exec()) {
			DSI_LOG_ERROR(TR("No se pudo actualizar la configuración para la zona de escaneo '%1'").arg(criterion.name.toLower()));
			qDebug() << qUpdate.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
}

QList<Criterion> DbManager::readCriterions()
{
	QList<Criterion> criterions;
	if (DbManager::db->open()) {
		QSqlQuery qCriterions (*DbManager::db);
		qCriterions.prepare("SELECT "
								"scan_location_id,"
								"scan_location_name,"
								"scan_location_enabled,"
								"scan_location_diameter,"
								"scan_location_depth "
							"FROM ScanLocationConfig");
		if (qCriterions.exec()) {
			while (qCriterions.next()) {
				Criterion criterion;
				criterion.criterionId = qCriterions.value("scan_location_id").toInt();
				criterion.name = qCriterions.value("scan_location_name").toString();
				criterion.enabled = qCriterions.value("scan_location_enabled").toBool();
				criterion.diameter = qCriterions.value("scan_location_diameter").toFloat();
				criterion.depth = qCriterions.value("scan_location_depth").toFloat();

				criterions << criterion;
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudieron leer los criterios de las zonas de escaneo."));
			qDebug() << qCriterions.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
	return criterions;
}

QStringList DbManager::generateCsvReportOfPartsAndDefects(const int lotId)
{
	QStringList report;

	if (DbManager::db->open())
	{
		QSqlQuery qSelect (*DbManager::db);
		qSelect.prepare(
			"WITH PartCTE AS ("
				"SELECT "
					"ROW_NUMBER() OVER (PARTITION BY lot_id ORDER BY part_datetime ASC) AS part_number, "
					"* "
				"FROM Part "
				"WHERE Part.lot_id = :lot_id"
			"), "
			"DefectCTE AS ("
				"SELECT "
					"ROW_NUMBER() OVER (PARTITION BY Defect.part_id) AS defect_number, "
					"* "
				"FROM Defect "
			") "
			"SELECT "
				"PartCTE.part_id,"
				"part_number,"
				"part_datetime,"
				"lot_name,"
				"part_reference_name,"
				"part_description,"
				"part_repeated,"
				"part_aborted,"
				"part_result,"
				"part_pattern,"
				"defect_id,"
				"defect_number,"
				"defect_diameter,"
				"defect_depth,"
				"defect_location,"
				"defect_type_name,"
				"defect_limit_control,"
				"defect_pattern,"
				"defect_pattern_id "
			"FROM PartCTE "
			"INNER JOIN Lot ON PartCTE.lot_id = Lot.lot_id "
			"LEFT JOIN DefectCTE "
			"ON PartCTE.part_id = DefectCTE.part_id "
			"WHERE PartCTE.lot_id = :lot_id "
			"ORDER BY PartCTE.part_datetime DESC "
		);
		qSelect.bindValue(":lot_id", lotId);
		if (qSelect.exec())
		{
			const QString headerRow =
				"part_id\t"
				"part_number\t"
				"part_datetime\t"
				"lot_name\t"
				"part_reference_name\t"
				"part_description\t"
				"part_repeated\t"
				"part_aborted\t"
				"part_result\t"
				"part_pattern\t"
				"defect_id\t"
				"defect_number\t"
				"defect_diameter\t"
				"defect_depth\t"
				"defect_location\t"
				"defect_type_name\t"
				"defect_limit_control\t"
				"defect_pattern\t"
				"defect_pattern_id\t"
			;
			report << headerRow;
			while (qSelect.next())
			{
				QString newRow;
				newRow.reserve(255);
				newRow += qSelect.value("part_id").toString() + "\t";
				newRow += qSelect.value("part_number").toString() + "\t";
				newRow += qSelect.value("part_datetime").toString() + "\t";
				newRow += qSelect.value("lot_name").toString() + "\t";
				newRow += qSelect.value("part_reference_name").toString() + "\t";
				newRow += qSelect.value("part_description").toString() + "\t";
				newRow += qSelect.value("part_repeated").toString() + "\t";
				newRow += qSelect.value("part_aborted").toString() + "\t";
				newRow += qSelect.value("part_result").toString() + "\t";
				newRow += qSelect.value("part_pattern").toString() + "\t";
				newRow += qSelect.value("defect_id").toString() + "\t";
				newRow += qSelect.value("defect_number").toString() + "\t";
				newRow += qSelect.value("defect_diameter").toString() + "\t";
				newRow += qSelect.value("defect_depth").toString() + "\t";
				newRow += qSelect.value("defect_location").toString() + "\t";
				newRow += qSelect.value("defect_type_name").toString() + "\t";
				newRow += qSelect.value("defect_limit_control").toString() + "\t";
				newRow += qSelect.value("defect_pattern").toString() + "\t";
				newRow += qSelect.value("defect_pattern_id").toString() + "\t";
				report << newRow;
			}
		}
		else
		{
			DSI_LOG_ERROR(TR("No se pudieron leer las piezas con sus defectos para el informe CSV."));
			DSI_LOG_ERROR(qSelect.lastError().text());
		}
	}
	else
	{
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
	return report;
}

DbManager::DbManager()
{

}

QList<Defect> DbManager::readDefects(const int partId)
{
	QList<Defect> defects;
	if (DbManager::db->open()) {
		QSqlQuery qDefect (*DbManager::db);
		qDefect.prepare("SELECT "
							"defect_id,"
							"defect_number,"
							"defect_diameter,"
							"defect_depth,"
							"defect_location,"
							"defect_type_name,"
							"defect_result,"
							"defect_limit_control,"
							"defect_pattern,"
							"defect_pattern_id "
						"FROM DefectView "
						"WHERE part_id = :part_id");
		qDefect.bindValue(":part_id", partId);
		if (qDefect.exec()) {
			while (qDefect.next()) {
				Defect defect;
				defect.defectId = qDefect.value("defect_id").toInt();
				defect.number = qDefect.value("defect_number").toInt();
				defect.diameter = qDefect.value("defect_diameter").toFloat();
				defect.depth = qDefect.value("defect_depth").toFloat();
				defect.zone = qDefect.value("defect_location").toString();
				defect.type = qDefect.value("defect_type_name").toString();
				defect.limitcontrol = qDefect.value("defect_limit_control").toBool();
				defect.result = qDefect.value("defect_result").toBool();
				defect.pattern = qDefect.value("defect_pattern").toBool();
				defect.pattern_defect_id = qDefect.value("defect_pattern_id").toInt();

				defects << defect;
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudieron leer los defectos de la pieza con part_id '%1'.").arg(partId));
			qDebug() << qDefect.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}
	return defects;
}

QList<Measurement> DbManager::readMeasures(const int partId)
{
	QList<Measurement> measures;

	if (DbManager::db->open()) {
		QSqlQuery qMeasure (*DbManager::db);
		qMeasure.prepare("SELECT "
							"measure_id,"
							"measure_number,"
							"measure_value,"
							"measure_nominal,"
							"measure_min_value,"
							"measure_max_value,"
							"measure_result,"
							"measure_limit_control,"
							"measure_type_name,"
							"measure_name,"
							"measure_min_control,"
							"measure_max_control,"
							"measure_offset "
						 "FROM MeasureView "
						 "WHERE part_id = :part_id");
		qMeasure.bindValue(":part_id", partId);
		if (qMeasure.exec()) {
			while (qMeasure.next()) {
				Measurement measure;
				measure.measureId = qMeasure.value("measure_id").toInt();
				measure.number = qMeasure.value("measure_number").toInt();
				measure.value = qMeasure.value("measure_value").toFloat();
				measure.nominal = qMeasure.value("measure_nominal").toFloat();
				measure.tolinferior = qMeasure.value("measure_min_value").toFloat();
				measure.tolsuperior = qMeasure.value("measure_max_value").toFloat();
				measure.result = qMeasure.value("measure_result").toBool();
				measure.limitcontrol = qMeasure.value("measure_limit_control").toBool();
				measure.typeName = qMeasure.value("measure_type_name").toString();
				measure.name = qMeasure.value("measure_name").toString();
				measure.minControl = qMeasure.value("measure_min_control").toFloat();
				measure.maxControl = qMeasure.value("measure_max_control").toFloat();
				measure.offset = qMeasure.value("measure_offset").toFloat();

				measures << measure;
			}
		} else {
			DSI_LOG_ERROR(TR("No se pudieron leer las medidas de la pieza con part_id '%1'.").arg(partId));
			qDebug() << qMeasure.lastError();
		}
	} else {
		DSI_LOG_ERROR(TR(error_apertura_bbdd));
		qDebug() << __PRETTY_FUNCTION__ << "unable to open database";
	}

	return measures;
}

void DbManager::updateLotBeginAndEnd(const int lotId, const QDateTime datetime)
{
	{  // Solo se actualiza la fecha de inicio de lote cuando está sin fecha
		QSqlQuery qUpdateLotBegin (*DbManager::db);
		qUpdateLotBegin.prepare("UPDATE Lot "
								"SET lot_begin = :datetime "
								"WHERE lot_id = :lot_id AND lot_begin = :default_datetime_text");
		qUpdateLotBegin.bindValue(":datetime", datetime.toString(DATETIME_FORMAT));
		qUpdateLotBegin.bindValue(":lot_id", lotId);
		qUpdateLotBegin.bindValue(":default_datetime_text", defaultDateTimeText);
		if (qUpdateLotBegin.exec()) {

		} else {
			DSI_LOG_ERROR(TR("No se puedo actualizar la fecha de inicio del lote con id '%1'").arg(lotId));
			qDebug() << qUpdateLotBegin.lastError();
		}
	}
	{
		QSqlQuery qUpdateLotEnd (*DbManager::db);
		qUpdateLotEnd.prepare("UPDATE Lot "
							  "SET lot_end = :datetime "
							  "WHERE lot_id = :lot_id");
		qUpdateLotEnd.bindValue(":datetime", datetime.toString(DATETIME_FORMAT));
		qUpdateLotEnd.bindValue(":lot_id", lotId);
		if (qUpdateLotEnd.exec()) {
			if (qUpdateLotEnd.numRowsAffected() != 1) {
				DSI_LOG_WARNING(TR("La actualización de la fecha de fin del lote con lot_id '%1' no afectó a 1 fila").arg(lotId));
			}
		} else {
			DSI_LOG_ERROR(TR("No se puedo actualizar la fecha de fin del lote con id '%1'").arg(lotId));
			qDebug() << qUpdateLotEnd.lastError();
		}
	}
}

int DbManager::writePartDefects(int partId, const QList<Defect> &defects)
{
	if (defects.size()) {
		QSqlQuery qInsertDefects (*DbManager::db);
		qInsertDefects.prepare(
			"INSERT INTO Defect ("
				"part_id,"
				"defect_diameter,"
				"defect_depth,"
				"defect_location,"
				"defect_result,"
				"defect_type_name,"
				"defect_limit_control,"
				"defect_pattern,"
				"defect_pattern_id"
			") VALUES ("
				":part_id,"
				":defect_diameter,"
				":defect_depth,"
				":defect_location,"
				":defect_result,"
				":defect_type_name,"
				":defect_limit_control,"
				":defect_pattern,"
				":defect_pattern_id"
			")"
		);
		QVariantList
			partIds,
			defectDiameters,
			defectDepths,
			defectLocations,
			defectResults,
			defectTypeNames,
			defectLimitControls,
			defectPatterns,
			defectPatternIds
		;
		for (const auto &defect : defects)
		{
			partIds << partId;
			defectDiameters << defect.diameter;
			defectDepths << defect.depth;
			defectLocations << defect.zone;
			defectResults << defect.result;
			defectTypeNames << defect.type;
			defectLimitControls << defect.limitcontrol;
			defectPatterns << defect.pattern;
			defectPatternIds << defect.pattern_defect_id;
		}
		qInsertDefects.bindValue(":part_id", partIds);
		qInsertDefects.bindValue(":defect_diameter", defectDiameters);
		qInsertDefects.bindValue(":defect_depth", defectDepths);
		qInsertDefects.bindValue(":defect_location", defectLocations);
		qInsertDefects.bindValue(":defect_result", defectResults);
		qInsertDefects.bindValue(":defect_type_name", defectTypeNames);
		qInsertDefects.bindValue(":defect_limit_control", defectLimitControls);
		qInsertDefects.bindValue(":defect_pattern", defectPatterns);
		qInsertDefects.bindValue(":defect_pattern_id", defectPatternIds);

		if (!qInsertDefects.execBatch()) {
			DSI_LOG_ERROR(TR("No se pudieron insertar los defectos de la pieza con part_id %1 en la tabla Defect").arg(partId));
			qDebug() << qInsertDefects.lastError();
			partId = -1;
		}
	}

	return partId;
}

int DbManager::writePartMeasures(int partId, const QList<Measurement> &measures)
{
	if (measures.size()) {
		QSqlQuery qInsertMeasures (*DbManager::db);
		QString measuresQuery = "INSERT INTO Measure ("
									"part_id,"
									"measure_value,"
									"measure_nominal,"
									"measure_min_value,"
									"measure_max_value,"
									"measure_result,"
									"measure_limit_control,"
									"measure_type_name,"
									"measure_name,"
									"measure_min_control,"
									"measure_max_control,"
									"measure_offset"
								") VALUES ";
		for (int i = 0; i < measures.size(); ++i) {
			auto &measure = measures[i];
			measuresQuery += QString("('%1', '%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9', '%10', '%11', '%12'),")
							 .arg(QString::number(partId))
							 .arg(QString::number(measure.value))
							 .arg(QString::number(measure.nominal))
							 .arg(QString::number(measure.tolinferior))
							 .arg(QString::number(measure.tolsuperior))
							 .arg(QString::number(measure.result ? 1 : 0))
							 .arg(QString::number(measure.limitcontrol ? 1 : 0))
							 .arg(measure.typeName)
							 .arg(measure.name)
							 .arg(QString::number(measure.minControl))
							 .arg(QString::number(measure.maxControl))
							 .arg(QString::number(measure.offset));
		}
		measuresQuery.chop(1);  // Quitamos la última coma
		qInsertMeasures.prepare(measuresQuery);
		if (!qInsertMeasures.exec()) {
			DSI_LOG_ERROR(TR("No se pudieron insertar las medidas de la pieza con part_id %1 en la tabla Measure").arg(partId));
			qDebug() << qInsertMeasures.lastError();
			partId = -1;
		}
	}
	return partId;
}
