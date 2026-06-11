#ifndef MEASUREMENTWIDGET_H
#define MEASUREMENTWIDGET_H

#include <QWidget>

namespace Ui { class MeasurementWidget; }

namespace Sm {

class Measurement;
class MeasurementWidget : public QWidget
{
		Q_OBJECT
		Measurement* mMeasurement = nullptr;
	public:
		explicit MeasurementWidget(Measurement* m, QWidget *parent = nullptr);
		~MeasurementWidget();

	private slots:
		void onUpdateMeasurementParameters();

	private:
		void loadWidgets();
		Ui::MeasurementWidget *ui;
};
}

#endif // MEASUREMENTWIDGET_H
