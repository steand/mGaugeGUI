#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QGraphicsRectItem>
#include "MyOszi.h"
#include <QMessageBox>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    qDebug() << "cto of MainWindow:";
    ui->statusbar->showMessage("Start mGaugeGUI....");

    for (int i=0;i<4;i++) plotSource[i]=0;

    // INA219

    QColor color;
    color.setRgb(135,206,250);

    // BLEController
    connect(&controller, &BLEController::serviceConnect, this,&MainWindow::serviceConnect);
    connect(&controller, &BLEController::deviceConnect, this,&MainWindow::deviceConnect);
    connect(&controller, &BLEController::deviceNotFound, this,&MainWindow::deviceNotFound);
    connect(&controller, &BLEController::conectionLost, this,&MainWindow::conectionLost);
    connect(&controller, &BLEController::deviceUnconnected, this,&MainWindow::onUnconnected);


    // Dispatcher
    connect(&controller, &BLEController::espData, &dispatcher,&Dispatcher::resiver);

    connect(&dispatcher, &Dispatcher::resivedData, ui->o_graphicsView,&MyOszi::resiveData);

    // Oszi

    connect(ui->o_graphicsView,&MyOszi::sampleFlash ,ui->labelLEDSample,&MyLED::setFlash);

    // LCD output

    connect(&dispatcher, &Dispatcher::inaVoltage,
            ui->u_inaLcdVoltage, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));
    connect(&dispatcher, &Dispatcher::inaCurrent,
            ui->u_inaLcdCurrent, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));
    connect(&dispatcher, &Dispatcher::inaPower,
            ui->u_inaLcdPower, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));

    connect(&dispatcher, &Dispatcher::ina1Voltage,
            ui->u_ina1LcdVoltage, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));
    connect(&dispatcher, &Dispatcher::ina1Current,
            ui->u_ina1LcdCurrent, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));
    connect(&dispatcher, &Dispatcher::ina1Power,
            ui->u_ina1LcdPower, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));

    connect(&dispatcher, &Dispatcher::fzVoltage,
            ui->u_fzLcdVoltage, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));
    connect(&dispatcher, &Dispatcher::fzCurrent,
            ui->u_fzLcdCurrent, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));
    connect(&dispatcher, &Dispatcher::fzCapacity,
            ui->u_fzLcdCapacity, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));
    connect(&dispatcher, &Dispatcher::fzTime,
            ui->u_fzLcdTime, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));

    // LogWindow
    connect(&logger,&LogWindow::logReady,this,&MainWindow::logReady);
    connect(&logger,&LogWindow::logCounter,this,&MainWindow::logCounter);
    connect(this,&MainWindow::startLogging,&logger,&LogWindow::startLogging);
    connect(this,&MainWindow::stopLogging,&logger,&LogWindow::stopLogging);

    ui->u_logLableLCD->setColor(MyLED::YELLOW);

    controller.startBLE();
    ui->o_graphicsView->clearAll(); 

    qDebug() << "cto of MainWindow End";
    ui->statusbar->showMessage("mGaugeGUI Started.",5000);

}

MainWindow::~MainWindow()
{
    delete ui;
}




void MainWindow::processError(const QString &s)
{
    Q_UNUSED(s);
    ui->statusbar->showMessage("** ERROR ?\n");
}

void MainWindow::processTimeout(const QString &s)
{
    Q_UNUSED(s);
    ui->statusbar->showMessage("** TimeOut ?\n");
}



void MainWindow::deviceConnect()
{
    ui->labelLED->setColor(MyLED::YELLOW,true);
    ui->statusbar->showMessage("ESP-Device found");

}

void MainWindow::deviceNotFound()
{
    ui->labelLED->setColor(MyLED::RED,true);
    ui->labelLED->setBlink(1000);
    msgBox.setText(QString("Gauge not found. Maybe Device is offline or trouble with Bluetooth ."));
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.exec();
    ui->actionConnect_ESP->setEnabled(false);
    ui->statusbar->showMessage("ESP-Device not found!!!!");
}

void MainWindow::conectionLost()
{
    ui->labelLED->setColor(MyLED::RED,true);
    ui->labelLED->setBlink(1000);
    msgBox.setText(QString("Gauge disconected. Maybe Device is change to offline."));
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.exec();
    ui->actionConnect_ESP->setEnabled(true);
    ui->statusbar->showMessage("ESP-Device: connection lost",5000);
}

void MainWindow::onUnconnected()
{
    ui->labelLED->setColor(MyLED::RED,true);
    ui->labelLED->setBlink(1000);
    msgBox.setText(QString("Gauge unconected. Maybe Device not avalible."));
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.exec();
    ui->actionConnect_ESP->setEnabled(true);
    ui->statusbar->showMessage("ESP-Device: Device not avalible");
}

void MainWindow::serviceConnect()
{
    ui->labelLED->setColor(MyLED::GREEN,true);
    ui->actionConnect_ESP->setEnabled(false);
    ui->statusbar->showMessage("ESP-Device: connection established ...",5000);
}




void MainWindow::on_u_connectButton_clicked()
{
        controller.startBLE();
        ui->o_graphicsView->clearAll();
}




void MainWindow::on_o_comboSourceCh0_currentIndexChanged(int index)
{
    if (!ui->o_graphicsView->setSource(0,index)) ui->o_comboSourceCh0->setCurrentIndex(0);
}

void MainWindow::on_o_comboSourceCh1_currentIndexChanged(int index)
{
    if (!ui->o_graphicsView->setSource(1,index)) ui->o_comboSourceCh1->setCurrentIndex(0);
}

