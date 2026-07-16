#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QDir>
#include <QMenu>
#include <QAction>
#include <QTimer>
#include <QActionGroup>
#include <QComboBox>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void FitImage();
    void SetFolder(const QString& d);
    void UpdateEnabled();
    QString GetCurrentFile();

    // Делаем таймер публичным для тестов
    QTimer *timer;

private slots:
    void on_btn_left_clicked();
    void on_btn_right_clicked();

    void on_action_up_windows_triggered(bool checked);
    void on_action_use_resources_triggered();
    void on_action_choose_dir_triggered();
    void on_action_exit_triggered();

    void period_0sec_triggered();
    void period_1sec_triggered();
    void period_5sec_triggered();
    void period_10sec_triggered();

    void updateSlideShow();
    void showContextMenu(const QPoint &pos);

private:
    void resizeEvent(QResizeEvent *event) override;
    void setupPeriodActions();

private:
    Ui::MainWindow *ui;
    QPixmap active_pixmap;
    QLabel lbl_new_{this};
    QString current_folder_;
    int cur_file_index_ = 0;

    QStringList list_files_;
    QVector<int> valid_indices_;
    int current_image_index_ = -1;

    int slideShowInterval;

    QAction *period_0sec;
    QAction *period_1sec;
    QAction *period_5sec;
    QAction *period_10sec;
    QActionGroup *periodGroup;
};
#endif // MAINWINDOW_H
