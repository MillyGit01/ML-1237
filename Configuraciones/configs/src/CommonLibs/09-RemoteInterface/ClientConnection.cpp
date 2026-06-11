/********************************************************************
============================================================================
 Name        : ClientConnection.cpp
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
#include "ClientConnection.h"
#include "RemoteInterface.h"
#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include "UserData.h"
#include "Part.h"
#include "SignalData.h"
#include "RiWidget.h"
#include "InteractiveTable.h"
#include "RemoteInterface_common.h"
#include <QSqlDatabase>
#include <QSqlQuery>

#include <QFile>

#define XML_BASE "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
#define XML_CONFIGURATION_MSG   "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <Configuration> \
                                        %4 \
                                    </Configuration> \
                                </DSIremoteInterface>"

#define XML_DATA_MSG           "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <Data> \
                                        %4 \
                                    </Data> \
                                </DSIremoteInterface>"

#define XML_DEFECTS_MSG           "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <Defects> \
                                        %4 \
                                    </Defects> \
                                </DSIremoteInterface>"

#define XML_WIDGETS_MSG          "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <Widgets> \
                                        %4 \
                                    </Widgets> \
                                </DSIremoteInterface>"

#define XML_WIDGET_UPDATE_MSG   "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <WidgetUpdate> \
                                        %4 \
                                    </WidgetUpdate> \
                                </DSIremoteInterface>"

#define XML_NAME_UPDATE_MSG   "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <NameUpdate> \
                                        %4 \
                                    </NameUpdate> \
                                </DSIremoteInterface>"

#define XML_CLEAR_CONTAINER_MSG   "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <ClearContainer> \
                                        %4 \
                                    </ClearContainer> \
                                </DSIremoteInterface>"

#define XML_CLEAR_SCHEMA_IMAGES_MSG   "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <ClearSchemaImages> \
                                        %4 \
                                    </ClearSchemaImages> \
                                </DSIremoteInterface>"

#define XML_DISPLAY_SCHEMA_IMAGE_MSG   "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <DisplaySchemaImage> \
                                        %4 \
                                    </DisplaySchemaImage> \
                                </DSIremoteInterface>"
#define XML_SELECT_TABLE_ROW_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <SelectTableRow> \
                                        %4 \
                                    </SelectTableRow> \
                                    </DSIremoteInterface>"

#define XML_ALERT_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <DisplayAlert> \
                                        %4 \
                                    </DisplayAlert> \
                                    </DSIremoteInterface>"

#define XML_SAVE_FILE_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
									<SaveFile> \
										%4 \
									</SaveFile> \
									</DSIremoteInterface>"

#define XML_SET_CHECKBOX_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <SetCheckBox> \
                                        %4 \
                                    </SetCheckBox> \
                                    </DSIremoteInterface>"

#define XML_SET_INPUT_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                <SetInput> \
                                    %4 \
                                </SetInput> \
                           </DSIremoteInterface>"

#define XML_SET_BORDER_BLINK_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
									<SchemaBorderBlink> \
										%4 \
									</SchemaBorderBlink> \
								 </DSIremoteInterface>"

#define XML_SET_BORDER_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
									<SchemaBorder> \
										%4 \
									</SchemaBorder> \
								 </DSIremoteInterface>"

#define XML_GET_CLICK_FROM_SCHEMA_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
									<GetSchemaClick> \
										%4 \
									</GetSchemaClick> \
								 </DSIremoteInterface>"

#define XML_SELECT_DEFECT_SCHEMA_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
									<SelectDefectSchema> \
										%4 \
									</SelectDefectSchema> \
								 </DSIremoteInterface>"

#define XML_CHANGE_SCHEMA_IMAGE_SRC_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
								<ChangeSchemaImageSrc> \
									%4 \
								</ChangeSchemaImageSrc> \
						   </DSIremoteInterface>"

#define XML_DRAW_SCHEMA_IMAGE_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
								<DrawSchemaImage> \
									%4 \
								</DrawSchemaImage> \
						   </DSIremoteInterface>"

#define XML_CHANGE_SCHEMA_DATA_POS_SIZE_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
											<ChangeSchemaDataPosSize> \
											%4 \
											</ChangeSchemaDataPosSize> \
										   </DSIremoteInterface>"

#define XML_CHANGE_SCHEMA_TEXT_DATA_POS_SIZE_MSG "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
											<ChangeSchemaTextDataPosSize> \
											%4 \
											</ChangeSchemaTextDataPosSize> \
										   </DSIremoteInterface>"

#define XML_INFO_MSG           "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <Info> \
                                        %4 \
                                    </Info> \
                                </DSIremoteInterface>"

#define XML_SIGNAL_CONFIG_MSG   "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <SignalConfiguration> \
                                        %4 \
                                    </SignalConfiguration> \
                                </DSIremoteInterface>"

#define XML_PART_CONFIG_MSG   "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <PartConfiguration> \
                                        %4 \
                                    </PartConfiguration> \
                                </DSIremoteInterface>"

#define XML_INTERACTIVE_TABLE_CONFIG_MSG   "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <InteractiveTableConfiguration> \
                                        %4 \
                                    </InteractiveTableConfiguration> \
                                </DSIremoteInterface>"

#define XML_SIGNAL_UPDATE_MSG   "<DSIremoteInterface appName='%1' appVer='%2' datetime='%3'> \
                                    <SignalUpdate> \
                                        %4 \
                                    </SignalUpdate> \
                                </DSIremoteInterface>"

#define TAG_COMMAND             "DSIremoteInterface"
#define ATTR_COMMAND            "command"
#define COMMAND_CONNECT         "connect"
#define COMMAND_CONTROL         "control"
#define COMMAND_REQUEST_SIGNALS "signalrequest"
#define TAG_USER                "User"
#define TAG_PASS                "Password"
#define TAG_BLOCK               "Block"
#define TAG_SIGNAL              "Signal"
#define TAG_VALUE               "v"
#define TAG_VALUE_X             "x"
#define TAG_VALUE_Y             "y"
#define TAG_STATUS              "Status"

ClientConnection::ClientConnection(QWebSocket *socketIn, QObject *parent) : QObject(parent), socket(socketIn), incompleteMessage(false), connected(false)
{
    this->clientId = socketIn->peerPort();
    this->socket->setParent(this);

    this->idConnection = QStringLiteral("%1:%2").arg(this->socket->peerAddress().toString(), QString::number(this->socket->peerPort()));
	DSI_LOG_2(TR("New client connection from: '%1'").arg(this->idConnection));

    connect(this->socket, &QWebSocket::textMessageReceived, this, &ClientConnection::on_newTextMessage);
    connect(this->socket, &QWebSocket::disconnected, this, &ClientConnection::on_disconnect);

    this->remoteInterface = dynamic_cast<RemoteInterface*>(parent);
}

ClientConnection::~ClientConnection()
{
}

/**
 * @brief ClientConnection::SetAppData
 * Actualiza los datos de la aplicación que se insertan en cada mensaje
 * para identificar la aplicación y asegurar que estamos conectados
 * donde creemos.
 * @param appNameIn
 * @param appVerIn
 */
