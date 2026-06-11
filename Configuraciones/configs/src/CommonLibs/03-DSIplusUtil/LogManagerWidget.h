#ifndef LOGMANAGERWIDGET_H
#define LOGMANAGERWIDGET_H

#include <QWidget>
#include "LogCompose.h"
#include "LogManagerModel.h"


namespace Ui { class LogManagerWidget; }

class QStringListModel;
class LogManagerModel;
class LogManagerModelFilter;
class QElapsedTimer;

class LogManagerWidget : public QWidget, LogManagerCB
{
		Q_OBJECT
		LogManagerModel* mLogModel = nullptr;
		LogManagerModelFilter* mLogFiltered = nullptr;
		QTimer* mInactiveTime = nullptr;

	public:
		explicit LogManagerWidget(QWidget *parent = nullptr, int bufferSize = 1000);
		~LogManagerWidget();

		void setLogLevel(LogManagerLevel lv);
		void setDateFormat(const QString& format);


	private:
		virtual bool LogManagerCallback(string cadena, char level, QDateTime dateTime) override;
		Ui::LogManagerWidget *ui;
	private slots:
		void onNewLog(QString str, char level, QDateTime datetime);
		void on_tableView_customContextMenuRequested(const QPoint &pos);
		void on_lineEdit_textChanged(const QString &arg1);
		void onDataChanged();

		void on_warningButton_clicked(bool checked);

		void on_errorButton_clicked(bool checked);

		void on_logsButton_clicked(bool checked);

		bool eventFilter(QObject *obj, QEvent *event) override;

signals:
		void sgNewLog(QString str, char level, QDateTime datetime);
};



#endif // LOGMANAGERWIDGET_H
