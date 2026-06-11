#include "MeasurementWidget.h"
#include "ui_MeasurementWidget.h"
#include "Measurement.h"

namespace Sm {

MeasurementWidget::MeasurementWidget(Measurement* m, QWidget* parent)
	: QWidget(parent), mMeasurement(m), ui(new Ui::MeasurementWidget)
{
	ui->setupUi(this);
	loadWidgets();
	connect(ui->nominalValue,SIGNAL(valueChanged(double)),this,SLOT(onUpdateMeasurementParameters()));
	connect(ui->tolInf,SIGNAL(valueChanged(double)),this,SLOT(onUpdateMeasurementParameters()));
	connect(ui->tolSup,SIGNAL(valueChanged(double)),this,SLOT(onUpdateMeasurementParameters()));
	connect(ui->limInf,SIGNAL(valueChanged(double)),this,SLOT(onUpdateMeasurementParameters()));
	connect(ui->limSup,SIGNAL(valueChanged(double)),this,SLOT(onUpdateMeasurementParameters()));
	connect(ui->refValue,SIGNAL(valueChanged(double)),this,SLOT(onUpdateMeasurementParameters()));
	connect(ui->offset,SIGNAL(valueChanged(double)),this,SLOT(onUpdateMeasurementParameters()));
	connect(ui->calibEnable,SIGNAL(toggled(bool)),this,SLOT(onUpdateMeasurementParameters()));
}

MeasurementWidget::~MeasurementWidget()
{
	delete ui;
}

void MeasurementWidget::onUpdateMeasurementParameters()
{
	Q_ASSERT(mMeasurement);
	mMeasurement->mInfo.nominal = ui->nominalValue->value();
	mMeasurement->mInfo.minValue = ui->tolInf->value();
	mMeasurement->mInfo.maxValue = ui->tolSup->value();
	mMeasurement->mInfo.minControlLimit = ui->limInf->value();
	mMeasurement->mInfo.maxControlLimit= ui->limSup->value();
	mMeasurement->mInfo.fix = ui->calibEnable->isChecked();
	mMeasurement->mInfo.referenceVal = ui->refValue->value();
	mMeasurement->mInfo.offsetValue = ui->offset->value();
	mMeasurement->mInfo.enable = ui->enable->isChecked();
	mMeasurement->mInfo.evaluate = ui->evaluate->isChecked();
}

void MeasurementWidget::loadWidgets()
{
	Q_ASSERT(mMeasurement);
	ui->name->setText(mMeasurement->name());
	ui->nominalValue->setValue(mMeasurement->nominalValue());
	ui->tolInf->setValue(mMeasurement->minValue());
	ui->tolSup->setValue(mMeasurement->maxValue());
	ui->limInf->setValue(mMeasurement->minControLimitValue());
	ui->limSup->setValue(mMeasurement->maxControlLimitValue());
	ui->calibEnable->setChecked(mMeasurement->isFixup());
	ui->refValue->setValue(mMeasurement->referenceValue());
	ui->offset->setValue(mMeasurement->offsetValue());
	ui->enable->setChecked(mMeasurement->isEnable());
	ui->evaluate->setChecked(mMeasurement->isEvaluable());
}

}


