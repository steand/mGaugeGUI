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

public slots:
    void resiveData(qreal data[]);
    void startLogging();
    void stopLogging();


private slots:

    void on_l_fileSelectButton_clicked();

    void on_l_inaCheckAll_stateChanged(int arg1);

    void on_l_fxCheckAll_stateChanged(int arg1);

    void on_l_buttonBox_accepted();

    void on_pushButton_clicked();

    void on_l_buttonBox_rejected();

    void on_radioButton_toggled(bool checked);

    void on_l_rateComboBox_activated(int index);

signals:
    void logReady(bool ready);
    void logFlash();

private:
    Ui::LogWindow *ui;

    QString fileName;
    QFile *file;
    QTextStream streamOut;

    bool ready;
    bool logItem[7];
    bool running;
    bool comma;
    int  timeStep;
    int  timeRate;
};

#endif // LOGWINDOW_H
