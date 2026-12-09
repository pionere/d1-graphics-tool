#pragma once

#include <QDialog>

class D1Gfx;
class D1Gfxset;

class ShadowsGenerateParam {
public:
    int baseline;
    int rangeFrom;
    int rangeTo;
    bool shadowAll;
};

namespace Ui {
class ShadowsGenerateDialog;
}

class ShadowsGenerateDialog : public QDialog {
    Q_OBJECT

public:
    explicit ShadowsGenerateDialog(QWidget *parent);
    ~ShadowsGenerateDialog();

    void initialize(D1Gfx *gfx, D1Gfxset *gfxset);

private:
    void setMinSize(bool width);

private slots:
    void on_minBaselineButton_clicked();

    void on_generateButton_clicked();
    void on_cancelButton_clicked();

    // this event is called, when a new translator is loaded or the system language is changed
    void changeEvent(QEvent *event) override;

private:
    Ui::ShadowsGenerateDialog *ui;

    D1Gfx *gfx;
    D1Gfxset *gfxset;
};
