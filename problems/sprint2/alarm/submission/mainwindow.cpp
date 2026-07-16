#include "mainwindow.h"
#include "ui_mainwindow.h"

QString TimeToString(prac::QTime time) {
    return QString("%1:%2:%3").arg(time.hour(), 2, 10, QChar('0')).arg(time.minute(), 2, 10, QChar('0')).arg(time.second(), 2, 10, QChar('0'));
}

QString TimeToString(std::chrono::milliseconds ms) {
    return TimeToString(prac::QTime::fromMSecsSinceStartOfDay(ms.count() + 500));
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Устанавливаем родителя и имя для таймера
    timer_.setParent(this);
    timer_.setObjectName("timer");

    // Настройка таймера
    connect(&timer_, &prac::QTimer::timeout, this, &MainWindow::OnTimer);
    OnTimer();

    // Настройка медиаплеера
    player_.setAudioOutput(&audio_output_);
    audio_output_.setVolume(50);

    // Соединение сигналов и слотов
    connect(ui->pb_start_stop, &QPushButton::clicked, this, &MainWindow::OnStartStop);
    connect(ui->action_load_file, &QAction::triggered, this, &MainWindow::OnLoadFile);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::OnTimer()
{
    auto now = prac::QTime::currentTime();
    ui->lbl_now->setText(TimeToString(now));
    timer_.start(1000 - now.msec());
    ProcessAlarm();
}

void MainWindow::OnStartStop()
{
    if (alarm_moment_.isNull()) {
        auto now = prac::QDateTime::currentDateTime();
        prac::QTime alarm_time(ui->sb_hour->value(), ui->sb_min->value(), ui->sb_sec->value());
        alarm_moment_ = prac::QDateTime(now.date(), alarm_time);

        if (alarm_moment_ < now) {
            alarm_moment_ = alarm_moment_.addDays(1);
        }

        ui->pb_start_stop->setText("Стоп");
    } else {
        alarm_moment_ = prac::QDateTime();
        ui->pb_start_stop->setText("Старт");
        player_.stop();
    }

    ProcessAlarm();
}

void MainWindow::OnLoadFile()
{
    QString file_name = prac::QFileDialog::getOpenFileName(this,
                                                           QString::fromUtf8("Открыть файл"),
                                                           QDir::currentPath(),
                                                           "*.wav;*.mp3");

    if (!file_name.isEmpty()) {
        player_.setSource(file_name);
        ui->lbl_melody->setText(QFileInfo(file_name).fileName());
    }
}

void MainWindow::ProcessAlarm()
{
    if (alarm_moment_.isNull()) {
        ui->lbl_timeout->setText("Установите будильник");
        return;
    }

    auto now = prac::QDateTime::currentDateTime();
    if (now >= alarm_moment_) {
        ui->lbl_timeout->setText("Пора вставать");
        if (player_.playbackState() != prac::QMediaPlayer::PlayingState) {
            player_.play();
        }
    } else {
        auto time_left = alarm_moment_.toMSecsSinceEpoch() - now.toMSecsSinceEpoch();
        ui->lbl_timeout->setText(TimeToString(std::chrono::milliseconds(time_left)));
    }
}
