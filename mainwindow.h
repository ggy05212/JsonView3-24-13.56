#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include"josnview.h"
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    josnview* m_JsonView;
};

#endif // MAINWINDOW_H
