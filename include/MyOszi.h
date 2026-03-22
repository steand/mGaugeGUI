#ifndef MYOSZI_H
#define MYOSZI_H


#include <QWidget>
#include <QtGraphs>
#include <QGraphicsItem>
#include <QGraphicsView>
#include <QGraphsLine>
#include <QPen>
#include <QPixmap>

#define osziHeight 550
#define osziHeightStep 55  // osziHeight/10
#define osziWidht  780
#define osziPlotWight 600
#define plotStepsX 3 // 6 pixel per. dot -> 60
#define maxPlotItems 200 // 10 dots per. step
#define osziOffsetX 40

#define _mapY(_posY) (osziHeight - (_posY))

#define defaultWidht 240


class MyOszi : public QGraphicsView
{
    Q_OBJECT

public:
    MyOszi(QWidget *parent = nullptr);
    ~MyOszi();

    void setUnit(int chanel,QString unit);
    void setFactor(int chanel,qreal factor = 1.0);
    void setOffset(int chanel,int offset);
    bool setSource(int chanel,int source);
    void setSampleRate(int rate);
    void clearAll();
    void reset();

public slots:
    void resiveData(qreal data[]);

signals:
    void sampleFlash(qint64 millis);


private:
    const QString arrowsPNG[4] =  {"://icons/arrowYellow.png","://icons/arrowRed.png","://icons/arrowGreen.png","://icons/arrowBlue.png"};
    const QString arrowsPNGoff[4] = {"://icons/arrowGray1.png","://icons/arrowGray2.png","://icons/arrowGray3.png","://icons/arrowGray4.png"};
    const QColor chanelColor[4] = {QColor(255,255,0),QColor(255,0,0),QColor(127,255,0),QColor(135,206,255)};
    const QString units[9]  = {"V","A","W","V","A","W","V","A","Ah"};

    struct chanels_t {
        QGraphicsSimpleTextItem *minValueText;
        QGraphicsSimpleTextItem *maxValueText;
        QGraphicsPixmapItem  *arrows;
        QGraphicsRectItem *rectangle;

        QString unit;
        qreal value;
        QPen  pen;
        qreal factor;
        int   offset;
        qreal maxValue;
        qreal minValue;
        int   source;
        bool  activ;
        bool  firstLineDot;
    };

    chanels_t chanels[4];

    QGraphicsLineItem *line[4][maxPlotItems];

    QPen pen;
    QFont font;
    QGraphicsScene *scene;
    int   sampleRate;
    int   sampleCount;






    QTimer *timer = new QTimer();

    bool  shifting;
    bool  running;
    int   timePos;
    qreal plotHeight;

    void setArrowsOffset();
    void plot(int chanel,qreal value);
    void clear(int chanel);
    void shift(int chanel);
    void setActiveChanel(int chanel,bool activ = true);

protected:

    void showEvent(QShowEvent *event) override;
};

#endif // MYOSZI_H
