#ifndef JOSNVIEW_H
#define JOSNVIEW_H

#include <QWidget>
#include <QTreeWidgetItem>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "ResizeHelper.h"
#include "droptreewidget.h"
#include<QMenu>
#include<QAction>
struct JsonTreeNode
{
    QString name;
    QString value;
    int index;
    QList<JsonTreeNode*> children;

    ~JsonTreeNode() {
        qDeleteAll(children);
    }
};

namespace Ui {
class josnview;
}

class josnview : public QWidget
{
    Q_OBJECT

public:
    explicit josnview(QWidget *parent = nullptr);
    ~josnview() override;
   void onTreeCopyItemChanged(QTreeWidgetItem *item, int column);
   void syncSelectionToCopy();

   void refreshItemTextColor(QTreeWidgetItem *item);//新增



protected:
    void keyPressEvent(QKeyEvent *event) override;


public slots:
    void printDropAreaTree();
    void printTreeCopyTree();

private slots:
    void syncDropToCopy();
    void deleteSelectedItem();
    void saveTreeEditToStruct();
    void updateJsonPreview();
    void saveToJsonFile();
    void onDropAreaContextMenu(const QPoint &pos);  // 新增
    void onDropAreaItemChanged(QTreeWidgetItem *item, int column); // 新增


private:
    void printTreeItem(QTreeWidgetItem *item, const QString &prefix, bool isLastChild);


    Ui::josnview *ui;
    JsonTreeNode *m_structureData;

    int m_dropSeqNum;  // 序号计数器

    void copyTree(QTreeWidgetItem *src, QTreeWidgetItem *dst);
    JsonTreeNode* traverseTreeItem(QTreeWidgetItem* item);
    JsonTreeNode* getTreeData();
    void parseNameIndex(const QString &fullName, QString &outName, int &outIndex);
    void printStructTree(JsonTreeNode* node, int level, const QString& parentPath, int siblingIndex);

    QJsonObject parseBytNode(JsonTreeNode* bytRoot);
    QJsonObject parseMessageNode(JsonTreeNode* msgRoot);
    QJsonObject parseBitNode(JsonTreeNode* bitRoot);
    QJsonObject parseDataNode(JsonTreeNode* dataRoot);
    QJsonDocument buildCorrectJson();


    // 初始化左侧树形结构（字段列表）
    void initTreeWidget();
    // 初始化右侧拖放区域
    void initDropArea();
    // 初始化复制同步树形控件
    void initTreeCopy();
    // 初始化信号槽连接
    void initConnections();
    // 初始化JSON预览框
    void initJsonPreview();


};

#endif // JOSNVIEW_H
