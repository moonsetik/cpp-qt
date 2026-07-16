#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "magic_horoscope.h"
#include <QIntValidator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Установка валидатора для года
    ui->le_year->setValidator(new QIntValidator(1, 9999, this));

    // Установка начальных значений
    ui->rb_eastern->setChecked(true);
    ui->rb_zodiac->setChecked(true);
    ui->cb_is_date->setChecked(false);
    ui->wd_horoscope->setEnabled(false);

    MakeMagic();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_rb_eastern_toggled(bool checked)
{
    if (checked) {
        calendar_ = Calendar::kEastern;
        MakeMagic();
    }
}

void MainWindow::on_rb_tibetan_toggled(bool checked)
{
    if (checked) {
        calendar_ = Calendar::kTibetan;
        MakeMagic();
    }
}

void MainWindow::on_rb_zoroastrian_toggled(bool checked)
{
    if (checked) {
        calendar_ = Calendar::kZoroastrian;
        MakeMagic();
    }
}

void MainWindow::on_cb_is_date_toggled(bool checked)
{
    ui->wd_horoscope->setEnabled(checked);
    ui->gb_horoscope->setEnabled(checked);
    MakeMagic();
}

void MainWindow::on_rb_zodiac_toggled(bool checked)
{
    if (checked) {
        horoscope_ = Horoscope::kZodiac;
        MakeMagic();
    }
}

void MainWindow::on_rb_druid_toggled(bool checked)
{
    if (checked) {
        horoscope_ = Horoscope::kDruid;
        MakeMagic();
    }
}

void MainWindow::on_sb_day_valueChanged()
{
    MakeMagic();
}

void MainWindow::on_cb_month_currentIndexChanged()
{
    MakeMagic();
}

void MainWindow::on_le_year_textChanged()
{
    MakeMagic();
}

void MainWindow::MakeMagic()
{
    QString yearText = ui->le_year->text();
    if (yearText.isEmpty()) {
        ui->lbl_calendar->setText("Введите год");
        ui->lbl_horoscope->setText("Ввод даты отключён");
        return;
    }

    int year = yearText.toInt();
    switch (calendar_) {
    case Calendar::kEastern:
        MakeEasternHoroscope(year);
        break;
    case Calendar::kTibetan:
        MakeTibetanHoroscope(year);
        break;
    case Calendar::kZoroastrian:
        MakeZoroastrianHoroscope(year);
        break;
    }

    if (ui->cb_is_date->isChecked()) {
        int day = ui->sb_day->value();
        int month = ui->cb_month->currentIndex() + 1;
        switch (horoscope_) {
        case Horoscope::kZodiac:
            MakeZodiacHoroscope(day, month, year);
            break;
        case Horoscope::kDruid:
            MakeDruidHoroscope(day, month, year);
            break;
        }
    } else {
        ui->lbl_horoscope->setText("Ввод даты отключён");
    }
}

void MainWindow::MakeEasternHoroscope(int year)
{
    QString animal = GetAnimalForEasternCalendar(year);
    QString element = GetElementForEasternCalendar(year);
    ui->lbl_calendar->setText(QString("%1 — это год %2. Стихия/цвет — %3.").arg(year).arg(animal).arg(element));
}

void MainWindow::MakeTibetanHoroscope(int year)
{
    QString animal = GetAnimalForTibetanCalendar(year);
    ui->lbl_calendar->setText(QString("%1 — это год %2.").arg(year).arg(animal));
}

void MainWindow::MakeZoroastrianHoroscope(int year)
{
    QString animal = GetAnimalForZoroastrianCalendar(year);
    ui->lbl_calendar->setText(QString("%1 — это год %2.").arg(year).arg(animal));
}

void MainWindow::MakeZodiacHoroscope(int day, int month, int year)
{
    QString zodiac = GetZodiac(day, month, year);
    if (zodiac.isEmpty()) {
        ui->lbl_horoscope->setText("Такой даты не существует");
    } else {
        ui->lbl_horoscope->setText(QString("%1.%2 — ваш знак зодиака %3 по зодиакальному гороскопу")
                                       .arg(day, 2, 10, QChar('0'))
                                       .arg(month, 2, 10, QChar('0'))
                                       .arg(zodiac));
    }
}

void MainWindow::MakeDruidHoroscope(int day, int month, int year)
{
    QString tree = GetTree(day, month, year);
    if (tree.isEmpty()) {
        ui->lbl_horoscope->setText("Такой даты не существует");
    } else {
        ui->lbl_horoscope->setText(QString("%1.%2 — ваше тотемное дерево %3 по гороскопу друидов")
                                       .arg(day, 2, 10, QChar('0'))
                                       .arg(month, 2, 10, QChar('0'))
                                       .arg(tree));
    }
}
