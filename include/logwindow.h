#ifndef LOGWINDOW_H
#define LOGWINDOW_H

#include "qdir.h"
#include <QDialog>

namespace Ui {
class LogWindow;
}

class LogWindow : public QDialog
{
    Q_OBJECT

public:
    explicit LogWindow(QWidget *parent = nullptr);
    ~LogWindow();
    bool isRuning();

public slots:
    void resiveData(qreal data[]);
    void startLogging();
    void stopLogging();


private slots:

    void on_l_fileSelectButton_clicked();

    void on_l_buttonBox_accepted();

    void on_l_buttonBox_rejected();

    void on_l_rateComboBox_activated(int index);

    void on_l_CheckAll_checkStateChanged(const Qt::CheckState &arg1);

    void on_l_fileRemovePushButton_clicked();

signals:
    void logReady(bool ready);
    void logFlash();
    void logCounter(int counter, int time);

private:
    Ui::LogWindow *ui;

    QString fileName;
    QFile *file;
    QTextStream streamOut;

    bool ready;
    bool logItem[7];
    bool running;
    int  timeStep;
    int  timeRate;
    int  counter;
};

#endif // LOGWINDOW_H