void ClientConnection::SetAppData(QString const &appNameIn, QString const &appVerIn)
{
    this->appNme = appNameIn;
    this->appVer = appVerIn;
}

/**
 * @brief ClientConnection::ReadClientConfig
 * Lee la configuración de pantallas del cliente en función del cliente que se conecta.
 * @return
 */
int ClientConnection::ReadClientConfig()
{
    //QString configData;
    QString filename;
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_CONFIG_PATH "#" TAG_DOCS "#" BASIC_RI_XML_PATH, &filename);
    filename += "/" + this->user + ".ric";
    QFile fid(filename);
    if(!fid.open(QFile::ReadOnly))
    {
		DSI_LOG_WARNING(TR("Reading of user configuration file failed: %1").arg(filename));
        return RI_USERCONFIGFILENAME_FAILED;
    }
    QString xmlContent = fid.readAll();
    QXmlStreamReader xml(XML_BASE+xmlContent);

    if(!xml.readNextStartElement())
    {
        QString e = xml.errorString();
		DSI_LOG_WARNING(TR("User configuration xml empty").arg(filename));
        return RI_USER_CONFIG_FILE_EMPTY;
    }
    QString token = xml.name().toString();
    if(token.compare(TAG_UC_BASE, Qt::CaseInsensitive) != 0)
    {
		DSI_LOG_WARNING(TR("Invalid user configuration xml structure").arg(filename));
        return RI_INCONSISTENT_DATA;
    }

    while (!xml.atEnd() && !xml.hasError()) {
        xml.readNext();
    }

    if(xml.hasError())
    {
		DSI_LOG_WARNING(TR("User configuration xml has errors: '%1'").arg(xml.errorString()));
        return RI_USER_CONFIG_FILE_HAS_ERRORS;
    }

    this->wholeConfig = QString(XML_CONFIGURATION_MSG).arg(this->appNme).arg(this->appVer).arg(QDateTime::currentDateTime().toString(DATETIME_FORMAT)).arg(xmlContent);
    this->wholeConfig = XML_BASE + this->wholeConfig;
    return RI_NO_ERROR;
}

/**
 * @brief ClientConnection::on_newTextMessage
 * Este slot recibe el mensaje enviado desde el cliente y lo procesa.
 * @param message
 */
void ClientConnection::on_newTextMessage(QString message)
{
    if (this->incompleteMessage) {
        this->lastMessage += message;
    } else {
        this->lastMessage = message;
    }
    this->incompleteMessage = false;
    QXmlStreamReader xml;
    xml.addData(this->lastMessage);
    xml.readNext();
    if (xml.hasError())
    {
        if(xml.error() == QXmlStreamReader::PrematureEndOfDocumentError)
        {
            this->incompleteMessage = true;
            return;
        }
        this->SendStatus2User(STATUS_INVALID_MESSAGE, TR("Received invalid message from client"));
		DSI_LOG_WARNING(TR("Client '%1' message error. Line: %2, column: %3, message error: %4. Original message: %5")
						.arg(this->user, QString::number(xml.lineNumber()), QString::number(xml.columnNumber()), xml.errorString(), this->lastMessage));

        return;
    }
    xml.readNextStartElement();
    if(xml.name().toString().compare(TAG_COMMAND, Qt::CaseInsensitive) != 0)
    {
		DSI_LOG_WARNING(TR("Invalid start tag in client message, it was expected: 'DSIremoteInterface' and was found. Original message '%1'").arg(this->lastMessage));
        return;
    }
    // Decidimos qué comando se recibe y lo procesamos.
    QString command = (xml.attributes().value(ATTR_COMMAND)).toString();
    if (command.compare(COMMAND_CONNECT, Qt::CaseInsensitive) == 0)
    {
        if (this->CommandConnect(xml) == 0)
        {
            if (this->SendConfig2User() != 0)
            {
				DSI_LOG_WARNING(TR("Send configuration to user '%1' failed").arg(this->user));
                this->SendStatus2User(STATUS_USER_CONFIGURATION_FAILED, TR("User config send failed"));
                return;
            }
        }
    } else if (command.compare(COMMAND_CONTROL, Qt::CaseInsensitive) == 0) {
        //Emitir una señal con los valores de los controles. ¿Habría que controlar si el usuario tiene permiso para enviar mensajes de control.?
        this->ProcessControlMsg(xml);
    } else if (command.compare(COMMAND_REQUEST_SIGNALS, Qt::CaseInsensitive) == 0) {
        emit clientInterfaceReady(this->user);  // Si nos pide señales es que ya está lista la interfaz para visualizar cosas
    } else {
        this->SendStatus2User(STATUS_INVALID_COMMAND, "Command not recognized");
    }
}

