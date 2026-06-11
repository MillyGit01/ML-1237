#include "BasicWebServer.h"

#include "mongoose.h"  // Se pone MG_ENABLE_SSL a 1
#include <03-DSIplusUtil/LogCompose.h>

static struct mg_serve_http_opts s_http_server_opts;
static void ev_handler(struct mg_connection *nc, int ev, void *p) {
    if (ev == MG_EV_HTTP_REQUEST) {
        mg_serve_http(nc, static_cast<struct http_message *>(p), s_http_server_opts);
    }
}

/**
 * @brief BasicWebServer::BasicWebServer
 * Inicializa el objeto de servidor básico, listo para arrancar servidor.
 * @param portIn Puerto sobre el que se realiza la conexión HTTP. Por defecto estaría en 8080.
 * @param webDocsPath Directorio absoluto de la carpeta donde están alojados los archivos HTML, CSS y Javascript de la aplicación web.
 * La carpeta debe alojar un index.html.
 * @param secureConnection true: el servidor realiza conexión HTTPS, false: el servidor realiza conexión HTTP.
 * @param certificatePath Directorio absoluto del certificado SSL público del servidor. Si no se realiza conexión HTTPS este parámetro se ignora.
 * @param privateKeyPath Directorio absoluto de la clave privada del servidor. Si no se realiza conexión HTTPS este parámetro se ignora.
 * @param parent
 */
BasicWebServer::BasicWebServer(quint16 portIn, QString webDocsPath, bool secureConnection, QString certificatePath, QString privateKeyPath, QObject *parent) :
    QObject(parent), port(portIn), secureConnection(secureConnection)
{
    this->certificatePath = certificatePath.toUtf8();  // TODO, vigilar que se cargan bien los archivos SSL
    this->privateKeyPath = privateKeyPath.toUtf8();
    this->webDocsPath = webDocsPath.toUtf8();  // TODO, verificar que es un directorio válido

    this->mgr = std::make_unique<mg_mgr>();
    memset(this->mgr.get(), 0, sizeof(*this->mgr.get()));
    this->bind_opts = std::make_unique<mg_bind_opts>();
    memset(this->bind_opts.get(), 0, sizeof(*this->bind_opts.get()));

    s_http_server_opts.document_root = this->webDocsPath.constData();  // Serve current directory
    s_http_server_opts.enable_directory_listing = "yes";
}

BasicWebServer::~BasicWebServer()
{
    this->StopServer();
    mg_mgr_free(this->mgr.get());
}

/**
 * @brief BasicWebServer::InitServer
 * Arranca el servidor
 * @return
 */
int BasicWebServer::InitServer()
{
    if (!this->running)
    {
        mg_mgr_init(this->mgr.get(), nullptr);
        DSI_LOG_1(TR("Starting web server on port %1").arg(this->port));

        mg_connection *nc = nullptr;
        if (this->secureConnection == true) {
            //El servidor genera conexión HTTPS
            this->bind_opts->ssl_cert = this->certificatePath.constData();
            this->bind_opts->ssl_key = this->privateKeyPath.constData();
            nc = mg_bind_opt(this->mgr.get(), QString::number(this->port).toUtf8().constData(), ev_handler, *this->bind_opts.get());
        } else {
            //El servidor genera conexión HTTP
            nc = mg_bind(this->mgr.get(), QString::number(this->port).toUtf8().constData(), ev_handler);
        }

        if (nc == nullptr)
        {
            DSI_LOG_ERROR(TR("BasicWebServer::InitServer Failed to create listener"));
            return -1;
        }
        mg_set_protocol_http_websocket(nc);

        connect(&this->parallelThread, &QThread::started, this, &BasicWebServer::run);
        this->moveToThread(&this->parallelThread);
        this->running = true;
        this->parallelThread.start();
        return 0;
    } else {
        DSI_LOG_1(TR("Se ha tratado de iniciar BasicWebServer pero ya estaba iniciado."));
        return -1;
    }
}

/**
 * @brief BasicWebServer::run
 * Función que ejecuta el hilo del servidor cuando está operativo.
 */
void BasicWebServer::run()
{
    while (this->isRunning()) {
        mg_mgr_poll(this->mgr.get(), 1000);
    }
}

bool BasicWebServer::isRunning()
{
    QMutexLocker(&this->mutex);
    return this->running;
}

int BasicWebServer::StopServer()
{
    this->mutex.lock();
    this->running = false;
    this->mutex.unlock();

    this->parallelThread.quit();
    this->parallelThread.wait();
    return 0;
}
