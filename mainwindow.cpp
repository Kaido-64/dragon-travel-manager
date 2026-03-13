#include "mainwindow.h"
#include "drachenart.h"
#include "drachenflug.h"
#include "nachtlager.h"
#include "ui_mainwindow.h"
#include <QInputDialog>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>
#include <QFileDialog>
#include <sstream>
#include <QFileDialog>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QBoxLayout>
#include <QFormLayout>
#include "suchergebnisdialog.h"

// Konstruktor
MainWindow::MainWindow(Filmstudio* s, QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), studio(s)
{
    ui->setupUi(this);
    ui->actionBeenden->setIcon(QIcon("/Users/adibgharibe/Documents/Uni/2.Semester/PG2/Pg2Praktikum4/icons/beenden.svg"));
    ui->actionSpeichern->setIcon(QIcon("/Users/adibgharibe/Documents/Uni/2.Semester/PG2/Pg2Praktikum4/icons/speichern.svg"));
    ui->actionEinlesen->setIcon(QIcon("/Users/adibgharibe/Documents/Uni/2.Semester/PG2/Pg2Praktikum4/icons/einlesen.svg"));
    ui->actionDracheLoeschen->setIcon(QIcon("/Users/adibgharibe/Documents/Uni/2.Semester/PG2/Pg2Praktikum4/icons/drache.svg"));
    ui->actionReiseplanLoeschen->setIcon(QIcon("/Users/adibgharibe/Documents/Uni/2.Semester/PG2/Pg2Praktikum4/icons/reiseplan.svg"));
    ui->actionDrachereiseLoeschen->setIcon(QIcon("/Users/adibgharibe/Documents/Uni/2.Semester/PG2/Pg2Praktikum4/icons/drachenreise.svg"));
    ui->actionPassagierLoeschen->setIcon(QIcon("/Users/adibgharibe/Documents/Uni/2.Semester/PG2/Pg2Praktikum4/icons/passagier.svg"));
    ui->actionPassagierSuchen->setIcon(QIcon("/Users/adibgharibe/Documents/Uni/2.Semester/PG2/Pg2Praktikum4/icons/suchen.svg"));

    mapHandler = new DragonMap(ui->graphicsViewMap, ui->horizontalSliderZoom, this);

    fillDrachenListe();
}

    /*
    // Signal-Slot-Verbindungen nicht notwendig, wenn Bennenung regelkonform (on_<Buttonname>_clicked), diese
    // ... werden automatisch intern über das Signal-Slot-System von Qt (per MOC = Meta-Object Compiler) aufgelöst
    connect(ui->drachenListWidget, &QListWidget::itemClicked, this, &MainWindow::on_drachenListWidget_itemClicked);
    connect(ui->flugListWidget, &QListWidget::itemClicked, this, &MainWindow::on_flugListWidget_itemClicked);

    // Signal-Slot-Verbindungen sind auch nicht bei Buttons notwendig, wenn Bennenung regelkonform --> MOC
    connect(ui->addDracheButton, &QPushButton::clicked, this, &MainWindow::on_addDracheButton_clicked);
    connect(ui->addDrachenflugButton, &QPushButton::clicked, this, &MainWindow::on_addDrachenflugButton_clicked);
    connect(ui->addPassengerButton, &QPushButton::clicked, this, &MainWindow::on_addPassengerButton_clicked);
    connect(ui->saveButton, &QPushButton::clicked, this, &MainWindow::on_saveButton_clicked);
*/

// Destruktor
MainWindow::~MainWindow()
{
    delete ui;
    delete mapHandler;
    mapHandler = nullptr;
}

void MainWindow::fillDrachenListe() {
    ui->drachenListWidget->clear();
    for (Drache* d : studio->getDrachenListe()) {
        ui->drachenListWidget->addItem(QString::fromStdString(d->getDrachenName()));
    }
}

void MainWindow::showDrachenDetails(Drache* drache) {
    std::stringstream ss;
    ss << "Name: " << drache->getDrachenName() << "\n"
       << "Player: " << drache->getMeinPlayer() << "\n"
       << "Art: " << drache->getDrachenArt() << "\n"
       << "Geschwindigkeit: " << drache->getGeschwindigkeit() << "\n"
       << "Ausdauer: " << drache->getAusdauer() << "\n"
       << "Erholung: " << drache->getErholung() << "\n"
       << "Preis: " << drache->getDrachenPreis();
    ui->detailTextEdit->setPlainText(QString::fromStdString(ss.str()));
}

