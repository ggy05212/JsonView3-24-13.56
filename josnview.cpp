#include "josnview.h"
#include "ui_josnview.h"
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QFileDialog>
#include <QRegularExpression>
#include <QSizeGrip>
#include<QDebug>
#include <QMenu>          // 新增
#include <QAction>        // 新增

josnview::josnview(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::josnview),
    m_structureData(nullptr)
{
    ui->setupUi(this);
    initTreeWidget();
    initDropArea();
    initTreeCopy();
    initConnections();
    initJsonPreview();
}

josnview::~josnview()
{
    delete m_structureData;
    delete ui;
}

void josnview::parseNameIndex(const QString &fullName, QString &outName, int &outIndex)
{
    QRegularExpression re(R"((\w+)\[(\d+)\])");
    QRegularExpressionMatch match = re.match(fullName);
    if (match.hasMatch()) {
        outName = match.captured(1);
        outIndex = match.captured(2).toInt();
    } else {
        outName = fullName;
        outIndex = -1;
    }
}

JsonTreeNode* josnview::traverseTreeItem(QTreeWidgetItem* item)
{
    if (!item) return nullptr;

    JsonTreeNode* node = new JsonTreeNode();
    parseNameIndex(item->text(0), node->name, node->index);
    node->value = item->text(1);

    for (int i = 0; i < item->childCount(); ++i) {
        node->children.append(traverseTreeItem(item->child(i)));
    }
    return node;
}

JsonTreeNode* josnview::getTreeData()
{
    return traverseTreeItem(ui->treeCopy->invisibleRootItem());
}

// 删除选中节点（你原有函数）
void josnview::deleteSelectedItem()
{
    QTreeWidgetItem *item = ui->dropArea->currentItem();
    if (!item) return;
    delete item;
    syncDropToCopy();
}

void josnview::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Delete) deleteSelectedItem();
}

// 右键菜单槽函数（新增）
void josnview::onDropAreaContextMenu(const QPoint &pos)
{
    QTreeWidgetItem *item = ui->dropArea->itemAt(pos);
    if (!item) return;

    // 选中右键点击的项
    ui->dropArea->setCurrentItem(item);

    QMenu menu(this);
    QAction *delAction = menu.addAction("删除节点");

    connect(delAction, &QAction::triggered, this, &josnview::deleteSelectedItem);

    // 显示菜单
    menu.exec(ui->dropArea->viewport()->mapToGlobal(pos));
}

void josnview::copyTree(QTreeWidgetItem *src, QTreeWidgetItem *dst)
{
    for (int i = 0; i < src->childCount(); i++) {
        QTreeWidgetItem *c = src->child(i);
        QTreeWidgetItem *n = new QTreeWidgetItem;
        n->setText(0, c->text(0));
        n->setText(1, c->text(1));

        // ===================== 关键：父节点不可编辑，子节点可编辑 =====================
        if (c->childCount() > 0) {
            // 有子节点 = 父节点 → 不可编辑
            n->setFlags(n->flags() & ~Qt::ItemIsEditable);
        } else {
            // 无子节点 = 叶子节点 → 可编辑
            n->setFlags(n->flags() | Qt::ItemIsEditable);
        }

        dst->addChild(n);
        copyTree(c, n);
    }
}

void josnview::syncDropToCopy()
{
    ui->treeCopy->clear();
    copyTree(ui->dropArea->invisibleRootItem(), ui->treeCopy->invisibleRootItem());

    if (m_structureData) {
        delete m_structureData;
        m_structureData = nullptr;
    }
    m_structureData = getTreeData();
    printDropAreaTree();
    updateJsonPreview();


    refreshItemTextColor(ui->dropArea->invisibleRootItem());

}


void josnview::saveTreeEditToStruct()
{
    if (m_structureData) {
        delete m_structureData;
        m_structureData = nullptr;
    }
    m_structureData = getTreeData();
    updateJsonPreview();
}

