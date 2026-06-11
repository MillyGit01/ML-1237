#include "DpiSlotsDetectorUI.h"
#include "ui_DpiSlotsDetectorUI.h"
#include <QFileDialog>
#include <03-DSIplusUtil/LogCompose.h>
#include "DpiSlotsDetector.h"
#include <QElapsedTimer>
#include <15-Camera/ReadWriteMatRaw.h>
#include <05-QtUtils/CvImgToQImageARGB32.h>

DpiSlotsDetectorUI::DpiSlotsDetectorUI(QWidget *parent) : QWidget(parent), ui(new Ui::DpiSlotsDetectorUI)
{
	ui->setupUi(this);
}

DpiSlotsDetectorUI::~DpiSlotsDetectorUI()
{
	delete ui;
}

void DpiSlotsDetectorUI::on_detectButton_clicked()
{
	DpiSlotsDetector::Params params;
	params.minRadius = ui->minRadius->value();
	params.maxRadius = ui->maxRadius->value();
	params.minZ = ui->minZ->value();
	params.maxZ = ui->maxZ->value();
	params.radiusThreshold = ui->radThreshold->value();
	params.doThresholing = ui->thresholdenable->isChecked();
	params.threshold = ui->threshold->value();
	params.maxThresholdValue = ui->maxthresholdvalue->value();
	params.maxCannyThreshold =  ui->maxcannythreshold->value();
	params.minCannyThreshold =  ui->mincannythreshold->value();
	params.gaussianKernel =  ui->gaussianKernel->value();
	params.gaussianSigmaX =  ui->gaussiansigmax->value();
	params.gaussianSigmaY =  ui->gaussiansigmay->value();
	params.closingKernel =  ui->closingkernel->value();
	params.closingIterations =  ui->closigiterations->value();
	params.houghLinesRho =  ui->houglinesrho->value();
	params.houghLinesTheta =  ui->houglinestheta->value();
	params.houghLinesThreshold =  ui->houglinesthreshold->value();
	params.houghLinesMinLine =  ui->houglinesminline->value();
	params.houghLinesMaxGap =  ui->houglinesmaxgap->value();
	params.finishHoriDilate =  ui->finishhoridilate->value();
	params.middlePosition =  ui->middleposition->value();
	params.windowSeparation =  ui->windowseparation->value();
	params.windowSize =  ui->windowsize->value();
	params.minBlobSize =  ui->minblobsize->value();
	params.minSlotSize =  ui->minslotsize->value();
	params.candidatesMaxGap =  ui->cadidatesmaxgap->value();
	params.maxLinesDesviation =  ui->maxlinesdesviation->value();
	params.slotVerticalOffset =  ui->slotverticaloffset->value();
	params.slotHorizontalOffset =  ui->slothorioffset->value();
    params.miniSlot = ui->qMiniSlot->isChecked();
    params.second_search = ui->qSecondSearch->isChecked();

	params.debug = true;
	params.debug_filePath = ui->tmppfolder->text();

	if(params.debug_filePath.isEmpty())
	{
		DSI_LOG_WARNING(TR("Tmp folder empty. Impossible detect slot"));
		return;
	}


	if(mData.empty())
	{
		DSI_LOG_WARNING(TR("Scan data empty. Impossible detect slot"));
		return;
	}

	DpiSlotsDetector detector("SlotDetectorUI",mData);

	if(ui->imgsButton->isChecked())
		detector.setFilteredImg(mData);

	detector.setParams(params);
    bool ok;
    QList<cv::Rect> slotsfound = detector.detect(ok);


	DpiSlotsDetector::Imgs imgs = detector.getDebugImgs();

	ui->img1->setPixmap(QPixmap(imgs.beginImgPath).scaledToWidth(ui->img1->width(),Qt::SmoothTransformation));
	ui->img2->setPixmap(QPixmap(imgs.thresholdImgPath).scaledToWidth(ui->img2->width(),Qt::SmoothTransformation));
	ui->img3->setPixmap(QPixmap(imgs.gaussianImgPath).scaledToWidth(ui->img3->width(),Qt::SmoothTransformation));
	ui->img4->setPixmap(QPixmap(imgs.cannyImgPath).scaledToWidth(ui->img4->width(),Qt::SmoothTransformation));
	ui->img5->setPixmap(QPixmap(imgs.closingImgPath).scaledToWidth(ui->img5->width(),Qt::SmoothTransformation));
	ui->img6->setPixmap(QPixmap(imgs.finalFilteredImgPath).scaledToWidth(ui->img6->width(),Qt::SmoothTransformation));
	ui->img7->setPixmap(QPixmap(imgs.debugImgPath).scaledToWidth(ui->img7->width(),Qt::SmoothTransformation));
}

QImage DpiSlotsDetectorUI::Mat2QImage(cv::Mat const& src)
{
	if(src.empty())
		return  QImage();
	cv::Mat temp(src.cols,src.rows,src.type());
	cvtColor(src, temp,CV_BGR2RGB);
	QImage dest= QImage((uchar*) temp.data, temp.cols, temp.rows, temp.step, QImage::Format_RGB888);
	return dest;
}

void DpiSlotsDetectorUI::on_browseButton_clicked()
{
	QString filepath = QFileDialog::getOpenFileName(this,tr("Select Slot detector config"),"/home/developer/Nissan/scripts");
	ui->browseline->setStyleSheet("");
	ui->browseline->setText(filepath);
}

