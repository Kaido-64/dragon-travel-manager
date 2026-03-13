#include "suchergebnisdialog.h"
#include "ui_suchergebnisdialog.h"
#include "QMessageBox"
#include "QString"
#include "drachenflug.h"
#include "nachtlager.h"
#include "nachtlagerdialog.h"
#include "drachenflugdialog.h"

// ********************************* Aufgabe 10g: TableWidgets Layout ergänzt  *********************************
SuchergebnisDialog::SuchergebnisDialog(Filmstudio* s, QWidget *parent)
    : QDialog(parent), ui(new Ui::SuchergebnisDialog), studio(s)
{
    ui->setupUi(this);

    //ui->lineEditPassagierName->setReadOnly(false);

    // Tabellen initialisieren
    QStringList headers = {"PlanNr.", "PlanName", "ReiseBeginn", "ReiseEnde", "Preis"};
    QStringList headersReisen = {"Typ", "Ziel/Lagerort", "Abfahrt", "Ankunft", "Preis"};

    // Setzt die Anzahl der Spalten beider Tabellen (Player & Passagier) auf 4
    ui->tableWidgetPlayer->setColumnCount(5);
    ui->tableWidgetPassagier->setColumnCount(5);
    ui->tableWidgetReiseabschnitte->setColumnCount(5);

    // Spaltenbreite für Preis-Spalte (index 4)
    ui->tableWidgetPlayer->setColumnWidth(4, 80);
    ui->tableWidgetPassagier->setColumnWidth(4, 80);
    ui->tableWidgetReiseabschnitte->setColumnWidth(4, 80);

    // Setzt die Beschriftungen der Spaltenköpfe (z.B. PlanNr., Name, Beginn, Ende)
    ui->tableWidgetPlayer->setHorizontalHeaderLabels(headers);
    ui->tableWidgetPassagier->setHorizontalHeaderLabels(headers);
    ui->tableWidgetReiseabschnitte->setHorizontalHeaderLabels(headersReisen);

    // Sorgt dafür, dass die letzte Spalte automatisch den verbleibenden Platz nutzt
    ui->tableWidgetPlayer->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidgetPassagier->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidgetReiseabschnitte->horizontalHeader()->setStretchLastSection(true);

    // Verhindert, dass Zellen direkt bearbeitet werden können (rein zur Anzeige)
    ui->tableWidgetPlayer->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidgetPassagier->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidgetReiseabschnitte->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Macht die Auswahl zeilenweise – beim Klicken wird die ganze Zeile markiert
    ui->tableWidgetPlayer->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidgetPassagier->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidgetReiseabschnitte->setSelectionBehavior(QAbstractItemView::SelectRows);

    // Erlaubt nur eine einzige Auswahl gleichzeitig – keine Mehrfachauswahl
    ui->tableWidgetPlayer->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidgetPassagier->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidgetReiseabschnitte->setSelectionMode(QAbstractItemView::SingleSelection);

    // Blendet die linke vertikale Kopfspalte (Zeilennummerierung) aus
    ui->tableWidgetPlayer->verticalHeader()->setVisible(false);
    ui->tableWidgetPassagier->verticalHeader()->setVisible(false);
    ui->tableWidgetReiseabschnitte->verticalHeader()->setVisible(false);

    // setzt lineEdit als nicht editierbar
    //ui->lineEditPassagierName->setReadOnly(true);

    // Hintergrundfarbe der Headerzeile ändern
    QHeaderView* headerTablePlayer = ui->tableWidgetPlayer->horizontalHeader();
    headerTablePlayer->setStyleSheet("QHeaderView::section { background-color: lightblue; color: black; }");

    QHeaderView* headerTablePassagier = ui->tableWidgetPassagier->horizontalHeader();
    headerTablePassagier->setStyleSheet("QHeaderView::section { background-color: rgb(200, 245, 220); color: black; }");
}

SuchergebnisDialog::~SuchergebnisDialog()
{
    delete ui;
}

void SuchergebnisDialog::addPlayerEntry(const std::string& nummer, const QString& name, const QString& beginn, const QString& ende, double preis)
{
    int row = ui->tableWidgetPlayer->rowCount();
    ui->tableWidgetPlayer->insertRow(row);
    ui->tableWidgetPlayer->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(nummer)));
    ui->tableWidgetPlayer->setItem(row, 1, new QTableWidgetItem(name));
    ui->tableWidgetPlayer->setItem(row, 2, new QTableWidgetItem(beginn));
    ui->tableWidgetPlayer->setItem(row, 3, new QTableWidgetItem(ende));
    ui->tableWidgetPlayer->setItem(row, 4, new QTableWidgetItem(QString::number(preis, 'f', 2)));
}

void SuchergebnisDialog::addPassagierEntry(const std::string& nummer, const QString& name, const QString& beginn, const QString& ende, double preis)
{
    int row = ui->tableWidgetPassagier->rowCount();
    ui->tableWidgetPassagier->insertRow(row);
    ui->tableWidgetPassagier->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(nummer)));
    ui->tableWidgetPassagier->setItem(row, 1, new QTableWidgetItem(name));
    ui->tableWidgetPassagier->setItem(row, 2, new QTableWidgetItem(beginn));
    ui->tableWidgetPassagier->setItem(row, 3, new QTableWidgetItem(ende));
    ui->tableWidgetPassagier->setItem(row, 4, new QTableWidgetItem(QString::number(preis, 'f', 2)));
}