/**
 * @brief ClientConnection::on_disconnect
 * Emite la señal de connectionClosed. Útil para que la clase RemoteInterface sepa cuando un cliente se desconecte.
 */
void ClientConnection::on_disconnect()
{
	DSI_LOG_2(TR("Client connection socket closed: %1. User '%2' disconnected.").arg(this->idConnection, this->user));
    emit this->connectionClosed(this->clientId);
}

/**
 * @brief ClientConnection::ProcessControlMsg
 * Procesa el mensaje de controles y genera la señal que deberá ser recogida por la aplicación principal.
 * @param xml
 */
void ClientConnection::ProcessControlMsg(QXmlStreamReader &xml)
{
    QMap<QString, QString> controls;
    while(xml.readNextStartElement())
    {
        if(xml.name().toString().compare(TAG_CONTROL, Qt::CaseInsensitive) != 0)
            continue;
        const QString key = xml.attributes().value(ATTR_ID).toString();
        const QString value = xml.attributes().value(ATTR_VALUE).toString();
        if(key.length() > 0) {
            controls.insert(key, value);
        }
    }
    emit newControlCommand(controls);
}

/**
 * @brief ClientConnection::CommandConnect
 * Si el comando es de conexión se comprueban las credenciales y en caso positivo
 * se envía la configuración de las pantallas para el usuario al que se le ha concedido acceso.
 * Se comprueba que no se exceda el número máximo de sesiones.
 * @param xml Mensaje XML enviado por el cliente con los datos de un login.
 * @return
 */
int ClientConnection::CommandConnect(QXmlStreamReader &xml)
{
    this->connected = false;
    QString userInput;
    QString passInput;

    // Recojemos el usuario y contraseña enviados
    while(!xml.atEnd())
    {
        xml.readNextStartElement();
        if (xml.name().toString().compare(TAG_USER, Qt::CaseInsensitive) == 0)
            userInput = xml.readElementText();
        else if (xml.name().toString().compare(TAG_PASS, Qt::CaseInsensitive) == 0)
            passInput = xml.readElementText();
    }

    // Si no se especificó el usuario
    if(userInput.length() == 0)
        return -1;

    // Consulta a la base de datos
    const UserData::ValidationResult validation = UserData::singleton()->ValidateUser(userInput, passInput);
    switch (validation) {
        case (UserData::ValidationResult::DatabaseError) :
            return -1;
        case (UserData::ValidationResult::UserNotInDatabase) :
			DSI_LOG_WARNING(TR("User '%1' not recognized").arg(userInput));
            this->SendStatus2User(STATUS_ACCESS_DENIED, TR("User not registered"));
            return -2;
        case (UserData::ValidationResult::IncorrectPassword) :
			DSI_LOG_WARNING(TR("Login failed for user '%1'").arg(userInput));
            this->SendStatus2User(STATUS_ACCESS_DENIED, TR("Invalid Password"));
            return -3;
        case (UserData::ValidationResult::LoginSuccess) :
            break;
    }

    // Si el usuario ya tiene una sesión activa, se cierra.
    const auto clientsMapCopy = this->remoteInterface->clients;
    for (const auto &client : clientsMapCopy) {
        if (client->user == userInput) {
            client->socket->close();
        }
    }

    // Si el número de sesiones abiertas es igual o superior al máximo
    if (this->remoteInterface->getCurrentSessions() >= this->remoteInterface->maxSessions) {
		DSI_LOG_WARNING(TR("User '%1' tried to connect. But the max number of sessions forbids the access").arg(this->user));
        this->SendStatus2User(STATUS_ACCESS_DENIED, TR("MaxSessions Reached"));
        return -4;
    }

    this->user = userInput;
    this->connected = true;
    return 0;
}

/**
 * @brief ClientConnection::SendConfig2User
 * Lee la configuración de cliente y la envía. Si el resultado de la lectura no es exitoso se manda un mensaje de estado.
 * @return
 */
int ClientConnection::SendConfig2User()
{
    int ret = this->ReadClientConfig();
    switch(ret)
    {
    case RI_USERCONFIGFILENAME_FAILED:
        this->SendStatus2User(STATUS_USER_CONFIGURATION_FAILED, TR("User config xml file read failed"));
        break;
    case RI_USER_CONFIG_FILE_HAS_ERRORS:
        this->SendStatus2User(STATUS_USER_CONFIGURATION_FAILED, TR("User config xml file has errors"));
        break;
    case RI_USER_CONFIG_FILE_EMPTY:
        this->SendStatus2User(STATUS_USER_CONFIGURATION_FAILED, TR("User config xml file is empty"));
        break;
    case RI_INCONSISTENT_DATA:
        this->SendStatus2User(STATUS_USER_CONFIGURATION_FAILED, TR("User config xml file bad structure"));
        break;
    case RI_NO_ERROR:
        this->socket->sendTextMessage(this->wholeConfig);
		DSI_LOG_2(TR("User config xml file sent to '%1'").arg(this->user));
        break;
    }
    return ret;
}

