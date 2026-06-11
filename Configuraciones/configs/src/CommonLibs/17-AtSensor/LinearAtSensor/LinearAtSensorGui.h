#ifndef LINEARATSENSORGUI_H
#define LINEARATSENSORGUI_H

#include <QWidget>

namespace Ui { class LinearAtSensorGui; }

class LinearAtSensor;
class LinearAtSensorGui : public QWidget
{
		Q_OBJECT
		LinearAtSensor* mSensor = nullptr;
	public:
		explicit LinearAtSensorGui(LinearAtSensor* sensor, QWidget *parent = nullptr);
		~LinearAtSensorGui();

	private slots:
		void on_acquiire_clicked();

		void on_postive_toggled(bool checked);

		void on_negative_toggled(bool checked);

		void on_browse_clicked();

		void on_filepath_textChanged(const QString &arg1);

		void on_filename_textChanged(const QString &arg1);

		void on_stop_clicked();

		void on_increment_valueChanged(double arg1);

	private:
		Ui::LinearAtSensorGui *ui;
};

#endif // LINEARATSENSORGUI_H