void MainWindow::showReiseplaene(Drache* drache) {
    ui->reisePlanListWidget->clear();
    for (Reiseplan* plan : drache->getReiseplaene()) {
        ui->reisePlanListWidget->addItem(QString::fromStdString(plan->getName()));
    }
}

void MainWindow::showDrachenreisen(Reiseplan* plan) {
    ui->reiseListWidget->clear();
    for (Drachenreise* abschnitt : plan->getReiseabschnitte()) {
        ui->reiseListWidget->addItem(QString::number(abschnitt->getReiseNummer()));
    }
}


void MainWindow::showDrachenreiseDetails(Drachenreise* reise) {
    ui->reiseDetailsListWidget->clear();
    QStringList reiseDetails;

    reiseDetails << QString("Reisenummer: %1").arg(reise->getReiseNummer());
    reiseDetails << QString("Abfahrt: %1").arg(QString::fromStdString(reise->getAbfahrt()));
    reiseDetails << QString("Ankunft: %1").arg(QString::fromStdString(reise->getAnkunft()));

    // Spezifische Attribute je nach Typ
    if (Drachenflug* flug = dynamic_cast<Drachenflug*>(reise)) {
        reiseDetails << QString("Flugnummer: %1").arg(flug->getFlugNummer());
        reiseDetails << QString("Ziel: %1").arg(QString::fromStdString(flug->getZiel()));
        reiseDetails << QString("Entfernung: %1 km").arg(flug->getEntfernung());
    }
    else if (Nachtlager* lager = dynamic_cast<Nachtlager*>(reise)) {
        reiseDetails << QString("Lager-ID: %1").arg(lager->getLagerID());
        reiseDetails << QString("Ort: %1").arg(QString::fromStdString(lager->getLagerOrt()));
        reiseDetails << QString("Unterkunft: %1").arg(QString::fromStdString(lager->getUnterkunftsTyp()));
        reiseDetails << QString("Ruhelevel: %1").arg(lager->getRuheLevel());
        reiseDetails << QString("Preis: %1 €").arg(lager->getPreis());
    }

    reiseDetails << "Passagiere:";
    for (const QString& detail : reiseDetails) {
        ui->reiseDetailsListWidget->addItem(detail);
    }

    if (reise->getReiseplan()) {
        for (const std::string& name : reise->getReiseplan()->getPassagiere()) {
            ui->reiseDetailsListWidget->addItem(QString::fromStdString(name));
        }
    }
}

void MainWindow::on_drachenListWidget_itemClicked(QListWidgetItem* item) {
    std::string name = item->text().toStdString();
    Drache* drache = studio->sucheDrache(name);
    if (drache) {
        showDrachenDetails(drache);
        showReiseplaene(drache);
        ui->reiseListWidget->clear();
        ui->reiseDetailsListWidget->clear();
    }
}

void MainWindow::on_reisePlanListWidget_itemClicked(QListWidgetItem* item) {
    QListWidgetItem* dracheItem = ui->drachenListWidget->currentItem();
    if (!dracheItem || !item) return;

    Drache* drache = studio->sucheDrache(dracheItem->text().toStdString());
    if (!drache) return;

    Reiseplan* plan = drache->findeReiseplan(item->text().toStdString());
    if (!plan) return;

    showDrachenreisen(plan);
    ui->reiseDetailsListWidget->clear();
}

void MainWindow::on_reiseListWidget_itemClicked(QListWidgetItem* item) {
    QListWidgetItem* dracheItem = ui->drachenListWidget->currentItem();
    QListWidgetItem* planItem = ui->reisePlanListWidget->currentItem();
    if (!dracheItem || !planItem || !item) return;

    Drache* drache = studio->sucheDrache(dracheItem->text().toStdString());
    Reiseplan* plan = drache->findeReiseplan(planItem->text().toStdString());
    if (!plan) return;

    int nummer = item->text().toInt();
    for (Drachenreise* r : plan->getReiseabschnitte()) {
        if (r->getReiseNummer() == nummer) {
            showDrachenreiseDetails(r);
            break;
        }
    }
}

