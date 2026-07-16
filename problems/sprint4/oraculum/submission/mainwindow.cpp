#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    Reset();
    ShowQuestion();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::Reset() {
    a_ = 1;
    b_ = 100;
    m_ = (a_+b_)/2;
}

void MainWindow::ShowQuestion() {
    // Показываем вопрос, используя ui->lbl_question->setText.
    // Если b_ - a_ <= 1, то мы угадали. Нужно показать не вопрос,
    // а ответ.
    if(b_-a_<=1){
        ui->lbl_question->setText(QString("Ваше число меньше %1!").arg(m_));
        ui->btn_yes->setEnabled(false);
        ui->btn_no->setEnabled(false);
    }
    else{
        ui->lbl_question->setText(QString("Ваше число меньше %1?").arg(m_));
    }
}

void MainWindow::on_btn_yes_clicked() {
    b_ = m_ - 1;
    m_ = (a_ + b_) / 2;
    ShowQuestion();
}

void MainWindow::on_btn_no_clicked() {
    a_ = m_;
    m_ = (a_ + b_) / 2;
    ShowQuestion();
}