/**
 * @brief ClientConnection::SendTextMessage
 * Envía directamente al cliente una string
 * @param msg
 * @return
 */
int ClientConnection::SendTextMessage(QString msg)
{
    this->socket->sendTextMessage(msg);
    return 0;
}

/**
 * @brief ClientConnection::SendSignalUpdate
 * Envía a cliente la actualización de una señal
 * @param signalData Datos a actualizar de la señal. Se toman de ellos el id, rango y nuevo valor nominal de la señal.
 * @return
 */
int ClientConnection::SendSignalUpdate(SignalData *signalData)
{
    QString msgSignalConfig = "";
    const QString id = signalData->GetId();
    const QString range = signalData->GetRange();
    const QString nominal = signalData->GetNominal();

    QString signalTag = "<Signal id='%1' range='%2' nominal='%3'/>";
	signalTag = signalTag.arg(id, range, nominal);
    msgSignalConfig += signalTag;

    QString dsiTagMsg = XML_SIGNAL_UPDATE_MSG;
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), msgSignalConfig);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
    return 0;
}

/**
 * @brief ClientConnection::SendWidgetUpdate
 * Envía a cliente la actualización de un widget (activado/desactivado)
 * @param widget
 * @return
 */
int ClientConnection::SendWidgetUpdate(RiWidget *widget)
{
    QString msgSignalConfig = "";
    const QString id = widget->GetId();
    const QString widgetType = widget->GetWidgetTypeStr();
    const QString enabled= widget->GetEnabled();

    QString widgetTag = "<Widget id='%1' widget_type='%2' enabled='%3'/>";
	widgetTag = widgetTag.arg(id, widgetType, enabled);
    msgSignalConfig += widgetTag;

    QString dsiTagMsg = XML_WIDGET_UPDATE_MSG;
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), msgSignalConfig);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);

    return 0;
}
/**
 * @brief ClientConnection::SendWidgetUpdateValues
 * Envía a cliente la actualización de los items de un widget. Pensado para un ComboBox
 * @param widget
 * @return
 */
int ClientConnection::SendWidgetUpdateValues(RiWidget *widget)
{
    QString msgWidgetUpdateValues = "";
    const QString id = widget->GetId();
    const QString widgetType = widget->GetWidgetTypeStr();
    const QString valuesNames = widget->GetValuesNames();
    const QString values = widget->GetValues();

    QString widgetTag = "<Widget id=\"%1\" widget_type=\"%2\" values_names=\"%3\" values=\"%4\"/>";
	widgetTag = widgetTag.arg(id, widgetType, valuesNames, values);
    msgWidgetUpdateValues += widgetTag;

    QString dsiTagMsg = XML_WIDGET_UPDATE_MSG;
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), msgWidgetUpdateValues);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);

    return 0;
}

int ClientConnection::SendWidgetSelectIndex(RiWidget *widget, int index)
{
    QString msgWidgetSelectIndex = "";
    const QString id = widget->GetId();
    const QString widgetType = widget->GetWidgetTypeStr();

    QString widgetTag = "<Widget id='%1' widget_type='%2' index='%3'/>";
	widgetTag = widgetTag.arg(id, widgetType, QString::number(index));
    msgWidgetSelectIndex += widgetTag;

    QString dsiTagMsg = XML_WIDGET_UPDATE_MSG;
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), msgWidgetSelectIndex);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);

    return 0;
}

/**
 * @brief ClientConnection::SendSignalData
 * Envía a cliente la información sobre las señales cuando se conecta.
 * @param msg
 * @return
 */
int ClientConnection::SendSignalData(QList<std::shared_ptr<SignalData>> signalsData)
{
    QString msgSignalConfig = "";
    for (int i = 0; i < signalsData.length(); i++) {
        const int type = signalsData[i]->GetType();
        const QString id = signalsData[i]->GetId();
        const QString name = signalsData[i]->GetName();
        const QString units = signalsData[i]->GetUnits();
        const QString scale_range = signalsData[i]->GetScaleRange();
        const QString range = signalsData[i]->GetRange();
        const QString nominal = signalsData[i]->GetNominal();
        const QString symbol = signalsData[i]->GetSymbol();

        switch (type) {
            case SignalData::SIGNAL_X: {
                QString signalTag = "<XSignal id='%1' name='%2' units='%3' />";
				signalTag = signalTag.arg(id, name, units);
                msgSignalConfig += signalTag;
                break;
            }
            case SignalData::SIGNAL_Y: {
                QString signalTag = "<YSignal id='%1' name='%2' units='%3' scale_range='%4' range='%5' nominal='%6' symbol='%7'/>";
				signalTag = signalTag.arg(id, name, units, scale_range, range, nominal, symbol);
                msgSignalConfig += signalTag;
                break;
            }
            case SignalData::SIGNAL_XY: {
                QString signalTag = "<XYSignal id='%1' name='%2' units='%3' scale_range='%4' range='%5'/>";
				signalTag = signalTag.arg(id, name, units, scale_range, range);
                msgSignalConfig += signalTag;
                break;
            }
        }
    }
    QString dsiTagMsg = XML_SIGNAL_CONFIG_MSG;
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), msgSignalConfig);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
    return 0;
}

