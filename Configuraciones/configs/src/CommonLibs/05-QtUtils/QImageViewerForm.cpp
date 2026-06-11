#include "QImageViewerForm.h"
#include "ui_QImageViewerForm.h"
#include "niceticks.h"
#include "QRowColSelectionDialog.h"
#include <QPainter>
#include <QResizeEvent>
#include "qwt_plot.h"
#include "qwt_plot_curve.h"
#include <qwt_text.h>

#define COLORMAPJET_LENGTH      65536
QVector<uchar> QImageViewerForm::colormapJet=QVector<uchar>();

#define CLAMP(x,min,max) (((x)<(min)) ? (min) : (((x)>(max)) ? (max) : (x)))
#ifndef MIN
#  define MIN(a,b)  ((a) > (b) ? (b) : (a))
#endif

#ifndef MAX
#  define MAX(a,b)  ((a) < (b) ? (b) : (a))
#endif

QImageViewerForm::QImageViewerForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::QImageViewerForm)
{
    data=NULL;
    showColorBar=false;
    btn_external_signal=Qt::LeftButton;
    keyb_external_signal=Qt::NoModifier;
    btn_row_select=Qt::NoButton;
    keyb_row_select=Qt::NoModifier;
    btn_col_select=Qt::NoButton;
    keyb_col_select=Qt::NoModifier;


    ui->setupUi(this);
    CreateColormapJet();

    connect(ui->qImageScrollArea,SIGNAL(PointSelected(QPoint,QPoint,qreal,Qt::MouseButtons,Qt::KeyboardModifiers)),this,SLOT(OnPointSelected(QPoint,QPoint,qreal,Qt::MouseButtons,Qt::KeyboardModifiers)));

    // Se genera el objeto de calibración
#if  defined(QWT_VERSION) && QWT_VERSION>=0x060200
    QwtText row_name("Row", QwtText::PlainText);
    rowView=new QwtPlot(row_name);

    QwtText col_name("Col", QwtText::PlainText);
    colView=new QwtPlot(col_name);
#else
    rowView=new QwtPlot(QString("Row"));
    colView=new QwtPlot(QString("Col"));
#endif

    rowView->setVisible(false);
    rowCurve=new QwtPlotCurve();
    rowCurve->attach(rowView);
    rowSelected=-1;

    colView->setVisible(false);
    colCurve=new QwtPlotCurve();
    colCurve->attach(colView);
    colSelected=-1;
}

QImageViewerForm::~QImageViewerForm()
{
    delete ui;
}

int QImageViewerForm::AddOverlay(const QVector<QPointF> &points, const QPen &pen, const QString &marker,const QStringList& comment)
{
    return ui->qImageScrollArea->AddOverlay(points,pen,marker,comment);
}

void QImageViewerForm::ClearOverlay(int i_overlay)
{
    ui->qImageScrollArea->ClearOverlay(i_overlay);
}

cv::Mat QImageViewerForm::GetRow(int i_row) const
{
    int cv_type;
    switch (dataType)
    {
    case PIX_TYPE_UCHAR:
        cv_type=CV_8UC1;
        break;
    case PIX_TYPE_USHORT:
        cv_type=CV_16UC1;
        break;
    case PIX_TYPE_FLOAT:
        cv_type=CV_32FC1;
        break;
    case PIX_TYPE_DOUBLE:
        cv_type=CV_64FC1;
        break;
    }

    cv::Mat r(1,size.width(),cv_type);
    cv::Mat(size.height(),size.width(),cv_type,data).rowRange(i_row,i_row+1).copyTo(r);

    cv::Mat rfloat(1,size.width(),CV_32FC1);
    r.convertTo(rfloat,CV_32FC1);
    return rfloat;
}

cv::Mat QImageViewerForm::GetCol(int i_col) const
{
    int cv_type;
    switch (dataType)
    {
    case PIX_TYPE_UCHAR:
        cv_type=CV_8UC1;
        break;
    case PIX_TYPE_USHORT:
        cv_type=CV_16UC1;
        break;
    case PIX_TYPE_FLOAT:
        cv_type=CV_32FC1;
        break;
    case PIX_TYPE_DOUBLE:
        cv_type=CV_64FC1;
        break;
    }

    cv::Mat r(size.height(),1,cv_type);
    cv::Mat(size.height(),size.width(),cv_type,data).colRange(i_col,i_col+1).copyTo(r);

    cv::Mat rfloat(size.height(),1,CV_32FC1);
    r.convertTo(rfloat,CV_32FC1);
    return rfloat;
}

