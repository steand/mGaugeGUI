#include "Dispatcher.h"

#define _strF(_str) QString *str = QString("%1").arg(_str, 0, 'f', 3)

Dispatcher::Dispatcher(QObject *parent)
    : QObject{parent}
{

}

void Dispatcher::resiver(QByteArray value)
{
    QString str;
    data = (data_t*)value.data();
    qdata[INA_VOLTAGE]  = data->inaVoltage;
    qdata[INA_CURRENT]  = data->inaCurrent;
    qdata[INA_POWER]    = data->inaPower;
    qdata[FZ_VOLTAGE]   = data->fzVoltage;
    qdata[FZ_CURRENT]   = data->fzCurrent;
    qdata[FZ_CAPACITY]  = data->fzCapacity;

    emit resivedData(qdata);
    str = QString("%1").arg(qdata[INA_VOLTAGE], 0, 'f', 3);
    emit inaVoltage(str);
    str = QString("%1").arg(qdata[INA_CURRENT], 0, 'f', 3);
    emit inaCurrent(str);
    str = QString("%1").arg( qdata[INA_POWER], 0, 'f', 3);
    emit inaPower(str);
    str = QString("%1").arg( qdata[FZ_VOLTAGE], 0, 'f', 3);
    emit fzVoltage(str);
    str = QString("%1").arg(qdata[FZ_CURRENT] , 0, 'f', 3);
    emit fzCurrent(str);
    str = QString("%1").arg(qdata[FZ_CAPACITY] , 0, 'f', 3);
    emit fzCapacity(str);
    emit fzTime(data->FzTime);
}
