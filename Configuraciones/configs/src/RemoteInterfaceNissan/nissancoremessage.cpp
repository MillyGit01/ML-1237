#include "nissancoremessage.h"

#include "RemoteInterfaceNissanSupport.h"

#include "04-Xml/procesaconfiguracionxml.h"
#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/LogCompose.h>

#define XML_BASE "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
#define XML_UPDATE_CRITERIONS_MSG  "<NissanCoreMessage> \
                                        <UpdateCriterions> \
                                            %1 \
                                        </UpdateCriterions> \
                                    </NissanCoreMessage>"


NissanCoreMessage::NissanCoreMessage(QObject *parent) : QObject(parent), disk(Part())
{

}



//http://qt.shoutwiki.com/wiki/QXmlStreamReader_to_parse_XML_in_Qt
void NissanCoreMessage::ParseXmlMessage(QString &xmlStringRaw)
{
	const QString xmlString = "<RootTag>" + xmlStringRaw + "</RootTag>";
    this->currentXmlMessage = xmlString;
	this->disk = Part();

    QXmlStreamReader xml;
    xml.addData(xmlString);
    xml.readNext();

    while(!xml.atEnd() && !xml.hasError()) {
        /* Read next element.*/
        QXmlStreamReader::TokenType token = xml.readNext();
        /* If token is just StartDocument, we'll go to next.*/
        if(token == QXmlStreamReader::StartDocument) {
            continue;
        }
        /* If token is StartElement, we'll see if we can read it.*/
        if(token == QXmlStreamReader::StartElement) {
            /* If it's named NissanCoreMessage, we'll go to the next.*/
            if(xml.name() == NISSAN_CORE_MESSAGE_XML_PATH) {
                continue;
            }
            /* If it's named Disk, we'll dig the information from there.*/
            if(xml.name() == TAG_DISK) {
                this->ParseDisk(xml);
            }
            /* If it's named State, we'll dig the information from there.*/
            if(xml.name() == TAG_STATE) {
                this->ParseState(xml);
            }
            /* If it's named Log, we'll dig the information from there.*/
            if(xml.name() == TAG_LOG) {
                this->ParseLog(xml);
            }
            /* If it's named NewDisk, we'll dig the information from there.*/
            if(xml.name() == TAG_NEW_LOT) {
                this->ParseNewLot(xml);
            }
            /* If it's named CurrentCriterions, we'll dig the information from there.*/
            if(xml.name() == TAG_CURRENT_CRITERIONS) {
                this->ParseCurrentCriterions(xml);
            }
			/* If it's named ResetOperarioCounters, we'll dig the information from there.*/
			if(xml.name() == TAG_RESET_OPERARIO_COUNTERS) {
				this->ParseResetOperarioCounters(xml);
			}
            /* TODO...If it's named Pattern..., we'll dig the information from there. */
        }
    }


    if (xml.hasError())
    {
        if(xml.error() == QXmlStreamReader::PrematureEndOfDocumentError)
        {
            return;
        }
        DSI_LOG_WARNING(TR("NissanCoreMessage Error."));
        return;
    }
}

QString NissanCoreMessage::xmlUpdateCriterions(const QList<std::shared_ptr<Criterion>> criterions)
{
    QString tagMsg = XML_UPDATE_CRITERIONS_MSG;
    QString messageCriterions = "";
    for (const auto &criterion : criterions) {
        QString messageCriterion = "<Zone name='%1' enabled='%2' diameter='%3' depth='%4'/>";
        messageCriterion = messageCriterion.arg(criterion->name).arg(criterion->enabled ? "true" : "false").arg(criterion->diameter).arg(criterion->depth);
        messageCriterions += messageCriterion;
    }
    tagMsg = tagMsg.arg(messageCriterions);
    return XML_BASE + tagMsg;
}

QString NissanCoreMessage::xmlRequestCurrentCriterions()
{
    const QString request = "<RequestCurrentCriterions request='true' />";
    return XML_BASE + request;
}

