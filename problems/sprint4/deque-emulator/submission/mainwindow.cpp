#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "algo.h"

#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , random_gen_(std::random_device{}()) {
    ui->setupUi(this);
    ui->lbl_count->setText("0");
    ApplyModel();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::ApplyModel() {
    auto iter = deque_model_.iterator;

    ui->list_widget->clear();
    for(int i = 0; i < deque_model_.items.size(); i++){
        QString text = QString("%1: %2").arg(i).arg(QString::fromStdString(deque_model_.items[i]));
        ui->list_widget->addItem(text);
    }
    ui->list_widget->addItem("end");

    deque_model_.iterator = iter;
    ApplyIterator();

    ui->pb_pop_back->setDisabled(deque_model_.items.empty());
    ui->pb_pop_front->setDisabled(deque_model_.items.empty());
    ui->pb_erase->setDisabled(deque_model_.items.empty());
    ui->txt_size->setText(QString::number(deque_model_.items.size()));
}

void MainWindow::ApplyIterator(){
    int index = -1;
    if(deque_model_.iterator != deque_model_.items.end()){
        index = std::distance(deque_model_.items.begin(), deque_model_.iterator);
    } else {
        index = deque_model_.items.size();
    }
    ui->list_widget->setCurrentRow(index);

    bool is_begin = deque_model_.iterator == deque_model_.items.begin();
    bool is_end = deque_model_.iterator == deque_model_.items.end();

    ui->pb_edit->setDisabled(is_end);
    ui->pb_erase->setDisabled(is_end);
    ui->pb_increment->setDisabled(is_end);
    ui->pb_decrement->setDisabled(is_begin || deque_model_.items.empty());

    if(!is_end){
        ui->txt_elem_content->setText(QString::fromStdString(*deque_model_.iterator));
    }
    else{
        ui->txt_elem_content->clear();
    }
}

void MainWindow::on_pb_push_back_clicked() {
    QString text = ui->txt_elem_content->text();
    if(!text.isEmpty()){
        deque_model_.items.push_back(text.toStdString());
        deque_model_.iterator = deque_model_.items.begin();
        ui->txt_elem_content->clear();
        ApplyModel();
    }
}

void MainWindow::on_pb_pop_back_clicked() {
    if(!deque_model_.items.empty()){
        deque_model_.items.pop_back();
        deque_model_.iterator = deque_model_.items.begin();
        ApplyModel();
    }
}

