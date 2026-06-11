#ifndef QIMAGESCROLLAREA_H
#define QIMAGESCROLLAREA_H

#include <QScrollArea>
#include <QLabel>
#include <QPen>

typedef struct
{
    QVector<QPointF> points;
    QPen pen;
    QString marker;
    QStringList comments;
} overlayStr;

class QImageScrollArea : public QScrollArea
{
    Q_OBJECT
private:
    QLabel* labelWidget;
    QPixmap pixmap,pixmap_with_scales;
    double pixmap_zoom,pixmap_zoom_min,pixmap_zoom_max;
    QPoint pixmap_pos;
    QSize pixmap_size;
    bool isGrayLevel;
    QVector<overlayStr> overlays;

    void DrawPixmapWithScales();
    void DrawOverlays();
public:
    explicit QImageScrollArea(QWidget *parent = 0);
    void SetImage(const QPixmap& i_pixmap,bool isGrayLevel);
    void SetZoom(double i_zoom,double i_min_zoom,double i_max_zoom);
    int AddOverlay(const QVector<QPointF>& points,const QPen& pen,const QString& marker=QString(),const QStringList& comments=QStringList());
    void ClearOverlay(int i_overlay=-1);
protected:
    virtual void mousePressEvent(QMouseEvent *);
    virtual void mouseMoveEvent(QMouseEvent *);
    virtual void mouseReleaseEvent(QMouseEvent *);
    virtual void wheelEvent(QWheelEvent *);
    virtual void resizeEvent(QResizeEvent* evt);
signals:
    void PointSelected(QPoint image_point,QPoint view_point,qreal image_to_view_conversion,Qt::MouseButtons btn,Qt::KeyboardModifiers keyb);
};

#endif // QIMAGESCROLLAREA_H