void QImageViewerForm::SetButtonSelectionFlags(Qt::MouseButtons i_btn, Qt::KeyboardModifiers i_keyb)
{
    btn_external_signal=i_btn;
    keyb_external_signal=i_keyb;
}

void QImageViewerForm::CreateColormapJet()
{
    if (! colormapJet.isEmpty())
        return;

    colormapJet.resize(4*COLORMAPJET_LENGTH);

    int i;
    uchar* ptMap;
    double fourValue;

    // From http://www.metastine.com/?p=7
    for (i=0,ptMap=colormapJet.data();i<65536;i++,ptMap+=4)
    {
         fourValue = 4 * (1.0-(double) i/(double) (COLORMAPJET_LENGTH-1));
         ptMap[0] = 255*CLAMP(MIN(fourValue -  1.5, -fourValue +  4.5), 0.0, 1.0);
         ptMap[1] = 255*CLAMP(MIN(fourValue -  0.5, -fourValue +  3.5), 0.0, 1.0);
         ptMap[2]= 255*CLAMP(MIN(fourValue +  0.5, -fourValue +  2.5), 0.0, 1.0);
    }
}


template <typename T>
void QImageViewerForm::DrawImage(const char* name,const T *i_pixels, int cols, int rows,qreal pixel_size,qreal minv,qreal maxv,bool i_showColorBar,
                                 bool i_showGrayLevel,double i_zoom,double i_zoom_min,double i_zoom_max)
{
    ui->qGrayLevelCheckBox->setChecked(i_showGrayLevel);
    ui->qImageScrollArea->SetZoom(i_zoom,i_zoom_min,i_zoom_max);
    showColorBar=i_showColorBar;
    dataType=DataType<T>();
    if (i_pixels)
    {
        int n=GetPixelBytes();
        dataPix.resize(rows*cols*n);
        memcpy(dataPix.data(),i_pixels,rows*cols*n);
        data=(void*) dataPix.data();
    }
    size=QSize(cols,rows);
    if (minv==maxv)
    {
        minv=maxv=i_pixels[0];
        for (int j=0;j<cols*rows;j++)
        {
            if (i_pixels[j]<minv)
                minv=i_pixels[j];
            if (i_pixels[j]>maxv)
                maxv=i_pixels[j];
        }
        if (minv>0)
            minv=NNGL_NiceNum(minv,1);
        else
            minv=-NNGL_NiceNum(-minv,0);
        if (maxv>0)
            maxv=NNGL_NiceNum(maxv,0);
        else
            maxv=-NNGL_NiceNum(-maxv,1);
    }

    titlePixmap=QPixmap(ui->qImageTitleLabel->size());
    QPainter paint(&titlePixmap);
    paint.setBackground(QBrush(QColor(255,100,255)));
    paint.fillRect(QRect(QPoint(0,0),titlePixmap.size()),QBrush(QColor(100,255,255)));
    paint.drawText(18,titlePixmap.height()-4,QString("Image: %1, Size=%2x%3, PixSize=%4mm").arg(name).arg(cols).arg(rows).arg(pixel_size,0,'f',3));
    ui->qImageTitleLabel->setPixmap(titlePixmap);

    ui->qScaleMinLineEdit->setText(QString("%1").arg(minv));
    ui->qScaleMaxLineEdit->setText(QString("%1").arg(maxv));

    resizeEvent(NULL);
//    on_qGrayLevelCheckBox_clicked();
}

