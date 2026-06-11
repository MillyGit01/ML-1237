#include "QImageWidget.h"
#include "ui_QImageWidget.h"

QImageWidget::QImageWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::QImageWidget)
{
    ui->setupUi(this);
}

QImageWidget::~QImageWidget()
{
    delete ui;
}
