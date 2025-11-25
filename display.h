#ifndef DISPLAY_H
#define DISPLAY_H

#include <QMainWindow>
#include <QSlider>
#include <QTimer>
#include <QCheckBox>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>

#include "bottleitem.h"
#include "ingredients.h"
#include "bottleitem.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Display;
}
QT_END_NAMESPACE

class Display : public QMainWindow
{
    Q_OBJECT

public:
    Display(QWidget *parent = nullptr);
    ~Display();

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    Ui::Display *ui;
    QGraphicsPixmapItem *bgItem = nullptr;
    QGraphicsView *barView = nullptr;
    QGraphicsScene *barScene = nullptr;
    QVector<BottleItem*> bottles;

};
#endif // DISPLAY_H
