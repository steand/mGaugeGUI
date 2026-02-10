#ifndef DISPATCHER_H
#define DISPATCHER_H

#include <QObject>

class Dispatcher : public QObject
{
    Q_OBJECT
public:
    enum DATA_E {INA_VOLTAGE,INA_CURRENT,INA_POWER,FZ_VOLTAGE,FZ_CURRENT,FZ_CAPACITY,FZ_TIME};
    struct data_t {
        float inaVoltage;
        float inaCurrent;
        float inaPower;
        float fzVoltage;
        float fzCurrent;
        float fzCapacity;
        uint16_t FzTime;
    } *data;

    qreal qdata[6];

    explicit Dispatcher(QObject *parent = nullptr);

public slots:
    void resiver(QByteArray value);

signals:
    void resivedData(qreal data[]);
    void inaVoltage(QString value);
    void inaCurrent(QString value);
    void inaPower(QString value);
    void fzVoltage(QString value);
    void fzCurrent(QString value);
    void fzCapacity(QString value);
    void fzTime(qint16 value);



};

#endif // DISPATCHER_H
