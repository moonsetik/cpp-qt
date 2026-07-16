#pragma once

#include <QMainWindow>
#include <QAudioOutput>

#include <QDir>
#include <QFileInfo>

#include <prac/QTimer>
#include <prac/QMediaPlayer>
#include <prac/QTime>
#include <prac/QDateTime>
#include <prac/QFileDialog>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    prac::QDateTime GetAlarmMoment() const {
        return alarm_moment_;
    }

private slots:
    void OnTimer();
    void OnStartStop();
    void OnLoadFile();

private:
    void ProcessAlarm();

    Ui::MainWindow *ui;
    prac::QDateTime alarm_moment_;
    prac::QTimer timer_;
    prac::QMediaPlayer player_;
    QAudioOutput audio_output_;
};
