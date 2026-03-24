#ifndef RESIZEWIDGET_H
#define RESIZEWIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <QHBoxLayout>

class ResizeWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ResizeWidget(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setMouseTracking(true);
        setMinimumSize(100, 100);
    }

protected:
    void mousePressEvent(QMouseEvent *event) override {
        if (isResizeArea(event->pos())) {
            m_isResizing = true;
            m_startPos = event->globalPos();
            m_originalGeo = geometry();
        }
    }

    void mouseMoveEvent(QMouseEvent *event) override {
        if (m_isResizing) {
            int dx = event->globalX() - m_startPos.x();
            int dy = event->globalY() - m_startPos.y();

            int w = qMax(100, m_originalGeo.width() + dx);
            int h = qMax(100, m_originalGeo.height() + dy);

            setGeometry(m_originalGeo.x(), m_originalGeo.y(), w, h);
        }

        if (isResizeArea(event->pos()))
            setCursor(Qt::SizeFDiagCursor);
        else
            setCursor(Qt::ArrowCursor);
    }

    void mouseReleaseEvent(QMouseEvent *) override {
        m_isResizing = false;
    }

private:
    bool isResizeArea(QPoint pos) {
        return pos.x() > width() - 12 && pos.y() > height() - 12;
    }

    bool m_isResizing = false;
    QPoint m_startPos;
    QRect m_originalGeo;
};

#endif // RESIZEWIDGET_H
