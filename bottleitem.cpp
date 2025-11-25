#include "bottleitem.h"
#include <QGraphicsSceneMouseEvent>

BottleItem::BottleItem(const QPixmap &pix, const QPointF &originalPosition)
    : QGraphicsPixmapItem(pix), origPos(originalPosition)
{
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemSendsScenePositionChanges);
}

void BottleItem::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    setPos(origPos);
    QGraphicsPixmapItem::mouseReleaseEvent(event);
}
