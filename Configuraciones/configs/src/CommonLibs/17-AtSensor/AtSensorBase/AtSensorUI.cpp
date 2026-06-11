/****************************************************************************
* Copyright (c) 2021  DSI PLUS                                              *
*                                                                           *
* All rights reserved.                                                      *
*                                                                           *
* Redistribution and use in source and/or binary forms, with or without     *
* modification, are NOT permitted without specific prior written permission.*
*                                                                           *
* Redistributions in binary form must reproduce the above copyright	        *
* notice, this list of conditions and the following disclaimer in the       *
* documentation and/or other materials provided with the distribution.      *
*                                                                           *
* Neither the name of DSI+ nor the names of its contributor                 *
* may be used to endorse or promote products derived from this              *
* software without specific prior written permission.                       *
*                                                                           *
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS       *
* "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT         *
* LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR     *
* A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT      *
* OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,     *
* SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT           *
* LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,     *
* DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON         *
* ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR        *
* TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF        *
* THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH      *
* DAMAGE.                                                                   *
 ****************************************************************************/

/**
 * @file AtSensorUI.cpp
 * @author Daniel Pérez García
 * @date 2020/05/20
 */
#include "ui_AtSensorUI.h"
#include "AtSensorUI.h"
#include "AtSensorParameters.h"
#include "AtSensorBase.h"
#include "AtSensorCore.h"
#include "AtSensorOptionsUI.h"

#include <03-DSIplusUtil/LogCompose.h>

#include <qwt_plot.h>
#include <qwt_legend.h>
#include <qwt_plot_grid.h>
#include <qwt_symbol.h>
#include <qwt_plot_magnifier.h>
#include <qwt_plot_panner.h>
#include <qwt_plot_zoomer.h>
#include <qwt_plot_picker.h>


#include <QTimer>
#include <QMenu>
#include <QWidgetAction>
#include <QLabel>
#include <QActionGroup>


#include <cvb/algorithm.hpp>
#include <cvb/_cexports/c_core_3d.h>
#include <cvb/_cexports/c_core.h>
#include <cvb/_cexports/c_img.h>
#include <cvb/point_cloud_factory.hpp>
#include <cvb/driver/discovery_information.hpp>
#include <cvb/driver/driver.hpp>
#include <cvb/ui/ui.hpp>
#include <cvb/genapi/node_map.hpp>
#include <cvb/driver/stream.hpp>
#include <cvb/core_3d.hpp>


AtSensorUI::AtSensorUI(AtSensorCore* core, QWidget *parent)
	: QWidget(parent), mCore(core), ui(new Ui::AtSensorUI)
{
	ui->setupUi(this);
	this->setWindowTitle(TR("AT Viewer :: DSI Plus :: CIN Systems"));
	setupWidgets();
	updateSensorInfo();
}

AtSensorUI::~AtSensorUI()
{
	delete mCurve;
	delete mPlot;
	delete ui;
}

void AtSensorUI::onUpdateViews()
{
	if(!mCore->isReady())
		return;


	AtFrame inImg = mCore->mLastFrame;

	if(inImg.empty())
		return;

	Cvb::ImagePtr toShowImg;
	if(ui->channelSelected->currentText().compare("DC0") == 0)
		toShowImg = inImg[ui->aoisCount->value() -1].img_dc0;
	else if(ui->channelSelected->currentText().compare("DC1") == 0)
		toShowImg = inImg[ui->aoisCount->value() -1].img_dc1;
	else
		toShowImg = inImg[ui->aoisCount->value() -1].img_dc2;

	ui->millimeters->setEnabled(ui->channelSelected->currentText().compare("DC2") == 0);

	qreal frameRate = mCore->getProfilesRate();
	qreal percent = frameRate / ui->infoFrameRate->text().toDouble() * 100;

	ui->currentFps->setText(QString("%1 (%2%)").arg(QString::number(mCore->getProfilesRate(),'f',1))
							.arg(QString::number(percent,'f',0)));

	if(!toShowImg)
	{
		return;
	}

	view->Refresh(Cvb::MapTo8Bit((*toShowImg.get())));

	if(ui->millimeters->isChecked() && ui->channelSelected->currentText().compare("DC2") == 0)
		plotCalibratedPoints(toShowImg);
	else
		plotSensorData(toShowImg);
}