void SuchergebnisDialog::setPassagierName(const QString& name)
{
    ui->lineEditPassagierName->setText(name);
}

void SuchergebnisDialog::starteSuche(QString name)
{
    ui->lineEditPassagierName->setText(name);
    ui->tableWidgetPassagier->setRowCount(0);
    ui->tableWidgetPlayer->setRowCount(0);

    // Suche als Player
    vector<ReiseInfo> alsPlayer = studio->findeReiseplaeneAlsPlayer(name.toStdString());
    for (const auto& info : alsPlayer)
    {
        addPlayerEntry(
            std::to_string(info.nummer),
            QString::fromStdString(info.name),
            QString::fromStdString(info.beginn),
            QString::fromStdString(info.ende),
            info.preis
            );
    }

    // Suche als Passagier
    vector<ReiseInfo> alsPassagier = studio->findeReiseplaeneAlsPassagier(name.toStdString());
    for (const auto& info : alsPassagier) {
        addPassagierEntry(
            std::to_string(info.nummer),
            QString::fromStdString(info.name),
            QString::fromStdString(info.beginn),
            QString::fromStdString(info.ende),
            info.preis
            );
    }
}

void SuchergebnisDialog::zeigeReiseabschnitte(int planNr) const
{
    ui->tableWidgetReiseabschnitte->setRowCount(0);

    Reiseplan* plan = studio->findeReiseplan(planNr);

    if (!plan)
    {
        return;
    }

    const auto& reise = plan->getReiseabschnitte();

    for (auto pDr : reise)
    {
        //Das fragt: Wie viele Zeilen gibt es aktuell?
        //Das ist die Indexnummer, an der man die neue Zeile einfügen muss.
        int row = ui->tableWidgetReiseabschnitte->rowCount();
        //Fügt eine leere neue Zeile bei Index row in die Tabelle ein.
        ui->tableWidgetReiseabschnitte->insertRow(row);

        QString iconPath;
        QString ziel;

        if (auto* flug = dynamic_cast<Drachenflug*>(pDr)) {
            iconPath = ":/icons/nachtlager.svg";
            ziel = QString::fromStdString(flug->getZiel());
        } else if (auto* lager = dynamic_cast<Nachtlager*>(pDr)) {
            iconPath = ":/icons/baumkrone.svg";
            ziel = QString::fromStdString(lager->getLagerOrt());
        } else {
            // Sicherung: falls weder noch – sonst crasht es
            iconPath = ":/icons/baumkrone.svg";
            ziel = "-";
        }

        QTableWidgetItem* iconItem = new QTableWidgetItem();
        iconItem->setIcon(QIcon(iconPath));
        ui->tableWidgetReiseabschnitte->setItem(row, 0, iconItem);

        ui->tableWidgetReiseabschnitte->setItem(row, 1, new QTableWidgetItem(ziel));
        ui->tableWidgetReiseabschnitte->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(pDr->getAbfahrt())));
        ui->tableWidgetReiseabschnitte->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(pDr->getAnkunft())));
        ui->tableWidgetReiseabschnitte->setItem(row, 4, new QTableWidgetItem(QString::number(pDr->getPreis(), 'f', 2)));
    }
}


void SuchergebnisDialog::on_pushButtonSuche_clicked()
{
    QString name = ui->lineEditPassagierName->text();  //.trimmed() = Leerzeichen vorne entfernen und .simplified() = Alle Leerzeichen entfernen

    if(name.isEmpty())
    {
        QMessageBox::warning(this, "Fehler", "Bitte einen Namen eingeben.");
        return;
    }
    starteSuche(name);
}


void SuchergebnisDialog::on_tableWidgetPlayer_itemDoubleClicked(QTableWidgetItem *item)
{
    int zeile = item->row();
    QString planNrString = ui->tableWidgetPlayer->item(zeile, 0)->text();
    int planNr = planNrString.toInt();

    Rplan = studio->findeReiseplan(planNr);
    zeigeReiseabschnitte(planNr);
}


void SuchergebnisDialog::on_tableWidgetPassagier_itemDoubleClicked(QTableWidgetItem *item)
{
    int zeile = item->row();
    QString planNrString = ui->tableWidgetPassagier->item(zeile, 0)->text();
    int planNr = planNrString.toInt();

    Rplan = studio->findeReiseplan(planNr);
    zeigeReiseabschnitte(planNr);
}


void SuchergebnisDialog::on_tableWidgetReiseabschnitte_itemDoubleClicked(QTableWidgetItem *item)
{
    int zeile = item->row();
    if (!Rplan) return;

    const auto& reisen = Rplan->getReiseabschnitte();
    int max = reisen.size();
    if (zeile < 0 || zeile >= max) return;

    Drachenreise* reise = reisen[zeile];

    if (auto* flug = dynamic_cast<Drachenflug*>(reise)) {
        DrachenflugDialog dlg(flug, this);
        if (dlg.exec() == QDialog::Accepted)
        {
            Rplan->sortiereReisen();
            zeigeReiseabschnitte(Rplan->getReiseplanNummer());
        }
    } else if (auto* lager = dynamic_cast<Nachtlager*>(reise)) {
        NachtlagerDialog dlg(lager, this);
        dlg.exec();
    }
}

