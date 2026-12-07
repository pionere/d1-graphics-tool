#include "shadowsgeneratedialog.h"

#include <QMessageBox>

#include "d1gfxset.h"
#include "mainwindow.h"
#include "ui_shadowsgeneratedialog.h"

ShadowsGenerateDialog::ShadowsGenerateDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ShadowsGenerateDialog())
{
    ui->setupUi(this);
}

ShadowsGenerateDialog::~ShadowsGenerateDialog()
{
    delete ui;
}

void ShadowsGenerateDialog::initialize(D1Gfx *gfx, D1Gfxset *gfxset)
{
    this->gfx = gfx;
    this->gfxset = gfxset;

    this->ui->shadowAllCheckBox->setVisible(gfxset != nullptr);
    // this->ui->baselineLineEdit->setText("");
}

void ShadowsGenerateDialog::on_minBaselineButton_clicked()
{
    const bool gfxOnly = QGuiApplication::queryKeyboardModifiers() & Qt::ShiftModifier;
    QRect rect;
    if (this->gfxset != nullptr && !gfxOnly) {
        rect = this->gfxset->getBoundary();
    } else {
        rect = this->gfx->getBoundary();
    }
    this->ui->baselineLineEdit->setText(QString::number(rect.bottom()));
}

void ShadowsGenerateDialog::on_generateButton_clicked()
{
    ShadowsGenerateParam params;

    params.baseline = this->ui->baselineLineEdit->text()->toInt();
    params.rangeFrom = this->ui->rangeFromLineEdit->nonNegInt();
    params.rangeTo = this->ui->rangeToLineEdit->nonNegInt();
    params.shadowAll = this->ui->shadowAllCheckBox->isChecked();

    this->close();

    dMainWindow().genShadows(params);
}

void ShadowsGenerateDialog::on_cancelButton_clicked()
{
    this->close();
}

void ShadowsGenerateDialog::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange) {
        this->ui->retranslateUi(this);
    }
    QDialog::changeEvent(event);
}
