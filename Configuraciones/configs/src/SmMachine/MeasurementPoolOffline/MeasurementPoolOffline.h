#ifndef MEASUREMENTPOOLMANUAL_H
#define MEASUREMENTPOOLMANUAL_H

#include <QWidget>

#include <SmMachine/Machine/MeasurementPool.h>
#include <QFutureWatcher>


namespace Ui { class MeasurementPoolOffline; }
class QTimer;
namespace Sm {

class MeasurementPoolOffline : public QWidget
{
        Q_OBJECT
        QString name;
		QTimer* mTimer = nullptr;
        MeasurementPoolPtr measurementPool = nullptr;
		QFutureWatcher<bool> mLoadWatcher;
		QMap<int,QStringList> mResultsList;
		QMap<int,bool> mResults;
		bool mCalculateAll = false;

    public:
		explicit MeasurementPoolOffline(QWidget *parent = nullptr);
		~MeasurementPoolOffline();
        QMap<int, QString> getAvailableMeasurementsScript(QString path);

	private:
		void loadNewMeasurementPool();

private slots:

        void on_loadScriptButton_clicked();
		void on_loadScansButton_clicked();
		void on_browseScans_clicked();
        void on_calculateButton_clicked();
		void on_browseScriptButton_clicked();
		void onRelease();
		void onTimeout();

		void on_scriptsPath_textChanged(const QString &arg1);

		void on_scnaslLine_textChanged(const QString &arg1);

		void on_dataline_textChanged(const QString &arg1);

		void on_browseData_clicked();

		void on_abortButton_clicked();

		void on_calculateAll_clicked();

		void on_listPools_currentRowChanged(int currentRow);

	private:
		Ui::MeasurementPoolOffline *ui;
};
}

#endif // MEASUREMENTPOOLMANUAL_H
