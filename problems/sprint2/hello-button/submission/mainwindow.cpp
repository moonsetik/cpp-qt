#include "mainwindow.h"

#include "ui_mainwindow.h"


using namespace std::literals;
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);
}

MainWindow::~MainWindow() {
    delete ui;
}


void MainWindow::on_pb_result_clicked() {
    QString name = ui->le_input->text();
    auto greeting = "Привет из Qt, " + name + "!";
    ui->lbl_result->setText(greeting);
}

