#ifndef DRACHENFLUGDIALOG_H
#define DRACHENFLUGDIALOG_H

#include <QDialog>
#include "drachenflug.h"

namespace Ui {
class DrachenflugDialog;
}

class DrachenflugDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DrachenflugDialog(Drachenflug* flug,QWidget *parent = nullptr);
    ~DrachenflugDialog();

private:
    Ui::DrachenflugDialog *ui;

    Drachenflug* m_pFlug;

    void ladeDaten();
    void speichereDaten();

private slots:
    void accept() override;
};

#endif // DRACHENFLUGDIALOG_H

