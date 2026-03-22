#ifndef DISPATCHER_H
#define DISPATCHER_H

#include <QObject>
#include "APIData.h"

class Dispatcher : public QObject
{
    Q_OBJECT
public:
    enum DATA_E {INA0_VOLTAGE,INA0_CURRENT,INA0_POWER,
                  INA1_VOLTAGE,INA1_CURRENT,INA1_POWER,
                  FZ_VOLTAGE,FZ_CURRENT,FZ_CAPACITY,FZ_TIME};
    API_Data *data;

    qreal qdata[11];
    uint16_t fzTimeIn;

    explicit Dispatcher(QObject *parent = nullptr);

public slots:
    void resiver(QByteArray value);

signals:
    void resivedData(qreal data[]);
    void inaVoltage(QString value);
    void inaCurrent(QString value);
    void inaPower(QString value);
    void ina1Voltage(QString value);
    void ina1Current(QString value);
    void ina1Power(QString value);
    void fzVoltage(QString value);
    void fzCurrent(QString value);
    void fzCapacity(QString value);
    void fzTime(QString value);



};

#endif // DISPATCHER_H
