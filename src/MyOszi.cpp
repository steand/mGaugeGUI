#include "MyOszi.h"
#include "qmessagebox.h"

MyOszi::MyOszi(QWidget *parent)
    : QGraphicsView(parent) {

    QGraphicsLineItem *lineTmp;

    scene = new QGraphicsScene();
    scene->setBackgroundBrush(Qt::black);

    setScene(scene);

    // Init lines for plot
    int x;
    for  (int c = 0;c<4;c++){
        pen.setBrush(chanelColor[c]);
        for (int i=0;i<maxPlotItems;i++){
            lineTmp = new QGraphicsLineItem();
            lineTmp->setVisible(false);
            x = i* plotStepsX + osziOffsetX;
            lineTmp->setLine(x,0,x + plotStepsX,0);
            lineTmp->setPen(pen);
            lineTmp->setZValue(10);
            line[c][i] = lineTmp;
            scene->addItem(line[c][i]);
        }
    }

    font.setFamily("Courier New"); // A well-known fixed-pitch font
    font.setPointSize(9); // Set the size explicitly
    font.setFixedPitch(true);
    pen.setColor(Qt::gray);


    timePos = 0;
    int helpX = osziOffsetX+osziPlotWight+15;
    for (int i=0;i<4;i++) {
        setUnit(i,"?");
        // add rectangle for data
        chanels[i].rectangle = scene->addRect(osziOffsetX+osziPlotWight+10,i*100+5,120,90,pen);
        // fill it
        chanels[i].maxValueText = new QGraphicsSimpleTextItem();
        chanels[i].maxValueText->setPos(helpX,i*100+20);
        chanels[i].maxValueText->setText("max:");
        chanels[i].maxValueText->setBrush(Qt::gray);
        chanels[i].maxValueText->setFont(font);
        scene->addItem(chanels[i].maxValueText);

        chanels[i].minValueText = new QGraphicsSimpleTextItem();
        chanels[i].minValueText->setPos(helpX,i*100+40);
        chanels[i].minValueText->setText("min:");
        chanels[i].minValueText->setBrush(Qt::gray);
        chanels[i].minValueText->setFont(font);
        scene->addItem(chanels[i].minValueText);
        // set arrow
        chanels[i].arrows = new QGraphicsPixmapItem();
        chanels[i].arrows->setPixmap(QPixmap(arrowsPNG[i]));
        chanels[i].arrows->setZValue(4-i);
        chanels[i].arrows->setVisible(false);
        chanels[i].offset = 0;
        scene->addItem(chanels[i].arrows);
        chanels[i].value = 0.0;
        chanels[i].activ = false;
        chanels[i].source = 0;
        chanels[i].firstLineDot = true;
        setFactor(i);
    }

    shifting = false;
    running = false;
    timePos = 0;
    sampleRate = 1;
    sampleCount = 0;

    setArrowsOffset();
    qDebug() << " cton started end";
}

MyOszi::~MyOszi() {}

void MyOszi::showEvent(QShowEvent *event)
{
    Q_UNUSED(event);

    // qDebug() << " Start event Grid ";

    setSceneRect(0, 0, osziWidht, osziHeight);  // set view to osziSize

    QPen pen(Qt::lightGray);

    // draw Grid 10 widht  8 heigth

    int xd = osziPlotWight / 10;  // Helper
    int yd = osziHeight /10;       // helper

    for (int i=0; i<=10; i++) scene->addLine(osziOffsetX, yd*i ,osziOffsetX+osziPlotWight, yd*i, pen);  // Plot y-Lines
    for (int i=0; i<=10; i++)  scene->addLine(osziOffsetX+xd*i, 0 ,osziOffsetX+xd*i, osziHeight, pen); // Plot x-Lines

    int xd1 = osziPlotWight / 100;          // Helper
    int yd1 = osziHeight /100;              // helper
    int x = osziOffsetX+osziPlotWight/2;    // helper
    int y = osziHeight/2;                   // helper

    for (int k=0;k<10;k++)  for (int i=1; i<10; i++) scene->addLine(x-3, k*yd+yd1*i ,x+3, k*yd+yd1*i, pen);                          // divider for middle line y
    for (int k=0;k<10;k++) for (int i=1; i<10; i++)  scene->addLine(osziOffsetX+xd1*i+k*xd, y-3,osziOffsetX+xd1*i+k*xd, y+3, pen);  // divider for middle line x

    // qDebug() << " Start event ende ";
}

void MyOszi::setFactor(int chanel, qreal factor)
{
    chanels[chanel].factor = 10.0 * factor;     // by default 10
    clear(chanel);
    qDebug() << "Set Factor: " << factor << "This :" << chanels[chanel].factor;
}

bool MyOszi::setSource(int chanel, int source)
{
    if (source >0) {
        for (int i=0;i<4;i++) {
            if (chanels[i].source == source) {
                QMessageBox msgBox;
                msgBox.setText(QString("Source already selected to Chanel: #%1 !").arg(chanel));
                msgBox.setIcon(QMessageBox::Warning);
                msgBox.exec();
                return false;
            }
        }
        setActiveChanel(chanel, true);
        chanels[chanel].firstLineDot = true;
        chanels[chanel].source = source;
        chanels[chanel].activ =true;
        chanels[chanel].unit = units[source-1];
        running = true;
    } else {
        chanels[chanel].activ = false;
        chanels[chanel].source = 0;
        setActiveChanel(chanel, false);
        bool stat;
        for (int i=0; i<4; i++ ) if (chanels[i].activ) stat = true;
        if (!stat) {
            running = false;
            for (int i=0;i<4;i++) clear(i);
            timePos = 0;
        }
    }
    return true;
}