void NissanCoreMessage::ParseDisk(QXmlStreamReader &xml)
{
    /* Let's check that we're really getting a Disk. */
    if(xml.tokenType() != QXmlStreamReader::StartElement &&
            xml.name() == TAG_DISK) {
        return;
    }
	this->disk = Part();
	QString datetimeStr = "";

    QXmlStreamAttributes attributes = xml.attributes();
    if(attributes.hasAttribute(ATTR_DISK_ID)) {
        this->disk.id = attributes.value(ATTR_DISK_ID).toInt();
    }
	if(attributes.hasAttribute(ATTR_DISK_STATION_ID)) {
		this->disk.stationId = attributes.value(ATTR_DISK_STATION_ID).toInt();
	}
    if(attributes.hasAttribute(ATTR_DISK_PATTERN)) {
        this->disk.pattern = QString2Bool(attributes.value(ATTR_DISK_PATTERN).toString());
    }
    if(attributes.hasAttribute(ATTR_DISK_REFERENCE)) {
        this->disk.reference = attributes.value(ATTR_DISK_REFERENCE).toString();
    }
	if(attributes.hasAttribute(ATTR_DISK_DESCRIPTION)) {
		this->disk.description = attributes.value(ATTR_DISK_DESCRIPTION).toString();
	}
    if(attributes.hasAttribute(ATTR_DISK_DATETIME)) {
		datetimeStr = attributes.value(ATTR_DISK_DATETIME).toString();
		this->disk.datetime = QDateTime::fromString(datetimeStr, DATETIME_FORMAT);
    }
    if(attributes.hasAttribute(ATTR_DISK_REPEATED)) {
        this->disk.repeated = QString2Bool(attributes.value(ATTR_DISK_REPEATED).toString());
    }
    if(attributes.hasAttribute(ATTR_DISK_OK)) {
        this->disk.ok = QString2Bool(attributes.value(ATTR_DISK_OK).toString());
    }
	if(attributes.hasAttribute(ATTR_DISK_ABORTED)) {
		this->disk.aborted = QString2Bool(attributes.value(ATTR_DISK_ABORTED).toString());
	}
    /* Next element... */
    xml.readNext();

    // TODO, viendo si hay bug por aquí...
	if (datetimeStr.size() == 0) {
        DSI_LOG_WARNING(TR("Se percibe un nuevo disco de una estación con un datetime sin especificar. Por favor revisar el mensaje XML."));
        qDebug() << this->currentXmlMessage;
    }

    /*
     * We're going to loop over the things because the order might change.
     * We'll continue the loop until we hit an EndElement named Disk.
     */
    while(!(xml.tokenType() == QXmlStreamReader::EndElement && xml.name() == TAG_DISK)) {
        if(xml.tokenType() == QXmlStreamReader::StartElement) {
            /* We've found Defect. */
            if(xml.name() == TAG_DEFECT) {
                this->ParseDefect(xml);
            }
            /* We've found Measurement. */
            if(xml.name() == TAG_MEASUREMENT) {
                this->ParseMeasurement(xml);
            }
        }
        /* ...and next... */
        xml.readNext();
    }
}

void NissanCoreMessage::ParseDefect(QXmlStreamReader &xml)
{
    Defect defect;
    /* Let's check that we're really getting a Disk. */
    if(xml.tokenType() != QXmlStreamReader::StartElement && xml.name() == TAG_DEFECT) {
        return;
    }
    /* Let's get the attributes for Defect */
    QXmlStreamAttributes attributes = xml.attributes();
    /* Let's check that defect has pattern attribute. */
    if(attributes.hasAttribute(ATTR_DEFECT_PATTERN)) {
        /* We'll add it to the defect struct. */
        defect.pattern = QString2Bool(attributes.value(ATTR_DEFECT_PATTERN).toString());
    }
    /* Let's check that defect has pattern_defect_id attribute. */
    if(attributes.hasAttribute(ATTR_DEFECT_PATTERN_DEFECT_ID)) {
        /* We'll add it to the defect struct. */
        defect.pattern_defect_id = attributes.value(ATTR_DEFECT_PATTERN_DEFECT_ID).toInt();
    }
    /* Let's check that defect has type attribute. */
    if(attributes.hasAttribute(ATTR_DEFECT_TYPE)) {
        /* We'll add it to the defect struct. */
        defect.type = attributes.value(ATTR_DEFECT_TYPE).toString();
    }
    /* Let's check that defect has zone attribute. */
    if(attributes.hasAttribute(ATTR_DEFECT_ZONE)) {
        /* We'll add it to the defect struct. */
        defect.zone = attributes.value(ATTR_DEFECT_ZONE).toString();
    }
    /* Let's check that defect has diameter attribute. */
    if(attributes.hasAttribute(ATTR_DEFECT_DIAMETER)) {
        /* We'll add it to the defect struct. */
		defect.diameter = attributes.value(ATTR_DEFECT_DIAMETER).toFloat();
    }
    /* Let's check that defect has depth attribute. */
    if(attributes.hasAttribute(ATTR_DEFECT_DEPTH)) {
        /* We'll add it to the defect struct. */
		defect.depth = attributes.value(ATTR_DEFECT_DEPTH).toFloat();
    }
    /* Let's check that defect has limitcontrol attribute. */
    if(attributes.hasAttribute(ATTR_DEFECT_LIMIT_CONTROL)) {
        /* We'll add it to the defect struct. */
        defect.limitcontrol = QString2Bool(attributes.value(ATTR_DEFECT_LIMIT_CONTROL).toString());
    }

    this->disk.defects << defect;
}

