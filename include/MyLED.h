#ifndef MYLED_H
#define MYLED_H

#include <QObject>
#include <QLabel>
#include <QTimer>


class MyLED : public QLabel
{
public:
    MyLED(QWidget *parent=NULL);
    ~MyLED();

    enum Color {BLACK,RED,GREEN,YELLOW};
    void setColor(Color color = MyLED::RED, bool status = false);
    void setStatus(bool onoff);
    void setFlash(qint64 millis = 500);
    void setBlink(qint64 millis = 1000);


protected:


private:
    const QString ledColor[4]  { ":/icons/led_black_32x32.png",
                                 ":/icons/led_red_32x32.png",
                                 ":/icons/led_green_32x32.png",
                                 ":/icons/led_yellow_32x32.png"} ;
    void blinking();
    Color myColor;
    bool status;
    QTimer *blinkTimer = new QTimer(this);

};


#endif // MYLED_H