void AtSensorUI::plotCalibratedPoints(Cvb::ImagePtr img)
{
	int profileSize = img->Width();

	// Loading transform matrix
	if(mCore->mTestMode)				// NOTE: Si no estamos en modo test no tocamos el calibrador y trabajamos con el de la rutina principal
	{
		Cvb::AffineMatrix3D m;
		m = mCore->mCalib->ExtrinsicMatrix();
		m.SetTranslation(Cvb::Vector3D<double>(mCore->mInitPos.x(),mCore->mInitPos.y(),mCore->mInitPos.z()));
		m.SetMatrix(Cvb::Matrix3D(mCore->mInitOri.x(),mCore->mInitOri.y(),mCore->mInitOri.z()));
		mCore->mCalib->SetExtrinsicMatrix(m);
	}

	AtCV3DPointsCompositePtr points(new CV3DPointsComposite());
#ifdef __AT_FLOAT_DATA_TYPE__
	int error = CVC_ERROR_FROM_HRES(Cvb::CExports::CVC3DCreateCalibratedPointCloudFromRangeMap(img->Handle(),mCore->mCalib->Handle(),Cvb::CExports::CVC3DPCF_DTFloat,points->composite));
#else
	int error = CVC_ERROR_FROM_HRES(Cvb::CExports::CVC3DCreateCalibratedPointCloudFromRangeMap(img->Handle(),mCore->mCalib->Handle(),Cvb::CExports::CVC3DPCF_DTDouble,points->composite));
#endif


	if(error)
		DSI_LOG_WARNING(TR("%1 - Impossible generate cloud of points from range map frame (Cvb error: %2)").arg(Q_FUNC_INFO).arg(error));

#ifdef __AT_FLOAT_DATA_TYPE__
	error = CVC_ERROR_FROM_HRES(Cvb::CExports::CVC3DPointCloudGetPointFsPointer(points->composite,points->points,points->size));
#else
	error = CVC_ERROR_FROM_HRES(Cvb::CExports::CVC3DPointCloudGetPointDsPointer(points->composite,points->points,points->size));
#endif

	if(error)
	{
		DSI_LOG_WARNING(TR("%1 - Impossible generate double from cvb compoisite (Cvb error: %2)").arg(Q_FUNC_INFO).arg(error));
		return;
	}

	AtCVC3DPoint* calibratedPoints = points->points;
	QVector<double> xpoints;
	xpoints.reserve(profileSize);
	QVector<double> ypoints;
	ypoints.reserve(profileSize);
	QVector<double> zpoints;
	zpoints.reserve(profileSize);

	Cvb::LinearAccessData data = img->Plane(0).LinearAccess();

	Q_ASSERT_X(data.XInc() != 1, "AtSensorUi","8 bits data haven't been handled");

	QVector<double> profileZdata(profileSize);
	ushort* ptr = (ushort*) data.BasePtr();

	for(int i = 0; i < profileSize; i++)
		profileZdata[i] = double(*(ptr + i));

	for(int c = 0; c < profileSize; c++)
	{
		if(profileZdata.at(c) <= ui->minSensorValue->value()  ||  profileZdata.at(c) >= ui->maxSensoValue->value())
			continue;
		AtCVC3DPoint* currentPointIt = calibratedPoints  + c;
		xpoints.append(currentPointIt->X);
		ypoints.append(currentPointIt->Y);
		zpoints.append(currentPointIt->Z);
	}

	Cvb::CExports::ReleaseObject(points->composite);

	if(!xpoints.count())
		return;


	//TODO: Implementar que se puedan elegir los ejes a mostrar
	if(ui->axis->currentText().compare("XZ") == 0)
		mCurve->setSamples(xpoints.data(),zpoints.data(), xpoints.count());
	else if(ui->axis->currentText().compare("XY") == 0)
		mCurve->setSamples(xpoints.data(),ypoints.data(), xpoints.count());
	else if(ui->axis->currentText().compare("YZ") == 0)
		mCurve->setSamples(ypoints.data(),zpoints.data(), xpoints.count());

	mPlot->replot();
}