void MainWindow::on_addDracheButton_clicked() {
    // 1. Name abfragen
    QString name = QInputDialog::getText(this, "Neuer Drache", "Name des Drachen:");
    if (name.isEmpty()) return;

    // 2. Player abfragen
    QString player = QInputDialog::getText(this, "Spielername", "Name des Spielers:");
    if (player.isEmpty()) return;

    // 3. Art auswählen
    QStringList arten = {"Nachtschatten", "Tagschatten", "ToedlicherNadder", "Skrill"};
    QString art = QInputDialog::getItem(this, "Art auswählen", "Drachenart:", arten, 0, false);

    // ***** 4. Drache erzeugen: Aufgabe 8: Konstruktor mit zwei Parametern anpassen *****
    Drache* neuerDrache = nullptr;
    if (art == "Nachtschatten") neuerDrache = new Nachtschatten(name.toStdString(), player.toStdString());
    else if (art == "Tagschatten") neuerDrache = new Tagschatten(name.toStdString(), player.toStdString());
    else if (art == "ToedlicherNadder") neuerDrache = new ToedlicherNadder(name.toStdString(), player.toStdString());
    else if (art == "Skrill") neuerDrache = new Skrill(name.toStdString(), player.toStdString());

    // 5. Aufgabe 8: diese setter-Aufrufe sollen hier ersetzt werden
    neuerDrache->setDrachenName(name.toStdString());
    neuerDrache->setMeinPlayer(player.toStdString());

    // 6. Drache hinzufügen
    studio->addDrache(neuerDrache);
    fillDrachenListe();
}

void MainWindow::on_addReiseplanButton_clicked() {
    QListWidgetItem* selectedItem = ui->drachenListWidget->currentItem();
    if (!selectedItem) return;

    Drache* drache = studio->sucheDrache(selectedItem->text().toStdString());
    if (!drache) return;

    drache->addReiseplan(new Reiseplan());
    showReiseplaene(drache);
}

void MainWindow::on_addDrachenreiseButton_clicked() {
    QListWidgetItem* dracheItem = ui->drachenListWidget->currentItem();
    QListWidgetItem* planItem = ui->reisePlanListWidget->currentItem();
    if (!planItem) {
        QMessageBox::warning(this, "Kein Reiseplan ausgewählt", "Bitte wählen Sie zuerst einen Reiseplan aus.");
        return;
    }
    if (!dracheItem) return;

    Drache* drache = studio->sucheDrache(dracheItem->text().toStdString());
    Reiseplan* plan = drache->findeReiseplan(planItem->text().toStdString());
    if (!plan) return;

    QDate abfahrtDatum;

    //1. Abfahrtsdatum ermitteln
    if (plan->getReiseabschnitte().empty())
    {
        abfahrtDatum = QDate::currentDate();
    }
    else
    {
        QString endeStr = QString::fromStdString(plan->getEnde().toString());
        abfahrtDatum = QDate::fromString(endeStr, "yyyy-MM-dd");
    }

    //2. Reisetyp abfragen
    QStringList arten = {"Drachenflug", "Nachtlager"};
    QString art = QInputDialog::getItem(this, "Typ auswählen", "Reisetyp:", arten, 0, false);
    if (art.isEmpty()) return;

    //3. Ankunft abhängig vom Typ
    QDate ankunftDatum = (art == "Drachenflug") ? abfahrtDatum : abfahrtDatum.addDays(1);

    //4. Benutzer fragen mit vorbelegtem Datum
    QString abfahrt = frageDatum("Abfahrt", "Bitte Abfahrtsdatum wählen:", abfahrtDatum);
    QString ankunft = frageDatum("Ankunft", "Bitte Ankunftsdatum wählen:", ankunftDatum);
    if (abfahrt.isEmpty() || ankunft.isEmpty()) return;

    Drachenreise* reise = nullptr;
    if (art == "Drachenflug") {
        QString ziel = QInputDialog::getText(this, "Flug", "Ziel:");
        double entfernung = QInputDialog::getDouble(this, "Flug", "Entfernung (km):", 100.0, 0.0);
        reise = new Drachenflug(abfahrt.toStdString(), ankunft.toStdString(), ziel.toStdString(), entfernung);
    } else {
        QString ort = QInputDialog::getText(this, "Nachtlager", "Ort:");
        QStringList typen = {"Bergplateau", "Höhle", "Baumkrone"};
        QString typ = QInputDialog::getItem(this, "Typ", "Unterkunftstyp:", typen, 0, false);
        int ruhe = QInputDialog::getInt(this, "Nachtlager", "Ruhelevel:", 5, 1, 10);
        double preis = QInputDialog::getDouble(this, "Nachtlager", "Preis:", 100.0, 0.0);
        reise = new Nachtlager(abfahrt.toStdString(), ankunft.toStdString(), preis, ort.toStdString(), typ.toStdString(), ruhe);
    }

    if (reise) {
        plan->addReise(std::unique_ptr<Drachenreise> (reise));
        showDrachenreisen(plan);
    }
}


