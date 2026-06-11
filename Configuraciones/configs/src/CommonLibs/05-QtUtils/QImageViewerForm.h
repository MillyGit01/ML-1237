#ifndef QIMAGEVIEWERFORM_H
#define QIMAGEVIEWERFORM_H

#include <QWidget>
#include <opencv2/core.hpp>

namespace Ui {
class QImageViewerForm;
}

class QwtPlot;
class QwtPlotCurve;

class QImageViewerForm : public QWidget
{
    Q_OBJECT
private:
    static QVector<uchar> colormapJet;
    QPixmap titlePixmap;
    bool showColorBar;

    void* data;
    QVector<unsigned char> dataPix;
    typedef enum { PIX_TYPE_UCHAR,PIX_TYPE_USHORT,PIX_TYPE_FLOAT,PIX_TYPE_DOUBLE } pixTypeEnum;
    pixTypeEnum dataType;
    QSize size;

    Qt::MouseButtons btn_external_signal,btn_row_select,btn_col_select;
    Qt::KeyboardModifiers keyb_external_signal,keyb_row_select,keyb_col_select;

    QwtPlot *rowView,*colView;
    QwtPlotCurve *rowCurve,*colCurve;

    int rowSelected,colSelected;

    template <typename T>    pixTypeEnum DataType();
    template <typename T>    QImage CreateQImage();
    static void CreateColormapJet();

    void RedrawSelectedRow();
    void RedrawSelectedCol();
    int GetPixelBytes() const;
public:
    static QImage Colorbar(const QSize& label_size,double min_img,double max_img,bool gray_level,const QBrush& background);

    explicit QImageViewerForm(QWidget *parent = 0);
    ~QImageViewerForm();

    template <typename T>
    void DrawImage(const char* name,const T *pixels, int cols, int rows,qreal pixel_size,qreal minv,qreal maxv,bool i_showColorBar=false,
                   bool i_showGrayLevel=false,double i_zoom=1,double i_zoom_min=0.25,double i_zoom_max=20);
    template <typename T>
    void RedrawImage(const T *pixels,int new_rows=-1);
    int AddOverlay(const QVector<QPointF>& points,const QPen& pen,const QString& marker=QString(),const QStringList& comment=QStringList());
    void ClearOverlay(int i_overlay=-1);

    QSize GetSize() const { return size; }

    cv::Mat GetRow(int i_row) const;
    cv::Mat GetCol(int i_col) const;

    void SetButtonSelectionFlags(Qt::MouseButtons i_btn,Qt::KeyboardModifiers i_keyb);

signals:
    void PointSelected(QPoint image_point,QPoint view_point,qreal image_to_view_conversion);
    void ScaleChanged(double min_scale,double max_scale);
private slots:
    void on_qGrayLevelCheckBox_clicked();

    void on_qScaleMinLineEdit_editingFinished();

    void on_qScaleMaxLineEdit_editingFinished();

    void OnPointSelected(QPoint image_point,QPoint view_point,qreal image_to_view_conversion,Qt::MouseButtons btn,Qt::KeyboardModifiers keyb);

    void on_qViewProfilePushButton_clicked();

protected:
    virtual void resizeEvent(QResizeEvent* evt);

private:
    Ui::QImageViewerForm *ui;
};

#endif // QIMAGEVIEWERFORM_H