void AtSensorUI::plotSensorData(Cvb::ImagePtr img)
{

	int profileSize = img->Width();
	Cvb::LinearAccessData data = img->Plane(0).LinearAccess();

	Q_ASSERT_X(data.XInc() != 1, "AtSensorUi","8 bits data haven't been handled");

	QVector<double> profileXdata(profileSize);
	QVector<double> profileZdata(profileSize);
	ushort* ptr = (ushort*) data.BasePtr();

	for(int i = 0; i < profileSize; i++)
	{
		profileXdata[i] = double(i);
		profileZdata[i] = double(*(ptr + i));
	}

	QVector<qreal> profileXFiltered;
	QVector<qreal> profileZFiltered;

	for(int i = 0; i < profileSize; i++)
	{
		if(profileZdata.at(i) <= ui->minSensorValue->value()  ||  profileZdata.at(i) >= ui->maxSensoValue->value())
			continue;
		profileXFiltered.append(profileXdata.at(i));
		profileZFiltered.append(profileZdata.at(i));
	}

	mPlot->setAxisScale(QwtPlot::xBottom, 0, profileSize );

	mCurve->setSamples(profileXFiltered.data(),profileZFiltered.data(), profileXFiltered.count());

	mPlot->replot();
}

void AtSensorUI::updateSensorInfo()
{
	ui->infoAcquiring->setText(mCore->isAcquiring() ? "ACQUIRING" : "STOPPED");

	QHostAddress ip(mCore->getParameter("Std::GevCurrentIPAddress").toInt());
	ui->infoIP->setText(ip.toString());
	ui->infoSerial->setText(mCore->getParameter("Std::DeviceSerialNumber").toString());
	ui->infoAoiHeight->setText(mCore->getParameter("Cust::AoiHeight").toString());
	ui->infoAoiOffset->setText(mCore->getParameter("Cust::AoiOffsetY").toString());
	ui->infoExportime->setText(mCore->getParameter("Std::ExposureTime").toString());
	ui->infoFramesize->setText(mCore->getParameter("Cust::ProfilesPerFrame").toString());
	ui->infoFrameRate->setText(QString::number(mCore->getParameter("Cust::FrameRate").toDouble(),'f',3));
}

void AtSensorUI::onSetupContextMenu(const QPoint &  pos)
{
	QMenu* menu = new QMenu(mPlot);

	QWidgetAction* wa1 = new QWidgetAction(menu);
	QLabel* lineLable = new QLabel("  Line");
	wa1->setDefaultWidget(lineLable);
	menu->addAction(wa1);

	QAction* solid = menu->addAction("Solid");
	solid->setCheckable(true);
	solid->setChecked(mCurve->style() != QwtPlotCurve::Dots);
	connect(solid,  &QAction::toggled, this,[&](bool checked)
	{
		if(checked)
			mCurve->setStyle(QwtPlotCurve::Lines);
	});
	QAction* points = menu->addAction("Points");
	points->setCheckable(true);
	points->setChecked(mCurve->style() == QwtPlotCurve::Dots);
	connect(points,  &QAction::toggled, this,[&](bool checked)
	{
		if(checked)
			mCurve->setStyle(QwtPlotCurve::Dots);
	});
	auto group1 = new QActionGroup(menu);
	group1->setExclusive(true);
	group1->addAction(solid);
	group1->addAction(points);

	QWidgetAction* wa2 = new QWidgetAction(menu);
	QLabel* scaleLabel = new QLabel("  Scale");
	wa2->setDefaultWidget(scaleLabel);
	menu->addAction(wa2);

	QAction* autoscale = menu->addAction("Auto scale");
	autoscale->setCheckable(true);
	autoscale->setChecked(mPlot->axisAutoScale(QwtPlot::xBottom));
	connect(autoscale,  &QAction::toggled, this,[&](bool checked)
	{
		if(checked)
		{
			mPlot->setAxisAutoScale(QwtPlot::yLeft);
			mPlot->setAxisAutoScale(QwtPlot::xBottom);
		}
	});
	QAction* fixedScale = menu->addAction("Fixed scale");
	fixedScale->setCheckable(true);
	fixedScale->setChecked(!mPlot->axisAutoScale(QwtPlot::xBottom));
	connect(fixedScale,  &QAction::toggled, this,[&](bool checked)
	{
		if(checked)
		{
			mPlot->setAxisAutoScale(QwtPlot::yLeft,false);
			mPlot->setAxisAutoScale(QwtPlot::xBottom,false);
		}
	});
	auto group2 = new QActionGroup(menu);
	group2->setExclusive(true);
	group2->addAction(autoscale);
	group2->addAction(fixedScale);


	menu->popup(mPlot->mapToGlobal(pos));

}