void MainWindow::on_pb_clear_clicked() {
    deque_model_.items.clear();
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_pb_edit_clicked() {
    if(deque_model_.iterator != deque_model_.items.end()){
        *deque_model_.iterator = ui->txt_elem_content->text().toStdString();
        ApplyModel();
    }
}

void MainWindow::on_pb_erase_clicked() {
    deque_model_.items.erase(deque_model_.iterator);
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_pb_insert_clicked() {
    QString text = ui->txt_elem_content->text();
    if(!text.isEmpty()){
        if(deque_model_.iterator != deque_model_.items.end()){
            deque_model_.items.insert(deque_model_.iterator, text.toStdString());
        }
        else{
            deque_model_.items.push_back(text.toStdString());
        }
        deque_model_.iterator = deque_model_.items.begin();
        ApplyModel();
    }
}

void MainWindow::on_pb_decrement_clicked() {
    deque_model_.iterator--;
    ApplyIterator();
}

void MainWindow::on_pb_increment_clicked() {
    deque_model_.iterator++;
    ApplyIterator();
}

void MainWindow::on_pb_begin_clicked() {
    deque_model_.iterator = deque_model_.items.begin();
    ApplyIterator();
}

void MainWindow::on_pb_end_clicked() {
    deque_model_.iterator = deque_model_.items.end();
    ApplyIterator();
}

void MainWindow::on_list_widget_currentRowChanged(int currentRow) {
    if (currentRow < 0) return;
    if (currentRow < deque_model_.items.size()){
        deque_model_.iterator = deque_model_.items.begin() + currentRow;
    }
    else{
        deque_model_.iterator = deque_model_.items.end();
    }
    ApplyIterator();
}

void MainWindow::on_pb_resize_clicked(){
    const size_t max_size = 1000;
    bool ok;
    int new_size = ui->txt_size->text().toInt(&ok);
    if(ok && new_size>=0 && new_size<=max_size){
        deque_model_.items.resize(new_size);
        deque_model_.iterator = deque_model_.items.begin();
        ApplyModel();
    } else {
        QMessageBox::warning(this, "Ошибка",
                             "Некорректный размер! Допустимый диапазон: 0-1000");
    }
}

void MainWindow::on_pb_find_clicked() {
    QString search_text = ui->txt_elem_content->text();
    if (!search_text.isEmpty()) {
        auto it = std::find(deque_model_.items.begin(),
                            deque_model_.items.end(),
                            search_text.toStdString());
        deque_model_.iterator = it;
        ApplyIterator();
    }
}

void MainWindow::on_pb_count_clicked() {
    QString search_text = ui->le_count->text();
    int count = std::count(deque_model_.items.begin(),
                           deque_model_.items.end(),
                           search_text.toStdString());
    ui->lbl_count->setText(QString::number(count));
}

void MainWindow::on_pb_max_element_clicked() {
    if (!deque_model_.items.empty()) {
        auto it = std::max_element(deque_model_.items.begin(),
                                   deque_model_.items.end());
        deque_model_.iterator = it;
        ApplyIterator();
    }
}

void MainWindow::on_pb_min_element_clicked() {
    if (!deque_model_.items.empty()) {
        auto it = std::min_element(deque_model_.items.begin(),
                                   deque_model_.items.end());
        deque_model_.iterator = it;
        ApplyIterator();
    }
}

void MainWindow::on_pb_unique_clicked() {
    if(std::is_sorted(deque_model_.items.begin(), deque_model_.items.end())){
        auto last = std::unique(deque_model_.items.begin(), deque_model_.items.end());
        deque_model_.items.erase(last, deque_model_.items.end());
        deque_model_.iterator = deque_model_.items.begin();
        ApplyModel();
    }
}

void MainWindow::on_pb_reverse_clicked() {
    if (deque_model_.items.empty()) return;

    int current_index = -1;
    if (deque_model_.iterator != deque_model_.items.end()) {
        current_index = std::distance(deque_model_.items.begin(), deque_model_.iterator);
    }

    std::reverse(deque_model_.items.begin(), deque_model_.items.end());

    if (current_index != -1) {
        deque_model_.iterator = deque_model_.items.begin() + current_index;
    } else {
        deque_model_.iterator = deque_model_.items.end();
    }

    ApplyModel();
}

void MainWindow::on_pb_shuffle_clicked() {
    if (deque_model_.items.empty()) return;

    int current_index = -1;
    if (deque_model_.iterator != deque_model_.items.end()) {
        current_index = std::distance(deque_model_.items.begin(), deque_model_.iterator);
    }

    std::shuffle(deque_model_.items.begin(), deque_model_.items.end(), random_gen_);

    if (current_index != -1) {
        deque_model_.iterator = deque_model_.items.begin() + current_index;
    } else {
        deque_model_.iterator = deque_model_.items.end();
    }

    ApplyModel();
}

void MainWindow::SetRandomGen(const std::mt19937& random_gen) {
    random_gen_ = random_gen;
}

void MainWindow::on_pb_push_front_clicked() {
    QString text = ui->txt_elem_content->text();
    if(!text.isEmpty()){
        deque_model_.items.push_front(text.toStdString());
        deque_model_.iterator = deque_model_.items.begin();
        ui->txt_elem_content->clear();
        ApplyModel();
    }
}

void MainWindow::on_pb_pop_front_clicked() {
    if(!deque_model_.items.empty()){
        deque_model_.items.pop_front();
        deque_model_.iterator = deque_model_.items.begin();
        ApplyModel();
    }
}

void MainWindow::on_pb_upper_bound_clicked() {
    if (!std::is_sorted(deque_model_.items.begin(), deque_model_.items.end())) {
        return;
    }

    QString search_text = ui->txt_elem_content->text();
    if (!search_text.isEmpty()) {
        auto it = std::upper_bound(deque_model_.items.begin(),
                                   deque_model_.items.end(),
                                   search_text.toStdString());
        deque_model_.iterator = it;
        ApplyIterator();
    }
}

void MainWindow::on_pb_lower_bound_clicked() {
    if (!std::is_sorted(deque_model_.items.begin(), deque_model_.items.end())) {
        return;
    }

    QString search_text = ui->txt_elem_content->text();
    if (!search_text.isEmpty()) {
        auto it = std::lower_bound(deque_model_.items.begin(),
                                   deque_model_.items.end(),
                                   search_text.toStdString());
        deque_model_.iterator = it;
        ApplyIterator();
    }
}

void MainWindow::on_pb_tea_clicked() {
    static std::deque<std::string> tea {
        "Чай Лунцзин",
        "Эрл Грей",
        "Сенча",
        "Пуэр",
        "Дарджилинг",
        "Ассам",
        "Матча",
        "Ганпаудер",
        "Оолонг",
        "Лапсанг Сушонг"
    };
    deque_model_.items = tea;
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_pb_cakes_clicked() {
    static std::deque<std::string> cakes {
        "Красный бархат",
        "Наполеон",
        "Медовик",
        "Тирамису",
        "Прага",
        "Чизкейк",
        "Захер",
        "Эстерхази",
        "Морковный торт",
        "Чёрный лес",
    };
    deque_model_.items = cakes;
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_pb_merge_sort_clicked() {
    deque_model_.items = MergeSort(deque_model_.items, std::less<std::string>());
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
    ApplyIterator();
}

void MainWindow::on_pb_merge_sort_insensitive_clicked() {
    auto comparator = [](const std::string& str1, const std::string& str2){
        auto s1 = QString::fromStdString(str1);
        auto s2 = QString::fromStdString(str2);
        return QString::compare(s1, s2, Qt::CaseInsensitive) < 0;
    };
    deque_model_.items = MergeSort(deque_model_.items, comparator);
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
    ApplyIterator();
}