void NissanCoreMessage::ParseMeasurement(QXmlStreamReader &xml)
{
    Measurement measurement;
    /* Let's check that we're really getting a Measurement. */
    if(xml.tokenType() != QXmlStreamReader::StartElement && xml.name() == TAG_MEASUREMENT) {
        return;
    }
    /* Let's get the attributes for Defect */
    QXmlStreamAttributes attributes = xml.attributes();
    /* Let's check that measurement has name attribute. */
    if(attributes.hasAttribute(ATTR_MEASUREMENT_NAME)) {
        /* We'll add it to the measurement struct. */
        measurement.name = attributes.value(ATTR_MEASUREMENT_NAME).toString();
    }
	/* Let's check that measurement has type attribute. */
	if(attributes.hasAttribute(ATTR_MEASUREMENT_TYPE_NAME)) {
		/* We'll add it to the measurement struct. */
		measurement.typeName = attributes.value(ATTR_MEASUREMENT_TYPE_NAME).toString();
	}
	/* Let's check that measurement has mincontrol attribute. */
	if(attributes.hasAttribute(ATTR_MEASUREMENT_MIN_CONTROL)) {
		/* We'll add it to the measurement struct. */
		measurement.minControl = attributes.value(ATTR_MEASUREMENT_MIN_CONTROL).toFloat();
	}
	/* Let's check that measurement has maxcontrol attribute. */
	if(attributes.hasAttribute(ATTR_MEASUREMENT_MAX_CONTROL)) {
		/* We'll add it to the measurement struct. */
		measurement.maxControl = attributes.value(ATTR_MEASUREMENT_MAX_CONTROL).toFloat();
	}
    /* Let's check that measurement has tolinferior attribute. */
    if(attributes.hasAttribute(ATTR_MEASUREMENT_TOL_INFERIOR)) {
        /* We'll add it to the measurement struct. */
		measurement.tolinferior = attributes.value(ATTR_MEASUREMENT_TOL_INFERIOR).toFloat();
    }
    /* Let's check that measurement has tolsuperior attribute. */
    if(attributes.hasAttribute(ATTR_MEASUREMENT_TOL_SUPERIOR)) {
        /* We'll add it to the measurement struct. */
		measurement.tolsuperior = attributes.value(ATTR_MEASUREMENT_TOL_SUPERIOR).toFloat();
    }
    /* Let's check that measurement has nominal attribute. */
    if(attributes.hasAttribute(ATTR_MEASUREMENT_NOMINAL)) {
        /* We'll add it to the measurement struct. */
		measurement.nominal = attributes.value(ATTR_MEASUREMENT_NOMINAL).toFloat();
    }
    /* Let's check that measurement has value attribute. */
    if(attributes.hasAttribute(ATTR_MEASUREMENT_VALUE)) {
        /* We'll add it to the measurement struct. */
		measurement.value = attributes.value(ATTR_MEASUREMENT_VALUE).toFloat();
	}
	/* Let's check that measurement has result attribute. */
	if(attributes.hasAttribute(ATTR_MEASUREMENT_RESULT)) {
		/* We'll add it to the measurement struct. */
		measurement.result = attributes.value(ATTR_MEASUREMENT_RESULT).toInt();
	}
	/* Let's check that measurement has limitcontrol attribute. */
	if(attributes.hasAttribute(ATTR_MEASUREMENT_LIMIT_CONTROL)) {
		/* We'll add it to the measurement struct. */
		measurement.limitcontrol = attributes.value(ATTR_MEASUREMENT_LIMIT_CONTROL).toInt();
	}
	/* Let's check that measurement has offset attribute. */
	if(attributes.hasAttribute(ATTR_MEASUREMENT_OFFSET)) {
		/* We'll add it to the measurement struct. */
		measurement.offset = attributes.value(ATTR_MEASUREMENT_OFFSET).toFloat();
	}
    this->disk.measurements << measurement;
}

void NissanCoreMessage::ParseState(QXmlStreamReader &xml)
{
    /* Let's check that we're really getting a State. */
    if(xml.tokenType() != QXmlStreamReader::StartElement &&
            xml.name() == TAG_STATE) {
        return;
    }
    this->state = State();

    /* Let's get the attributes for State */
    QXmlStreamAttributes attributes = xml.attributes();
    /* Let's check that state has reset attribute. */
    if(attributes.hasAttribute(ATTR_STATE_RESET)) {
        /* We'll add it to the state struct. */
        this->state.reset = QString2Bool(attributes.value(ATTR_STATE_RESET).toString());
    }
    /* Next element... */
    xml.readNext();
}