template void QImageViewerForm::DrawImage<uchar>(const char* name,const uchar *pixels, int cols, int rows,qreal pixel_size,qreal minv,qreal maxv,bool i_showColorBar,bool i_grayLevel,double i_zoom,double i_zoom_min,double i_zoom_max);
template void QImageViewerForm::DrawImage<ushort>(const char* name,const ushort *pixels, int cols, int rows,qreal pixel_size,qreal minv,qreal maxv,bool i_showColorBar,bool i_grayLevel,double i_zoom,double i_zoom_min,double i_zoom_max);
template void QImageViewerForm::DrawImage<double>(const char* name,const double *pixels, int cols, int rows,qreal pixel_size,qreal minv,qreal maxv,bool i_showColorBar,bool i_grayLevel,double i_zoom,double i_zoom_min,double i_zoom_max);
template void QImageViewerForm::DrawImage<float>(const char* name,const float *pixels, int cols, int rows,qreal pixel_size,qreal minv,qreal maxv,bool i_showColorBar,bool i_grayLevel,double i_zoom,double i_zoom_min,double i_zoom_max);

template <> QImageViewerForm::pixTypeEnum QImageViewerForm::DataType<uchar>()
{
    return PIX_TYPE_UCHAR;
}

template <> QImageViewerForm::pixTypeEnum QImageViewerForm::DataType<ushort>()
{
    return PIX_TYPE_USHORT;
}

template <> QImageViewerForm::pixTypeEnum QImageViewerForm::DataType<double>()
{
    return PIX_TYPE_DOUBLE; // PIX_TYPE_UCHAR,,PIX_TYPE_FLOAT
}

template <> QImageViewerForm::pixTypeEnum QImageViewerForm::DataType<float>()
{
    return PIX_TYPE_FLOAT;
}

#define CLAMP(x,min,max) (((x)<(min)) ? (min) : (((x)>(max)) ? (max) : (x)))

template <typename T> QImage QImageViewerForm::CreateQImage()
{
    int cols=size.width(),rows=size.height();
    T* ptr;
    int irow,icol;
    QImage img_dest(cols,rows,QImage::Format_ARGB32);
    uchar* pt_dest;
    qreal min_img=ui->qScaleMinLineEdit->text().toDouble(),max_img=ui->qScaleMaxLineEdit->text().toDouble();
    bool gray_level=ui->qGrayLevelCheckBox->isChecked();
    qreal scale=(gray_level ? 255.0 : (COLORMAPJET_LENGTH-1))/(max_img-min_img);
    qreal value;

    for (irow=0,ptr=(T*) data,pt_dest=img_dest.bits();irow<rows;irow++)
    {
        for (icol=0;icol<cols;icol++,ptr++,pt_dest+=4)
        {
            value=(*ptr-min_img)*scale;
            if (gray_level)
            {
                value=CLAMP(value,0,255);
                pt_dest[0]=pt_dest[1]=pt_dest[2]=value;
                pt_dest[3]=255;
            }
            else
            {
                int index=(int) CLAMP(value,0,COLORMAPJET_LENGTH-1);
                pt_dest[0]=colormapJet[index*4];
                pt_dest[1]=colormapJet[index*4+1];
                pt_dest[2]=colormapJet[index*4+2];
                pt_dest[3]=255;
            }
        }
    }

    return img_dest;
}

template QImage QImageViewerForm::CreateQImage<ushort>();
template QImage QImageViewerForm::CreateQImage<double>();
template QImage QImageViewerForm::CreateQImage<float>();

