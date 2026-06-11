#ifndef DPISLOTSDETECTORUI_H
#define DPISLOTSDETECTORUI_H

#include <QWidget>
#include <opencv2/opencv.hpp>

namespace Ui { class DpiSlotsDetectorUI; }

class DpiSlotsDetectorUI : public QWidget
{	
		Q_OBJECT
	public:
		explicit DpiSlotsDetectorUI(QWidget *parent = nullptr);
		~DpiSlotsDetectorUI();
		cv::Mat mData;

private slots:
	void on_detectButton_clicked();

	void on_browseButton_clicked();


	void on_LoadButton_clicked();

	void on_browseScanButton_clicked();

	void on_LoadScanButton_clicked();

	void on_scansTable_itemSelectionChanged();

	void on_browsetmp_clicked();

	void on_scansButton_toggled(bool checked);

	void on_imgsButton_toggled(bool checked);

private:
	QImage Mat2QImage(cv::Mat const& src);
	bool loadScanData(QString path);
		Ui::DpiSlotsDetectorUI *ui;
};

#endif // DPISLOTSDETECTORUI_H