/**
 * @brief ClientConnection::SendPartsData
 * Envía la configuración de las piezas en las que se van a dibujar los defectos.
 * En principio no necesitaríamos esta función.
 * @param parts
 * @return
 */
int ClientConnection::SendPartsData(QList<std::shared_ptr<schema::Part>> parts)
{
    QString msgPartConfig = "";
    for (const auto &part : parts) {
        const QString id = part->GetId();
        const QString schemaImage = part->GetSchemaImage();
        QString signalTag = "<Part id='%1' schema='%2'/>";
		signalTag = signalTag.arg(id, schemaImage);
        msgPartConfig += signalTag;
    }
    QString dsiTagMsg = XML_PART_CONFIG_MSG;
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), msgPartConfig);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
    return 0;
}

int ClientConnection::SendInteractiveTablesData(QList<std::shared_ptr<InteractiveTable>> interactiveTables)
{
    QString msgInteractiveTableConfig = "";
    for (const auto &interactiveTable : interactiveTables) {
        const QString id = interactiveTable->GetId();
        const QString command = interactiveTable->GetCommand();
        QString interactiveTableTag = "<InteractiveTable id='%1' command='%2'/>";
		interactiveTableTag = interactiveTableTag.arg(id, command);
        msgInteractiveTableConfig += interactiveTableTag;
    }
    QString dsiTagMsg = XML_INTERACTIVE_TABLE_CONFIG_MSG;
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), msgInteractiveTableConfig);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
    return 0;
}

/**
 * @brief ClientConnection::SendDefects
 * Envía a los clientes el mensaje XML con nuevos defectos.
 * @param messageDefects Mensaje XML de nuevos defectos. Lo produce la clase Part.
 * @return
 */
int ClientConnection::SendDefects(QString messageDefects)
{
    QString dsiTagMsg = XML_DEFECTS_MSG;
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageDefects);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
    return 0;
}

/**
 * @brief ClientConnection::SendWidgets
 * Envía a cliente los widgets permitidos
 * @param msg
 * @return
 */
int ClientConnection::SendWidgets(QList<std::shared_ptr<RiWidget>> widgets)
{
    QString msgSignalConfig = "";
    for (int i = 0; i < widgets.length(); i++) {
        const RiWidget::WidgetType widgetType = widgets[i]->GetWidgetType();
        const QString id = widgets[i]->GetId();
        const QString enabled = widgets[i]->GetEnabled();
        const QString command = widgets[i]->GetCommand();
        const QString onchangesend = widgets[i]->GetOnChangeSend();
        const QString onreleasesend = widgets[i]->GetOnReleaseSend();
        const QString onclicksend = widgets[i]->GetOnClickSend();
        const QString critic = widgets[i]->GetCritic();
        const QString img_pressed = widgets[i]->GetImgPressed();
        const QString img_released = widgets[i]->GetImgReleased();
        const QString img_disabled = widgets[i]->GetImgDisabled();
        const QString valuesNames = widgets[i]->GetValuesNames();
        const QString values = widgets[i]->GetValues();
        const QString type = widgets[i]->GetType();
        const QString range = widgets[i]->GetRange();
        const QString step = widgets[i]->GetStep();
        const QString initialValue = widgets[i]->GetInitialValue();
        const QString checked = widgets[i]->GetChecked();
        const QString square = widgets[i]->GetSquare();
        const QString commandX = widgets[i]->GetCommandX();
        const QString commandY = widgets[i]->GetCommandY();


        switch (widgetType) {
            case RiWidget::INPUT: {
                QString widgetTag = "<Input id=\"%1\" enabled=\"%2\" onchangesend=\"%3\" type=\"%4\" command=\"%5\"/>";
				widgetTag = widgetTag.arg(id, enabled, onchangesend, type, command);
                msgSignalConfig += widgetTag;
                break;
            }
            case RiWidget::SPINBOX: {
                QString widgetTag = "<SpinBox id=\"%1\" enabled=\"%2\" onchangesend=\"%3\" command=\"%4\" range=\"%5\" step=\"%6\" initialValue=\"%7\"/>";
				widgetTag = widgetTag.arg(id, enabled, onchangesend, command, range, step, initialValue);
                msgSignalConfig += widgetTag;
                break;
            }
            case RiWidget::SLIDER: {
                QString widgetTag = "<Slider id=\"%1\" enabled=\"%2\" onchangesend=\"%3\" onreleasesend=\"%4\" command=\"%5\" range=\"%6\" step=\"%7\" initialValue=\"%8\"/>";
				widgetTag = widgetTag.arg(id, enabled, onchangesend, onreleasesend, command, range, step, initialValue);
                msgSignalConfig += widgetTag;
                break;
            }
            case RiWidget::CHECKBOX: {
                QString widgetTag = "<CheckBox id=\"%1\" enabled=\"%2\" onchangesend=\"%3\" command=\"%4\" checked=\"%5\"/>";
				widgetTag = widgetTag.arg(id, enabled, onchangesend, command, checked);
                msgSignalConfig += widgetTag;
                break;
            }
            case RiWidget::COMBOBOX: {
                QString widgetTag = "<ComboBox id=\"%1\" enabled=\"%2\" onchangesend=\"%3\" command=\"%4\" values_names=\"%5\" values=\"%6\"/>";
				widgetTag = widgetTag.arg(id, enabled, onchangesend, command, valuesNames, values);
                msgSignalConfig += widgetTag;
                break;
            }
            case RiWidget::RADIOBUTTONS: {
                QString widgetTag = "<RadioButtons id=\"%1\" enabled=\"%2\" onchangesend=\"%3\" command=\"%4\" values_names=\"%5\" values=\"%6\"/>";
				widgetTag = widgetTag.arg(id, enabled, onchangesend, command, valuesNames, values);
                msgSignalConfig += widgetTag;
                break;
            }
            case RiWidget::BUTTON: {
                QString widgetTag = "<Button id=\"%1\" enabled=\"%2\" onclicksend=\"%3\" onreleasesend=\"%4\" critic=\"%5\"/>";
				widgetTag = widgetTag.arg(id, enabled, onclicksend, onreleasesend, critic);
                msgSignalConfig += widgetTag;
                break;
            }
            case RiWidget::BUTTONIMG: {
                QString widgetTag = "<ButtonImg id=\"%1\" enabled=\"%2\" onclicksend=\"%3\" onreleasesend=\"%4\" img_released=\"%5\" img_pressed=\"%6\" img_disabled=\"%7\"/>";
				widgetTag = widgetTag.arg(id, enabled, onclicksend, onreleasesend, img_released, img_pressed, img_disabled);
                msgSignalConfig += widgetTag;
                break;
            }
            case RiWidget::JOYSTICK: {
                QString widgetTag = "<Joystick id=\"%1\" enabled=\"%2\" square=\"%3\" commandX=\"%4\" commandY=\"%5\"/>";
				widgetTag = widgetTag.arg(id, enabled, square, commandX, commandY);
                msgSignalConfig += widgetTag;
                break;
            }
        }
    }
    QString dsiTagMsg = XML_WIDGETS_MSG;
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), msgSignalConfig);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
    return 0;
}

