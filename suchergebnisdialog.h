#ifndef SUCHERGEBNISDIALOG_H
#define SUCHERGEBNISDIALOG_H

#include "filmstudio.h"

#include <QDialog>
#include <QTableWidgetItem>

namespace Ui {
class SuchergebnisDialog;
}

class SuchergebnisDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SuchergebnisDialog(Filmstudio* s,QWidget *parent = nullptr);
    ~SuchergebnisDialog();

    void addPlayerEntry(const std::string& nummer, const QString& name, const QString& beginn, const QString& ende, double preis);
    void addPassagierEntry(const std::string& nummer, const QString& name, const QString& beginn, const QString& ende, double preis);
    void setPassagierName(const QString& name);
    void starteSuche(QString name);
    void zeigeReiseabschnitte(int planNr) const;

private slots:
    void on_pushButtonSuche_clicked();

    void on_tableWidgetPlayer_itemDoubleClicked(QTableWidgetItem *item);

    void on_tableWidgetPassagier_itemDoubleClicked(QTableWidgetItem *item);

    void on_tableWidgetReiseabschnitte_itemDoubleClicked(QTableWidgetItem *item);

private:
    Ui::SuchergebnisDialog *ui;
    Filmstudio* studio;
    Reiseplan* Rplan;
};

#endif // SUCHERGEBNISDIALOG_H

