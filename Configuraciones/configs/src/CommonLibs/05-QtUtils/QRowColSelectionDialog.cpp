#include "QRowColSelectionDialog.h"
#include "ui_QRowColSelectionDialog.h"

QRowColSelectionDialog::QRowColSelectionDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::QRowColSelectionDialog)
{
    ui->setupUi(this);
}

QRowColSelectionDialog::~QRowColSelectionDialog()
{
    delete ui;
}

void QRowColSelectionDialog::SetSelectionModifiers(Qt::MouseButtons row_sel_btn, Qt::KeyboardModifiers row_sel_keyb, Qt::MouseButtons col_sel_btn, Qt::KeyboardModifiers col_sel_keyb)
{
    rowSelBtn=row_sel_btn;
    rowSelKeyb=row_sel_keyb;
    colSelBtn=col_sel_btn;
    colSelKeyb=col_sel_keyb;

    ui->qRowKeybAltCheckBox->setChecked(rowSelKeyb & Qt::AltModifier);
    ui->qRowKeybShiftCheckBox->setChecked(rowSelKeyb & Qt::ShiftModifier);
    ui->qRowKeybCtrlCheckBox->setChecked(rowSelKeyb & Qt::ControlModifier);

    switch (rowSelBtn)
    {
    case  Qt::LeftButton:
        ui->qRowMouseLeftRadioButton->setChecked(true);
        break;
    case Qt::RightButton:
        ui->qRowMouseRightRadioButton->setChecked(true);
        break;
    case Qt::MiddleButton:
        ui->qRowMouseMiddleRadioButton->setChecked(true);
        break;
    case Qt::NoButton:
    default:
        ui->qRowInactiveRadioButton->setChecked(true);
        break;
    }

    ui->qColKeybAltCheckBox->setChecked(colSelKeyb & Qt::AltModifier);
    ui->qColKeybShiftCheckBox->setChecked(colSelKeyb & Qt::ShiftModifier);
    ui->qColKeybCtrlCheckBox->setChecked(colSelKeyb & Qt::ControlModifier);

    switch (colSelBtn)
    {
    case  Qt::LeftButton:
        ui->qColMouseLeftRadioButton->setChecked(true);
        break;
    case Qt::RightButton:
        ui->qColMouseRightRadioButton->setChecked(true);
        break;
    case Qt::MiddleButton:
        ui->qColMouseMiddleRadioButton->setChecked(true);
        break;
    case Qt::NoButton:
    default:
        ui->qColInactiveRadioButton->setChecked(true);
        break;
    }}

void QRowColSelectionDialog::GetSelectionModifiers(Qt::MouseButtons *row_sel_btn, Qt::KeyboardModifiers *row_sel_keyb, Qt::MouseButtons *col_sel_btn, Qt::KeyboardModifiers *col_sel_keyb)
{
    *row_sel_btn=rowSelBtn;
    *row_sel_keyb=rowSelKeyb;
    *col_sel_btn=colSelBtn;
    *col_sel_keyb=colSelKeyb;
}

void QRowColSelectionDialog::on_buttonBox_accepted()
{
    if (ui->qRowMouseLeftRadioButton->isChecked())
        rowSelBtn=Qt::LeftButton;
    else     if (ui->qRowMouseRightRadioButton->isChecked())
        rowSelBtn=Qt::RightButton;
    else     if (ui->qRowMouseMiddleRadioButton->isChecked())
        rowSelBtn=Qt::MiddleButton;
    else if (ui->qRowInactiveRadioButton->isChecked())
        rowSelBtn=Qt::NoButton;

    rowSelKeyb=0;
    if (ui->qRowKeybAltCheckBox->isChecked())
        rowSelKeyb|=Qt::AltModifier;
    if (ui->qRowKeybShiftCheckBox->isChecked())
        rowSelKeyb|=Qt::ShiftModifier;
    if (ui->qRowKeybCtrlCheckBox->isChecked())
        rowSelKeyb|=Qt::ControlModifier;

    if (ui->qColMouseLeftRadioButton->isChecked())
        colSelBtn=Qt::LeftButton;
    else     if (ui->qColMouseRightRadioButton->isChecked())
        colSelBtn=Qt::RightButton;
    else     if (ui->qColMouseMiddleRadioButton->isChecked())
        colSelBtn=Qt::MiddleButton;
    else if (ui->qColInactiveRadioButton->isChecked())
        colSelBtn=Qt::NoButton;

    colSelKeyb=0;
    if (ui->qColKeybAltCheckBox->isChecked())
        colSelKeyb|=Qt::AltModifier;
    if (ui->qColKeybShiftCheckBox->isChecked())
        colSelKeyb|=Qt::ShiftModifier;
    if (ui->qColKeybCtrlCheckBox->isChecked())
        colSelKeyb|=Qt::ControlModifier;

    QDialog::accept();
}
