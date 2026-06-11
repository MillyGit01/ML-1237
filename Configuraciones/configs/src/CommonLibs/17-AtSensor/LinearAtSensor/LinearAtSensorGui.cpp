#include "LinearAtSensorGui.h"
#include "ui_LinearAtSensorGui.h"
#include "LinearAtSensor.h"
#include <QFileDialog>
#include <QCoreApplication>
#include <QSettings>

#define	 SETTINGS_NAME "SETTINGS_NAME"
#define	 SETTINGS_PATH "SETTINGS_PATH"
#define	 SETTINGS_INCREMENT "SETTINGS_INCREMENT"



LinearAtSensorGui::LinearAtSensorGui(LinearAtSensor* sensor, QWidget *parent) :
	QWidget(parent), mSensor(sensor), ui(new Ui::LinearAtSensorGui)
{
	ui->setupUi(this);

	QCoreApplication::setOrganizationName("CINSystems");
	QCoreApplication::setOrganizationDomain("cinsystems.es");
	QCoreApplication::setApplicationName("LinearAtSensorGui");

	ui->horizontalLayout_12->addWidget(sensor->getUI());
	QSettings setting;

	ui->filepath->setText(setting.value(SETTINGS_PATH).toString());
	ui->filename->setText(setting.value(SETTINGS_NAME).toString());
	ui->increment->setValue(setting.value(SETTINGS_INCREMENT).toDouble());
}

LinearAtSensorGui::~LinearAtSensorGui()
{
	delete ui;
}

void LinearAtSensorGui::on_acquiire_clicked()
{
	mSensor->setOutputRawFilePath(ui->filepath->text());
	mSensor->setScanName(ui->filename->text());
	mSensor->setScanIncrement(ui->increment->value());
	mSensor->setScanIncrementDirection(ui->postive->isChecked() ? AtScanBase::POSITIVE : AtScanBase::NEGATIVE);
	mSensor->startAcquisition(QVector3D(ui->x->value(),ui->y->value(),ui->z->value()),QVector3D(0,ui->ry->value(),0));
}

void LinearAtSensorGui::on_postive_toggled(bool checked)
{
	ui->negative->setChecked(!checked);
}

void LinearAtSensorGui::on_negative_toggled(bool checked)
{
	ui->postive->setChecked(!checked);
}

void LinearAtSensorGui::on_browse_clicked()
{
	QString filepath = QFileDialog::getExistingDirectory(this,tr("Select the output path"),"/home/developer/",
														 QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
	ui->filepath->setText(filepath);
}

void LinearAtSensorGui::on_filepath_textChanged(const QString &arg1)
{
	QSettings settings;
	settings.setValue(SETTINGS_PATH,arg1);
}

void LinearAtSensorGui::on_filename_textChanged(const QString &arg1)
{
	QSettings settings;
	settings.setValue(SETTINGS_NAME,arg1);
}

void LinearAtSensorGui::on_stop_clicked()
{
	mSensor->stopAcquisition();
}

void LinearAtSensorGui::on_increment_valueChanged(double arg1)
{
	QSettings settings;
	settings.setValue(SETTINGS_INCREMENT,arg1);
}