void DpiSlotsDetectorUI::on_LoadButton_clicked()
{
	bool ok;
	DpiSlotsDetector::Params params  =  DpiSlotsDetector::LoadParamsFromXml(ui->browseline->text(),&ok);

	if(!ok)
	{
		DSI_LOG_WARNING(TR("Impossible load slot detector parameters"));
		ui->browseline->setStyleSheet("background-color:lightred");
		return;
	}

	ui->minRadius->setValue(params.minRadius);
	ui->maxRadius->setValue(params.maxRadius);
	ui->minZ->setValue(params.minZ);
	ui->maxZ->setValue(params.maxZ);
	ui->radThreshold->setValue(params.radiusThreshold);

	ui->thresholdenable->setChecked(params.doThresholing);
	ui->threshold->setValue(params.threshold);
	ui->maxthresholdvalue->setValue(params.maxThresholdValue);
	ui->maxcannythreshold->setValue(params.maxCannyThreshold);
	ui->mincannythreshold->setValue(params.minCannyThreshold);
	ui->gaussianKernel->setValue(params.gaussianKernel);
	ui->gaussiansigmax->setValue(params.gaussianSigmaX);
	ui->gaussiansigmay->setValue(params.gaussianSigmaY);
	ui->closingkernel->setValue(params.closingKernel);
	ui->closigiterations->setValue(params.closingIterations);
	ui->houglinesrho->setValue(params.houghLinesRho);
	ui->houglinestheta->setValue(params.houghLinesTheta);
	ui->houglinesthreshold->setValue(params.houghLinesThreshold);
	ui->houglinesminline->setValue(params.houghLinesMinLine);
	ui->houglinesmaxgap->setValue(params.houghLinesMaxGap);
	ui->finishhoridilate->setValue(params.finishHoriDilate);
	ui->middleposition->setValue(params.middlePosition);
	ui->windowseparation->setValue(params.windowSeparation);
	ui->windowsize->setValue(params.windowSize);
	ui->minblobsize->setValue(params.minBlobSize);
	ui->minslotsize->setValue(params.minSlotSize);
	ui->cadidatesmaxgap->setValue(params.candidatesMaxGap);
	ui->maxlinesdesviation->setValue(params.maxLinesDesviation);
	ui->slotverticaloffset->setValue(params.slotVerticalOffset);
	ui->slothorioffset->setValue(params.slotHorizontalOffset);
	ui->browseline->setStyleSheet("background-color:lightgreen");
    ui->qMiniSlot->setChecked(params.miniSlot);
    ui->qSecondSearch->setChecked(params.second_search);


}

void DpiSlotsDetectorUI::on_browseScanButton_clicked()
{
	QString filepath = QFileDialog::getOpenFileName(this,tr("Select scan data"),"/home/developer/Nissan/scripts");
	ui->browseScanline->setStyleSheet("");
	ui->browseScanline->setText(filepath);
}

void DpiSlotsDetectorUI::on_LoadScanButton_clicked()
{
	QFile inputFile(ui->browseScanline->text());
	if (inputFile.open(QIODevice::ReadOnly))
	{
		ui->scansTable->clear();
		ui->scansTable->setColumnCount(1);
		QTextStream in(&inputFile);
		while (!in.atEnd())
		{
			QString line = in.readLine();
			ui->scansTable->insertRow (ui->scansTable->rowCount() );
			ui->scansTable->setItem ( ui->scansTable->rowCount()-1,0, new QTableWidgetItem(line));
		}
		inputFile.close();
		ui->browseScanline->setStyleSheet("background-color:lightgreen");
		return;
	}
	ui->browseScanline->setStyleSheet("background-color:lightred");


}

bool DpiSlotsDetectorUI::loadScanData(QString path)
{
	QElapsedTimer el;
	el.start();
	if(ui->scansButton->isChecked())
	{
		DSI_LOG_1(TR("Reading scan data from %1.").arg(path));
	if(ReadWriteMatRaw::ReadMatRaw(path,0,&mData))
		{
                mData.convertTo(mData,CV_64FC4);
			DSI_LOG_1(TR("Data scan loaded! (Load time: %2 ms) ").arg(el.elapsed()));
			return true;
		}
	}
	else
	{
		DSI_LOG_1(TR("Reading img data from %1.").arg(path));
		mData = cv::imread(path.toStdString(),cv::IMREAD_GRAYSCALE);
		return true;
	}

	DSI_LOG_WARNING(TR("Impossible load scan data from %1").arg(path));
	return false;
}

void DpiSlotsDetectorUI::on_scansTable_itemSelectionChanged()
{
	int selectRow =  ui->scansTable->selectionModel()->currentIndex().row();
	QString scanPath = ui->scansTable->item(selectRow,0)->text();
	if(!loadScanData(scanPath))
		return;
	on_detectButton_clicked();
}

void DpiSlotsDetectorUI::on_browsetmp_clicked()
{
	QString filepath = QFileDialog::getExistingDirectory(this,tr("Select tmp folder"),"/home/developer/tmp/",QFileDialog::ShowDirsOnly);
	ui->tmppfolder->setText(filepath);
}

void DpiSlotsDetectorUI::on_scansButton_toggled(bool checked)
{
	ui->imgsButton->setChecked(!checked);
}

void DpiSlotsDetectorUI::on_imgsButton_toggled(bool checked)
{
	ui->scansButton->setChecked(!checked);
}
