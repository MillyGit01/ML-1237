#ifndef TCP_SERVER_NISSAN_H
#define TCP_SERVER_NISSAN_H

#include <QObject>
#include <22-TcpComm/TCP_Server.h>
#include <memory>

struct Criterion;
struct Part;
struct Log;
struct NewLot;

class TCP_Server_Nissan : public TCP_Server
{
    Q_OBJECT
public:
    TCP_Server_Nissan(QHostAddress ip = QHostAddress((quint32)0), uint port=8050);
    void requestReady(QByteArray answer, int clientID);
    /**
     * @brief sendCriterions
     * Envía los nuevos criterios de zonas de escaneo desde admin a los Nissan Core
     * @param criterions
     */
    void sendCriterions(QList<std::shared_ptr<Criterion>> criterions);
    void requestCurrentCriterions();

private:
    /**
     * @brief disks Mapa de discos con su respectivo id, si nos llega uno con un mismo id lo borramos y enviamos a RemoteInterface
     */
	QMap<int, std::shared_ptr<Part>> disks;

signals:
	void sendDisk(std::shared_ptr<Part> disk);
    void sendLog(std::shared_ptr<Log> log);
    void sendNewLot(std::shared_ptr<NewLot> newLot);
    void sendCurrentCriterions(QList<std::shared_ptr<Criterion>> currentCriterions);
	void sendResetOperarioCounters();
};

#endif // TCP_SERVER_NISSAN_H
