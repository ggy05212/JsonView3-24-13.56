#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_JsonView = new josnview(this);
    ui->verticalLayout->addWidget(m_JsonView);
}

MainWindow::~MainWindow()
{
    delete ui;
}
