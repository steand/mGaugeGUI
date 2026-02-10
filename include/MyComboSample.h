#ifndef MYCOMBOSAMPLE_H
#define MYCOMBOSAMPLE_H

#include <QComboBox>
#include <QObject>
#include <QWidget>

class MyComboSample : public QComboBox
{
public:
    explicit MyComboSample(QWidget *parent = nullptr);
    int getSampleRate();

};

#endif // MYCOMBOSAMPLE_H
