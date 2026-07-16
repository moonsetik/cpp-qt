#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_rb_asc_clicked()
{
    updateSortedText();
}

void MainWindow::on_rb_desc_clicked()
{
    updateSortedText();
}

void MainWindow::on_cb_case_clicked()
{
    updateSortedText();
}

void MainWindow::on_le_unsorted_textChanged(const QString&)
{
    updateSortedText();
}

void MainWindow::updateSortedText(){
    QString text = ui->le_unsorted->text();
    QStringList str_list = text.split(' ', Qt::SkipEmptyParts);
    bool ascending = ui->rb_asc->isChecked();
    Qt::CaseSensitivity sens = ui->cb_case->isChecked() ? Qt::CaseSensitive : Qt::CaseInsensitive;

    auto comp = [&](QString &a, QString &b){
        int comparision = QString::compare(a,b,sens);
        return ascending ? comparision < 0 : comparision > 0;
    };

    std::sort(str_list.begin(), str_list.end(), comp);

    QString sort_text = "";
    sort_text += str_list[0];
    for(int i = 1; i<str_list.size(); i++){
        sort_text+=" " + str_list[i];
    }
    ui->le_sorted->setText(sort_text);

}
