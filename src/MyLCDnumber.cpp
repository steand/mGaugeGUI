#include "MyLCDnumber.h"

MyLCDNumber::MyLCDNumber(QWidget *parent)
    : QLCDNumber{parent}
{

    plotChanel = -1;

}

void MyLCDNumber::setPlotChanel(int chanel)
{
    qDebug() <<"chanel set to:" <<chanel;
    plotChanel = chanel;
}

void MyLCDNumber::myDisplay(const qreal &data)
{

    QString str = QString("%1").arg(data, 0, 'f', 3);
    display(str);
    if (plotChanel>=0) emit sendData(plotChanel, data);
}
