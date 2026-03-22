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
    timeRate = 1;

}

LogWindow::~LogWindow()
{
    delete ui;
}

bool LogWindow::isRuning()
{
    return running;
}



void LogWindow::resiveData(qreal qdata[])
{
    QString str;
    if (running) {
        if ((timeStep % timeRate) == 0) {

            str = QString("%1").arg(timeStep);
            for (int i=0;i<2;i++) {
                if (logItem[i]) {
                    str = str + QString(";%1;%2;%3").arg(qdata[i*3], 0, 'f', 3,'0')
                                                    .arg(qdata[i*3+1], 0, 'f', 3,'0')
                                                    .arg(qdata[i*3+2], 0, 'f', 3,'0');
                }
            }
            if (logItem[2]) {
                str = str + QString(";%1;%2;%3;%4").arg(qdata[6], 0, 'f', 3,'0')
                                                .arg(qdata[7], 0, 'f', 3,'0')
                                                .arg(qdata[8], 0, 'f', 3,'0')
                                                .arg(int(qdata[9]));
            }
            if(ui->l_radioButtonComma->isChecked()) str.replace(".",",");
            streamOut << str <<"\n";
            counter++;
            emit logCounter(counter, timeStep);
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
        if( ui->l_ina0CheckBox->isChecked()){
            logItem[0] = true;
            str = str + ";ina0Voltag(V);ina0Current(A);ina0Power(W)";
        } else logItem[0] = false;
        if( ui->l_ina1CheckBox->isChecked()){
            logItem[1] = true;
            str = str + ";ina1Voltag(V);ina1Current(A);ina1Power(W)";
        }  else logItem[1] = false;
        if( ui->l_fzCheckBox->isChecked()){
            logItem[2] = true;
            str = str + ";fzVoltag(V);fzCurrent(A);fzCapacity(W);fzTime(Min)";
        }  else logItem[2] = false;
        if(file->open(QIODevice::WriteOnly | QIODevice::Text)) qDebug() << "File opend :" ;
        streamOut.setDevice(file) ;
        streamOut << str <<"\n";
        qDebug() << "To File:" << str;
        timeStep = 0;
        counter = 0;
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
        qDebug() << "File: " << fileName;
        ui->l_fileName->setText(QFileInfo(*file).fileName());
        ui->l_dirName->setText(QFileInfo(*file).path());
        emit logReady(true);
    } else {
        emit logReady(false);
        qDebug() << "File Not OK";
    }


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



void LogWindow::on_l_rateComboBox_activated(int index)
{
    Q_UNUSED(index)
    timeRate = ui->l_rateComboBox->getSampleRate();
    qDebug() << "timeRate :" <<timeRate ;
}



void LogWindow::on_l_CheckAll_checkStateChanged(const Qt::CheckState &arg1)
{
    ui->l_ina0CheckBox->setChecked(arg1);
    ui->l_ina1CheckBox->setChecked(arg1);
    ui->l_fzCheckBox->setChecked(arg1);

}


void LogWindow::on_l_fileRemovePushButton_clicked()
{
    ui->l_fileName->setText("");
    fileName = nullptr;
    file->setFileName(nullptr);
    emit logReady(false);
}