void MainWindow::on_addPassengerButton_clicked() {
    QListWidgetItem* flugItem = ui->reiseListWidget->currentItem();

    if (!flugItem) {
        QMessageBox::warning(this, "Keine Drachenreise ausgewählt", "Bitte zuerst eine Drachenreise auswählen");
        return;
    }

    QString name = QInputDialog::getText(this, "Passagier hinzufügen", "Name des Passagiers:");
    if (name.isEmpty()) return;

    int reiseNummer = flugItem->text().toInt();
    Drachenreise* reise = studio->getDrachenreise(reiseNummer);
    if (!reise) return;

    // Zugriff auf Reiseplan:
    if (reise->getReiseplan()) {
        reise->getReiseplan()->addPassagier(name.toStdString());
        showDrachenreiseDetails(reise);
    }
}

void MainWindow::on_saveButton_clicked() {
    QString fileName = QFileDialog::getSaveFileName(this, "Daten speichern", "", "/Users/rinor/Pg2Praktikum2/filmstudio.json");
    if (!fileName.isEmpty()) {
        studio->speichernJSON(fileName.toStdString());
        QMessageBox::information(this, "Gespeichert", "Die Daten wurden erfolgreich gespeichert.");
    }
    else
        QMessageBox::warning(this, "Speichern abgebrochen", "Dateiname wurde nicht angegeben.");
}



void MainWindow::on_actionBeenden_triggered()
{
    close();
}


void MainWindow::on_actionSpeichern_triggered()
{
    on_saveButton_clicked();
}


void MainWindow::on_actionEinlesen_triggered()
{
    ui->drachenListWidget->clear();
    ui->reisePlanListWidget->clear();
    ui->reiseListWidget->clear();
    ui->reiseDetailsListWidget->clear();
    ui->detailTextEdit->clear();

    QString filename = QFileDialog::getOpenFileName(this, "Daten speichern", "", "JSON Dateien (*.json)");

    try {
        studio->einlesenJSON(filename.toStdString());
        fillDrachenListe();
        QMessageBox::information(this, "Daten eingelesen", "Die Daten wurden erfolgreich eingelesen.");

        QString poiFile = QFileDialog::getOpenFileName(this, "POI_Datei öffnen", "", "JSON Datei (*.json)");
        if (!poiFile.isEmpty())
        {
            studio->einlesenPOIDatei(poiFile.toStdString());
            QMessageBox::information(this, "POIs eingelesen", "Die POI-Datei wurde erfolgreich eingelesen.");
            on_actionLandkarteSuchen_triggered();
        }
    }
    catch (const json::parse_error& e) {
        QMessageBox::critical(this, "JSON-Fehler", QString("Fehler beim Parsen:\n%1").arg(e.what()));
    }
    catch (const json::type_error& e) {
        QMessageBox::critical(this, "JSON-Typfehler", QString("Typfehler in den Daten:\n%1").arg(e.what()));
    }
    catch (const json::out_of_range& e) {
        QMessageBox::critical(this, "JSON-Strukturfehler", QString("Feld fehlt oder Indexfehler:\n%1").arg(e.what()));
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Allgemeiner Fehler", QString("Ein unbekannter Fehler ist aufgetreten:\n%1").arg(e.what()));
    }


}


void MainWindow::on_actionDracheLoeschen_triggered()
{
    QListWidgetItem* drachenItem = ui->drachenListWidget->currentItem();

    if (!drachenItem)
    {
        QMessageBox::warning(this, "Kein Drache gewählt", "Bitte Drache auswählen");
        return;
    }

    if (QMessageBox::question(this, "Drache löschen", "Drache wirklich löschen?") != QMessageBox::Yes)
    {
        return;
    }

    QString drachenName = drachenItem->text();

    bool ok = studio->loescheDrache(drachenName.toStdString());

    if(ok)
    {
        fillDrachenListe();
        ui->reiseDetailsListWidget->clear();
        ui->reiseListWidget->clear();
        ui->reisePlanListWidget->clear();
        ui->detailTextEdit->clear();
    }
    else
    {
        QMessageBox::warning(this, "Fehler", "Drache konnte nicht gelöscht werden.");
    }
}