/**
 * @brief ClientConnection::SendUpdateName
 * Envía al cliente la actualización del título de un contenedor.
 * @param idContainer
 * @param newName
 * @return
 */
int ClientConnection::SendUpdateName(const QString idContainer, const QString newName)
{
    QString dsiTagMsg = XML_NAME_UPDATE_MSG;
    QString messageUpdateName = "<Name id='%1' newName='%2'/>";
	messageUpdateName = messageUpdateName.arg(idContainer, newName);
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageUpdateName);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
    return 0;
}

/**
 * @brief ClientConnection::SendClearContainer
 * Ordena al cliente que limpie el contenido de un contenedor. No afecta a la persistencia de los datos.
 * @param idContainer
 * @return
 */
int ClientConnection::SendClearContainer(const QString idContainer)
{
    QString dsiTagMsg = XML_CLEAR_CONTAINER_MSG;
    QString messageClearContainer = "<Container id='%1'/>";
    messageClearContainer = messageClearContainer.arg(idContainer);
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageClearContainer);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
    return 0;
}

/**
 * @brief ClientConnection::SendClearSchemaImages
 * Ordena al cliente que invisibilice todas las imágenes superpuestas en el schema especificado.
 * @param idSchema
 * @return
 */
int ClientConnection::SendClearSchemaImages(const QString idSchema)
{
    QString dsiTagMsg = XML_CLEAR_SCHEMA_IMAGES_MSG;
    QString messageClearSchemaImages = "<Schema id='%1'/>";
    messageClearSchemaImages = messageClearSchemaImages.arg(idSchema);
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(),this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageClearSchemaImages);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
    return 0;
}

/**
 * @brief ClientConnection::SendDisplaySchemaImage
 * Ordena al cliente que visibilice la imagen especificada en el schema especificado
 * @param idSchema
 * @param image
 * @return
 */
int ClientConnection::SendDisplaySchemaImage(const QString idSchema, const QString image)
{
    QString dsiTagMsg = XML_DISPLAY_SCHEMA_IMAGE_MSG;
    QString messageDisplaySchemaImage = "<Image idschema='%1' idimage='%2'/>";
	messageDisplaySchemaImage = messageDisplaySchemaImage.arg(idSchema, image);
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageDisplaySchemaImage);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
    return 0;
}

/**
 * @brief ClientConnection::SendSelectTableRow
 * Ordena al cliente que seleccione la fila en la tabla indicada
 * @param idTable
 * @param row Se selecciona la fila cuya variable independiente coincida con este valor
 * @return
 */
int ClientConnection::SendSelectTableRow(const QString idTable, const QString row)
{
    QString dsiTagMsg = XML_SELECT_TABLE_ROW_MSG;
    QString messageSelectTableRow = "<TableRow idtable='%1' row='%2'/>";
	messageSelectTableRow = messageSelectTableRow.arg(idTable, row);
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageSelectTableRow);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
    return 0;

}

/**
 * @brief ClientConnection::SendAlert
 * @param alert  Mensaje de alerta
 * @param username  Nombre de usuario
 * @return
 */
int ClientConnection::SendAlert(QString alert, QString username)
{
    if (username == this->user || username == nullptr) {
        QString dsiTagMsg = XML_ALERT_MSG;
        QString messageAlert = "<Alert message='%1'/>";
        messageAlert = messageAlert.arg(alert);
		dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageAlert);
        this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
        return 0;
    }
	return -1;
}

int ClientConnection::SendSaveFile(QString fileName, QString fileContents, QString user)
{
	if (user == this->user || user == nullptr) {
		QString dsiTagMsg = XML_SAVE_FILE_MSG;
		QString saveFileMsg = QString("<FileName>%1</FileName><FileContents><![CDATA[%2]]></FileContents>").arg(fileName, fileContents);
		dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), saveFileMsg);
		this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
		return 0;
	}
	return -1;
}