void AtSensorUI::setupWidgets()
{

	view.reset(new Cvb::UI::ImageView(this));
	view->SetUploadMode(Cvb::UI::UploadMode::Viewport);
	view->SetRenderEngine(Cvb::UI::RenderEngine::Raster);
	view->SetWaitForRepaintEnabled(false);

	auto viewLayout = new QHBoxLayout();
	viewLayout->setSpacing(0);
	viewLayout->addItem(new QSpacerItem(40, 20, QSizePolicy::Fixed, QSizePolicy::Minimum));
	viewLayout->addWidget(view.get());

	// Plot configuration
	mPlot = new QwtPlot();
	mPlot->setCanvasBackground(Qt::white);
	mPlot->setContextMenuPolicy(Qt::CustomContextMenu);
	QwtPlotGrid *grid = new QwtPlotGrid();;
	grid->setMajorPen( QColor(64,144,211), 0, Qt::DotLine );
	grid->attach(mPlot);
	mCurve = new QwtPlotCurve();
	mCurve->setStyle(QwtPlotCurve::Dots);
	mCurve->attach(mPlot);
	mCurve->setPen(QColor(57,80,141), 2 ),
			mCurve->setRenderHint( QwtPlotItem::RenderAntialiased, true );
	connect(mPlot,&QwtPlot::customContextMenuRequested,this,&AtSensorUI::onSetupContextMenu);

	QwtPlotMagnifier *plotMagnifier = new QwtPlotMagnifier(mPlot->canvas());
	QwtPlotPanner *plotPanner = new QwtPlotPanner(mPlot->canvas());
	QwtPlotZoomer *plotZoomer = new QwtPlotZoomer(mPlot->canvas(), true);
	QwtPlotPicker *picker = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft,QwtPlotPicker::CrossRubberBand, QwtPicker::ActiveOnly, this->mPlot);

	plotMagnifier->setMouseButton(Qt::MidButton);
	plotMagnifier->setEnabled(true);
	plotPanner->setMouseButton(Qt::LeftButton);
	plotPanner->setEnabled(true);
	plotZoomer->setMousePattern(QwtEventPattern::MouseSelect1, Qt::LeftButton, Qt::ControlModifier);
	plotZoomer->setMousePattern(QwtEventPattern::MouseSelect2, Qt::MidButton);
	plotZoomer->setEnabled(true);
	picker->setRubberBandPen(QColor(Qt::darkCyan));
	picker->setRubberBand(QwtPicker::CrossRubberBand);
	picker->setEnabled(!true);


	// Options Widget AT
	auto options = new AtSensorOptionsUI(mCore,this);
	ui->splitter->addWidget(options);
	ui->widgetsLayout->addLayout(viewLayout);
	//ui->widgetsLayout->addWidget(view.get());
	ui->widgetsLayout->addWidget(mPlot);

	mTimerUpdate = new QTimer(this);
	QObject::connect(mTimerUpdate,&QTimer::timeout,this,&AtSensorUI::onUpdateViews);
	connect(mCore,&AtSensorCore::sg_acquisitionStarted,this,&AtSensorUI::onConnect,Qt::QueuedConnection);
	connect(mCore,&AtSensorCore::sg_acquisitionStopped,this,&AtSensorUI::onDisconnect,Qt::QueuedConnection);

	// Starting test acquisition
	QObject::connect(ui->startButton, &QPushButton::clicked, [=]()
	{
		mCore->setTestMode(true);
		this->onUpdateStartPoint(0);
		mCore->startAcquisition();
	});

	// Stop test acquisition
	QObject::connect(ui->stopButton, &QPushButton::clicked, [=]()
	{
		mCore->stopAcquisition();
		mCore->setTestMode(false);
	});
	connectDoubleSpinBoxes();

	// Beginning state of UI
	ui->startButton->setEnabled(!mCore->mAcquiring);
	ui->stopButton->setEnabled(mCore->mAcquiring);
	ui->testingFrame->setEnabled(!mCore->mAcquiring);
	ui->channelSelected->setEnabled(false);
}