void MainWindow::on_o_comboSourceCh2_currentIndexChanged(int index)
{
    if (!ui->o_graphicsView->setSource(2,index)) ui->o_comboSourceCh2->setCurrentIndex(0);
}


void MainWindow::on_o_comboSourceCh3_currentIndexChanged(int index)
{
    if (!ui->o_graphicsView->setSource(3,index)) ui->o_comboSourceCh3->setCurrentIndex(0);
}


void MainWindow::on_o_comboDivCh0_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    ui->o_graphicsView->setFactor(0,ui->o_comboDivCh0->getFactor());
}

void MainWindow::on_o_comboDivCh1_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    ui->o_graphicsView->setFactor(1,ui->o_comboDivCh1->getFactor());
}

void MainWindow::on_o_comboDivCh2_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    ui->o_graphicsView->setFactor(2,ui->o_comboDivCh2->getFactor());
}

void MainWindow::on_o_comboDivCh3_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    ui->o_graphicsView->setFactor(3,ui->o_comboDivCh3->getFactor());
}


void MainWindow::on_o_comboOffsetCh0_currentIndexChanged(int index)
{
    ui->o_graphicsView->setOffset(0,9-index);
}


void MainWindow::on_o_comboOffsetCh1_currentIndexChanged(int index)
{
    ui->o_graphicsView->setOffset(1,9-index);
}


void MainWindow::on_o_comboOffsetCh2_currentIndexChanged(int index)
{
    ui->o_graphicsView->setOffset(2,9-index);
}


void MainWindow::on_o_comboOffsetCh3_currentIndexChanged(int index)
{
    ui->o_graphicsView->setOffset(3,9-index);
}

void MainWindow::on_o_comboSampleRate_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    ui->o_graphicsView->setSampleRate(ui->o_comboSampleRate->getSampleRate());

}


void MainWindow::on_u_logSetUpButton_clicked()
{
    // logger.setWindowTitle("Output Settings");
    qDebug() << "Logger return:" << logger.exec();
    qDebug() << "Logger Result:" << logger.result();
}


void MainWindow::on_o_clearPlot_clicked()
{
    ui->o_graphicsView->clearAll();
}




void MainWindow::on_o_reset_clicked()
{
    ui->o_comboSourceCh0->setCurrentIndex(0);
    ui->o_comboSourceCh1->setCurrentIndex(0);
    ui->o_comboSourceCh2->setCurrentIndex(0);
    ui->o_comboSourceCh3->setCurrentIndex(0);
    ui->o_graphicsView->clearAll();

}

void MainWindow::logReady(bool ready)
{
    if (ready) {
        ui->actionStart_Logging->setEnabled(true);
    } else {
        ui->actionStart_Logging->setEnabled(false);
    }
}


void MainWindow::logCounter(int counter, int time)
{
    int hour,minute,second;
    ui->u_logLableLCD->setFlash(300);
    ui->u_logCount->setText(QString("#%1").arg(counter));
    second = time % 60;
    minute = (time/60) % 60;
    hour = time / 3600;
    ui->u_logTime->setText(QString("%1:%2:%3").arg(hour % 60, 2, 10,'0').arg(minute, 2, 10,'0').arg(second, 2, 10,'0'));
}



void MainWindow::on_actionAbout_triggered()
{

    QMessageBox msgBox;
    msgBox.setTextFormat(Qt::RichText);   //this is what makes the links clickable
    msgBox.setText(tr("GUI for ESP-mGauge.<br><br>"
                      "More Informations: <a href='https://github.com/steand/mGaugeGUI'>Github</a><br><br>"
                      "©2026 by Stefan Andres"));
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.exec();
}


void MainWindow::on_actionLicence_triggered()
{
    QMessageBox msgBox;
    msgBox.setTextFormat(Qt::RichText);
    msgBox.setText(tr("This program is free software: you can redistribute it and/or modify"
                    "it under the terms of the GNU General Public License as published by"
                    "the Free Software Foundation, either version 3 of the License, or"
                    "(at your option) any later version.<br><br>"

                    " <a href='https://github.com/steand/mGaugeGUI/blob/master/LICENSE'>entire license agreement</a>"));
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.exec();
}



void MainWindow::on_actionQuit_triggered()
{
    close();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (logger.isRuning()) {
        QMessageBox msgBox(QMessageBox::Warning, "Warning", "Data logging is running\n Do you want exit?",
                           QMessageBox::Abort | QMessageBox::Ok , nullptr);
        int ret = msgBox.exec();

        if (ret == QMessageBox::Abort) {
            event->ignore();
        } else {
            event->accept();
        }
    }
}





void MainWindow::on_actionStart_Logging_triggered()
{
    qDebug() << "Start logging";
    ui->actionConfig_Logging->setEnabled(false);
    ui->actionStop_Logging->setEnabled(true);
    ui->actionStart_Logging->setEnabled(false);
    loggerConnection =  connect(&dispatcher, &Dispatcher::resivedData,
                               &logger,&LogWindow::resiveData);
    emit startLogging();
    ui->statusbar->showMessage("Logging started ...");
}


void MainWindow::on_actionConfig_Logging_triggered()
{
    // logger.setWindowTitle("Output Settings");
    logger.exec();

}


void MainWindow::on_actionStop_Logging_triggered()
{
    ui->actionConfig_Logging->setEnabled(true);
    ui->actionStop_Logging->setEnabled(false);
    disconnect(loggerConnection);
    emit stopLogging();
    ui->statusbar->showMessage("Logging stoped!",5000);
}


void MainWindow::on_actionConnect_ESP_triggered()
{
    controller.startBLE();
    ui->o_graphicsView->clearAll();
}


void MainWindow::on_actionShow_Toolbar_triggered(bool checked)
{

    ui->toolBar->setVisible(checked);

}

