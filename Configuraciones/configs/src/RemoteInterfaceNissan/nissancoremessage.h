#ifndef NISSANCOREMESSAGE_H
#define NISSANCOREMESSAGE_H


#define NISSAN_CORE_MESSAGE_XML_PATH "NissanCoreMessage"
#define ATTR_NISSAN_CORE_MESSAGE_VERSION "version"
#define ATTR_NISSAN_CORE_MESSAGE_NAME "name"

    #define TAG_DISK "Disk"
        #define ATTR_DISK_ID "id"
		#define ATTR_DISK_STATION_ID "station_id"
        #define ATTR_DISK_PATTERN "pattern"
        #define ATTR_DISK_REFERENCE "reference"
		#define ATTR_DISK_DESCRIPTION "description"  // TODO generarlo cuando crean la pieza
        #define ATTR_DISK_DATETIME "datetime"
        #define ATTR_DISK_REPEATED "repeated"
        #define ATTR_DISK_OK "ok"
		#define ATTR_DISK_ABORTED "aborted"

        #define TAG_DEFECT "Defect"
            #define ATTR_DEFECT_PATTERN "pattern"
            #define ATTR_DEFECT_PATTERN_DEFECT_ID "pattern_defect_id"
            #define ATTR_DEFECT_TYPE "type"
            #define ATTR_DEFECT_ZONE "zone"
            #define ATTR_DEFECT_DIAMETER "diameter"
            #define ATTR_DEFECT_DEPTH "depth"
            #define ATTR_DEFECT_LIMIT_CONTROL "limitcontrol"

        #define TAG_MEASUREMENT "Measurement"
            #define ATTR_MEASUREMENT_NAME "name"
			#define ATTR_MEASUREMENT_TYPE_NAME "type"
			#define ATTR_MEASUREMENT_MIN_CONTROL "mincontrol"
			#define ATTR_MEASUREMENT_MAX_CONTROL "maxcontrol"
			#define ATTR_MEASUREMENT_TOL_INFERIOR "minvalue"
			#define ATTR_MEASUREMENT_TOL_SUPERIOR "maxvalue"
            #define ATTR_MEASUREMENT_NOMINAL "nominal"
            #define ATTR_MEASUREMENT_VALUE "value"
			#define ATTR_MEASUREMENT_RESULT "result"
			#define ATTR_MEASUREMENT_LIMIT_CONTROL "limitcontrol"
			#define ATTR_MEASUREMENT_OFFSET "offset"

    #define TAG_STATE "State"
        #define ATTR_STATE_RESET "reset"

    #define TAG_LOG "Log"
        #define ATTR_LOG_TYPE "type"

    #define TAG_NEW_LOT "NewLot"
        #define ATTR_NEW_LOT_NAME "name"
        #define ATTR_NEW_LOT_REFERENCE "reference"

    #define TAG_CURRENT_CRITERIONS "CurrentCriterions"
        #define TAG_ZONE "Zone"
            #define ATTR_ZONE_NAME "name"
            #define ATTR_ZONE_ENABLED "enabled"
            #define ATTR_ZONE_DIAMETER "diameter"
            #define ATTR_ZONE_DEPTH "depth"

	#define TAG_RESET_OPERARIO_COUNTERS "ResetOperarioCounters"

#include <QObject>
#include <QXmlStreamReader>
#include <QDateTime>
#include <memory>

#include "PartSupport.h"

struct State {
    bool reset = false;
};

struct NewLot {
    QString name;
    QString reference;
};

// TODO Pattern

class NissanCoreMessage : public QObject
{
    Q_OBJECT
public:
    explicit NissanCoreMessage(QObject *parent = nullptr);
    void ParseXmlMessage(QString &xmlString);
    QString xmlUpdateCriterions(const QList<std::shared_ptr<Criterion>> criterions);
    QString xmlRequestCurrentCriterions();
	Part getDisk() const {return disk;}
    State getState() const {return state;}
    Log getLog() const {return log;}
    NewLot getNewLot() const {return newLot;}
    QList<std::shared_ptr<Criterion>> getCurrentCriterions() const {return currentCriterions;}
	bool getResetOperarioCounters() const {return this->resetOperarioCounters;}

private:
    void ParseDisk(QXmlStreamReader &xml);
    void ParseDefect(QXmlStreamReader &xml);
    void ParseMeasurement(QXmlStreamReader &xml);
    void ParseState(QXmlStreamReader &xml);
    void ParseLog(QXmlStreamReader &xml);
    void ParseNewLot(QXmlStreamReader &xml);
    void ParseCurrentCriterions(QXmlStreamReader &xml);
	void ParseResetOperarioCounters(QXmlStreamReader &xml);
    void ParseZone(QXmlStreamReader &xml);
    bool QString2Bool(QString);

	Log log;
	Part disk;
	NewLot newLot;
	QString currentXmlMessage;
	QList<std::shared_ptr<Criterion>> currentCriterions;
	State state;
	bool resetOperarioCounters = false;


signals:

};

#endif // NISSANCOREMESSAGE_H
