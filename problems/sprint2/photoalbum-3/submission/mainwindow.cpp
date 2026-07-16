#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDir>
#include <algorithm>
#include <QDebug>

// Функция подгоняет изображение под нужный размер окна.
[[nodiscard]] QPixmap ResizeImgToFit(const QPixmap &src, int window_width, int window_height) {
    int img_w = src.width();
    int img_h = src.height();

    double w_ratio = double(img_w) / window_width;
    double h_ratio = double(img_h) / window_height;

    if ( w_ratio < h_ratio ) {
        return src.scaledToWidth(window_width);
    } else {
        return src.scaledToHeight(window_height);
    }
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , cur_file_index_(0) // Инициализация поля
{
    ui->setupUi(this);

    // Инициализируем метку для изображения
    lbl_new_.setParent(this);
    lbl_new_.setAlignment(Qt::AlignCenter);
    lbl_new_.show();

    SetFolder(":/cats/images/");
    FitImage();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::FitImage()
{
    if (active_pixmap.isNull()) {
        return; // Не пытаемся обработать пустое изображение
    }

    QPixmap pix = ResizeImgToFit(active_pixmap, this->width(), this->height());
    lbl_new_.setPixmap(pix);

    int img_w = pix.width();
    int img_h = pix.height();
    int win_w = this->width();
    int win_h = this->height();

    lbl_new_.resize(img_w, img_h);

    int lbl_x = (win_w - img_w) / 2; // Координата x.
    int lbl_y = (win_h - img_h) / 2; // Координата y.

    lbl_new_.move(lbl_x, lbl_y);
}

void MainWindow::UpdateEnabled() {
    QDir dir(current_folder_);
    // Получаем только файлы, исключая директории . и ..
    QStringList list_files = dir.entryList(QDir::Files);
    int max_images = list_files.size();

    // Устанавливаем активность кнопки «влево».
    ui->btn_left->setEnabled(cur_file_index_ > 0);

    // Устанавливаем активность кнопки «вправо».
    ui->btn_right->setEnabled(cur_file_index_ < max_images - 1);
}

QString MainWindow::GetCurrentFile() {
    QDir dir(current_folder_);

    // Получаем только файлы, исключая директории . и ..
    QStringList list_files = dir.entryList(QDir::Files);

    int total = list_files.size();
    if (total == 0) {
        return QString(); // Возвращаем пустую строку, если файлов нет
    }

    int file_index = std::min(cur_file_index_, total - 1);
    file_index = std::max(0, file_index);

    // Используем file_index, а не cur_file_index_.
    return dir.filePath(list_files[file_index]);
}

void MainWindow::SetFolder(const QString& d){
    current_folder_ = d;
    cur_file_index_ = 0;

    // Загружаем изображение и устанавливаем его в метку
    QString file_path = GetCurrentFile();
    QPixmap pixmap(file_path);
    if (!pixmap.isNull()) {
        active_pixmap = pixmap;
        lbl_new_.setPixmap(active_pixmap); // Используем напрямую setPixmap метки
        FitImage();
    } else {
        qDebug() << "Failed to load image:" << file_path;
        active_pixmap = QPixmap();
        lbl_new_.clear();
    }

    UpdateEnabled();
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    FitImage();
}

void MainWindow::on_btn_left_clicked()
{
    if (cur_file_index_ > 0) {
        cur_file_index_--;
        // Загружаем и устанавливаем новое изображение
        QString file_path = GetCurrentFile();
        QPixmap pixmap(file_path);
        if (!pixmap.isNull()) {
            active_pixmap = pixmap;
            lbl_new_.setPixmap(active_pixmap); // Используем напрямую setPixmap метки
            FitImage();
        }
        UpdateEnabled();
    }
}

void MainWindow::on_btn_right_clicked()
{
    QDir dir(current_folder_);
    // Получаем только файлы, исключая директории . и ..
    QStringList list_files = dir.entryList(QDir::Files);

    if (cur_file_index_ < list_files.size() - 1) {
        cur_file_index_++;
        // Загружаем и устанавливаем новое изображение
        QString file_path = GetCurrentFile();
        QPixmap pixmap(file_path);
        if (!pixmap.isNull()) {
            active_pixmap = pixmap;
            lbl_new_.setPixmap(active_pixmap); // Используем напрямую setPixmap метки
            FitImage();
        }
        UpdateEnabled();
    }
}
