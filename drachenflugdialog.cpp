#include "drachenflugdialog.h"
#include "ui_drachenflugdialog.h"

DrachenflugDialog::DrachenflugDialog(Drachenflug* flug, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DrachenflugDialog)
    , m_pFlug(flug)
{
    ui->setupUi(this);

    ladeDaten();

    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &DrachenflugDialog::accept);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &DrachenflugDialog::reject);
}

DrachenflugDialog::~DrachenflugDialog()
{
    delete ui;
}

void DrachenflugDialog::ladeDaten()
{
    if (!m_pFlug) return;

    ui->lineEditOrt->setText(QString::fromStdString(m_pFlug->getZiel()));
    ui->lineEditAbfahrt->setText(QString::fromStdString(m_pFlug->getAbfahrt()));
    ui->lineEditAnkunft->setText(QString::fromStdString(m_pFlug->getAnkunft()));
    ui->doubleSpinBoxPreis->setValue(m_pFlug->getPreis());
    ui->doubleSpinBoxRuhelevel->setValue(m_pFlug->getEntfernung());
}

void DrachenflugDialog::speichereDaten()
{
    if (!m_pFlug) return;

    m_pFlug->setZiel(ui->lineEditOrt->text().toStdString());
    m_pFlug->setAbfahrt(ui->lineEditAbfahrt->text().toStdString());
    m_pFlug->setAnkunft(ui->labelAnkunft->text().toStdString());
    m_pFlug->setPreis(ui->doubleSpinBoxPreis->value());
    m_pFlug->setEntfernung(ui->doubleSpinBoxRuhelevel->value());
}

void DrachenflugDialog::accept()
{
    speichereDaten();
    QDialog::accept();
}

