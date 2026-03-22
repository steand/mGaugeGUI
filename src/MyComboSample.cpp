#include "MyComboSample.h"


MyComboSample::MyComboSample(QWidget *parent)
    :QComboBox(parent)

{
    addItem("1s");
    addItem("2s");
    addItem("5s");
    addItem("10s");
    addItem("30s");
    addItem("1min");
    addItem("2min");
    addItem("5min");
    addItem("10min");
    addItem("30min");
    addItem("1h");
    setCurrentIndex(0);
    for (int i=0;i<10;i++) {
        setItemData(i, Qt::AlignCenter, Qt::TextAlignmentRole);
    }
}

int MyComboSample::getSampleRate()
{
    switch (currentIndex()) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 5;
    case 3: return 10;
    case 4: return 30;
    case 5: return 60;
    case 6: return 120;
    case 7: return 300;
    case 8: return 600;
    case 9: return 1800;
    case 10: return 3600;
    }
    return 0;
}