void MainWindow::on_actionReiseplanLoeschen_triggered()
{
    QListWidgetItem* dracheItem = ui->drachenListWidget->currentItem();
    QListWidgetItem* planItem = ui->reisePlanListWidget->currentItem();

    if (!dracheItem || !planItem)
    {
        QMessageBox::warning(this, "Warnung", "Bitte Drache und Reiseplan auswählen.");
        {
            return;
        }
    }

    QString drachenName = dracheItem->text();
    QString planName = planItem->text();

    Drache* drache = studio->sucheDrache(drachenName.toStdString());

    if (!drache)
    {
        return;
    }

    if (QMessageBox::question(this, "Reiseplan löschen", "Reiseplan " + planName + " wirklich löschen?") != QMessageBox::Yes)
    {
        return;
    }
    else
    {
        bool geloescht = drache->loescheReiseplan(planName.toStdString());

        if (geloescht)
        {
            ui->reiseListWidget->clear();
            ui->reiseDetailsListWidget->clear();
        }
        else
        {
            QMessageBox::warning(this, "Fehler", "Reiseplan konnte nicht gelöscht werden.");
        }
    }
}


void MainWindow::on_actionDrachereiseLoeschen_triggered()
{
    QListWidgetItem* dracheItem = ui->drachenListWidget->currentItem();
    QListWidgetItem* planItem = ui->reisePlanListWidget->currentItem();
    QListWidgetItem* reiseItem = ui->reiseListWidget->currentItem();

    if (!dracheItem || !planItem || !reiseItem)
    {
        QMessageBox::warning(this, "Fehler", "Bitte Drache, Reiseplan und Reise auswählen.");
        return;
    }

    QString drachenName = dracheItem->text();
    QString planName = planItem->text();
    int reiseNummer = reiseItem->text().toInt();

    Drache* drache = studio->sucheDrache(drachenName.toStdString());
    if (!drache)
    {
        return;
    }

    Reiseplan* reise = drache->findeReiseplan(planName.toStdString());
    if (!reise)
    {
        return;
    }

    if (QMessageBox::question(this, "Drachenreise löschen", "Drachenreise wirklich löschen?") != QMessageBox::Yes)
    {
        return;
    }
    else
    {
        bool geloescht = reise->loescheDrachenreise(reiseNummer);

        if (geloescht)
        {
            reise->loescheDrachenreise(reiseNummer);
            ui->reiseDetailsListWidget->clear();
        }
        else
        {
            QMessageBox::warning(this, "Löschen fehlgeschlagen", "Drachenreise konnte nicht gelöscht werden.");
        }
    }
}


void MainWindow::on_actionPassagierLoeschen_triggered()
{
    QListWidgetItem* dracheItem = ui->drachenListWidget->currentItem();
    QListWidgetItem* planItem = ui->reisePlanListWidget->currentItem();
    QListWidgetItem* passagierItem = ui->reiseDetailsListWidget->currentItem();

    if (!dracheItem || !planItem || !passagierItem)
    {
        QMessageBox::warning(this, "Fehler", "Bitte Drache, Reiseplan und Passagier auswählen");
        return;
    }

    QString drachenName = dracheItem->text();
    QString planName = planItem->text();
    QString passagierName = passagierItem->text();

    Drache* drache = studio->sucheDrache(drachenName.toStdString());
    if (!drache)
    {
        return;
    }

    Reiseplan* reise = drache->findeReiseplan(planName.toStdString());
    if (!reise)
    {
        return;
    }

    if (QMessageBox::question(this, "Passagier löschen", "Passagier " + passagierName + " wirklich löschen?") != QMessageBox::Yes)
    {
        return;
    }
    else
    {
        bool geloescht = reise->loeschePassagier(passagierName.toStdString());

        if (geloescht)
        {
            delete ui->reiseDetailsListWidget->takeItem(ui->reiseDetailsListWidget->currentRow());
        }
        else
        {
            QMessageBox::warning(this, "Löschen fehlgeschlagen", "Passagier konnte nicht gelöscht werden.");
        }
    }
}

