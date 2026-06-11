#include "QImageScrollArea.h"
#include <QWheelEvent>
#include <QMouseEvent>
#include <QLabel>
#include <QPixmap>
#include <QDebug>
#include <QScrollBar>
#include <QPainter>
#include "niceticks.h"

QImageScrollArea::QImageScrollArea(QWidget *parent) :  QScrollArea(parent)
{
    pixmap_zoom=3.0;
    pixmap_zoom_min=0.25;
    pixmap_zoom_max=20;
    pixmap_pos=QPoint(100,20);

    labelWidget=new QLabel();
    labelWidget->setScaledContents(false);
    labelWidget->setMaximumSize(1<<10,1<<10);
    setWidget(labelWidget);
    labelWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    setAlignment(Qt::AlignTop | Qt::AlignLeft);
//    widget()->resize(size());
}

void QImageScrollArea::SetZoom(double i_zoom, double i_min_zoom, double i_max_zoom)
{
    pixmap_zoom=i_zoom;
    pixmap_zoom_min=i_min_zoom;
    pixmap_zoom_max=i_max_zoom;

    wheelEvent(NULL);
}


int QImageScrollArea::AddOverlay(const QVector<QPointF> &points, const QPen &pen,const QString& marker,const QStringList& comments)
{
    overlayStr new_overlay={points,pen,marker,comments};
    overlays.append(new_overlay);
    wheelEvent(NULL);

    return overlays.count()-1;
}

void QImageScrollArea::ClearOverlay(int i_overlay)
{
    if (i_overlay<0)
        overlays.clear();
    else if (i_overlay>=0 && i_overlay<overlays.count())
        overlays.removeAt(i_overlay);
    wheelEvent(NULL);
}


void QImageScrollArea::SetImage(const QPixmap& i_pixmap,bool i_isGrayLevel)
{

    pixmap=i_pixmap;
    isGrayLevel=i_isGrayLevel;

//    labelWidget->setMinimumSize(pixmap.size());
//    labelWidget->setBaseSize(pixmap.size());
//    labelWidget->resize(pixmap.size());
//    labelWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    wheelEvent(NULL);
//    qDebug() << "LABEL WIDGET SIZE = " << labelWidget->size();
}

void QImageScrollArea::wheelEvent(QWheelEvent *evt)
{
    if (pixmap.isNull())
        return;
    double old_zoom=pixmap_zoom;
    QPointF old_central_pixel;
    if (evt)
    {
        if (evt->angleDelta().y()>0)
            pixmap_zoom*=1.0625;
        else if (evt->angleDelta().y()<0)
            pixmap_zoom/=1.0625;
    }
    if (pixmap_zoom<pixmap_zoom_min || pixmap_zoom>pixmap_zoom_max)
        pixmap_zoom=old_zoom;
    if (old_zoom!=pixmap_zoom)
    {
//        qDebug() << "HS OLD = " << horizontalScrollBar()->value() << " , " << horizontalScrollBar()->maximum();
        if (horizontalScrollBar()->maximum() > 0)
            old_central_pixel.setX((qreal) horizontalScrollBar()->value()/(qreal) horizontalScrollBar()->maximum());
        else
            old_central_pixel.setX(0.5);
        if (verticalScrollBar()->maximum() > 0)
            old_central_pixel.setY((qreal) verticalScrollBar()->value()/(qreal) verticalScrollBar()->maximum());
        else
            old_central_pixel.setY(0.5);
    }
    DrawPixmapWithScales();
    DrawOverlays();
    labelWidget->setMinimumSize(pixmap_with_scales.size());
//    labelWidget->resize(pixmap_zoom*pixmap.size());


    if (old_zoom!=pixmap_zoom)
    {
//        qDebug() << "HS NEW = " << horizontalScrollBar()->value() << " , " << horizontalScrollBar()->maximum();

        if (horizontalScrollBar()->maximum() > 0)
            horizontalScrollBar()->setValue((int) (old_central_pixel.x()*horizontalScrollBar()->maximum()));
        if (verticalScrollBar()->maximum() > 0)
            verticalScrollBar()->setValue((int) (old_central_pixel.y()*verticalScrollBar()->maximum()));
    }
    viewport()->update();
}

void QImageScrollArea::resizeEvent(QResizeEvent *evt)
{
    QScrollArea::resizeEvent(evt);
    return;
}

void QImageScrollArea::mousePressEvent(QMouseEvent *ev)
{
//    if (ev->button()==Qt::LeftButton)
    {
 //       if (ev->modifiers() == Qt::NoModifier)
        {
            QRect labelRect=labelWidget->geometry();
            QPoint view_pos=labelWidget->mapFromGlobal(ev->globalPos());
            if (pixmap_with_scales.height()<labelRect.height())
                view_pos.setY(view_pos.y()-(labelRect.height()-pixmap_with_scales.height())/2);
            QPoint image_pos((view_pos.x()-pixmap_pos.x())/pixmap_zoom,
                             (view_pos.y()-pixmap_pos.y())/pixmap_zoom);
            emit PointSelected(image_pos,view_pos,(qreal) labelWidget->width()/(qreal) pixmap.width(),
                               ev->button(),ev->modifiers());
        }
    }
//    qDebug() << "CURRENT = " << labelWidget->size();
}

