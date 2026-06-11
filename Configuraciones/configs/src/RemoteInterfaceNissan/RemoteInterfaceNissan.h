/********************************************************************
============================================================================
 Name        : RemoteInterfaceNissan.h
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
#ifndef REMOTEINTERFACENISSAN_H
#define REMOTEINTERFACENISSAN_H

#include <QObject>
#include <QProcess>
#include <QDialog>
#include <memory>
#include <QMap>

namespace Ui {
class RemoteInterfaceNissan;
}

struct Criterion;
struct Part;
struct Log;
struct NewLot;

class TCP_Client;
class TCP_Server_Nissan;
class RemoteInterface;

class RemoteInterfaceNissan : public QDialog
{
    Q_OBJECT
    QProcess * mStationProcess1 = nullptr;
    QProcess * mStationProcess2 = nullptr;
public:
    explicit RemoteInterfaceNissan(QWidget *parent = nullptr);
    ~RemoteInterfaceNissan();
    std::unique_ptr<RemoteInterface> remoteInterface;

private:
	/**
	 * @brief
	 * Envía defectos y medidas a la pantalla de operario.
	 * Actualiza de paso títulos de contenedores necesarios.
	 * @param part
	 */
	void sendPartContentsToOperario(const Part &part);
    /**
     * @brief newLot
     * Los nuevos discos tendrán el nombre de lote asociado. Borra la tabla de discos en las interfaces gráficas.
     * @param lot  Nuevo lote de producción
     */
    int newLot(QString lot);
    /**
     * @brief mapZoneParametersToWidgets
     * @param zoneParametersList
     * Mapea una lista de criterios de detección de defecto a los widgets correspondientes
     */
	void mapZoneParametersToWidgets(QList<Criterion> zoneParametersList, QMap<QString, bool> &checkBoxStates, QMap<QString, QString> &inputContents);
    /**
     * @brief readCriterionsFromDatabase
     * Lee los criterios de zonas de escaneo y los envía a la pantalla de admin
     */
    void readCriterionsFromDatabase();

    /**
     * @brief writeCriterionsToDatabaseAndNissanCores
     * Escribe los criterios en la base de datos y en los Nissan Core
     * @param controls
     */
    void writeCriterionsToDatabaseAndNissanCores(const QMap<QString, QString> controls);

    /**
     * @brief setupBrowser
     * Lanza la ventana de navegador en la que se visualiza la interfaz
     */
    void setupBrowser();
    /**
     * @brief setupNissanCoreServer
     * Lanza el servidor TCP NissanCore para atender a las dos máquinas de la estación
     */
    void setupNissanCoreServer();

    /**
     * @brief displayDefectsZone
     * Dibuja en la pantalla del usuario correspondiente las zonas de discos cuyos nombres se indican
     * @param defectsZoneNames Lista de nombres de las zonas del disco que presentan defectos
     * @param diskNumber Número de disco dentro del lote
     * @param user Nombre del usuario: operario o admin
     */
    void displayDefectsZone(const QSet<QString> &defectsZoneNames, const int diskNumber, QString user);

    /**
     * @brief clearClient
     * Limpiamos tabla de discos del lote y schemas, del usuario indicado.
     * Ponemos títulos por defecto a los contenedores.
     * @param user Nombre de usuario: operario o admin
     */
    void clearClient(const QString user);
	/**
	 * @brief
	 * Actualiza los contadores presentes en operario (ok, nok, abortados, inspeccionados)
	 * Se cuenta desde las 00:00 del presente día.
	 */
	void updateOperarioCounters();
	/**
	 * @brief
	 * Genera un informe en formato CSV de las piezas + defectos
	 * @param lotId
	 * @param user
	 * @return
	 */
	QString generateCsvReport(const int lotId, const QString &user);

private slots:
    void on_newControlCommand(QMap<QString, QString>);
    void on_newClientInterfaceReady(QString);

    void on_tcpSendMessage_clicked();

	void on_newDisk(std::shared_ptr<Part> disk);  // Si nos llegan todos los datos de un nuevo disco

    void on_newLog(std::shared_ptr<Log> log);

    void on_newLot(std::shared_ptr<NewLot> newLot);

    void on_newCurrentCriterions(QList<std::shared_ptr<Criterion>> currentCriterions);

	void on_resetOperarioCounters();
	void onStation1StateChanged(QProcess::ProcessState state);
	void onStation2StateChanged(QProcess::ProcessState state);
	void onStationErrorOcurred(QProcess::ProcessError error);
	void onStartStation1();
	void onStartStation2();

private:
    Ui::RemoteInterfaceNissan *ui;

    std::unique_ptr<TCP_Client> m_client;
    std::unique_ptr<TCP_Server_Nissan> m_server;
	QString mConfig1, mConfig2, mAppPath;

    std::unique_ptr<class QWebEngineView> view;
    std::unique_ptr<class QShortcut> shortcut;

    bool secureRemoteInterface = false;
    QString webServerUrl;

signals:
    // Para simular un cliente que es una estación Nissan Core...
    void sendNissanCoreMessage(QByteArray mssg);
};

#endif // REMOTEINTERFACENISSAN_H
