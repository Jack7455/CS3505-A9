#ifndef BOTTLEITEM_H
#define BOTTLEITEM_H

#include <QGraphicsPixmapItem>
#include <QPointF>

class BottleItem : public QGraphicsPixmapItem
{
public:
    BottleItem(const QPixmap &pix, const QPointF &originalPosition);
    QPointF originalPosition() const { return origPos; }
    QSize originalSize() const { return origSize; }

protected:
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;

private:
    QPointF origPos;
    QSize origSize;
};

#endif // BOTTLEITEM_H
