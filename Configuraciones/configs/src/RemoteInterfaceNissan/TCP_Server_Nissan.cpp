#include "TCP_Server_Nissan.h"
#include "nissancoremessage.h"
#include <03-DSIplusUtil/LogCompose.h>

TCP_Server_Nissan::TCP_Server_Nissan(QHostAddress ip, uint port) : TCP_Server(ip, port)
{
}

void TCP_Server_Nissan::requestReady(QByteArray answer, int clientID)
{
    Q_UNUSED(clientID);

    QString xmlString = QString::fromUtf8(answer);
    DSI_LOG_1(TR("Se recibe el siguiente mensaje por un cliente TCP:"));
    DSI_LOG_1(xmlString);

    NissanCoreMessage nissanCoreMessage;
    nissanCoreMessage.ParseXmlMessage(xmlString);

	Part disk = nissanCoreMessage.getDisk();
    // Vemos si se ha cargado un disk
    if (disk.id != -1) {
        // Comprobar que este disk no lo tengo ya
        if (this->disks.contains(disk.id)) {
            // Si ya tenemos una digitalización de una estación, juntamos todo y enviamos
			const std::shared_ptr<Part> previousDisk = this->disks[disk.id];
			if (previousDisk->stationId == disk.stationId) {  // Si nos llega el mismo id de la misma estación, se sobreescribe
				this->disks[disk.id] = std::make_shared<Part>(disk);
			} else {
				if (previousDisk->ok == false) {
					disk.ok = false;
				}
				if (previousDisk->aborted == true)
				{
					disk.aborted = true;
				}
				disk.defects.append(previousDisk->defects);
				for (int i = previousDisk->measurements.length() - 1; i >= 0; i--) {
					disk.measurements.prepend(previousDisk->measurements[i]);
				}
	//            disk.measurements.append(previousDisk.measurements);
				this->disks.remove(disk.id);
				emit this->sendDisk(std::make_shared<Part>(disk));
			}
        } else {
			this->disks[disk.id] = std::make_shared<Part>(disk);
        }
    }


    State state = nissanCoreMessage.getState();
    if (state.reset == true) {
        this->disks.clear();
    }

    Log log = nissanCoreMessage.getLog();
    if (log.logMessage.length() > 0) {
        emit this->sendLog(std::make_shared<Log>(log));
    }

    NewLot newLot = nissanCoreMessage.getNewLot();
    if (newLot.name.length() > 0) {
        emit this->sendNewLot(std::make_shared<NewLot>(newLot));
    }

    QList<std::shared_ptr<Criterion>> currentCriterions = nissanCoreMessage.getCurrentCriterions();
    if (currentCriterions.length() > 0) {
        emit this->sendCurrentCriterions(currentCriterions);
    }

	bool resetOperarioCounters = nissanCoreMessage.getResetOperarioCounters();
	if (resetOperarioCounters) {
		emit this->sendResetOperarioCounters();
	}

    // TODO, hacemos algo con clientID? Enviar respuesta de confirmación?
}


void TCP_Server_Nissan::sendCriterions(QList<std::shared_ptr<Criterion>> criterions)
{
    NissanCoreMessage nissanCoreMessage;
    const QString message = nissanCoreMessage.xmlUpdateCriterions(criterions) + "\n";

    for (const int id : m_clients.keys()) {
        this->send(message.toUtf8(), id);
    }
}

void TCP_Server_Nissan::requestCurrentCriterions()
{
    NissanCoreMessage nissanCoreMessage;
    const QString message = nissanCoreMessage.xmlRequestCurrentCriterions() + "\n";

    for (const int id : m_clients.keys()) {
        this->send(message.toUtf8(), id);
    }
}
