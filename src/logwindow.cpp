#include "logwindow.h"
#include "ui_logwindow.h"
#include <QFileDialog>

LogWindow::LogWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LogWindow)
{
    ui->setupUi(this);
    file = new QFile();
    running =false;
    comma = true;
    timeRate = 1;

}

LogWindow::~LogWindow()
{
    delete ui;
}



void LogWindow::resiveData(qreal qdata[])
{
    QString str;
    if (running) {
        if ((timeStep % timeRate) == 0) {
            str = QString("%1").arg(timeStep);
            for (int i=0;i<6;i++) {
                if (logItem[i]) {
                    str = str + QString(";%1").arg(qdata[i], 0, 'f', 3);
                }
            }
            if(comma) str.replace(".",",");
            streamOut << str <<"\n";
            logFlash();
        }
        timeStep++;
    }
}

void LogWindow::stopLogging()
{
    running = false;
    emit logReady(false);
    file->close();

    file->setFileName(nullptr);
    ui->l_fileName->setText("");
    fileName = nullptr;
}

void LogWindow::startLogging()
{
    QString str = "Time(s)";
        if( ui->l_inaVoltageCheckBox->isChecked()){
            logItem[0] = true;
            str = str + ";inaVoltag(V)";
        }
        if( ui->l_inaCurrentCheckBox->isChecked()){
            logItem[1] = true;
            str = str + ";inaCurrent(A)";
        }
        if( ui->l_inaPowerCheckBox->isChecked()){
            logItem[2] = true;
            str = str + ";inaPower(W)";
        }
        if( ui->l_fxVoltageCheckbox->isChecked()){
            logItem[3] = true;
            str = str + ";fxVoltag(V)";
        }
        if( ui->l_fxCurrentCheckBox->isChecked()){
            logItem[4] = true;
            str = str + ";fxCurrent(A)";
        }
        if( ui->l_fxCapacityCheckBox->isChecked()){
            logItem[5] = true;
            str = str + ";fxCapacity(Ah)";
        }
                if( ui->l_fxTimeCheckBox->isChecked()){
            logItem[6] = true;
            str = str + ";fxTime";
        }
        if (file->open(QIODevice::WriteOnly | QIODevice::Text)){
        }

        streamOut.setDevice(file) ;
        streamOut << str <<"\n";
        timeStep = 0;
        running = true;
}

void LogWindow::on_l_fileSelectButton_clicked()
{
    QString str = QDateTime::currentDateTime().toString("yyyy-MM-dd_hh-mm-ss");

    fileName = QFileDialog::getSaveFileName(this,tr("File for logging"),
                                            QDir::homePath() + "/mGauge-" + str + ".csv",
                                            tr("Data Files (*.csv)") );

    if (fileName != nullptr) {
        file->setFileName(fileName);
        qDebug() << "File OK";
        if (QFileInfo(*file).suffix() != "csv") fileName = fileName + ".csv";
        file->setFileName(fileName);
        ui->l_fileName->setText(QFileInfo(*file).fileName());
        ui->l_dirName->setText(QFileInfo(*file).path());
        emit logReady(true);
    } else {
        emit logReady(false);
        qDebug() << "File Not OK";
    }


}
;

void LogWindow::on_l_inaCheckAll_stateChanged(int arg1)
{
    ui->l_inaVoltageCheckBox->setChecked(arg1);
    ui->l_inaCurrentCheckBox->setChecked(arg1);
    ui->l_inaPowerCheckBox->setChecked(arg1);
}




void LogWindow::on_l_fxCheckAll_stateChanged(int arg1)
{
    ui->l_fxVoltageCheckbox->setChecked(arg1);
    ui->l_fxCurrentCheckBox->setChecked(arg1);
    ui->l_fxCapacityCheckBox->setChecked(arg1);
    ui->l_fxTimeCheckBox->setChecked(arg1);

}


void LogWindow::on_l_buttonBox_accepted()
{
    this->close();
}

void LogWindow::on_l_buttonBox_rejected()
{
    this->close();
    ui->l_fileName->setText("");
    fileName = nullptr;
    file->setFileName(nullptr);
    emit logReady(false);
}

void LogWindow::on_pushButton_clicked()
{
    ui->l_fileName->setText("");
    fileName = nullptr;
    file->setFileName(nullptr);
    emit logReady(false);
}

void LogWindow::on_radioButton_toggled(bool checked)
{
    comma = checked;
    qDebug() << "Radio :" <<comma ;
}


void LogWindow::on_l_rateComboBox_activated(int index)
{
    Q_UNUSED(index)
    timeRate = ui->l_rateComboBox->getSampleRate();
    qDebug() << "timeRate :" <<timeRate ;
}


