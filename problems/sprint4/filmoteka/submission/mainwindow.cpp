#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pb_add_clicked() {
    Movie movie = GetMovie();

    if (movie.name.isEmpty()) {
        return;
    }

    int existingIndex = movies_.indexOf(movie);

    if (existingIndex >= 0) {
        movies_[existingIndex] = movie;
    } else {
        movies_.append(movie);
    }

    ApplyModel(movie);
    ApplyMovie(movie);
}

void MainWindow::ApplyModel(const Movie &selection) {
    ui->cb_list_wait->clear();
    ui->cb_list_done->clear();

    QList<Movie> waitList;
    QList<Movie> doneList;

    for (const Movie &movie : movies_) {
        if (movie.is_watched) {
            doneList.append(movie);
        } else {
            waitList.append(movie);
        }
    }

    ui->cb_list_wait->addItems(ToString(waitList));
    ui->cb_list_done->addItems(ToString(doneList));

    if (!selection.name.isEmpty()) {
        QString selectionStr = ToString(selection);
        int waitIndex = ui->cb_list_wait->findText(selectionStr);
        if (waitIndex >= 0) {
            ui->cb_list_wait->setCurrentIndex(waitIndex);
            return;
        }

        int doneIndex = ui->cb_list_done->findText(selectionStr);
        if (doneIndex >= 0) {
            ui->cb_list_done->setCurrentIndex(doneIndex);
        }
    }
}

QString MainWindow::ToString(const Movie &movie) {
    QString str_genre = "";
    switch(movie.genre) {
    case Genre::kComedy : str_genre = "Комедия"; break;
    case Genre::kAction : str_genre = "Боевик"; break;
    case Genre::kDrama : str_genre = "Драма"; break;
    case Genre::kFairyTale : str_genre = "Сказка"; break;
    case Genre::kAnimation : str_genre = "Мультфильм"; break;
    case Genre::kHorror : str_genre = "Ужасы"; break;
    }
    return str_genre + " '" + movie.name + "' рейтинг: " + QString::number(movie.rating);
}

QStringList MainWindow::ToString(const QList<Movie> &movies) {
    QStringList result;
    for (const Movie &movie : movies) {
        result.append(ToString(movie));
    }
    return result;
}

Movie MainWindow::GetMovie() const {
    return Movie{.name = ui->le_name->text(),
                 .genre = static_cast<Genre>(ui->cb_genre->currentIndex()),
                 .rating = ui->dsb_rating->value(),
                 .is_watched = ui->chb_is_done->isChecked()};
}

void MainWindow::ApplyMovie(const Movie &movie) {
    ui->le_name->setText(movie.name);
    ui->cb_genre->setCurrentIndex(static_cast<int>(movie.genre));
    ui->dsb_rating->setValue(movie.rating);
    ui->chb_is_done->setCheckState(movie.is_watched ? Qt::CheckState::Checked : Qt::CheckState::Unchecked);
}

void MainWindow::on_cb_list_wait_currentIndexChanged(int index) {
    if (index >= 0){
        QString selectedText = ui->cb_list_wait->itemText(index);

        for (const Movie &movie : movies_) {
            if (!movie.is_watched && ToString(movie) == selectedText) {
                ApplyMovie(movie);
                break;
            }
        }
    }
}

void MainWindow::on_cb_list_done_currentIndexChanged(int index) {
    if (index >= 0) {
        QString selectedText = ui->cb_list_done->itemText(index);

        for (const Movie &movie : movies_) {
            if (movie.is_watched && ToString(movie) == selectedText) {
                ApplyMovie(movie);
                break;
            }
        }
    }
}