void QImageScrollArea::mouseMoveEvent(QMouseEvent *ev)
{
}

void QImageScrollArea::mouseReleaseEvent(QMouseEvent *ev)
{
}

// #define PROBANDO_PROBANDO

void QImageScrollArea::DrawPixmapWithScales()
{
    pixmap_size=pixmap_zoom*pixmap.size();
    QSize pixmap_with_scales_size=pixmap_size+QSize(pixmap_pos.x(),pixmap_pos.y())+QSize(20,30);
    pixmap_with_scales=QPixmap(pixmap_with_scales_size);

    QPainter paint(&pixmap_with_scales);
    paint.fillRect(pixmap_with_scales.rect(),palette().background());
    paint.drawPixmap(pixmap_pos,pixmap.scaled(pixmap_size,Qt::IgnoreAspectRatio,Qt::FastTransformation));

#ifndef PROBANDO_PROBANDO
    char fmtStringDouble[24];
    double minV,maxV,inc,x,y;
    int nTicks;
    int tickRow,tickCol;
    int i;
    QFontInfo fontInfo(paint.font());
    QPen pen(Qt::DashLine);
    pen.setWidth(1);
    if (isGrayLevel)
        pen.setColor(QColor(0,0,255));
    else
        pen.setColor(QColor(0,0,0));

    paint.setPen(pen);
    NNGL_LooseLabel(0,pixmap.size().height()-1,pixmap_size.height()/20,&minV,&maxV,&nTicks,&inc,fmtStringDouble,0);
    for (i=0,y=minV; y<pixmap.size().height()-0.5;y+=inc,i++)
    {
        tickRow=y*pixmap_zoom+pixmap_zoom/2;
//            tickRow=(double) i/(double) (nTicks-1)*(double) (scale.rows-1);
        QString text=QString().sprintf(fmtStringDouble,y);
        paint.drawText(pixmap_pos.x()-40,tickRow+pixmap_pos.y()+fontInfo.pixelSize()/2,text);
        paint.drawLine(pixmap_pos.x()-5,tickRow+pixmap_pos.y(),pixmap_pos.x()+5+pixmap_size.width(),tickRow+pixmap_pos.y());
    }

    NNGL_LooseLabel(0,pixmap.size().width()-1,pixmap_size.width()/40,&minV,&maxV,&nTicks,&inc,fmtStringDouble,0);
    for (i=0,x=minV; x<pixmap.size().width()-0.5;x+=inc,i++)
    {
        tickCol=x*pixmap_zoom+pixmap_zoom/2;
//            tickRow=(double) i/(double) (nTicks-1)*(double) (scale.rows-1);
        QString text=QString().sprintf(fmtStringDouble,x);
        paint.drawText(pixmap_pos.x()+tickCol,pixmap_pos.y()+pixmap_size.height()+5+fontInfo.pixelSize(),text);
        paint.drawLine(pixmap_pos.x()+tickCol,pixmap_pos.y()+/*pixmap_size.height()*/-5,pixmap_pos.x()+tickCol,pixmap_pos.y()+pixmap_size.height()+5);
    }

#endif

    labelWidget->setPixmap(pixmap_with_scales);

    horizontalScrollBar()->setMinimum(0);
    verticalScrollBar()->setMinimum(0);
    horizontalScrollBar()->setMaximum(pixmap_with_scales.width()/* +horizontalScrollBar()->pageStep()/2 */);
    verticalScrollBar()->setMaximum(pixmap_with_scales.height()/*+verticalScrollBar()->pageStep()/2 */);

}

void QImageScrollArea::DrawOverlays()
{
    QPainter paint(&pixmap_with_scales);
    QFont font(paint.font()),commentFont(paint.font());
    commentFont.setItalic(true);

    for (int i=0;i<overlays.size();i++)
    {
        overlayStr& o=overlays[i];
        paint.setPen(o.pen);
        QPointF curPoint,lastPoint;
        for (int j=0;j<o.points.count();j++)
        {
            qreal pointCol=pixmap_pos.x()+o.points[j].x()*pixmap_zoom+pixmap_zoom/2;
            qreal pointRow=pixmap_pos.y()+o.points[j].y()*pixmap_zoom+pixmap_zoom/2;
            lastPoint=curPoint;
            curPoint=QPointF(pointCol,pointRow);
            if (j>0)
                paint.drawLine(lastPoint,curPoint);
            QFontMetrics fMetrics(font);
            if (o.marker!="")
            {
                paint.drawText(curPoint.x()-fMetrics.width(o.marker)/2,
                               curPoint.y()+fMetrics.descent(),o.marker);
            }
            if (o.comments.count()>j)
            {
                paint.setFont(commentFont);
                paint.drawText(curPoint.x()-fMetrics.width(o.comments[j])/2,
                               curPoint.y()+fMetrics.descent()+fMetrics.height()+5,o.comments[j]);
                paint.setFont(font);
            }
        }
    }
    labelWidget->setPixmap(pixmap_with_scales);
}

