#include "mainwindow.h"

#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_pb_result_clicked()
{
    QString str = ui->le_result->text();
    QString result = "";

    for(auto c : str){
        result = c + result;
    }

    ui->le_result->setText(result);
}

