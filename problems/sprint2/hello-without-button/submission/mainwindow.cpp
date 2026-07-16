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
void MainWindow::on_le_result_textChanged(const QString &arg1)
{
    if(ui->le_result->text()==""){
        ui->lbl_result->setText("Введите имя");
    }
    else{
        ui->lbl_result->setText("Привет из Qt, " + arg1 + "!");
    }
}