QJsonObject josnview::parseBytNode(JsonTreeNode* bytRoot)
{
    QJsonObject obj;
    obj["code"] = ""; obj["min"] = ""; obj["max"] = ""; obj["unit"] = "";
    obj["Offset"] = ""; obj["factor"] = ""; obj["switch_result"] = ""; obj["result"] = "";

    for (auto c : bytRoot->children) {
        if (c->name == "code") obj["code"] = c->value;
        else if (c->name == "min") obj["min"] = c->value;
        else if (c->name == "max") obj["max"] = c->value;
        else if (c->name == "unit") obj["unit"] = c->value;
        else if (c->name == "Offset") obj["Offset"] = c->value;
        else if (c->name == "factor") obj["factor"] = c->value;
        else if (c->name == "switch_result") obj["switch_result"] = c->value;
        else if (c->name == "result") obj["result"] = c->value;
    }
    return obj;
}

QJsonObject josnview::parseMessageNode(JsonTreeNode* msgRoot)
{
    QJsonObject obj;
    obj["code"] = ""; obj["min"] = ""; obj["max"] = ""; obj["unit"] = "";
    obj["Offset"] = ""; obj["factor"] = ""; obj["switch_result"] = ""; obj["result"] = "";

    for (auto c : msgRoot->children) {
        if (c->name == "code") obj["code"] = c->value;
        else if (c->name == "min") obj["min"] = c->value;
        else if (c->name == "max") obj["max"] = c->value;
        else if (c->name == "unit") obj["unit"] = c->value;
        else if (c->name == "Offset") obj["Offset"] = c->value;
        else if (c->name == "factor") obj["factor"] = c->value;
        else if (c->name == "switch_result") obj["switch_result"] = c->value;
        else if (c->name == "result") obj["result"] = c->value;
    }
    return obj;
}

QJsonObject josnview::parseBitNode(JsonTreeNode* bitRoot)
{
    QJsonObject obj;
    obj["name"] = ""; obj["bit_start"] = 0; obj["bit_length"] = 0;
    QJsonArray msgArr;

    QList<JsonTreeNode*> msgNodes;
    for (auto c : bitRoot->children) if (c->name == "Message") msgNodes << c;
    for (auto n : msgNodes) msgArr.append(parseMessageNode(n));

    for (auto c : bitRoot->children) {
        if (c->name == "name") obj["name"] = c->value;
        else if (c->name == "bit_start") obj["bit_start"] = c->value.toInt();
        else if (c->name == "bit_length") obj["bit_length"] = c->value.toInt();
    }

    obj["Message"] = msgArr;
    return obj;
}

QJsonObject josnview::parseDataNode(JsonTreeNode* dataRoot)
{
    QJsonObject obj;
    obj["code"] = ""; obj["name"] = ""; obj["dataType"] = "";
    obj["start"] = 0; obj["length"] = 0; obj["switch_bytbit"] = 0;

    QList<JsonTreeNode*> bytNodes;
    for (auto c : dataRoot->children) if (c->name == "byt") bytNodes << c;
    QJsonArray bytArr;
    for (auto n : bytNodes) bytArr.append(parseBytNode(n));

    QList<JsonTreeNode*> bitNodes;
    for (auto c : dataRoot->children) if (c->name == "bit") bitNodes << c;
    QJsonArray bitArr;
    for (auto n : bitNodes) bitArr.append(parseBitNode(n));

    for (auto c : dataRoot->children) {
        if (c->name == "code") obj["code"] = c->value;
        else if (c->name == "name") obj["name"] = c->value;
        else if (c->name == "dataType") obj["dataType"] = c->value;
        else if (c->name == "start") obj["start"] = c->value.toInt();
        else if (c->name == "length") obj["length"] = c->value.toInt();
        else if (c->name == "switch_bytbit") obj["switch_bytbit"] = c->value.toInt();
    }

    obj["byt"] = bytArr;
    obj["bit"] = bitArr;
    return obj;
}

