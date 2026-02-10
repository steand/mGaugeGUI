#ifndef MYCOMBOSOURCE_H
#define MYCOMBOSOURCE_H

#include <QComboBox>
#include <QObject>
#include <QWidget>

class MyComboSource : public QComboBox
{
public:
    explicit MyComboSource(QWidget *parent = nullptr);
    QString getUnit();

};

#endif // MYCOMBOSOURCE_H
