/********************************************************************
============================================================================
 Name        : RemoteInterface.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : %{CurrentDate} %DATE%-%MONTH%-%YEAR%
 Copyright   : %YEAR% DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) %YEAR%, DSI+

All rights reserved.

Redistribution and use in source and/or binary forms, with or without
modification, are NOT permitted without specific prior written permission.

Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

Neither the name of DSI+ nor the names of its contributors
may be used to endorse or promote products derived from this
software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
DAMAGE.

********************************************************************/
#ifndef REMOTEINTERFACE_H
#define REMOTEINTERFACE_H


#include <memory>
#include <QWebSocket>
#include <QWebSocketServer>
#include <QHostAddress>
#include <QSslKey>
#include <QObject>
#include <QSqlDatabase>
#include <QMap>
#include <QPointF>

class BasicWebServer;
namespace schema {
class Part;
}
class SignalData;
class RiWidget;
class InteractiveTable;
class ClientConnection;

/**
 * @brief The RemoteInterface class Implementa el servidor de WebSocket y espera por conexiones, cuando se recibe una nueva se
 * crea una instancia de ClientConnection y se le transfiere el socket de la conexión para que lo gestione poniéndose nuevamente
 * a la escucha.
 * Cuando se envían datos se llama al método de envío de datos de cada cliente que está en la lista de clientes activos.
 */
class RemoteInterface : public QObject
{
    Q_OBJECT
public:
    enum SecurityMode{SecureMode=0, NonSecureMode};
    RemoteInterface(SecurityMode mode = SecureMode);
    ~RemoteInterface();
    void SetAppData(QString appNameIn, QString appVerIn);
    int StartServers();
    ///Interface pública de uso.
    QList<QString> GetSignalXnames();
    QList<QString> GetSignalYnames();
    QList<QString> GetSignalXYnames();
    QList<QString> GetPartsIds();
    QList<QString> GetWidgetIds();
    QMap<QString, std::shared_ptr<schema::Part>> GetParts();
    std::shared_ptr<schema::Part> GetPart(QString const partId);
    int UpdateWidget(QString const widgetId, bool enable);
    int UpdateWidgetValues(QString const widgetId, QString const valuesNames, QString const values);
    int UpdateWidgetSelectIndex(QString const widgetId, int index);
    int SetCheckBoxStates(const QMap<QString, bool> checkBoxStates);
    int SetInputContents(const QMap<QString, QString> inputContents);
	int SetBorderBlink(const QString schemaId, const bool activation);
	int SetBorder(const QString &schemaId, const QString &color);
    int UpdateYconfig(QString const idY, QPair<qreal, qreal> range);
    int UpdateYconfig(QString const idY, QPair<qreal, qreal> range, qreal newNominalValue);
    int UpdateXYconfig(QString const idXY, QList<qreal> range);//QPair<qreal,qreal> o QList<qreal>
    int UpdateName(const QString idContainer, const QString newName);
    int ClearContainer(const QString idContainer);
    int ClearSchemaImages(const QString idSchema);
    int DisplaySchemaImage(const QString idSchema, const QString image);
    int ClearPartDefects(const QString partId);
    int SelectTableRow(const QString idTable, const QString row);
    QString GetValueFromRow(const QString columnName, const QString rowValues);
    int SendData(QMap<QString, QVariant> const &xIds, QMap<QString, QVariant> const &data, bool boolSendNow);
    int SendData(QMap<QString, QList<QVariant> > const &xIds, QMap<QString, QList<QVariant> > const &data, bool boolSendNow, QString user = nullptr);
    int SendData(QString const xyId, QList<QPointF> const &data, bool boolSendNow);
    int SendLog(QString idRegister, QString logLine, QString user = nullptr);
    int SendLog(QString idRegister, QString logLine, QDateTime datetime, QString user = nullptr, bool disableShowDialog = false);  // Este se usa para enviar logs previamente guardados en una base de datos
    int SendAlert(QString alert, QString username = nullptr);
	int SendSaveFile(QString fileName, QString fileContents, QString user);
	int ChangeSchemaImageSrc(QString schemaId, QString src);
	int DrawSchemaImage(QString schemaId, QString src);
	int ChangeSchemaDataPosSize(QString dataId, QPointF pos, QPointF size = QPointF(-1, -1));
	int ChangeSchemaTextDataPosSize(QString textDataId, QPointF pos, QPointF size = QPointF(-1, -1));
	int GetClickFromSchema(QString schemaId, QString command);
	int SelectDefectInSchema(const QString schemaId, const int defectId);

    std::string GetPGConnection() const {return postgresConnectionParameters;}
    QSqlDatabase *GetSqliteDb() {return &this->sqliteDb;}

    QList<std::shared_ptr<SignalData>> getSignalsData() const {return signalsData;}
    QList<std::shared_ptr<RiWidget>> getWidgets() const {return widgets;}
    QUrl getRIUrl() const {return "https://" + serverAddress + ":" + QString::number(webPort);}

    int WriteUser(const QString name, const QString user, const QString password);
    int DeleteUser(const QString username);

public slots:
    void dataFromClient(QMap<QString, QString>);
    void clientInterfaceReady(QString);
    int SendDefects(QString message);

private:
    void sendSignalConfig(QWebSocket *clientSocket, ClientConnection *client);
    void ReadBasicIni();
    void ReadSignalIni();
    void ReadParts();
    void ReadInteractiveTables();
    void ReadWidgets();
    int ConfigureWebServer();
    int ConfiguraSocketServer();
    int SendToClients(QMap<QString, QList<QVariant> > const &data, bool boolSendNow, const QString user = nullptr);
    qint16 getCurrentSessions(); //número actual de sesiones de usuario abiertas
private slots:
    void on_newWebServerSocketConnection();
    void on_clientDisconnected(int clientId);
signals:
    void newDataFromClient(QMap<QString, QString>); //!< Se debe emitir cuando se reciben datos desde el cliente relativos a controles.
    void newClientInterfaceReady(QString);
protected:
    QString version;
    QString appname;
    QString appver;
    qint32 socketPort;  //!< Los hacemos como qint32 porque la librería XML no admite los unsigned y para que no se pierda ningún posible valor de puerto que puede llegar a 65500.
    qint32 webPort;  //!< Los hacemos como qint32 porque la librería XML no admite los unsigned y para que no se pierda ningún posible valor de puerto que puede llegar a 65500.
    QString serverAddress;
    qint16 maxSessions;
    QString webDocsPath;
    QString configPath;
    QString certificatePath;
    QString privateKeyPath;
    QWebSocketServer *server;
//    QList<std::shared_ptr<ClientConnection>> clients;
    QMap<int, ClientConnection *> clients;
    QList<std::shared_ptr<SignalData>> signalsData;
    QList<std::shared_ptr<schema::Part>> parts;
    QList<std::shared_ptr<InteractiveTable>> interactiveTables;
    QList<std::shared_ptr<RiWidget>> widgets;
    std::unique_ptr<BasicWebServer> webServer;
    bool secureConnection; ///El usuario de RemoteInterface decide si el servidor funciona con HTTP o HTTPS. Si secureConnection es false, la aplicación es vulnerable a sniffing.

    QString dbPath;
    QSqlDatabase sqliteDb;
    const std::string postgresConnectionParameters = "host=localhost user=developer password=dsiplus2007 port=5432 dbname=remoteinterface";


    friend class ClientConnection; //necesito acceder a maxSessions y currentSessions
};

#endif // REMOTEINTERFACE_H
