#ifndef DROPTREEWIDGET_H
#define DROPTREEWIDGET_H

#include <QTreeWidget>

class DropTreeWidget : public QTreeWidget
{
    Q_OBJECT
public:
    explicit DropTreeWidget(QWidget *parent = nullptr);

signals:
    void itemDropped();

protected:
//    void dragEnterEvent(QDragEnterEvent *event) override;
//    void dragMoveEvent(QDragMoveEvent *event) override;
    void dropEvent(QDropEvent *event) override;

private:
    void addItemRecursive(QTreeWidgetItem *src, QTreeWidgetItem *parent, int index);
};

#endif // DROPTREEWIDGET_H