QImage QImageViewerForm::Colorbar(const QSize& label_size,double min_img,double max_img,bool gray_level,const QBrush& background)
{
//    qreal min_img=ui->qScaleMinLineEdit->text().toDouble(),max_img=ui->qScaleMaxLineEdit->text().toDouble();
//    bool gray_level=ui->qGrayLevelCheckBox->isChecked();
    QImage img(1,(gray_level) ? 256 : COLORMAPJET_LENGTH,QImage::Format_ARGB32);

    int i,value;
    uchar* pt_dest;
    for (i=0,pt_dest=img.bits(),value=img.height()-1;i<img.height();i++,value--,pt_dest+=4)
    {
        if (gray_level)
        {
            pt_dest[0]=pt_dest[1]=pt_dest[2]=value;
            pt_dest[3]=255;
        }
        else
        {
            pt_dest[0]=colormapJet[value*4];
            pt_dest[1]=colormapJet[value*4+1];
            pt_dest[2]=colormapJet[value*4+2];
            pt_dest[3]=255;
        }
    }

    QImage scale_img(label_size,QImage::Format_ARGB32);
    QPainter paint(&scale_img);
    QPoint scale_pos(1,10);
    QSize scale_size(24,scale_img.height()-20);
    if (scale_size.height()<=0)
        return QImage();

    paint.setBackground(background);
    paint.eraseRect(scale_img.rect());
    paint.drawImage(scale_pos,img.scaled(scale_size));

    if (min_img<max_img)
    {
        char fmtStringDouble[24];
        double minV,maxV,inc,x;
        int nTicks;
        int tickRow;

        NNGL_LooseLabel(min_img,max_img,scale_size.height()/40,&minV,&maxV,&nTicks,&inc,fmtStringDouble);
        QFontInfo fontInfo(paint.font());
        for (i=0,x=maxV; x>minV -.5*inc && i<nTicks; x-=inc,i++)
        {
            tickRow=(max_img-x)/(max_img-min_img)*(scale_size.height()-1);
//            tickRow=(double) i/(double) (nTicks-1)*(double) (scale.rows-1);
            QString text=QString().sprintf(fmtStringDouble,x);
            paint.drawText(scale_pos.x()+scale_size.width()+4,tickRow+scale_pos.y()+fontInfo.pixelSize()/2,text);
            paint.drawLine(scale_pos.x()+scale_size.width()-10,tickRow+scale_pos.y(),scale_pos.x()+scale_size.width()+2,tickRow+scale_pos.y());
        }
    }
    return scale_img;
}

void QImageViewerForm::on_qGrayLevelCheckBox_clicked()
{
    switch (dataType)
    {
    case PIX_TYPE_USHORT:
        ui->qImageScrollArea->SetImage(QPixmap::fromImage(CreateQImage<ushort>()),ui->qGrayLevelCheckBox->isChecked());
        break;
    case PIX_TYPE_FLOAT:
        ui->qImageScrollArea->SetImage(QPixmap::fromImage(CreateQImage<float>()),ui->qGrayLevelCheckBox->isChecked());
        break;
    case PIX_TYPE_DOUBLE:
        ui->qImageScrollArea->SetImage(QPixmap::fromImage(CreateQImage<double>()),ui->qGrayLevelCheckBox->isChecked());
        break;
    }
    if (showColorBar && ui->qScaleLabel->width()>0 && ui->qScaleLabel->height()>0)
        ui->qScaleLabel->setPixmap(QPixmap::fromImage(Colorbar(ui->qScaleLabel->size(),
                                                               ui->qScaleMinLineEdit->text().toDouble(),ui->qScaleMaxLineEdit->text().toDouble(),
                                                               ui->qGrayLevelCheckBox->isChecked(),palette().background())));
    RedrawSelectedRow();
    RedrawSelectedCol();
}

void QImageViewerForm::on_qScaleMinLineEdit_editingFinished()
{
    resizeEvent(NULL);
//    on_qGrayLevelCheckBox_clicked();
    emit ScaleChanged(ui->qScaleMinLineEdit->text().toDouble(),ui->qScaleMaxLineEdit->text().toDouble());
}

void QImageViewerForm::on_qScaleMaxLineEdit_editingFinished()
{
    resizeEvent(NULL);
//    on_qGrayLevelCheckBox_clicked();
    emit ScaleChanged(ui->qScaleMinLineEdit->text().toDouble(),ui->qScaleMaxLineEdit->text().toDouble());
}

void QImageViewerForm::OnPointSelected(QPoint image_point, QPoint view_point, qreal image_to_view_conversion,Qt::MouseButtons btn,Qt::KeyboardModifiers keyb)
{
    if (btn==btn_external_signal && keyb==keyb_external_signal)
        emit PointSelected(image_point,view_point,image_to_view_conversion);
    if (btn==btn_row_select && keyb==keyb_row_select)
    {
        rowSelected=image_point.y();
        RedrawSelectedRow();
    }
    if (btn==btn_col_select && keyb==keyb_col_select)
    {
        colSelected=image_point.x();
        RedrawSelectedCol();
    }

}

