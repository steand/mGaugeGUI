#ifndef MYCOMBODIV_H
#define MYCOMBODIV_H

#include <QComboBox>
#include <QWidget>

class MyComboDiv : public QComboBox
{
    Q_OBJECT
public:
    MyComboDiv(QWidget *parent);
    float getFactor();

public slots:
    void mySlot(int index); //chain

signals:
    void factorChanged(float factor);
};

#endif // MYCOMBODIV_H
