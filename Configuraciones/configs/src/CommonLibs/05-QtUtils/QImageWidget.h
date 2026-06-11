#ifndef QIMAGEWIDGET_H
#define QIMAGEWIDGET_H

#include <QWidget>

namespace Ui {
class QImageWidget;
}

class QImageWidget : public QWidget
{
    Q_OBJECT

public:
    explicit QImageWidget(QWidget *parent = 0);
    ~QImageWidget();

private:
    Ui::QImageWidget *ui;
};

#endif // QIMAGEWIDGET_H
