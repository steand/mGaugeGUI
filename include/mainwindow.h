#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDataStream>
#include <QMessageBox>
#include "BLEController.h"
#include "Dispatcher.h"
#include "logwindow.h"
#include <QDialog>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void startReceiver();
    void processError(const QString &s);
    void processTimeout(const QString &s);
    void activateRunButton();

private slots:
    // BLEControler!
    void serviceConnect();
    void deviceConnect();
    void deviceNotFound();
    void conectionLost();
    void onUnconnected();


    void on_u_connectButton_clicked();

    void on_o_comboSourceCh0_currentIndexChanged(int index);

    void on_o_comboSourceCh1_currentIndexChanged(int index);

    void on_o_comboSourceCh2_currentIndexChanged(int index);

    void on_o_comboSourceCh3_currentIndexChanged(int index);

    void on_o_comboDivCh0_currentIndexChanged(int index);

    void on_o_comboDivCh1_currentIndexChanged(int index);

    void on_o_comboDivCh2_currentIndexChanged(int index);

    void on_o_comboDivCh3_currentIndexChanged(int index);

    void on_o_comboOffsetCh0_currentIndexChanged(int index);

    void on_o_comboOffsetCh1_currentIndexChanged(int index);

    void on_o_comboOffsetCh2_currentIndexChanged(int index);

    void on_o_comboOffsetCh3_currentIndexChanged(int index);

     void on_o_comboSampleRate_currentIndexChanged(int index);


     void on_u_logSetUpButton_clicked();

     void on_o_clearPlot_clicked();

     void on_o_reset_clicked();

     void logReady(bool raedy);
     void logCounter(int counter, int time);

     void on_actionAbout_triggered();

     void on_actionLicence_triggered();

     void on_actionQuit_triggered();

     void on_actionStart_Logging_triggered();

     void on_actionConfig_Logging_triggered();

     void on_actionStop_Logging_triggered();

     void on_actionConnect_ESP_triggered();

     void on_actionShow_Toolbar_triggered(bool checked);

 signals:
     void startLogging();
     void stopLogging();

 private:
    Ui::MainWindow *ui;
    BLEController controller;
    Dispatcher dispatcher;
    LogWindow logger;
    QMetaObject::Connection loggerConnection;
    QMessageBox msgBox;
    int plotSource[4]  = {0,0,0,0};
    bool selectSource(int source, int chanel);
    void msgWarning(QString msg);

protected:
    void closeEvent(QCloseEvent *event) override;

};
#endif // MAINWINDOW_H
