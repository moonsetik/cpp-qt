#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDir>
#include <QDebug>
#include <QFileDialog>
#include <QActionGroup>
#include <QResizeEvent>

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
    , cur_file_index_(0)
{
    ui->setupUi(this);

    // Скрываем главное меню (menu bar)
    menuBar()->setVisible(false);

    // Инициализируем метку для изображения
    lbl_new_.setParent(this);
    lbl_new_.setAlignment(Qt::AlignCenter);
    lbl_new_.show();

    // Инициализация таймера для слайд-шоу
    timer = new QTimer(this);
    timer->setObjectName("timer"); // Устанавливаем имя для тестов
    connect(timer, &QTimer::timeout, this, &MainWindow::updateSlideShow);
    slideShowInterval = 0; // По умолчанию отключено

    // Настраиваем действия для периодов переключения
    setupPeriodActions();

    // Устанавливаем контекстное меню для главного окна
    this->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(this, &QWidget::customContextMenuRequested, this, &MainWindow::showContextMenu);

    // Подключаем сигналы действий меню
    connect(ui->action_up_windows, &QAction::toggled, this, &MainWindow::on_action_up_windows_triggered);
    connect(ui->action_use_resources, &QAction::triggered, this, &MainWindow::on_action_use_resources_triggered);
    connect(ui->action_choose_dir, &QAction::triggered, this, &MainWindow::on_action_choose_dir_triggered);
    connect(ui->action_exit, &QAction::triggered, this, &MainWindow::on_action_exit_triggered);

    SetFolder(":/cats/images/");
    FitImage();
}

void MainWindow::setupPeriodActions()
{
    // Создаем группу для исключительного выбора периода
    periodGroup = new QActionGroup(this);
    periodGroup->setExclusive(true);

    // Создаем действия для периодов переключения с именами
    period_0sec = new QAction("0 сек", this);
    period_1sec = new QAction("1 сек", this);
    period_5sec = new QAction("5 сек", this);
    period_10sec = new QAction("10 сек", this);

    // Устанавливаем имена объектов для тестов
    period_0sec->setObjectName("period_0sec");
    period_1sec->setObjectName("period_1sec");
    period_5sec->setObjectName("period_5sec");
    period_10sec->setObjectName("period_10sec");

    // Делаем действия проверяемыми
    period_0sec->setCheckable(true);
    period_1sec->setCheckable(true);
    period_5sec->setCheckable(true);
    period_10sec->setCheckable(true);

    // Добавляем действия в группу
    periodGroup->addAction(period_0sec);
    periodGroup->addAction(period_1sec);
    periodGroup->addAction(period_5sec);
    periodGroup->addAction(period_10sec);

    // Устанавливаем начальное состояние
    period_0sec->setChecked(true);

    // Подключаем сигналы с использованием новых имен слотов
    connect(period_0sec, &QAction::triggered, this, &MainWindow::period_0sec_triggered);
    connect(period_1sec, &QAction::triggered, this, &MainWindow::period_1sec_triggered);
    connect(period_5sec, &QAction::triggered, this, &MainWindow::period_5sec_triggered);
    connect(period_10sec, &QAction::triggered, this, &MainWindow::period_10sec_triggered);

    // Добавляем действия периода в меню
    ui->menu->addSeparator();
    ui->menu->addAction(period_0sec);
    ui->menu->addAction(period_1sec);
    ui->menu->addAction(period_5sec);
    ui->menu->addAction(period_10sec);
}

MainWindow::~MainWindow()
{
    timer->stop();
    delete timer;
    delete ui;
}

void MainWindow::FitImage()
{
    if (active_pixmap.isNull()) {
        return;
    }

    QPixmap pix = ResizeImgToFit(active_pixmap, this->width(), this->height());
    lbl_new_.setPixmap(pix);

    int img_w = pix.width();
    int img_h = pix.height();
    int win_w = this->width();
    int win_h = this->height();

    lbl_new_.resize(img_w, img_h);

    int lbl_x = (win_w - img_w) / 2;
    int lbl_y = (win_h - img_h) / 2;

    lbl_new_.move(lbl_x, lbl_y);
}

void MainWindow::UpdateEnabled() {
    ui->btn_left->setEnabled(current_image_index_ > 0);
    ui->btn_right->setEnabled(current_image_index_ >= 0 && current_image_index_ < valid_indices_.size() - 1);
}

