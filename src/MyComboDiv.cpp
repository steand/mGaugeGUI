#include "MyComboDiv.h"

MyComboDiv::MyComboDiv(QWidget *parent)
    : QComboBox(parent)
{
    addItem("500m-/Div");
    addItem("1-/Div");
    addItem("2-/Div");
    addItem("4-/Div");
    addItem("5-/Div");
    setCurrentIndex(1);
    for (int i=0;i<5;i++) {
        setItemData(i, Qt::AlignCenter, Qt::TextAlignmentRole);
    }
    connect(this, qOverload<int>(&QComboBox::currentIndexChanged), this, &MyComboDiv::mySlot);


}

float MyComboDiv::getFactor()
{
    switch (currentIndex()) {
    case 0: return 0.5;
    case 1: return 1.0;
    case 2: return 2.0;
    case 3: return 4.0;
    case 4: return 5.0;
    default:
        setCurrentIndex(1);
        return 4.0;
        break;
    }
}

void MyComboDiv::mySlot(int index)
{
    Q_UNUSED(index);

    emit factorChanged(getFactor());
}