/**
 * @brief ClientConnection::SendSetCheckBoxStates
 * @param checkBoxStates
 * @return
 */
int ClientConnection::SendSetCheckBoxStates(const QMap<QString, bool> checkBoxStates)
{
    QString dsiTagMsg = XML_SET_CHECKBOX_MSG;
    QString messageCheckBoxes = "";
	const auto checkBoxStatesKeys = checkBoxStates.keys();
	for (const auto &key : checkBoxStatesKeys) {
        QString messageCheckBox = "<CheckBox id='%1' checked='%2'/>";
		messageCheckBox = messageCheckBox.arg(key, checkBoxStates[key] ? "true" : "false");
        messageCheckBoxes += messageCheckBox;
    }

	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageCheckBoxes);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
    return 0;
}

/**
 * @brief ClientConnection::SendSetInputContents
 * @param inputContents
 * @return
 */
int ClientConnection::SendSetInputContents(const QMap<QString, QString> inputContents)
{
    QString dsiTagMsg = XML_SET_INPUT_MSG;
    QString messageInputs = "";
	const auto inputContentsKeys = inputContents.keys();
	for (const auto &key : inputContentsKeys) {
        QString messageInput = "<Input id='%1' content='%2'/>";
		messageInput = messageInput.arg(key, inputContents[key]);
        messageInputs += messageInput;
    }

	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageInputs);
    this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
	return 0;
}

/**
 * @brief ClientConnection::ChangeSchemaImageSrc
 * Cambia el atributo src de la imagen base del schema especificado.
 * Por ahora funciona para imágenes pequeñas (<< 64 kB)
 * @param schemaId
 * @param src
 * @return
 */
int ClientConnection::ChangeSchemaImageSrc(const QString schemaId, const QString src)
{
	QString dsiTagMsg = XML_CHANGE_SCHEMA_IMAGE_SRC_MSG;
	const QString messageSchema = QString("<Schema id=\"%1\" src=\"%2\"/>").arg(schemaId, src);
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageSchema);
	this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
	return 0;
}

/**
 * @brief ClientConnection::DrawSchemaImage
 * Dibuja encima del schema la imagen especificada (en base 64 y mismas dimensiones que la imagen base)
 * @param schemaId
 * @param src
 * @return
 */
int ClientConnection::DrawSchemaImage(const QString schemaId, const QString src)
{
	QString dsiTagMsg = XML_DRAW_SCHEMA_IMAGE_MSG;
	const QString messageSchema = QString("<Schema id=\"%1\" src=\"%2\"/>").arg(schemaId, src);
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageSchema);
	this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
	return 0;
}

/**
 * @brief ClientConnection::ChangeSchemaDataPosSize
 * Mueve y redimensiona la cota especificada
 * @param dataId
 * @param pos left%, top%
 * @param size width%, height% (-1, -1) para que solo se mueva
 * @return
 */
int ClientConnection::ChangeSchemaDataPosSize(const QString dataId, const QPointF pos, const QPointF size)
{
	bool ok = true;
	ok &= pos.x() >= 0 && pos.x() <= 100;
	ok &= pos.y() >= 0 && pos.y() <= 100;
	ok &= (size.x() >= 0 && size.x() <= 100) || size.x() == -1;
	ok &= (size.y() >= 0 && size.y() <= 100) || size.y() == -1;
	if (!ok) {
		return 0;
	}
	QString dsiTagMsg = XML_CHANGE_SCHEMA_DATA_POS_SIZE_MSG;
	const QString posString = "[" + QString::number(pos.x(), 'f', 2) + "," + QString::number(pos.y(), 'f', 2) + "]";
	const QString sizeString = "[" + QString::number(size.x(), 'f', 2) + "," + QString::number(size.y(), 'f', 2) + "]";
	const QString messageDataPosSize = QString("<Data id=\"%1\" pos=\"%2\" size=\"%3\"").arg(dataId, posString, sizeString);
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageDataPosSize);
	this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
	return 0;
}

/**
 * @brief ClientConnection::ChangeSchemaTextDataPosSize
 * Mueve y redimensiona el TextData especificado
 * @param textDataId
 * @param pos left%, top%
 * @param size width%, height% (-1, -1) para que solo se mueva
 * @return
 */
int ClientConnection::ChangeSchemaTextDataPosSize(const QString textDataId, const QPointF pos, const QPointF size)
{
	bool ok = true;
	ok &= pos.x() >= 0 && pos.x() <= 100;
	ok &= pos.y() >= 0 && pos.y() <= 100;
	ok &= (size.x() >= 0 && size.x() <= 100) || size.x() == -1;
	ok &= (size.y() >= 0 && size.y() <= 100) || size.y() == -1;
	if (!ok) {
		return 0;
	}
	QString dsiTagMsg = XML_CHANGE_SCHEMA_TEXT_DATA_POS_SIZE_MSG;
	const QString posString = "[" + QString::number(pos.x(), 'f', 2) + "," + QString::number(pos.y(), 'f', 2) + "]";
	const QString sizeString = "[" + QString::number(size.x(), 'f', 2) + "," + QString::number(size.y(), 'f', 2) + "]";
	const QString messageTextDataPosSize = QString("<TextData id=\"%1\" pos=\"%2\" size=\"%3\"").arg(textDataId, posString, sizeString);
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageTextDataPosSize);
	this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
	return 0;
}

