#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QButtonGroup>
#include <QMessageBox>

namespace {
constexpr int kSourceStepFunction = 0;
constexpr int kSourceStepSpectr = 1;
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);

    m_groupShape = new QButtonGroup(this);
    m_groupShape->addButton(ui->radioCircle);
    m_groupShape->addButton(ui->radioSquare);
    m_groupShape->setExclusive(true);

    m_groupAxisUnits = new QButtonGroup(this);
    m_groupAxisUnits->addButton(ui->radioAxisMicrometers);
    m_groupAxisUnits->addButton(ui->radioAxisPixels);
    m_groupAxisUnits->setExclusive(true);

    updateStepFieldsAvailability();

    connect(ui->comboSourceParam, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onSourceParamChanged);
    connect(ui->btnRecalculate, &QPushButton::clicked, this, &MainWindow::onRecalculateClicked);
    connect(ui->btnCalculate, &QPushButton::clicked, this, &MainWindow::onCalculateClicked);
    connect(ui->btnResetAll, &QPushButton::clicked, this, &MainWindow::onResetAllClicked);
    connect(ui->btnRedraw, &QPushButton::clicked, this, &MainWindow::onRedrawClicked);

    syncUiFromParam();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::updateStepFieldsAvailability() {
    const bool stepFunctionIsSource = (ui->comboSourceParam->currentIndex() == kSourceStepFunction);
    ui->spinStepFunction->setEnabled(stepFunctionIsSource);
    ui->spinStepFunction->setReadOnly(!stepFunctionIsSource);
    ui->spinStepSpectr->setEnabled(!stepFunctionIsSource);
    ui->spinStepSpectr->setReadOnly(stepFunctionIsSource);
}

void MainWindow::onSourceParamChanged(int /*index*/) {
    updateStepFieldsAvailability();
}

void MainWindow::syncParamFromUiBasic() {
    const int n = ui->comboSampleSize->currentText().toInt();
    m_param.setSampleSize(n > 0 ? n : 512);
    m_param.m_dFunctionSize = ui->spinDiameterMm->value();
    m_param.m_bIsCircle = ui->radioCircle->isChecked();
    m_param.setStepFunction(ui->spinStepFunction->value());
    m_param.setStepSpectr(ui->spinStepSpectr->value());
}

void MainWindow::syncUiFromParam() {
    if (m_param.m_bIsCircle) {
        ui->radioCircle->setChecked(true);
    } else {
        ui->radioSquare->setChecked(true);
    }
    ui->spinDiameterMm->setValue(m_param.m_dFunctionSize);
    const int n = m_param.sampleSize();
    const QString nStr = QString::number(n);
    const int idx = ui->comboSampleSize->findText(nStr);
    if (idx >= 0) {
        ui->comboSampleSize->setCurrentIndex(idx);
    }
    ui->spinStepFunction->setValue(m_param.stepFunction());
    ui->spinStepSpectr->setValue(m_param.stepSpectr());
}

void MainWindow::onRecalculateClicked() {
    const int n = ui->comboSampleSize->currentText().toInt();
    if (n <= 0) {
        ui->statusbar->showMessage(tr("Задайте размер выборки N > 0."));
        return;
    }
    const double N = static_cast<double>(n);
    if (ui->comboSourceParam->currentIndex() == kSourceStepFunction) {
        const double dx = ui->spinStepFunction->value();
        if (dx <= 0) {
            ui->statusbar->showMessage(tr("Задайте шаг по функции > 0."));
            return;
        }
        const double dnu = 1.0 / (N * dx);
        ui->spinStepSpectr->setValue(dnu);
        m_param.setStepFunction(dx);
        m_param.setStepSpectr(dnu);
    } else {
        const double dnu = ui->spinStepSpectr->value();
        if (dnu <= 0) {
            ui->statusbar->showMessage(tr("Задайте шаг по спектру > 0."));
            return;
        }
        const double dx = 1.0 / (N * dnu);
        ui->spinStepFunction->setValue(dx);
        m_param.setStepFunction(dx);
        m_param.setStepSpectr(dnu);
    }
    m_param.setSampleSize(n);
    ui->statusbar->showMessage(tr("Шаги пересчитаны (Δx·Δν·N = 1)."));
}

void MainWindow::onCalculateClicked() {
    syncParamFromUiBasic();
    ui->statusbar->showMessage(tr("Вычисление преобразования Фурье от выбранной функции…"));
    QMessageBox::information(this, tr("Вычислить"),
        tr("Параметры применены. Вычисление и отображение Фурье можно добавить (например, через FFTW и виджеты графиков)."));
}

void MainWindow::onResetAllClicked() {
    m_param.Reset();
    syncUiFromParam();
    ui->comboSourceParam->setCurrentIndex(kSourceStepFunction);
    ui->comboSampleSize->setCurrentText(QStringLiteral("512"));
    ui->spinStepFunction->setValue(0.1);
    ui->spinStepSpectr->setValue(1.0 / (512.0 * 0.1));
    ui->radioAxisMicrometers->setChecked(true);
    updateStepFieldsAvailability();
    ui->statusbar->showMessage(tr("Все параметры сброшены."));
}

void MainWindow::onRedrawClicked() {
    syncParamFromUiBasic();
    const bool micrometers = ui->radioAxisMicrometers->isChecked();
    if (micrometers) {
        ui->statusbar->showMessage(
            tr("Перерисовка: оси в мкм (Δx = %1 мкм).").arg(m_param.stepFunction() * 1000.0, 0, 'f', 3));
    } else {
        ui->statusbar->showMessage(tr("Перерисовка: оси в пикселях (0…N−1)."));
    }
}