QString MainWindow::GetCurrentFile() {
    QDir dir(current_folder_);
    QStringList list_files = dir.entryList(QDir::Files);

    if (list_files.isEmpty()) {
        return QString();
    }

    int files_count = list_files.size();
    int file_index = cur_file_index_;

    // Обеспечиваем, чтобы индекс был в допустимых пределах
    if (file_index < 0) {
        file_index = 0;
    } else if (file_index >= files_count) {
        file_index = files_count - 1;
    }

    return dir.filePath(list_files[file_index]);
}

void MainWindow::SetFolder(const QString& d){
    // Останавливаем таймер при смене папки
    timer->stop();

    current_folder_ = d;
    QDir dir(d);
    if (!dir.exists()) {
        list_files_.clear();
        valid_indices_.clear();
        current_image_index_ = -1;
        cur_file_index_ = -1;
        active_pixmap = QPixmap();
        lbl_new_.clear();
        UpdateEnabled();
        return;
    }

    list_files_ = dir.entryList(QDir::Files);
    valid_indices_.clear();

    for (int i = 0; i < list_files_.size(); ++i) {
        QString file_path = dir.filePath(list_files_[i]);
        QPixmap pixmap(file_path);
        if (!pixmap.isNull()) {
            valid_indices_.append(i);
        }
    }

    if (!valid_indices_.isEmpty()) {
        current_image_index_ = 0;
        cur_file_index_ = valid_indices_[0];
        QString file_path = dir.filePath(list_files_[cur_file_index_]);
        active_pixmap = QPixmap(file_path);
        lbl_new_.setPixmap(active_pixmap);
        FitImage();
    } else {
        current_image_index_ = -1;
        cur_file_index_ = -1;
        active_pixmap = QPixmap();
        lbl_new_.clear();
    }
    UpdateEnabled();

    // Если был установлен интервал, перезапускаем таймер
    if (slideShowInterval > 0) {
        timer->start(slideShowInterval);
    }
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    FitImage();
}

void MainWindow::on_btn_left_clicked()
{
    if (current_image_index_ > 0) {
        current_image_index_--;
        cur_file_index_ = valid_indices_[current_image_index_];
        QDir dir(current_folder_);
        QString file_path = dir.filePath(list_files_[cur_file_index_]);
        active_pixmap = QPixmap(file_path);
        lbl_new_.setPixmap(active_pixmap);
        FitImage();
        UpdateEnabled();
    }
}

void MainWindow::on_btn_right_clicked()
{
    if (current_image_index_ < valid_indices_.size() - 1) {
        current_image_index_++;
        cur_file_index_ = valid_indices_[current_image_index_];
        QDir dir(current_folder_);
        QString file_path = dir.filePath(list_files_[cur_file_index_]);
        active_pixmap = QPixmap(file_path);
        lbl_new_.setPixmap(active_pixmap);
        FitImage();
        UpdateEnabled();
    }
}

void MainWindow::on_action_up_windows_triggered(bool checked)
{
    setWindowFlags(windowFlags().setFlag(Qt::WindowStaysOnTopHint, checked));
    show();
}

void MainWindow::on_action_use_resources_triggered()
{
    SetFolder(":/cats/images/");
}

void MainWindow::on_action_choose_dir_triggered()
{
    QString dir = QFileDialog::getExistingDirectory(this, "Выберите папку с изображениями", QDir::homePath());
    if (!dir.isEmpty()) {
        SetFolder(dir);
    }
}

void MainWindow::on_action_exit_triggered()
{
    close();
}

void MainWindow::period_0sec_triggered()
{
    slideShowInterval = 0;
    timer->stop();
}

void MainWindow::period_1sec_triggered()
{
    slideShowInterval = 1000;
    timer->start(slideShowInterval);
}

void MainWindow::period_5sec_triggered()
{
    slideShowInterval = 5000;
    timer->start(slideShowInterval);
}

void MainWindow::period_10sec_triggered()
{
    slideShowInterval = 10000;
    timer->start(slideShowInterval);
}

void MainWindow::updateSlideShow()
{
    if (current_image_index_ < valid_indices_.size() - 1) {
        on_btn_right_clicked();
    } else if (!valid_indices_.isEmpty()) {
        // Если достигнут конец, начинаем сначала
        current_image_index_ = 0;
        cur_file_index_ = valid_indices_[0];
        QDir dir(current_folder_);
        QString file_path = dir.filePath(list_files_[cur_file_index_]);
        active_pixmap = QPixmap(file_path);
        lbl_new_.setPixmap(active_pixmap);
        FitImage();
        UpdateEnabled();
    }
}

void MainWindow::showContextMenu(const QPoint &pos)
{
    // Показываем контекстное меню в позиции клика
    ui->menu->exec(this->mapToGlobal(pos));
}