void MyOszi::setSampleRate(int rate)
{
    sampleRate = rate;
    // reset Plot
    for (int i=0;i<4;i++) clear(i);
    timePos = 0;
}

void MyOszi::clearAll()
{
    for (int i=0;i<4;i++) clear(i);
    timePos = 0;
    shifting = false;
    sampleCount = 0;

}


void MyOszi::setOffset(int chanel,int offset){
    chanels[chanel].offset = offset;
    setArrowsOffset();
    clear(chanel);

}



void MyOszi::setActiveChanel(int chanel, bool activ)
{
    clear(chanel);
    if (activ) {
        chanels[chanel].rectangle->setPen(chanelColor[chanel]);
        chanels[chanel].minValueText->setBrush(chanelColor[chanel]);
        chanels[chanel].maxValueText->setBrush(chanelColor[chanel]);
        chanels[chanel].arrows->setVisible(true);
    } else {
        chanels[chanel].rectangle->setPen(QPen(Qt::gray));
        chanels[chanel].minValueText->setBrush(Qt::gray);
        chanels[chanel].minValueText->setText("min:");
        chanels[chanel].maxValueText->setBrush(Qt::gray);
        chanels[chanel].maxValueText->setText("max:");
        chanels[chanel].arrows->setVisible(false);
    }
    chanels[chanel].activ = activ;
    setArrowsOffset();
}

void MyOszi::setUnit(int chanel,QString unit)
{
    chanels[chanel].unit = unit;
}


void MyOszi::clear(int chanel)
{
    for (int i=0;i<maxPlotItems;i++) line[chanel][i]->setVisible(false);
    chanels[chanel].firstLineDot = true;
}
void MyOszi::shift(int chanel)
{
    QLineF lineF1;
    QLineF lineF2;

    for (int i = 0;i<maxPlotItems-1;i++){
        lineF1=line[chanel][i]->line();
        lineF2=line[chanel][i+1]->line();
        line[chanel][i]->setLine(lineF1.x1(),lineF2.y1(),lineF1.x2(),lineF2.y2());
        if (!line[chanel][i]->isVisible()) line[chanel][i]->setVisible(line[chanel][i+1]->isVisible());

    }
}
void MyOszi::plot(int chanel,qreal value)
{
    int x1,x2,y1,y2;

    qreal fact = (1.0 - value / chanels[chanel].factor);

    if (fact >1.0) fact = 1.0;
    else if ( fact< 0.0 ) fact = 0.0;

    y2 =  (osziHeight * fact) - chanels[chanel].offset*osziHeightStep;

    if (shifting) shift(chanel);

    x1 = line[chanel][timePos]->line().x1();
    x2 = line[chanel][timePos]->line().x2();

    if (chanels[chanel].firstLineDot) {
        y1 = y2;
        chanels[chanel].maxValue=0.0;
        chanels[chanel].minValue=100.0;
        chanels[chanel].firstLineDot = false;
    } else y1 = line[chanel][timePos-1]->line().y2();

    // qDebug() << "Plot #" << timePos  << "chanel:" << chanel << "Value" << value <<" Pos: x1:" << x1 << " y1:" <<y1 << " x2" << x2 <<" y2:" <<y2;
    line[chanel][timePos]->setLine(x1,y1,x2,y2);
    line[chanel][timePos]->setVisible(true);

    if (value < chanels[chanel].minValue) {
        chanels[chanel].minValue = value;
        chanels[chanel].minValueText->setText(QString("min: %1 "+chanels[chanel].unit).arg(chanels[chanel].minValue, 6, 'f', 3));
    }
    if (value > chanels[chanel].maxValue) {
        chanels[chanel].maxValue =value;
        chanels[chanel].maxValueText->setText(QString("max: %1 "+chanels[chanel].unit).arg(chanels[chanel].maxValue, 6, 'f', 3));
    }
}

void MyOszi::setArrowsOffset()
{
    int pos[4] = {0,0,0,0};

    // Order arrows

    qDebug() << "OrderArrows: " << chanels[0].offset << chanels[1].offset << chanels[2].offset << chanels[3].offset ;

    if ((chanels[3].offset == chanels[2].offset)
        && chanels[3].activ && chanels[2].activ) pos[3]++;
    if ((chanels[3].offset == chanels[1].offset)
        && chanels[3].activ && chanels[1].activ) pos[3]++;
    if ((chanels[3].offset == chanels[0].offset)
        && chanels[3].activ && chanels[0].activ) pos[3]++;
    if ((chanels[2].offset == chanels[1].offset)
        && chanels[2].activ && chanels[1].activ) pos[2]++;
    if ((chanels[2].offset == chanels[0].offset)
        && chanels[2].activ && chanels[0].activ) pos[2]++;
    if ((chanels[1].offset == chanels[0].offset)
        && chanels[1].activ && chanels[0].activ) pos[1]++;

    for (int i=0; i<4; i++){
        chanels[i].arrows->setZValue(40-i*5);
        chanels[i].arrows->setPos(15-pos[i]*5,_mapY(6 + chanels[i].offset * osziHeightStep + pos[i]*4));
    }
}


void MyOszi::resiveData(qreal data[])
{
    if (running  && (++sampleCount  >= sampleRate)) {
        sampleCount = 0;
        emit sampleFlash(200);
        for (int i=0;i<4;i++) {
            if (chanels[i].activ ) {
                plot(i,data[chanels[i].source-1]);
            }
        }
        if (timePos == maxPlotItems-1) shifting = true;
        if (timePos < maxPlotItems-1) timePos++;
    }
}