void QImageViewerForm::resizeEvent(QResizeEvent *)
{
    int reserve_right=20+((showColorBar) ? ui->qScaleLabel->width() : 0);
    int reserve_left=10;
    int reserve_top=ui->qScaleLabel->pos().y();
    int reserve_bottom=10;

    QSize img_size=geometry().size()-QSize(reserve_right+reserve_left,reserve_top+reserve_bottom);
    if (img_size.width()<0 || img_size.height()<0)
        return;
    ui->qImageScrollArea->resize(img_size);
    ui->qImageTitleLabel->resize(ui->qImageScrollArea->width(),ui->qImageTitleLabel->height());

    if (showColorBar)
    {
        ui->label_5->move(ui->qImageScrollArea->geometry().topRight()+QPoint(10,0));
        ui->qScaleMaxLineEdit->move(ui->label_5->geometry().topRight()+QPoint(2,0));
        ui->qGrayLevelCheckBox->move(ui->qImageScrollArea->geometry().topRight()+QPoint(10,-(ui->qScaleMaxLineEdit->height()+10)));
        ui->label_6->move(ui->qImageScrollArea->geometry().bottomRight()+QPoint(10,0)-QPoint(0,ui->label_6->height()));
        ui->qScaleMinLineEdit->move(ui->label_6->geometry().topRight()+QPoint(2,0));

        ui->qScaleLabel->resize(ui->qScaleLabel->width(),ui->qScaleMinLineEdit->geometry().top()-ui->qScaleMaxLineEdit->geometry().bottom()-20);
        ui->qScaleLabel->move(ui->label_5->geometry().bottomLeft()+QPoint(0,10));
    }

    ui->label_5->setVisible(showColorBar);
    ui->qScaleMaxLineEdit->setVisible(showColorBar);
    ui->qGrayLevelCheckBox->setVisible(showColorBar);
    ui->label_6->setVisible(showColorBar);
    ui->qScaleMinLineEdit->setVisible(showColorBar);


    if (data)
        on_qGrayLevelCheckBox_clicked();


}

template<typename T>
void QImageViewerForm::RedrawImage(const T *i_pixels,int new_rows)
{
    if (new_rows>0)
        size.setHeight(new_rows);

    int n=GetPixelBytes();
    dataPix.resize(size.width()*size.height()*n);
    memcpy(dataPix.data(),i_pixels,size.width()*size.height()*n);
    data=(void*) dataPix.data();


    resizeEvent(NULL);
}

template void QImageViewerForm::RedrawImage<ushort>(const ushort* i_pixels,int new_rows);
template void QImageViewerForm::RedrawImage<float>(const float* i_pixels,int new_rows);
template void QImageViewerForm::RedrawImage<double>(const double* i_pixels,int new_rows);

void QImageViewerForm::on_qViewProfilePushButton_clicked()
{
    QRowColSelectionDialog dlg(this);
    dlg.SetSelectionModifiers(btn_row_select,keyb_row_select,btn_col_select,keyb_col_select);
    if (dlg.exec()==QDialog::Accepted)
    {
        dlg.GetSelectionModifiers(&btn_row_select,&keyb_row_select,&btn_col_select,&keyb_col_select);
        rowView->setVisible(btn_row_select != Qt::NoButton);
        colView->setVisible(btn_col_select != Qt::NoButton);
    }
}

void QImageViewerForm::RedrawSelectedRow()
{
    if (rowView->isVisible() && rowSelected>=0 && rowSelected<size.height())
    {
        cv::Mat row=GetRow(rowSelected);
        QVector<QPointF> samples(row.cols);
        for (int i=0;i<row.cols;i++)
        {
            samples[i].setX(i);
            samples[i].setY(row.at<float>(0,i));
        }
        rowCurve->setSamples(samples);
        rowView->replot();
    }
}

void QImageViewerForm::RedrawSelectedCol()
{
    if (colView->isVisible() && colSelected>=0 && colSelected<size.width())
    {
        cv::Mat col=GetCol(colSelected);
        QVector<QPointF> samples(col.rows);
        for (int i=0;i<col.rows;i++)
        {
            samples[i].setX(col.at<float>(i,0));
            samples[i].setY(i);
        }
        colCurve->setSamples(samples);
        colView->replot();
    }
}

int QImageViewerForm::GetPixelBytes() const
{
    switch (dataType)
    {
    case PIX_TYPE_UCHAR:
        return 1;
    case PIX_TYPE_USHORT:
        return 2;
    case PIX_TYPE_FLOAT:
        return 4;
    case PIX_TYPE_DOUBLE:
        return 8;
    }

    return 0;
}
