#ifndef QROWCOLSELECTIONDIALOG_H
#define QROWCOLSELECTIONDIALOG_H

#include <QDialog>

namespace Ui {
class QRowColSelectionDialog;
}

class QRowColSelectionDialog : public QDialog
{
    Q_OBJECT
private:
    Qt::MouseButtons rowSelBtn,colSelBtn;
    Qt::KeyboardModifiers rowSelKeyb,colSelKeyb;

public:
    explicit QRowColSelectionDialog(QWidget *parent = 0);
    ~QRowColSelectionDialog();

    void SetSelectionModifiers(Qt::MouseButtons row_sel_btn,Qt::KeyboardModifiers row_sel_keyb,
                               Qt::MouseButtons col_sel_btn,Qt::KeyboardModifiers col_sel_keyb);
    void GetSelectionModifiers(Qt::MouseButtons *row_sel_btn,Qt::KeyboardModifiers *row_sel_keyb,
                               Qt::MouseButtons *col_sel_btn,Qt::KeyboardModifiers *col_sel_keyb);
private slots:
    void on_buttonBox_accepted();

private:
    Ui::QRowColSelectionDialog *ui;
};

#endif // QROWCOLSELECTIONDIALOG_H
