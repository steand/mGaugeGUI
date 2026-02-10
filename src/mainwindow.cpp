#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QGraphicsRectItem>
#include "MyOszi.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    qDebug() << "cto of MainWindow:";

    connect(ui->actionQuit, &QAction::triggered, this, &QWidget::close);

    for (int i=0;i<4;i++) plotSource[i]=0;

    // INA219

    QColor color;
    color.setRgb(135,206,250);

    // BLEController
    connect(&controller, &BLEController::serviceConnect, this,&MainWindow::serviceConnect);
    connect(&controller, &BLEController::deviceConnect, this,&MainWindow::deviceConnect);
    connect(&controller, &BLEController::deviceNotFound, this,&MainWindow::deviceNotFound);
    connect(&controller, &BLEController::conectionLost, this,&MainWindow::conectionLost);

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

    connect(&dispatcher, &Dispatcher::fzVoltage,
            ui->u_fzLcdVoltage, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));
    connect(&dispatcher, &Dispatcher::fzCurrent,
            ui->u_fzLcdCurrent, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));
    connect(&dispatcher, &Dispatcher::fzCapacity,
            ui->u_fzLcdCapacity, static_cast<void (QLCDNumber::*)(const QString &)>(&QLCDNumber::display));

    // LogWindow
    connect(&logger,&LogWindow::logReady,this,&MainWindow::logReady);
    connect(&logger,&LogWindow::logFlash,this,&MainWindow::logFlash);
    connect(this,&MainWindow::startLogging,&logger,&LogWindow::startLogging);
    connect(this,&MainWindow::stopLogging,&logger,&LogWindow::stopLogging);

    ui->u_logLableLCD->setColor(MyLED::YELLOW);

    controller.startBLE();
    ui->o_graphicsView->clearAll();

    qDebug() << "cto of MainWindow End";

}

MainWindow::~MainWindow()
{
    delete ui;
}




void MainWindow::processError(const QString &s)
{
    Q_UNUSED(s);
    ui->u_messageText->setText("** ERROR ?\n");
}

void MainWindow::processTimeout(const QString &s)
{
    Q_UNUSED(s);
    ui->u_messageText->setText("** TimeOut ?\n");
}

void MainWindow::deviceConnect()
{
    ui->labelLED->setColor(MyLED::YELLOW,true);
}

void MainWindow::deviceNotFound()
{
    ui->labelLED->setColor(MyLED::RED,true);
    ui->labelLED->setBlink(1000);
    msgBox.setText(QString("Gauge not found. Maybe Device is offline or truble with Bluetooth ."));
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.exec();
    ui->u_connectButton->setEnabled(true);
}

void MainWindow::conectionLost()
{
    ui->labelLED->setColor(MyLED::RED,true);
    ui->labelLED->setBlink(1000);
    msgBox.setText(QString("Gauge disconected. Maybe Device is change to offline."));
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.exec();
     ui->u_connectButton->setEnabled(true);
}

void MainWindow::serviceConnect()
{
    ui->labelLED->setColor(MyLED::GREEN,true);
     ui->u_connectButton->setEnabled(false);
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

}


void MainWindow::on_u_logStartButton_clicked()
{
    if (ui->u_logStartButton->text() == "Start") {
        ui->u_logStartButton->setText("Stop");
        ui->u_logStartButton->setIcon(QIcon(":/icons/stop.png"));
        loggerConnection =  connect(&dispatcher, &Dispatcher::resivedData,
                                    &logger,&LogWindow::resiveData);
        emit startLogging();
    } else {
        ui->u_logStartButton->setText("Start");
        ui->u_logStartButton->setIcon(QIcon(":/icons/start.png"));
        disconnect(loggerConnection);
        emit stopLogging();
    }
}

void MainWindow::logReady(bool ready)
{
    if (ready) {
        ui->u_logSetUpButton->setIcon(QIcon(":/icons/ok.png"));
        ui->u_logStartButton->setEnabled(true);
    } else {
        ui->u_logSetUpButton->setIcon(QIcon(":/icons/warning.png"));
        ui->u_logStartButton->setEnabled(false);
    }

}

void MainWindow::logFlash()
{
    ui->u_logLableLCD->setFlash(300);
}

