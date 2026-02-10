#ifndef MYLCDNUMBER_H
#define MYLCDNUMBER_H

#include <QWidget>
#include <QObject>
#include <QLCDNumber>

class MyLCDNumber : public QLCDNumber
{
    Q_OBJECT
public:
    explicit MyLCDNumber(QWidget *parent = nullptr);
    void setPlotChanel(int chanel = -1);

private:
    int plotChanel;

public slots:
    void myDisplay(const qreal &data);

signals:
    void sendData(int chanel,qreal data);

};

#endif // MYLCDNUMBER_H
