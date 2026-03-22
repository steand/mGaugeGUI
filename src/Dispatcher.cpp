#include "Dispatcher.h"

#define _strF(_str) QString *str = QString("%1").arg(_str, 0, 'f', 3)

Dispatcher::Dispatcher(QObject *parent)
    : QObject{parent}
{

}

void Dispatcher::resiver(QByteArray value)
{
    QString str;
    data = (API_Data*)value.data();
    qdata[INA0_VOLTAGE]  = data->inaVoltage[0];
    qdata[INA1_VOLTAGE]  = data->inaVoltage[1];
    qdata[INA0_CURRENT]  = data->inaCurrent[0];
    qdata[INA1_CURRENT]  = data->inaCurrent[1];
    qdata[INA0_POWER]    = data->inaPower[0];
    qdata[INA1_POWER]    = data->inaPower[1];



    qdata[FZ_VOLTAGE]   = data->fz35Voltage;
    qdata[FZ_CURRENT]   = data->fz35Current;
    qdata[FZ_CAPACITY]  = data->fz35Capacity;
    fzTimeIn = data->fz35DischargeTime;
    qdata[FZ_TIME]  = qreal(fzTimeIn);
    // qdata[FZ_CAPACITY]  = qreal(data->fz35DischargeTime);

    emit resivedData(qdata);
    str = QString("%1").arg(qdata[INA0_VOLTAGE], 0, 'f', 3);
    emit inaVoltage(str);
    str = QString("%1").arg(qdata[INA0_CURRENT], 0, 'f', 3);
    emit inaCurrent(str);
    str = QString("%1").arg(qdata[INA0_POWER], 0, 'f', 3);
    emit inaPower(str);

    str = QString("%1").arg(qdata[INA1_VOLTAGE], 0, 'f', 3);
    emit ina1Voltage(str);
    str = QString("%1").arg(qdata[INA1_CURRENT], 0, 'f', 3);
    emit ina1Current(str);
    str = QString("%1").arg(qdata[INA1_POWER], 0, 'f', 3);
    emit ina1Power(str);

    str = QString("%1").arg(qdata[FZ_VOLTAGE], 0, 'f', 3);
    emit fzVoltage(str);
    str = QString("%1").arg( qdata[FZ_CURRENT] , 0, 'f', 3);
    emit fzCurrent(str);
    str = QString("%1").arg(qdata[FZ_CAPACITY] , 0, 'f', 3);
    emit fzCapacity(str);
    int hour = fzTimeIn / 60;
    int minute = fzTimeIn % 60;
    str = QString("%1:%2").arg(hour, 2, 10,'0').arg(minute, 2, 10,'0');
    emit fzTime(str);
}