QJsonDocument josnview::buildCorrectJson()
{
    QJsonObject root;
    if (!m_structureData) return QJsonDocument(root);

    QString id, name;
    for (auto c : m_structureData->children) {
        if (c->name == "id") id = c->value;
        if (c->name == "name") name = c->value;
    }
    root["id"] = id;
    root["name"] = name;

    QList<JsonTreeNode*> dataNodes;
    for (auto c : m_structureData->children) {
        if (c->name == "data") dataNodes << c;
    }

    QJsonArray dataArr;
    for (auto n : dataNodes) dataArr.append(parseDataNode(n));

    root["data"] = dataArr;
    return QJsonDocument(root);
}

void josnview::saveToJsonFile()
{
    if (!m_structureData) return;
    QString path = QFileDialog::getSaveFileName(this, "保存JSON", "", "JSON (*.json)");
    if (path.isEmpty()) return;

    QFile f(path);
    if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        f.write(buildCorrectJson().toJson(QJsonDocument::Indented));
        f.close();
    }
}


void josnview::updateJsonPreview()
{
    if (!m_structureData) {
        ui->jsonPreviewEdit->setPlainText("{}");
        return;
    }

    QJsonDocument doc = buildCorrectJson();
    QString jsonStr = doc.toJson(QJsonDocument::Indented);

    ui->jsonPreviewEdit->setPlainText(jsonStr);
}

void josnview::initTreeWidget()
{
    ui->treeWidget->setColumnCount(1);
    ui->treeWidget->setHeaderLabels({"名称"});
    ui->treeWidget->setSelectionMode(QAbstractItemView::ExtendedSelection);
    ui->treeWidget->setDragEnabled(true);
    ui->treeWidget->setDragDropMode(QAbstractItemView::DragOnly);
    ui->treeWidget->setDefaultDropAction(Qt::CopyAction);
    ui->treeWidget->setAlternatingRowColors(true);
    ui->treeWidget->header()->setSectionResizeMode(QHeaderView::Stretch);

    ui->treeWidget->setStyleSheet(R"(
        QTreeWidget::item {
            border-right: 1px solid #d0d0d0;
            height: 28px;
        }

        QTreeWidget::item:has-children {
            background: #E8F0F6;
            border: 1px solid #B0C4DE;
            border-radius: 3px;
            margin: 2px;
            font-weight: bold;
        }
        QTreeWidget::item:has-children:selected {
            background: #3B566A;
            color: white;
            border: 1px solid #3B566A;
        }

        QTreeWidget::item:!has-children {
            background: transparent;
            border: none;
            margin: 0px;
            font-weight: normal;
        }
        QTreeWidget::item:!has-children:selected {
            background: #69a1f7;
            color: white;
        }

        QHeaderView::section {
            border: 1px solid #d0d0d0;
        }
    )");

    auto setParentCenter = [](QTreeWidgetItem *item) {
        item->setTextAlignment(0, Qt::AlignCenter);
    };

    QTreeWidgetItem *basicInfo = new QTreeWidgetItem(ui->treeWidget, {"基础信息"});
    setParentCenter(basicInfo);

    QTreeWidgetItem *id     = new QTreeWidgetItem(basicInfo, {"id"});
    setParentCenter(id);

    QTreeWidgetItem *name   = new QTreeWidgetItem(basicInfo, {"name"});
    setParentCenter(name);

    QTreeWidgetItem *data   = new QTreeWidgetItem(ui->treeWidget, {"data"});
    setParentCenter(data);

    QTreeWidgetItem *byt = new QTreeWidgetItem(ui->treeWidget, {"byt"});
    setParentCenter(byt);

    QTreeWidgetItem *bit = new QTreeWidgetItem(ui->treeWidget, {"bit"});
    setParentCenter(bit);

    new QTreeWidgetItem(data, {"code"});
    new QTreeWidgetItem(data, {"name"});
    new QTreeWidgetItem(data, {"dataType"});
    new QTreeWidgetItem(data, {"start"});
    new QTreeWidgetItem(data, {"length"});
    new QTreeWidgetItem(data, {"switch_bytbit"});

    new QTreeWidgetItem(byt, {"code"});
    new QTreeWidgetItem(byt, {"min"});
    new QTreeWidgetItem(byt, {"max"});
    new QTreeWidgetItem(byt, {"unit"});
    new QTreeWidgetItem(byt, {"Offset"});
    new QTreeWidgetItem(byt, {"factor"});
    new QTreeWidgetItem(byt, {"switch_result"});
    new QTreeWidgetItem(byt, {"result"});

    new QTreeWidgetItem(bit, {"name"});
    new QTreeWidgetItem(bit, {"bit_start"});
    new QTreeWidgetItem(bit, {"bit_length"});

    QTreeWidgetItem *msg = new QTreeWidgetItem(bit, {"Message"});
    new QTreeWidgetItem(msg, {"code"});
    new QTreeWidgetItem(msg, {"min"});
    new QTreeWidgetItem(msg, {"max"});
    new QTreeWidgetItem(msg, {"unit"});
    new QTreeWidgetItem(msg, {"Offset"});
    new QTreeWidgetItem(msg, {"factor"});
    new QTreeWidgetItem(msg, {"switch_result"});
    new QTreeWidgetItem(msg, {"result"});

    ui->treeWidget->expandAll();
}

