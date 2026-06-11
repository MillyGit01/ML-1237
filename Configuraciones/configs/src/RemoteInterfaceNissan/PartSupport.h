#pragma once

#include <QString>
#include <QDateTime>
#include <QList>

struct Defect {
	int partId;
	int defectId;
	int number;
	bool pattern = false;
	int pattern_defect_id = -1;
	QString type;
	QString zone;
	float diameter;
	float depth;
	bool limitcontrol;
	bool result = false;
};

struct Measurement {
	int partId;
	int measureId;
	int number;
	QString typeName;
	QString name;
	float tolinferior;
	float tolsuperior;
	float nominal;
	float value;
	bool limitcontrol;
	bool result;
	float minControl;
	float maxControl;
	float offset;
};

struct Part {
	int lotId;
	int id = -1;  ///< Id que nos da la máquina
	int stationId = -1;  ///< Id de la estación. Por ahora debe ser 1 ó 2
	int partId = -1;  ///< Id que se corresponde con la pieza en la bbdd
	int number;
	bool pattern = false;
	bool repeated;
	bool aborted;
	bool ok;
	QString reference;
	QString description;  ///< Lo tengo por si se necesita para pieza patrón
	QString lotName;
	QDateTime datetime;
	QList<Defect> defects;
	QList<Measurement> measurements;
};

struct Lot
{
	int lotId = -1;
	int number = -1;
	QString lotName = "";
	QString lotDescription = "";
	QDateTime lotBeginDatetime;
	QDateTime lotEndDatetime;
//	QString referenceName = "";
	int totalNOK = 0;
	int totalOK = 0;
	int totalAborted = 0;
	int total = 0;
	QList<Part> parts;
};

struct Log {
	int registerId = -1;
	QString type;  // error, warning, status
	QString logMessage;
	QDateTime datetime;
};

struct Criterion {
	int criterionId;
	QString name;
	bool enabled;
	float diameter;
	float depth;
};

