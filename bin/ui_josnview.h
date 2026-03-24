/********************************************************************************
** Form generated from reading UI file 'josnview.ui'
**
** Created by: Qt User Interface Compiler version 5.12.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_JOSNVIEW_H
#define UI_JOSNVIEW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "droptreewidget.h"

QT_BEGIN_NAMESPACE

class Ui_josnview
{
public:
    QGridLayout *gridLayout_4;
    QSplitter *splitter_2;
    QSplitter *splitter;
    QWidget *widget_6;
    QGridLayout *gridLayout_2;
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QTreeWidget *treeWidget;
    QWidget *widget_5;
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayout_6;
    QLabel *label_2;
    DropTreeWidget *dropArea;
    QWidget *widget_7;
    QGridLayout *gridLayout_3;
    QVBoxLayout *verticalLayout_2;
    QWidget *widget_2;
    QVBoxLayout *verticalLayout_3;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QLabel *label_3;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton;
    QPlainTextEdit *jsonPreviewEdit;
    QWidget *widget_4;
    QVBoxLayout *verticalLayout_4;
    QWidget *widget_3;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_4;
    QSpacerItem *horizontalSpacer_2;
    QTreeWidget *treeCopy;

    void setupUi(QWidget *josnview)
    {
        if (josnview->objectName().isEmpty())
            josnview->setObjectName(QString::fromUtf8("josnview"));
        josnview->resize(996, 735);
        gridLayout_4 = new QGridLayout(josnview);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        gridLayout_4->setVerticalSpacing(1);
        splitter_2 = new QSplitter(josnview);
        splitter_2->setObjectName(QString::fromUtf8("splitter_2"));
        splitter_2->setOrientation(Qt::Horizontal);
        splitter = new QSplitter(splitter_2);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setOrientation(Qt::Horizontal);
        widget_6 = new QWidget(splitter);
        widget_6->setObjectName(QString::fromUtf8("widget_6"));
        gridLayout_2 = new QGridLayout(widget_6);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        label = new QLabel(widget_6);
        label->setObjectName(QString::fromUtf8("label"));

        verticalLayout->addWidget(label);

        treeWidget = new QTreeWidget(widget_6);
        QTreeWidgetItem *__qtreewidgetitem = new QTreeWidgetItem();
        __qtreewidgetitem->setText(0, QString::fromUtf8("1"));
        treeWidget->setHeaderItem(__qtreewidgetitem);
        treeWidget->setObjectName(QString::fromUtf8("treeWidget"));

        verticalLayout->addWidget(treeWidget);


        gridLayout_2->addLayout(verticalLayout, 0, 0, 1, 1);

        splitter->addWidget(widget_6);
        widget_5 = new QWidget(splitter);
        widget_5->setObjectName(QString::fromUtf8("widget_5"));
        gridLayout = new QGridLayout(widget_5);
        gridLayout->setSpacing(0);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        verticalLayout_6 = new QVBoxLayout();
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        label_2 = new QLabel(widget_5);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        verticalLayout_6->addWidget(label_2);

        dropArea = new DropTreeWidget(widget_5);
        QTreeWidgetItem *__qtreewidgetitem1 = new QTreeWidgetItem();
        __qtreewidgetitem1->setText(0, QString::fromUtf8("1"));
        dropArea->setHeaderItem(__qtreewidgetitem1);
        dropArea->setObjectName(QString::fromUtf8("dropArea"));

        verticalLayout_6->addWidget(dropArea);


        gridLayout->addLayout(verticalLayout_6, 0, 0, 1, 1);

        splitter->addWidget(widget_5);
        splitter_2->addWidget(splitter);
        widget_7 = new QWidget(splitter_2);
        widget_7->setObjectName(QString::fromUtf8("widget_7"));
        gridLayout_3 = new QGridLayout(widget_7);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        gridLayout_3->setContentsMargins(0, 0, 0, 0);
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        widget_2 = new QWidget(widget_7);
        widget_2->setObjectName(QString::fromUtf8("widget_2"));
        verticalLayout_3 = new QVBoxLayout(widget_2);
        verticalLayout_3->setSpacing(2);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(0, 0, 0, 0);
        widget = new QWidget(widget_2);
        widget->setObjectName(QString::fromUtf8("widget"));
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label_3 = new QLabel(widget);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout->addWidget(label_3);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        pushButton = new QPushButton(widget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));

        horizontalLayout->addWidget(pushButton);


        verticalLayout_3->addWidget(widget);

        jsonPreviewEdit = new QPlainTextEdit(widget_2);
        jsonPreviewEdit->setObjectName(QString::fromUtf8("jsonPreviewEdit"));
        jsonPreviewEdit->setReadOnly(true);

        verticalLayout_3->addWidget(jsonPreviewEdit);


        verticalLayout_2->addWidget(widget_2);

        widget_4 = new QWidget(widget_7);
        widget_4->setObjectName(QString::fromUtf8("widget_4"));
        verticalLayout_4 = new QVBoxLayout(widget_4);
        verticalLayout_4->setSpacing(1);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        verticalLayout_4->setContentsMargins(0, 0, 0, 0);
        widget_3 = new QWidget(widget_4);
        widget_3->setObjectName(QString::fromUtf8("widget_3"));
        horizontalLayout_2 = new QHBoxLayout(widget_3);
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        label_4 = new QLabel(widget_3);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_2->addWidget(label_4);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);


        verticalLayout_4->addWidget(widget_3);

        treeCopy = new QTreeWidget(widget_4);
        QTreeWidgetItem *__qtreewidgetitem2 = new QTreeWidgetItem();
        __qtreewidgetitem2->setText(0, QString::fromUtf8("1"));
        treeCopy->setHeaderItem(__qtreewidgetitem2);
        treeCopy->setObjectName(QString::fromUtf8("treeCopy"));

        verticalLayout_4->addWidget(treeCopy);


        verticalLayout_2->addWidget(widget_4);


        gridLayout_3->addLayout(verticalLayout_2, 0, 0, 1, 1);

        splitter_2->addWidget(widget_7);

        gridLayout_4->addWidget(splitter_2, 0, 0, 1, 1);

        gridLayout_4->setColumnStretch(0, 1);

        retranslateUi(josnview);

        QMetaObject::connectSlotsByName(josnview);
    } // setupUi

    void retranslateUi(QWidget *josnview)
    {
        josnview->setWindowTitle(QApplication::translate("josnview", "Form", nullptr));
        label->setText(QApplication::translate("josnview", "\345\217\257\346\213\226\345\212\250\350\212\202\347\202\271", nullptr));
        label_2->setText(QApplication::translate("josnview", "\346\213\226\346\224\276\345\214\272\345\237\237", nullptr));
        label_3->setText(QApplication::translate("josnview", "\344\277\241\346\201\257\351\242\204\350\247\210", nullptr));
        pushButton->setText(QApplication::translate("josnview", "\345\257\274\345\207\272\346\226\207\344\273\266", nullptr));
        label_4->setText(QApplication::translate("josnview", "\347\274\226\350\276\221\346\225\260\346\215\256", nullptr));
    } // retranslateUi

};

namespace Ui {
    class josnview: public Ui_josnview {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_JOSNVIEW_H
