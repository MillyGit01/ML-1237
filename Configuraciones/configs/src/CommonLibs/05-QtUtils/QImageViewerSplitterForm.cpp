#include "QImageViewerSplitterForm.h"
#include "ui_QImageViewerSplitterForm.h"
#include <QTabWidget>
#include "QImageViewerForm.h"
#include "niceticks.h"

QImageViewerSplitterForm::QImageViewerSplitterForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::QImageViewerSplitterForm)
{
    count=-1;
    ui->setupUi(this);
    ui->qSplitViewRadioButton->setVisible(false);
}

QImageViewerSplitterForm::~QImageViewerSplitterForm()
{
    delete ui;
}

void QImageViewerSplitterForm::SetImageCount(int i_count)
{
    count=i_count;

    if (ui->qTabViewRadioButton->isChecked())
        on_qTabViewRadioButton_clicked();
    else
        on_qSplitViewRadioButton_clicked();
}

void QImageViewerSplitterForm::on_qSplitViewRadioButton_clicked()
{
    QRect pos=ui->qImagesWidget->geometry();
    if (ui->qImagesWidget)
    {
        delete ui->qImagesWidget;
        ui->qImagesWidget=NULL;
    }
}

void QImageViewerSplitterForm::on_qTabViewRadioButton_clicked()
{
    QRect pos=ui->qImagesWidget->geometry();
    if (ui->qImagesWidget)
    {
        delete ui->qImagesWidget;
        ui->qImagesWidget=NULL;
    }

    QTabWidget* tabWidget=new QTabWidget(this);
    tabWidget->setGeometry(pos);
    ui->qImagesWidget=(QWidget*) tabWidget;
    for (int i=0;i<count;i++)
    {
        tabWidget->addTab(new QImageViewerForm(),QString("Tab %1").arg(i));
    }
    tabWidget->show();
}

template <typename T>
void QImageViewerSplitterForm::DrawImage(int i_image,const char* name,const T *i_pixels, int cols, int rows,qreal pixel_size,qreal minv,qreal maxv)
{
    if (i_image<0 || i_image>=count)
        return;

    if (ui->qTabViewRadioButton->isChecked())
    {
        QTabWidget* tabWidget=(QTabWidget*) ui->qImagesWidget;
        QImageViewerForm* ptForm=(QImageViewerForm*) tabWidget->widget(i_image);
        ptForm->DrawImage(name,i_pixels,cols,rows,pixel_size,minv,maxv,false);
    }
    else
    {

    }

    ui->qScaleMinLineEdit->setText(QString("%1").arg(minv));
    ui->qScaleMaxLineEdit->setText(QString("%1").arg(maxv));

    ui->qScaleLabel->setPixmap(QPixmap::fromImage(QImageViewerForm::Colorbar(ui->qScaleLabel->size(),
                                                           ui->qScaleMinLineEdit->text().toDouble(),ui->qScaleMaxLineEdit->text().toDouble(),
                                                           ui->qGrayLevelCheckBox->isChecked(),palette().background())));
}

template void QImageViewerSplitterForm::DrawImage<ushort>(int i_image,const char* name,const ushort *pixels, int cols, int rows,qreal pixel_size,qreal minv,qreal maxv);
template void QImageViewerSplitterForm::DrawImage<double>(int i_image,const char* name,const double *pixels, int cols, int rows,qreal pixel_size,qreal minv,qreal maxv);
