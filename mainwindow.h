#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidgetItem>
#include <QStringList>
#include "filmstudio.h"
#include "dragonmap.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(Filmstudio* s, QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    // ***** Slots für ListWidgets benötigt *****
    void on_drachenListWidget_itemClicked(QListWidgetItem* item);
    void on_reisePlanListWidget_itemClicked(QListWidgetItem *item); // ***** Neu!!! *****
    void on_reiseListWidget_itemClicked(QListWidgetItem *item);

    // ***** Slots für Buttons benötigt *****
    void on_addDracheButton_clicked();
    void on_addReiseplanButton_clicked();                           // ***** Neu!!! *****
    void on_addDrachenreiseButton_clicked();
    void on_addPassengerButton_clicked();
    void on_saveButton_clicked();


    void on_actionBeenden_triggered();

    void on_actionSpeichern_triggered();

    void on_actionEinlesen_triggered();

    void on_actionDracheLoeschen_triggered();

    void on_actionReiseplanLoeschen_triggered();

    void on_actionDrachereiseLoeschen_triggered();

    void on_actionPassagierLoeschen_triggered();

    QString frageDatum(const QString& titel, const QString& label, const QDate& defaultDate);

    void on_actionPassagierSuchen_triggered();

    void on_actionLandkarteSuchen_triggered();

    void on_horizontalSliderZoom_valueChanged(int value);

    void resetZoomSlider();

    void resizeEvent(QResizeEvent* event) override;

private:
    Ui::MainWindow* ui;
    Filmstudio* studio;

    void fillDrachenListe();
    void showDrachenDetails(Drache* drache);
    void showReiseplaene(Drache* drache);                           // ***** Neu!!! *****
    void showDrachenreisen(Reiseplan* plan);                        // ***** Geändert!!! *****
    void showDrachenreiseDetails(Drachenreise* reise);

    DragonMap* mapHandler;
    int minZoom = 100;
    int maxZoom = 200;
};

#endif // MAINWINDOW_H


