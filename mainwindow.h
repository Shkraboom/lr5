#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "param.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QButtonGroup;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void onSourceParamChanged(int index);
    void onRecalculateClicked();
    void onCalculateClicked();
    void onResetAllClicked();
    void onRedrawClicked();
    void syncUiFromParam();
    void syncParamFromUiBasic();

private:
    void updateStepFieldsAvailability();

    Ui::MainWindow* ui;
    Param m_param;
    QButtonGroup* m_groupShape = nullptr;
    QButtonGroup* m_groupAxisUnits = nullptr;
};

#endif
