#include <MyLED.h>


MyLED::MyLED(QWidget *parent) : QLabel(parent)
{

    setColor(myColor=MyLED::RED); //default
    setStatus(true);
    connect(blinkTimer, &QTimer::timeout, this, &MyLED::blinking);

}

MyLED::~MyLED()
{

}

void MyLED::setColor(Color color, bool status)
{
    if (blinkTimer->isActive()) blinkTimer->stop();
    this->myColor = color;
    setStatus(status);
}

void MyLED::setStatus(bool onoff)
{

    if (onoff) {
        setPixmap(ledColor[myColor]);
        status=true;
    } else {
        setPixmap(ledColor[MyLED::BLACK]);
        status=false;
    }
}

void MyLED::setFlash(qint64 millis)
{
    setStatus(true);
    QTimer *timer = new QTimer();
    timer->singleShot(millis, this, &MyLED::blinking);
    timer->start(millis);
}

void MyLED::setBlink(qint64 millis)
{
    setStatus(true);
    // QTimer *timer = new QTimer(this);
    blinkTimer->setInterval(millis);
    blinkTimer->start();
}


void MyLED::blinking()
{
    status = !status;
    setStatus(status);
}