// *********************************** Aufgabe 10c: Datum mit eigenem Dialog ***********************************
QString MainWindow::frageDatum(const QString& titel, const QString& label, const QDate& defaultDate) {
    QDialog dialog(this);
    dialog.setWindowTitle(titel);

    QVBoxLayout layout(&dialog);

    QLabel info(label);
    layout.addWidget(&info);

    QDateEdit dateEdit;
    dateEdit.setCalendarPopup(true);
    dateEdit.setDate(defaultDate);
    layout.addWidget(&dateEdit);

    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout.addWidget(&buttons);

    connect(&buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        return dateEdit.date().toString("dd.MM.yyyy"); // Format anpassen
    }

    return ""; // oder QString(), wenn abgebrochen wurde
}

void MainWindow::on_actionPassagierSuchen_triggered()
{
    QString name = QInputDialog::getText(this, "Passagier suchen", "Name des Passagiers:");
    if (name.isEmpty())
    {
        return;
    }

    auto* dialog = new SuchergebnisDialog(studio, this);

    //dialog->setPassagierName(name);
    dialog->starteSuche(name);

    dialog->exec();
}



// ********************* Aufgabe 14b: neue Slot Methoden für Landkarte suchen *********************
void MainWindow::on_actionLandkarteSuchen_triggered()
{
    resetZoomSlider();   // Zoom-Slider zurücksetzen

    QDialog dialog(this);
    dialog.setWindowTitle("GPS Koordinaten und Optionen");
    QFormLayout form(&dialog);

    QDoubleSpinBox* latSpin = new QDoubleSpinBox(&dialog);
    latSpin->setRange(-90.0, 90.0);
    latSpin->setDecimals(6);
    latSpin->setValue(mapHandler->getGPSX());
    form.addRow("Latitude:", latSpin);

    QDoubleSpinBox* lonSpin = new QDoubleSpinBox(&dialog);
    lonSpin->setRange(-180.0, 180.0);
    lonSpin->setDecimals(6);
    lonSpin->setValue(mapHandler->getGPSY());
    form.addRow("Longitude:", lonSpin);

    QSpinBox* zoomSpin = new QSpinBox(&dialog);
    zoomSpin->setRange(8, 15);
    zoomSpin->setValue(mapHandler->getZoom());
    form.addRow("Zoom (8–15):", zoomSpin);

    QSpinBox* tileCountSpin = new QSpinBox(&dialog);
    tileCountSpin->setRange(3, 13);
    tileCountSpin->setSingleStep(2);
    tileCountSpin->setValue(mapHandler->getTileCount());
    form.addRow("Tile Count (3–13):", tileCountSpin);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);
    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    // Werte übernehmen
    double lat = latSpin->value();
    double lon = lonSpin->value();
    int zoom = zoomSpin->value();
    int tileCount = tileCountSpin->value();

    mapHandler->setGPSX(lat);
    mapHandler->setGPSY(lon);
    mapHandler->setZoom(zoom);
    mapHandler->setTileCount(tileCount);

    // Karte anzeigen
    mapHandler->landKarteAnzeigen(lat, lon, zoom, tileCount, studio->getPoiMap(), nullptr, nullptr);

    resetZoomSlider();               // Zoom-Slider zurücksetzen
    mapHandler->aktualisiereZoom();  // wichtig: wendet Zoom an
}

// ******************** Aufgabe 14b: neue Slot Methoden für Landkarte und Zoom ********************
void MainWindow::resetZoomSlider() {
    if (!mapHandler)
        return;

    minZoom = mapHandler->berechneMinZoom();   // dynamisch berechnen
    ui->horizontalSliderZoom->setMinimum(minZoom);
    ui->horizontalSliderZoom->setMaximum(maxZoom);

    ui->horizontalSliderZoom->setValue(minZoom);

    // Setzen in Map
    mapHandler->setScaleFactor(minZoom / 100.0);
    mapHandler->aktualisiereZoom();
}

// ******************** Aufgabe 14b: neue Slot Methoden für Landkarte und Zoom ********************
void MainWindow::on_horizontalSliderZoom_valueChanged(int value)
{
    double faktor = value / 100.0;  // Sliderwert (z.B. 150) → Faktor 1.5
    mapHandler->setScaleFactor(faktor);
    mapHandler->aktualisiereZoom();  // Zoom in der MapView anwenden
}


// ********************** Aufgabe 14b: Landkarte bei Fensteränderung anpassen *********************
void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);

    if (mapHandler) {
        resetZoomSlider();  // Nur wenn AutoZoom noch aktiv
    }
}