void NissanCoreMessage::ParseLog(QXmlStreamReader &xml)
{
    /* Let's check that we're really getting a Log. */
    if(xml.tokenType() != QXmlStreamReader::StartElement && xml.name() == TAG_LOG) {
        return;
    }
	this->log = Log();
	this->log.datetime = QDateTime::currentDateTime();

    /* Let's get the attributes for Log */
    QXmlStreamAttributes attributes = xml.attributes();
    /* Let's check that log has type attribute. */
    if(attributes.hasAttribute(ATTR_LOG_TYPE)) {
        /* We'll add it to the log struct. */
        this->log.type = attributes.value(ATTR_LOG_TYPE).toString();
    }
	this->log.logMessage = xml.readElementText().trimmed();
    /* Next element... */
    xml.readNext();
}

void NissanCoreMessage::ParseNewLot(QXmlStreamReader &xml)
{
    /* Let's check that we're really getting a NewLot. */
    if(xml.tokenType() != QXmlStreamReader::StartElement && xml.name() == TAG_NEW_LOT) {
        return;
    }
    this->newLot = NewLot();

    /* Let's get the attributes for NewLot */
    QXmlStreamAttributes attributes = xml.attributes();
    /* Let's check that newLot has type attribute. */
    if(attributes.hasAttribute(ATTR_NEW_LOT_NAME)) {
        /* We'll add it to the newLot struct. */
        this->newLot.name = attributes.value(ATTR_NEW_LOT_NAME).toString();
    }
    if(attributes.hasAttribute(ATTR_NEW_LOT_REFERENCE)) {
        /* We'll add it to the newLot struct. */
        this->newLot.reference = attributes.value(ATTR_NEW_LOT_REFERENCE).toString();
    }
    /* Next element... */
    xml.readNext();
}

void NissanCoreMessage::ParseCurrentCriterions(QXmlStreamReader &xml)
{
    /* Let's check that we're really getting a CurrentCriterions. */
    if(xml.tokenType() != QXmlStreamReader::StartElement && xml.name() == TAG_CURRENT_CRITERIONS) {
        return;
    }
    this->currentCriterions = QList<std::shared_ptr<Criterion>>();

    /* Next element... */
    xml.readNext();
    /*
     * We're going to loop over the things because the order might change.
     * We'll continue the loop until we hit an EndElement named CurrentCriterions.
     */
    while(!(xml.tokenType() == QXmlStreamReader::EndElement && xml.name() == TAG_CURRENT_CRITERIONS)) {
        if(xml.tokenType() == QXmlStreamReader::StartElement) {
            /* We've found Zone. */
            if(xml.name() == TAG_ZONE) {
                this->ParseZone(xml);
            }
        }
        /* ...and next... */
        xml.readNext();
	}
}

void NissanCoreMessage::ParseResetOperarioCounters(QXmlStreamReader &xml)
{
	/* Let's check that we're really getting a ResetOperarioCounters. */
	if(xml.tokenType() != QXmlStreamReader::StartElement && xml.name() == TAG_RESET_OPERARIO_COUNTERS) {
		return;
	}

	this->resetOperarioCounters = true;

	/* Next element... */
	xml.readNext();
}

void NissanCoreMessage::ParseZone(QXmlStreamReader &xml)
{
    Criterion criterion;
    /* Let's check that we're really getting a Zone. */
    if(xml.tokenType() != QXmlStreamReader::StartElement && xml.name() == TAG_ZONE) {
        return;
    }
    /* Let's get the attributes for Zone */
    QXmlStreamAttributes attributes = xml.attributes();
    /* Let's check that Zone has name attribute. */
    if(attributes.hasAttribute(ATTR_ZONE_NAME)) {
        /* We'll add it to the criterion struct. */
        criterion.name = attributes.value(ATTR_ZONE_NAME).toString();
    }
    /* Let's check that Zone has enabled attribute. */
    if(attributes.hasAttribute(ATTR_ZONE_ENABLED)) {
        /* We'll add it to the criterion struct. */
        criterion.enabled = QString2Bool(attributes.value(ATTR_ZONE_ENABLED).toString());
    }
    /* Let's check that Zone has diameter attribute. */
    if(attributes.hasAttribute(ATTR_ZONE_DIAMETER)) {
        /* We'll add it to the criterion struct. */
		criterion.diameter = attributes.value(ATTR_ZONE_DIAMETER).toFloat();
    }
    /* Let's check that Zone has depth attribute. */
    if(attributes.hasAttribute(ATTR_ZONE_DEPTH)) {
        /* We'll add it to the criterion struct. */
		criterion.depth = attributes.value(ATTR_ZONE_DEPTH).toFloat();
    }

    this->currentCriterions << std::make_shared<Criterion>(criterion);
}

bool NissanCoreMessage::QString2Bool(QString variable)
{
    return variable.toLower() == "true";
}