void AtSensorUI::onUpdateStartPoint(double value)
{
	(void) value;
	if(mUpdatingSpinBoxes)
		return;
	mCore->setInitPosition(QVector3D(ui->xPos->value(),ui->yPos->value(),ui->zPos->value()), QVector3D(ui->xOri->value(),ui->yOri->value(),ui->zOri->value()));
}

void AtSensorUI::onConnect()
{
	// Update timer started
	mTimerUpdate->start(mRefreshTimeout_ms);


	AtSensorCore::DCchannels channels = mCore->mOutChannels;
	ui->aoisCount->setMaximum(mCore->mOutAoisCount);
	ui->aoisCount->setEnabled(mCore->mOutAoisCount > 1);

	QString prevChannel = ui->channelSelected->currentText();

	ui->channelSelected->clear();
	int index = 0;
	if(channels.testFlag(AtSensorCore::DC0))
		ui->channelSelected->insertItem(index++,"DC0");
	if(channels.testFlag(AtSensorCore::DC1))
		ui->channelSelected->insertItem(index++,"DC1");
	if(channels.testFlag(AtSensorCore::DC2))
		ui->channelSelected->insertItem(index,"DC2");

	for(int i = 0; i < ui->channelSelected->count(); i++)
		if(ui->channelSelected->itemText(i).compare(prevChannel) == 0)
			ui->channelSelected->setCurrentIndex(i);

	// Handling user interactions
	ui->channelSelected->setEnabled(true);
	ui->startButton->setDisabled(true);
	ui->stopButton->setEnabled(true);

	// Loading start and initial orientations on spin boxes
	updateDoubleSpinBoxes();
	updateSensorInfo();
	if(mCore->mTestMode)
		ui->testingFrame->setEnabled(true);

}

void AtSensorUI::onDisconnect()
{
	// Update timer stopped
	mTimerUpdate->stop();
	updateSensorInfo();
	// Handling user interactions
	ui->startButton->setEnabled(true);
	ui->stopButton->setDisabled(true);
	ui->testingFrame->setEnabled(true);
	ui->channelSelected->setDisabled(true);
	ui->currentFps->setText(QStringLiteral("0 (0%)"));
}

void AtSensorUI::connectDoubleSpinBoxes()
{
	QObject::connect(ui->xPos,static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), this, &AtSensorUI::onUpdateStartPoint);
	QObject::connect(ui->yPos,static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), this, &AtSensorUI::onUpdateStartPoint);
	QObject::connect(ui->zPos,static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), this, &AtSensorUI::onUpdateStartPoint);
	QObject::connect(ui->xOri,static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), this, &AtSensorUI::onUpdateStartPoint);
	QObject::connect(ui->yOri,static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), this, &AtSensorUI::onUpdateStartPoint);
	QObject::connect(ui->zOri,static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), this, &AtSensorUI::onUpdateStartPoint);
}

void AtSensorUI::disconnectDoubleSpinBoxes()
{
	QObject::disconnect(ui->xPos);
	QObject::disconnect(ui->yPos);
	QObject::disconnect(ui->zPos);
	QObject::disconnect(ui->xOri);
	QObject::disconnect(ui->yOri);
	QObject::disconnect(ui->zOri);

}

void AtSensorUI::updateDoubleSpinBoxes()
{
	mUpdatingSpinBoxes = true;
	ui->xPos->setValue(mCore->getInitialPosition().x());
	ui->yPos->setValue(mCore->getInitialPosition().y());
	ui->zPos->setValue(mCore->getInitialPosition().z());
	ui->xOri->setValue(mCore->getInitialOrientation().x());
	ui->yOri->setValue(mCore->getInitialOrientation().y());
	ui->zOri->setValue(mCore->getInitialOrientation().z());
	mUpdatingSpinBoxes = false;
}



