#include "MyComboSource.h"

MyComboSource::MyComboSource(QWidget *parent)
    : QComboBox(parent)
{
    addItem("<Source>");
    addItem("INA219-0:U");
    addItem("INA219-0:I");
    addItem("INA219-0:P");
    addItem("INA219-1:U");
    addItem("INA219-1:I");
    addItem("INA219-1:P");
    addItem("FX35:U");
    addItem("FX35:I");
    addItem("FX35:Ih");
    for (int i=0;i<10;i++) {
        setItemData(i, Qt::AlignCenter, Qt::TextAlignmentRole);
    }
}

QString MyComboSource::getUnit()
{

    switch (currentIndex()) {
    case 1:  return "V";
    case 2:  return "A";
    case 3:  return "W";
    case 4:  return "V";
    case 5:  return "A";
    case 6:  return "W";
    case 7:  return "V";
    case 8:  return "A";
    case 9:  return "Ah";


    default: break;
    };
    return "";
}
