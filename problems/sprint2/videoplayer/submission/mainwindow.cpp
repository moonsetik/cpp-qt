#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <prac/QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    player_.setVideoOutput(ui->video_output);
    player_.setAudioOutput(&audio_output_);

    connect(&player_, &prac::QMediaPlayer::positionChanged, this, &MainWindow::on_position_changed);
    connect(&player_, &prac::QMediaPlayer::mediaStatusChanged, this, &MainWindow::on_media_status_changed);
    connect(&player_, &prac::QMediaPlayer::playbackStateChanged, this, &MainWindow::on_playback_state_changed);

    audio_output_.setVolume(1.f);
}

void MainWindow::on_position_changed(qint64 position) {
    position_changing_ = true;
    ui->sld_pos->setValue(static_cast<int>(position));
    position_changing_ = false;
}

void MainWindow::on_media_status_changed(QMediaPlayer::MediaStatus status) {
    if (status == QMediaPlayer::LoadedMedia) {
        ui->sld_pos->setMaximum(static_cast<int>(player_.duration()));
    }
}

void MainWindow::on_playback_state_changed(QMediaPlayer::PlaybackState new_state) {
    if (new_state == QMediaPlayer::PlayingState) {
        ui->btn_pause->setText("⏸");
    } else {
        ui->btn_pause->setText("⏵");
    }
}
void MainWindow::on_btn_choose_clicked()
{
    QString file_name = prac::QFileDialog::getOpenFileName(this, "Выберите видеофайл");
    if (!file_name.isEmpty()) {
        player_.setSource(QUrl::fromLocalFile(file_name));
        player_.play();
    }
}
void MainWindow::on_btn_pause_clicked()
{
    switch (player_.playbackState()) {
    case QMediaPlayer::PausedState:
    case QMediaPlayer::StoppedState:
        if (player_.playbackState() == QMediaPlayer::StoppedState) {
            player_.setPosition(0);
        }
        player_.play();
        break;
    case QMediaPlayer::PlayingState:
        player_.pause();
        break;
    default:
        break;
    }
}

void MainWindow::on_sld_volume_valueChanged(int value)
{
    audio_output_.setVolume(value / 100.f);
}

void MainWindow::on_sld_pos_valueChanged(int value)
{
    if (!position_changing_) {
        player_.setPosition(value);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}
