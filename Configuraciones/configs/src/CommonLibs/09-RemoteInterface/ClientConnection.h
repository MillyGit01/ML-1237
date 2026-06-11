/********************************************************************
============================================================================
 Name        : ClientConnection.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date	     : 13-09-2018
 Copyright   : 2018 DSI+
 WEB	     : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2018, DSI+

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
#ifndef CLIENTCONNECTION_H
#define CLIENTCONNECTION_H

#include <QObject>

#include <QWebSocket>
#include <QXmlStreamReader>
#include <QPointF>

#include <memory>

class RiWidget;
class RemoteInterface;
namespace schema {
class Part;
}
class InteractiveTable;
class SignalData;

/**
 * @brief The ClientConnection class Esta clase representa la conexión con un cliente. Contiene el socket de conexión y la configuración de sus gráficas.
 * La configuración de las gráficas se utiliza para comproba si los tamaños de las variables son consistentes para su representación, mismos datos en X e Y
 */
class ClientConnection : public QObject
{
    Q_OBJECT
public:
    explicit ClientConnection(QWebSocket* socketIn, QObject *parent = nullptr);
    int clientId;
    ~ClientConnection();
    void SetAppData(QString const &appNameIn, QString const &appVerIn);
    int SendData(QMap<QString, QList<QVariant> > const &data, bool boolSendNow);
    int SendData(QString const xyId, QList<QPointF> const &data, bool boolSendNow);
    int SendTextMessage (QString msg);
    int SendSignalUpdate (SignalData *signalData);
    int SendWidgetUpdate (RiWidget *widget);
    int SendWidgetUpdateValues (RiWidget *widget);
    int SendWidgetSelectIndex(RiWidget *widget, int index);
    int SendSignalData (QList<std::shared_ptr<SignalData>> signalsData);
    int SendPartsData (QList<std::shared_ptr<schema::Part>> parts);
    int SendInteractiveTablesData(QList<std::shared_ptr<InteractiveTable>> tables);
    int SendDefects (QString messageDefects);
    int SendWidgets(QList<std::shared_ptr<RiWidget>> widgets);
    int SendUpdateName(const QString idContainer, const QString newName);
    int SendClearContainer(const QString idContainer);
    int SendClearSchemaImages(const QString idSchema);
    int SendDisplaySchemaImage(const QString idSchema, const QString image);
    int SendSelectTableRow(const QString idTable, const QString row);
    int SendAlert(QString alert, QString username = nullptr);
	int SendSaveFile(QString fileName, QString fileContents, QString user);
    int SendSetCheckBoxStates(const QMap<QString, bool> checkBoxStates);
    int SendSetInputContents(const QMap<QString, QString> inputContents);
	int ChangeSchemaImageSrc(const QString schemaId, const QString src);
	int DrawSchemaImage(const QString schemaId, const QString src);
	int ChangeSchemaDataPosSize(const QString dataId, const QPointF pos, const QPointF size = QPointF(-1, -1));
	int ChangeSchemaTextDataPosSize(const QString textDataId, const QPointF pos, const QPointF size = QPointF(-1, -1));
	int SendSetBorderBlink(const QMap<QString, bool> borderBlinks);
	int SetBorder(const QString &schemaId, const QString &color);
	int GetClickFromSchema(const QString &schemaId, const QString &command);
	int SelectDefectInSchema(const QString &schemaId, const int defectId);

    const QString &GetAppNme() {return appNme;}
    const QString &GetAppVer() {return appVer;}

private:
    int ReadClientConfig();
    int CommandConnect(QXmlStreamReader &xml);
    int SendConfig2User();
    int SendStatus2User(QString status, QString message);
    void ProcessControlMsg(QXmlStreamReader &xml);
    QString dataStr = ""; //cada cliente con su dataStr
signals:
    /**
     * @brief connectionClosed
     * Se emite cuando se cierra la conexión del socket del cliente.
     * El receptor de la señal deberá averiguar qué cliente la envió y eliminarlo de la lista de clientes.
     */
    void connectionClosed(int clientId);
    /**
     * @brief clientInterfaceReady
     * Se emite cuando la pantalla del cliente está lista para visualizar datos
     */
    void clientInterfaceReady(QString user);
    /**
     * @brief newControlCommand
     * Se emite cuando se recibe un mensaje con el comando control desde el cliente. El parámetro es un mapa de cadenas de texto
     * en el que la clave es el identificador del widget y su valor de comando.
     */
    void newControlCommand(QMap<QString, QString>);
private slots:
    void on_newTextMessage(QString message);
    void on_disconnect();
private:
	  QWebSocket *socket;
    ///Datos de configuracion
    QString wholeConfig;
    QString signalsDataString;
    QString user;
    QString idConnection;
    QString appNme;
    QString appVer;
    QString lastMessage;
    bool incompleteMessage;
    bool connected;
    RemoteInterface *remoteInterface; //puntero a la interfaz, para acceder al numero de sesiones

    friend class RemoteInterface; //necesito saber si esta connected
};

#endif // CLIENTCONNECTION_H
