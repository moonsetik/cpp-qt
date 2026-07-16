#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QListWidgetItem>

// Заготовки данных
static std::map<std::string, std::string> words {
                                                {"Book", "Книга"},
                                                {"Cinnamon", "Корица"},
                                                {"Cup", "Чашка"},
                                                {"Kettle", "Чайник"},
                                                {"Saucer", "Блюдце"},
                                                {"Sugar", "Сахар"},
                                                {"Tea", "Чай"},
                                                {"Teaspoon", "Чайная ложка"},
                                                };

static std::map<std::string, std::string> authors_and_books {
                                                            {"Т. Пратчетт", "Плоский мир"},
                                                            {"Р. Брэдбери", "Лёд и пламя"},
                                                            {"Д. Адамс", "В основном безвредна"},
                                                            {"Ф. Дик", "Солнечная лотерея"},
                                                            {"А. и Б. Стругацкие", "Жук в муравейнике"},
                                                            {"Ф. Кафка", "Превращение"},
                                                            };

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);

    // Подключение сигналов к слотам
    connect(ui->list_widget, &QListWidget::itemSelectionChanged, this, &MainWindow::OnSelectionChanged);
    connect(ui->btn_set_by_key, &QPushButton::clicked, this, &MainWindow::OnSetByKey);
    connect(ui->btn_erase, &QPushButton::clicked, this, &MainWindow::OnErase);
    connect(ui->btn_clear, &QPushButton::clicked, this, &MainWindow::OnClear);
    connect(ui->btn_find, &QPushButton::clicked, this, &MainWindow::OnFind);
    connect(ui->btn_inc_iterator, &QPushButton::clicked, this, &MainWindow::OnIncIterator);
    connect(ui->btn_dec_iterator, &QPushButton::clicked, this, &MainWindow::OnDecIterator);
    connect(ui->btn_begin, &QPushButton::clicked, this, &MainWindow::OnBegin);
    connect(ui->btn_end, &QPushButton::clicked, this, &MainWindow::OnEnd);
    connect(ui->btn_books, &QPushButton::clicked, this, &MainWindow::OnBooks);
    connect(ui->btn_words, &QPushButton::clicked, this, &MainWindow::OnWords);

    ApplyModel();
    ApplyIterator();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::ApplyModel() {
    ui->list_widget->clear();

    // Добавляем реальные элементы map
    for (const auto& [key, value] : map_model_.items) {
        QString item_text = QString::fromStdString(key) + ": " + QString::fromStdString(value);
        ui->list_widget->addItem(item_text);
    }

    // Всегда добавляем фиктивный элемент "end" как последний элемент
    ui->list_widget->addItem("end");

    UpdateSize();
}

void MainWindow::ApplyIterator() {
    int index = -1;
    if (map_model_.iterator != map_model_.items.end()) {
        // Находим позицию итератора в map
        int current_pos = 0;
        for (auto it = map_model_.items.begin(); it != map_model_.items.end(); ++it, ++current_pos) {
            if (it == map_model_.iterator) {
                index = current_pos;
                break;
            }
        }
    } else {
        // Устанавливаем индекс на фиктивный элемент "end"
        index = map_model_.items.size();
    }

    // Блокируем сигналы чтобы избежать рекурсивного вызова
    ui->list_widget->blockSignals(true);
    ui->list_widget->setCurrentRow(index);
    ui->list_widget->blockSignals(false);

    // Обновление состояния кнопок
    bool has_items = !map_model_.items.empty();
    bool is_begin = (map_model_.iterator == map_model_.items.begin());
    bool is_end = (map_model_.iterator == map_model_.items.end());

    ui->btn_erase->setEnabled(!is_end && has_items);
    ui->btn_inc_iterator->setEnabled(!is_end && has_items);
    ui->btn_dec_iterator->setEnabled(!is_begin && has_items);

    // Обновляем поля ключа и значения
    if (!is_end) {
        ui->txt_elem_key->setText(QString::fromStdString(map_model_.iterator->first));
        ui->txt_elem_value->setText(QString::fromStdString(map_model_.iterator->second));
    } else {
        ui->txt_elem_key->clear();
        ui->txt_elem_value->clear();
    }
}

void MainWindow::UpdateSize() {
    ui->txt_size->setText(QString::number(map_model_.items.size()));
}

void MainWindow::OnSelectionChanged() {
    auto selected_items = ui->list_widget->selectedItems();
    if (selected_items.empty()) {
        return;
    }

    int current_row = ui->list_widget->currentRow();

    if (current_row < map_model_.items.size()) {
        // Находим итератор для выбранной позиции
        auto it = map_model_.items.begin();
        std::advance(it, current_row);
        map_model_.iterator = it;
    } else if (current_row == map_model_.items.size()) {
        // Выбран фиктивный элемент "end"
        map_model_.iterator = map_model_.items.end();
    }
    ApplyIterator();
}

void MainWindow::OnSetByKey() {
    QString key = ui->txt_elem_key->text();
    QString value = ui->txt_elem_value->text();

    if (!key.isEmpty()) {
        map_model_.items[key.toStdString()] = value.toStdString();
        // Итератор не меняем согласно условию - операции не меняют итератор
        ApplyModel();
        ApplyIterator();
    }
}

void MainWindow::OnErase() {
    if (map_model_.iterator != map_model_.items.end()) {
        map_model_.items.erase(map_model_.iterator);
        // После erase итератор инвалидируется, устанавливаем на begin
        map_model_.iterator = map_model_.items.begin();
        ApplyModel();
        ApplyIterator();
    }
}

void MainWindow::OnClear() {
    map_model_.items.clear();
    map_model_.iterator = map_model_.items.end();
    ApplyModel();
    ApplyIterator();
}

void MainWindow::OnFind() {
    QString key = ui->txt_elem_key->text();
    if (!key.isEmpty()) {
        map_model_.iterator = map_model_.items.find(key.toStdString());
        ApplyIterator();
    }
}

void MainWindow::OnIncIterator() {
    if (map_model_.iterator != map_model_.items.end()) {
        ++map_model_.iterator;
        ApplyIterator();
    }
}

void MainWindow::OnDecIterator() {
    if (map_model_.iterator != map_model_.items.begin()) {
        --map_model_.iterator;
        ApplyIterator();
    }
}

void MainWindow::OnBegin() {
    if (!map_model_.items.empty()) {
        map_model_.iterator = map_model_.items.begin();
        ApplyIterator();
    }
}

void MainWindow::OnEnd() {
    map_model_.iterator = map_model_.items.end();
    ApplyIterator();
}

void MainWindow::OnBooks() {
    map_model_.items = authors_and_books;
    map_model_.iterator = map_model_.items.begin();
    ApplyModel();
    ApplyIterator();
}

void MainWindow::OnWords() {
    map_model_.items = words;
    map_model_.iterator = map_model_.items.begin();
    ApplyModel();
    ApplyIterator();
}