int ClientConnection::SendSetBorderBlink(const QMap<QString, bool> borderBlinks)
{
	QString dsiTagMsg = XML_SET_BORDER_BLINK_MSG;
	QString messageBlinks = "";
	const auto borderBlinksKeys = borderBlinks.keys();
	for (const auto &key : borderBlinksKeys) {
		QString borderBlink = "<Schema id=\"%1\" activation=\"%2\"/>";
		borderBlink = borderBlink.arg(key, borderBlinks[key] ? "true" : "false");
		messageBlinks += borderBlink;
	}

	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageBlinks);
	this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
	return 0;
}

int ClientConnection::SetBorder(const QString &schemaId, const QString &color)
{
	const QString messageBorder = QString("<Schema id=\"%1\" color=\"%2\"/>").arg(schemaId, color);
	const QString dsiTagMsg = QString(XML_SET_BORDER_MSG).arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageBorder);
	this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
	return 0;
}

int ClientConnection::GetClickFromSchema(const QString &schemaId, const QString &command)
{
	QString dsiTagMsg = XML_GET_CLICK_FROM_SCHEMA_MSG;
	QString messageClick = QString("<Schema id=\"%1\" command=\"%2\"/>").arg(schemaId, command);
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageClick);
	this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
	return 0;
}

int ClientConnection::SelectDefectInSchema(const QString &schemaId, const int defectId)
{
	QString dsiTagMsg = XML_SELECT_DEFECT_SCHEMA_MSG;
	QString messageSelect = QString("<Schema id=\"%1\" defect_id=\"%2\" />").arg(schemaId, QString::number(defectId));
	dsiTagMsg = dsiTagMsg.arg(this->GetAppNme(), this->GetAppVer(), QDateTime::currentDateTime().toString(DATETIME_FORMAT), messageSelect);
	this->socket->sendTextMessage(XML_BASE + dsiTagMsg);
	return 0;
}


/**
 * @brief ClientConnection::SendData
 * Crea la estructura de datos y la envía al cliente al que está conectado este objeto.
 * Dedicado a señales independientes y dependientes, X e Y.
 * @param data Datos de las señales X e Y
 * @return
 */
int ClientConnection::SendData(QMap<QString, QList<QVariant> > const &data, bool boolSendNow)
{
    QXmlStreamWriter writer(&dataStr);

    writer.writeStartElement(TAG_BLOCK);
	const auto dataKeys = data.keys();
	for (const QString &key : dataKeys)
    {
        writer.writeStartElement(TAG_SIGNAL);
        writer.writeAttribute("id", key);
		for (const QVariant &value : data[key])
        {
            writer.writeStartElement(TAG_VALUE);
            writer.writeCharacters(value.toString());
            writer.writeEndElement();
        }
        writer.writeEndElement();
    }
    writer.writeEndElement();

    if(boolSendNow == false) {
        return 0;
    }

    QString dataOut(XML_BASE);
    dataOut += XML_DATA_MSG;
	dataOut = dataOut.arg(this->appNme, this->appVer, QDateTime::currentDateTime().toString(DATETIME_FORMAT), dataStr);
    this->socket->sendTextMessage(dataOut);
    dataStr = "";
    return 0;
}

/**
 * @brief ClientConnection::SendData
 * Crea la estructura de datos y la envía al cliente al que está conectado este objeto.
 * Dedicado a señales XY. Solo se puede enviar una señal XY por cada llamada.
 * @param xyId Identificador de la señal XY.
 * @param data Lista de nuevos puntos XY.
 * @param boolSendNow Si es true los nuevos puntos se mandan ya, si no se acumulan hasta cuando sea true en una próxima llamada de la función.
 * @return
 */
int ClientConnection::SendData(QString const xyId, QList<QPointF> const &data, bool boolSendNow) {
    QXmlStreamWriter writer(&dataStr);
    writer.writeStartElement(TAG_BLOCK);
    writer.writeStartElement(TAG_SIGNAL);
    writer.writeAttribute("id", xyId);
    for(QPointF point : data)
    {
        writer.writeStartElement(TAG_VALUE_X);
        writer.writeCharacters(QString::number(point.x()));
        writer.writeEndElement();

        writer.writeStartElement(TAG_VALUE_Y);
        writer.writeCharacters(QString::number(point.y()));
        writer.writeEndElement();
    }
    writer.writeEndElement();
    writer.writeEndElement();

    if(boolSendNow == false) {
        return 0;
    }

    QString dataOut(XML_BASE);
    dataOut += XML_DATA_MSG;
	dataOut = dataOut.arg(this->appNme, this->appVer, QDateTime::currentDateTime().toString(DATETIME_FORMAT), dataStr);
    this->socket->sendTextMessage(dataOut);
    dataStr = "";
    return 0;
}

/**
 * @brief ClientConnection::SendStatus2User
 * Envía status de conexión a usuario.
 * @param status
 * @param message
 * @return
 */
int ClientConnection::SendStatus2User(QString status, QString message)
{
    QString dataStr;
    QXmlStreamWriter writer(&dataStr);
    writer.writeStartElement(TAG_STATUS);
    writer.writeAttribute("value", status);
    writer.writeCharacters(message);
    writer.writeEndElement();
//    QString dataStr = writer.device()->readAll();
    QString dataOut(XML_BASE);
    dataOut += XML_INFO_MSG;
	dataOut = dataOut.arg(this->appNme, this->appVer, QDateTime::currentDateTime().toString(DATETIME_FORMAT), dataStr);
    this->socket->sendTextMessage(dataOut);
    return 0;
}
