#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
     SwitchWidget(new Switch_5_Widget(this))
{
    ui->setupUi(this);
setCentralWidget(SwitchWidget);
}

MainWindow::~MainWindow()
{
    delete ui;
}
