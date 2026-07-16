#include "mainwindow.h"
#include "ui_mainwindow.h"

// Функция подгоняет изображение под нужный размер окна.
[[nodiscard("Не игнорируйте результат функции")]] QPixmap ResizeImgToFit(const QPixmap &src, int window_width, int window_height) {
    int img_w = src.width();
    int img_h = src.height();

    double w_ratio = double(img_w) / window_width;
    double h_ratio = double(img_h) / window_height;

    if ( (w_ratio < h_ratio) ) {
        return src.scaledToHeight(window_height);
    } else {
        return src.scaledToWidth(window_width);
    }
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    SetPixmap(":/cats/images/cat1.jpg");
    FitImage();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::FitImage()
{
    Q_ASSERT(!active_pixmap.isNull());

    QPixmap pix = ResizeImgToFit(active_pixmap, this->width(), this->height());

    ui->lbl_img ->setPixmap(pix);

    int img_w = pix.width();
    int img_h = pix.height();
    int win_w = this->width();
    int win_h = this->height();

    ui->lbl_img->resize(img_w, img_h);

    int lbl_x = (win_w - img_w) / 2; // Координата x.
    int lbl_y = (win_h - img_h) / 2; // Координата y.

    ui->lbl_img->move(lbl_x, lbl_y);

}

void MainWindow::resizeEvent(QResizeEvent*)
{
    FitImage();
}
