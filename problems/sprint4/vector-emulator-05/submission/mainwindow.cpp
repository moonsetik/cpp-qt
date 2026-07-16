#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , random_gen_(std::random_device{}()){
    ui->setupUi(this);
    ui->txt_capacity->setText(QString::number(vector_model_.items.capacity()));
    ui->lbl_count->setText("0");
    ApplyModel();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::ApplyModel() {
    auto iter = vector_model_.iterator;

    ui->list_widget->clear();
    for(int i = 0; i < vector_model_.items.size(); i++){
        QString text = QString("%1: %2").arg(i).arg(QString::fromStdString(vector_model_.items[i]));
        ui->list_widget->addItem(text);
    }
    ui->list_widget->addItem("end");

    vector_model_.iterator = iter;
    ApplyIterator();

    ui->pb_pop_back->setDisabled(vector_model_.items.empty());
    ui->txt_size->setText(QString::number(vector_model_.items.size()));
    ui->txt_capacity->setText(QString::number(vector_model_.items.capacity()));
}

void MainWindow::ApplyIterator(){
    int index = -1;
    if(vector_model_.iterator != vector_model_.items.end()){
        index = std::distance(vector_model_.items.begin(), vector_model_.iterator);
    } else {
        index = vector_model_.items.size();
    }
    ui->list_widget->setCurrentRow(index);

    bool is_begin = vector_model_.iterator == vector_model_.items.begin();
    bool is_end = vector_model_.iterator == vector_model_.items.end();

    ui->pb_edit->setDisabled(is_end);
    ui->pb_erase->setDisabled(is_end);
    ui->pb_increment->setDisabled(is_end);;
    ui->pb_decrement->setDisabled(is_begin || vector_model_.items.empty());

    if(!is_end){
        ui->txt_elem_content->setText(QString::fromStdString(*vector_model_.iterator));
    }
    else{
        ui->txt_elem_content->clear();
    }
}

void MainWindow::on_pb_push_back_clicked()
{
    QString text = ui->txt_elem_content->text();
    if(!text.isEmpty()){
        vector_model_.items.push_back(text.toStdString());
        vector_model_.iterator = vector_model_.items.begin();
        ui->txt_elem_content->clear();
        ApplyModel();
    }
}


void MainWindow::on_pb_pop_back_clicked()
{
    if(!vector_model_.items.empty()){
        vector_model_.items.pop_back();
        vector_model_.iterator = vector_model_.items.begin();
        ApplyModel();
    }
}

void MainWindow::on_pb_clear_clicked()
{
    vector_model_.items.clear();
    vector_model_.iterator = vector_model_.items.begin();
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
    vector_model_.iterator = vector_model_.items.begin();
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

    vector_model_.iterator = vector_model_.items.begin();
    ApplyModel();
}


void MainWindow::on_pb_edit_clicked()
{
    if(vector_model_.iterator!=vector_model_.items.end()){
        *vector_model_.iterator = ui->txt_elem_content->text().toStdString();
        ApplyModel();
    }
}


void MainWindow::on_pb_erase_clicked()
{
    vector_model_.items.erase(vector_model_.iterator);
    vector_model_.iterator = vector_model_.items.begin();
    ApplyModel();
}


void MainWindow::on_pb_insert_clicked()
{
    QString text = ui->txt_elem_content->text();
    if(!text.isEmpty()){
        if(vector_model_.iterator != vector_model_.items.end()){
            vector_model_.items.insert(vector_model_.iterator, text.toStdString());
        }
        else{
            vector_model_.items.push_back(text.toStdString());
        }
        vector_model_.iterator = vector_model_.items.begin();
        ApplyModel();
    }
}


void MainWindow::on_pb_decrement_clicked()
{
    vector_model_.iterator--;
    ApplyIterator();
}

void MainWindow::on_pb_increment_clicked()
{
    vector_model_.iterator++;
    ApplyIterator();
}

void MainWindow::on_pb_begin_clicked()
{
    vector_model_.iterator = vector_model_.items.begin();
    ApplyIterator();
}

