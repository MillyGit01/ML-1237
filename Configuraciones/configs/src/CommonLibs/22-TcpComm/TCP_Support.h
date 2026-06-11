#ifndef TCP_SUPPORT_H
#define TCP_SUPPORT_H

#include <QObject>
#include <QMutex>
#include <QTcpServer>

# define    TCP_SERVER_BEG_TAG      QString("<TCP_SERVER_STRING>")
# define    TCP_SERVER_END_TAG      QString("</TCP_SERVER_STRING>")
# define    TCP_CLIENT_BEG_TAG      QString("<TCP_CLIENT_STRING>")
# define    TCP_CLIENT_END_TAG      QString("</TCP_CLIENT_STRING>")
# define    TCP_PAYLOAD_BEG_TAG     QString("<PAYLOAD>")
# define    TCP_PAYLOAD_END_TAG     QString("</PAYLOAD>")

class TCP_Client;
class TCP_ClientUI;
class TCP_Server;
class TCP_ServerUI;

#define TCP_ETB char(23)  // End of transmission block character
#define TCP_END_CHAR TCP_ETB

enum class TcpType
{
	CLIENT,
	SERVER
};

enum class MessageLimit { NONE, PAYLOAD, END_STRING };

enum class TcpClientStatus
{
	CLIENT_DISCONNECTED,
	CLIENT_CONNECTED,
	CLIENT_TRYING
};

enum class TcpClientEvent
{
	TRY_CONNECT,
	CONNECT,
	DISCONNECT,
	DISCONNECT_BY_USER,
	BUSY,
	ERROR,
	RECONNECT_ACTIVATE,
	RECONNECT_DEACTIVATE,
};
Q_DECLARE_METATYPE(TcpClientStatus)
Q_DECLARE_METATYPE(TcpClientEvent)



enum class TcpServerStatus
{
	SERVER_LISTENING,
	SERVER_PAUSED,
	SERVER_CLOSED
};
enum class TcpServerEvent
{
	LISTEN,
	LISTEN_PAUSE,
	LISTEN_ERROR,
	CLOSE,
	ERROR,
	BUSY,
	CLIENT_CONNECTED,
	CLIENT_DISCONNECTED,
	CLIENT_FAILED
};
Q_DECLARE_METATYPE(TcpServerStatus)
Q_DECLARE_METATYPE(TcpServerEvent)


class HostInfo
{
		QHostAddress m_ip;
		quint16 m_port;
	public:
		HostInfo(QHostAddress ip = QHostAddress("0.0.0.0") , quint16 port = 0) : m_ip(ip) , m_port(port) {  qRegisterMetaType<HostInfo>("HostInfo"); }
		HostInfo(const HostInfo& info) : m_ip(info.m_ip) , m_port(info.m_port)  { }
		QHostAddress& refIp()                               { return m_ip; }
		quint16& refPort()                                  { return m_port; }
		quint16 getPort()                                   { return m_port; }
		QHostAddress getIP()                                { return m_ip; }
		void setIP(QHostAddress ip)                         { m_ip = ip; }
		void setPort(quint16 port)                          { m_port = port; }
		void setAtts(HostInfo info)                         { m_ip = info.getIP(); m_port = info.getPort(); }
		void setAtts(QHostAddress ip , quint16 port)        { m_ip = ip; m_port = port; }
		bool operator == (const HostInfo& d) const			{ return (this->m_ip == d.m_ip)  && (this->m_port == d.m_port); }
		QString toString() { return QString().append("[").append(m_ip.toString()).append(" - ").append(QString::number(m_port)).append("]"); }

};

#endif // TCP_SUPPORT_H
