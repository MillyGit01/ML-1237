#ifndef QIMAGEVIEWERSPLITTERFORM_H
#define QIMAGEVIEWERSPLITTERFORM_H

#include <QWidget>

namespace Ui {
class QImageViewerSplitterForm;
}

class QImageViewerSplitterForm : public QWidget
{
    Q_OBJECT
private:
    int count;
public:
    explicit QImageViewerSplitterForm(QWidget *parent = 0);
    ~QImageViewerSplitterForm();

    void SetImageCount(int i_count);
    template <typename T>
    void DrawImage(int i_image,const char* name,const T *pixels, int cols, int rows,qreal pixel_size,qreal minv,qreal maxv);
private slots:
    void on_qSplitViewRadioButton_clicked();

    void on_qTabViewRadioButton_clicked();

private:
    Ui::QImageViewerSplitterForm *ui;
};

#endif // QIMAGEVIEWERSPLITTERFORM_H