void MainWindow::on_pb_end_clicked()
{
    vector_model_.iterator = vector_model_.items.end();
    ApplyIterator();
}

void MainWindow::on_list_widget_currentRowChanged(int currentRow)
{
    if (currentRow < 0) return;
    if (currentRow < vector_model_.items.size()){
        vector_model_.iterator = vector_model_.items.begin() + currentRow;
    }
    else{
        vector_model_.iterator = vector_model_.items.end();
    }
    ApplyIterator();
}


void MainWindow::on_pb_reserve_clicked()
{
    bool ok;
    int new_capacity = ui->txt_capacity->text().toInt(&ok);
    if(ok && new_capacity>=0 && new_capacity<=1000){
        vector_model_.items.reserve(new_capacity);
        vector_model_.iterator = vector_model_.items.begin();
        ApplyModel();
    } else {
        QMessageBox::warning(this, "Ошибка",
                             "Некорректная вместимость! Допустимый диапазон: 0-1000");
    }
}


void MainWindow::on_pb_resize_clicked(){
    bool ok;
    int new_size = ui->txt_size->text().toInt(&ok);
    if(ok && new_size>=0 && new_size<=1000){
        vector_model_.items.resize(new_size);
        vector_model_.iterator = vector_model_.items.begin();
        ApplyModel();
    } else {
        QMessageBox::warning(this, "Ошибка",
                             "Некорректный размер! Допустимый диапазон: 0-1000");
    }
}

void MainWindow::on_pb_find_clicked()
{
    QString search_text = ui->txt_elem_content->text();
    if (!search_text.isEmpty()) {
        auto it = std::find(vector_model_.items.begin(),
                            vector_model_.items.end(),
                            search_text.toStdString());
        vector_model_.iterator = it;
        ApplyIterator();
    }
}

void MainWindow::on_pb_count_clicked()
{
    QString search_text = ui->le_count->text();
    int count = std::count(vector_model_.items.begin(),
                           vector_model_.items.end(),
                           search_text.toStdString());
    ui->lbl_count->setText(QString::number(count));
}

void MainWindow::on_pb_max_element_clicked()
{
    if (!vector_model_.items.empty()) {
        auto it = std::max_element(vector_model_.items.begin(),
                                   vector_model_.items.end());
        vector_model_.iterator = it;
        ApplyIterator();
    }
}

void MainWindow::on_pb_min_element_clicked()
{
    if (!vector_model_.items.empty()) {
        auto it = std::min_element(vector_model_.items.begin(),
                                   vector_model_.items.end());
        vector_model_.iterator = it;
        ApplyIterator();
    }
}

void MainWindow::on_pb_sort_clicked()
{
    std::sort(vector_model_.items.begin(), vector_model_.items.end());
    ApplyModel();
    ApplyIterator();
}


void MainWindow::on_pb_sOrT_clicked()
{
    std::sort(vector_model_.items.begin(), vector_model_.items.end(),
              [](std::string& str1, std::string& str2){
        auto s1 = QString::fromStdString(str1);
        auto s2 = QString::fromStdString(str2);
        return QString::compare(s1, s2, Qt::CaseInsensitive) < 0;
    });
    ApplyModel();
    ApplyIterator();
}


void MainWindow::on_pb_unique_clicked()
{
    if(std::is_sorted(vector_model_.items.begin(), vector_model_.items.end())){
        auto last = std::unique(vector_model_.items.begin(), vector_model_.items.end());
        vector_model_.items.erase(last,  vector_model_.items.end());
        vector_model_.iterator =  vector_model_.items.begin();
        ApplyModel();
    }
}


void MainWindow::on_pb_reverse_clicked()
{
    std::reverse(vector_model_.items.begin(), vector_model_.items.end());
    ApplyModel();
    ApplyIterator();
}


void MainWindow::on_pb_shuffle_clicked()
{
    std::shuffle(vector_model_.items.begin(), vector_model_.items.end(), random_gen_);
    ApplyModel();
    ApplyIterator();
}

void MainWindow::SetRandomGen(const std::mt19937& random_gen)
{
    random_gen_ = random_gen;
}
