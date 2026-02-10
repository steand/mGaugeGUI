#include "MyComboOffset.h"


MyComboOffset::MyComboOffset(QWidget *parent)
    :QComboBox(parent)

{
    addItem("Pos-9");
    addItem("Pos-8");
    addItem("Pos-7");
    addItem("Pos-6"); 
    addItem("Middle");
    addItem("Pos-4");
    addItem("Pos-3");
    addItem("Pos-2");
    addItem("Pos-1");
    addItem("Bottem");
    setCurrentIndex(10);
    for (int i=0;i<11;i++) {
        setItemData(i, Qt::AlignCenter, Qt::TextAlignmentRole);
    }
}