// 初始化拖放区域（已开启右键菜单）
void josnview::initDropArea()
{
    ui->dropArea->setAcceptDrops(false);
    ui->dropArea->setColumnCount(2);
    ui->dropArea->setHeaderLabels({ "名称", "数据"});
    ui->dropArea->setAcceptDrops(true);
    ui->dropArea->setAlternatingRowColors(true);
    ui->dropArea->header()->setSectionResizeMode(QHeaderView::Stretch);
//    ui->dropArea->setEditTriggers(QTreeWidget::DoubleClicked | QTreeWidget::EditKeyPressed);

    // 开启右键菜单
    ui->dropArea->setContextMenuPolicy(Qt::CustomContextMenu);

    ui->dropArea->setStyleSheet(R"(
        QTreeWidget::item { border-right: 1px solid #d0d0d0; }
        QHeaderView::section { border: 1px solid #d0d0d0; }
        QTreeWidget::item:selected { color: white; background: #3B566A; }
    )");
}

// 初始化复制同步树
void josnview::initTreeCopy()
{
    ui->treeCopy->setColumnCount(2);
    ui->treeCopy->setHeaderLabels({"名称", "值"});
    ui->treeCopy->setAlternatingRowColors(true);
    ui->treeCopy->header()->setSectionResizeMode(QHeaderView::Stretch);
//    ui->treeCopy->setEditTriggers(QTreeWidget::DoubleClicked | QTreeWidget::EditKeyPressed);
    ui->treeCopy->setStyleSheet(R"(
        QTreeWidget::item { border-right: 1px solid #d0d0d0; }
        QHeaderView::section { border: 1px solid #d0d0d0; }
        QTreeWidget::item:selected { color: white; background: #3B566A; }
    )");
}

// 初始化信号槽（已绑定右键菜单）
void josnview::initConnections()
{
    connect(ui->dropArea, &QTreeWidget::itemChanged, this, &josnview::syncDropToCopy);
    connect(ui->treeCopy, &QTreeWidget::itemChanged, this, &josnview::saveTreeEditToStruct);
    connect(ui->pushButton, &QPushButton::clicked, this, &josnview::saveToJsonFile);
    connect(ui->dropArea, &DropTreeWidget::itemDropped, this, &josnview::syncDropToCopy);

    // 绑定右键菜单信号（新增）
    connect(ui->dropArea, &QTreeWidget::customContextMenuRequested,
            this, &josnview::onDropAreaContextMenu);
    connect(ui->treeCopy, &QTreeWidget::itemChanged, this, &josnview::onTreeCopyItemChanged);
    connect(ui->dropArea, &QTreeWidget::itemSelectionChanged,
            this, &josnview::syncSelectionToCopy);

    connect(ui->dropArea, &QTreeWidget::itemChanged, this, &josnview::onDropAreaItemChanged);

}

// 初始化JSON预览框
void josnview::initJsonPreview()
{
    ui->jsonPreviewEdit->setReadOnly(true);
    ui->jsonPreviewEdit->setStyleSheet("background-color:#f5f5f5; font-family:Consolas; font-size:12px;");
    updateJsonPreview();
}

// 递归打印
void josnview::printTreeItem(QTreeWidgetItem *item, const QString &prefix, bool isLastChild)
{
    if (!item) return;

    QString branch = isLastChild ? "└── " : "├── ";
    QString name = item->text(0);
    QString value = item->text(1);

    qDebug() << prefix + branch + QString("[%1]  =  %2").arg(name).arg(value);

    int childCount = item->childCount();
    for (int i = 0; i < childCount; ++i) {
        bool last = (i == childCount - 1);
        QString newPrefix = prefix + (isLastChild ? "    " : "│   ");
        printTreeItem(item->child(i), newPrefix, last);
    }
}

// 打印拖放区域
void josnview::printDropAreaTree()
{
    qDebug() << "\n==================== 打印 DropArea 树形结构 ====================";
    QTreeWidgetItem *root = ui->dropArea->invisibleRootItem();
    int childCount = root->childCount();
    for (int i = 0; i < childCount; ++i) {
        printTreeItem(root->child(i), "", (i == childCount - 1));
    }
    qDebug() << "=================================================================\n";
}

// 打印复制树
void josnview::printTreeCopyTree()
{
    qDebug() << "\n==================== 打印 TreeCopy 树形结构 =====================";
    QTreeWidgetItem *root = ui->treeCopy->invisibleRootItem();
    int childCount = root->childCount();
    for (int i = 0; i < childCount; ++i) {
        printTreeItem(root->child(i), "", (i == childCount - 1));
    }
    qDebug() << "=================================================================\n";
}



// ========================= 新增：treeCopy 编辑后同步到 dropArea =========================
void josnview::onTreeCopyItemChanged(QTreeWidgetItem *item, int column)
{
    if (!item || column != 1) return; // 只同步“值”列

    // 要查找的名称 & 新值
    QString targetName = item->text(0);
    QString newValue = item->text(1);

    // 递归在 dropArea 里找到同名节点
    std::function<QTreeWidgetItem*(QTreeWidgetItem*)> findItem;
    findItem = [&](QTreeWidgetItem *root) -> QTreeWidgetItem* {
        if (!root) return nullptr;

        // dropArea 第0列是名称，匹配就返回
        if (root->text(0) == targetName) {
            return root;
        }

        for (int i = 0; i < root->childCount(); ++i) {
            auto res = findItem(root->child(i));
            if (res) return res;
        }
        return nullptr;
    };

    // 找到就更新数据
    QTreeWidgetItem *dropItem = findItem(ui->dropArea->invisibleRootItem());
    if (dropItem) {
        dropItem->setText(1, newValue); // dropArea 第1列是数据
    }

}

// ==============================================
// dropArea 选中节点 → 自动选中 treeCopy 里对应的节点
// ==============================================
//void josnview::syncSelectionToCopy()
//{
//    // 清空 treeCopy 选中
//    ui->treeCopy->clearSelection();

//    // 获取 dropArea 选中的节点
//    QList<QTreeWidgetItem*> selectedItems = ui->dropArea->selectedItems();
//    if (selectedItems.isEmpty())
//        return;

//    // 递归查找匹配节点
//    std::function<QTreeWidgetItem*(QTreeWidgetItem*, const QString&)> findItemByName;
//    findItemByName = [&](QTreeWidgetItem* root, const QString& name) -> QTreeWidgetItem* {
//        if (!root) return nullptr;

//        // treeCopy 第0列 = 名称
//        if (root->text(0) == name) {
//            return root;
//        }

//        for (int i = 0; i < root->childCount(); ++i) {
//            auto res = findItemByName(root->child(i), name);
//            if (res) return res;
//        }
//        return nullptr;
//    };

//    // 遍历选中项，同步选中 treeCopy
//    for (auto item : selectedItems) {
//        QString name = item->text(0); // dropArea 第0列 = 名称
//        auto target = findItemByName(ui->treeCopy->invisibleRootItem(), name);
//        if (target) {
//            target->setSelected(true);
//            ui->treeCopy->scrollToItem(target);
//        }
//    }
//}


void josnview::syncSelectionToCopy()
{
    // 1. 先隐藏 treeCopy 所有节点
    std::function<void(QTreeWidgetItem*)> hideAll;
    hideAll = [&](QTreeWidgetItem* item) {
        if (!item) return;
        item->setHidden(true);
        for (int i = 0; i < item->childCount(); ++i) {
            hideAll(item->child(i));
        }
    };
    hideAll(ui->treeCopy->invisibleRootItem());

    // 2. 获取选中节点
    QList<QTreeWidgetItem*> selectedItems = ui->dropArea->selectedItems();
    if (selectedItems.isEmpty())
        return;

    QTreeWidgetItem* targetDropItem = selectedItems.first();

    // 3. 收集需要显示的节点路径（名称）
    QSet<QString> pathSet;
    QTreeWidgetItem* iter = targetDropItem;
    while (iter) {
        pathSet.insert(iter->text(0));
        iter = iter->parent();
    }

    // 4. 只显示路径上的节点
    std::function<bool(QTreeWidgetItem*)> showPath;
    showPath = [&](QTreeWidgetItem* item) -> bool {
        if (!item) return false;

        bool inPath = pathSet.contains(item->text(0));
        bool hasChildInPath = false;

        for (int i = 0; i < item->childCount(); ++i) {
            if (showPath(item->child(i))) {
                hasChildInPath = true;
            }
        }

        if (inPath || hasChildInPath) {
            item->setHidden(false);
        }
        return inPath || hasChildInPath;
    };
    showPath(ui->treeCopy->invisibleRootItem());

    // 5. 展开可见路径
    std::function<void(QTreeWidgetItem*)> expandPath;
    expandPath = [&](QTreeWidgetItem* item) {
        if (!item || item->isHidden()) return;
        item->setExpanded(true);
        for (int i = 0; i < item->childCount(); ++i) {
            expandPath(item->child(i));
        }
    };
    expandPath(ui->treeCopy->invisibleRootItem());
}

// 新加：遍历所有节点，数据为空则名称变红
void josnview::refreshItemTextColor(QTreeWidgetItem *item)
{
    if (!item) return;

    // 数据为空 → 名称红色
    if (item->text(1).isEmpty()) {
        item->setForeground(0, QColor(Qt::red));
    }
    // 数据不为空 → 名称黑色
    else {
        item->setForeground(0, QColor(Qt::black));
    }

    // 递归子节点
    for (int i = 0; i < item->childCount(); ++i) {
        refreshItemTextColor(item->child(i));
    }
}



// 编辑数据后自动切换颜色
void josnview::onDropAreaItemChanged(QTreeWidgetItem *item, int column)
{
    if (!item || column != 1) return; // 只处理数据列编辑

    if (item->text(1).isEmpty()) {
        item->setForeground(0, QColor(Qt::red));    // 空 → 红
    } else {
        item->setForeground(0, QColor(Qt::black));  // 非空 → 黑
    }
}
