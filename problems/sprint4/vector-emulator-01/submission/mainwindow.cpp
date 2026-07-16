#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);

    ApplyModel();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::ApplyModel() {
    ui->list_widget->clear();
    for(int i = 0; i < vector_model_.items.size(); i++){
        QString text = QString("%1: %2").arg(i).arg(QString::fromStdString(vector_model_.items[i]));
        ui->list_widget->addItem(text);
    }
    ui->pb_pop_back->setDisabled(vector_model_.items.empty());
    ui->txt_size->setText(QString::number(vector_model_.items.size()));
}

void MainWindow::on_pb_push_back_clicked()
{
    QString text = ui->txt_elem_content->text();
    if(!text.isEmpty()){
        vector_model_.items.push_back(text.toStdString());
        ui->txt_elem_content->clear();
        ApplyModel();
    }
}


void MainWindow::on_pb_pop_back_clicked()
{
    if(!vector_model_.items.empty()){
        vector_model_.items.pop_back();
        ApplyModel();
    }
}

void MainWindow::on_pb_clear_clicked()
{
    vector_model_.items.clear();
    ApplyModel();
}


void MainWindow::on_pb_days_of_week_clicked()
{
    vector_model_.items = {"Понедельник",
                           "Вторник",
                           "Среда",
                           "Четверг",
                           "Пятница",
                           "Суббота",
                           "Воскресенье"};
    ApplyModel();
}


void MainWindow::on_pb_months_clicked()
{
    vector_model_.items = {"Январь",
                           "Февраль",
                           "Март",
                           "Апрель",
                           "Май",
                           "Июнь",
                           "Июль",
                           "Август",
                           "Сентябрь",
                           "Октябрь",
                           "Ноябрь",
                           "Декабрь"};
    ApplyModel();
}

