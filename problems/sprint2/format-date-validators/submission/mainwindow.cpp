#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QIntValidator>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

// Список месяцев для форматирования

int DaysPerMonth(int month, int year)
{
    if (month == 2) {
        if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
            return 29; // Февраль в високосном году
        } else {
            return 28; // Февраль в невисокосном году
        }
    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30; // Апрель, июнь, сентябрь, ноябрь имеют 30 дней
    } else {
        return 31; // Все остальные месяцы имеют 31 день
    }
}

int CalculateDaysFromStartYear(int day, int month, int year)
{
    if(month < 1) {
        return 0;
    }
    int num_days = 0;
    for(int num_month = 1; num_month < month; ++num_month) {
        num_days += DaysPerMonth(num_month, year);
    }
    num_days += day;
    return num_days;
}

QString MainWindow::GetFormatType1(int day, int month, int year)
{
    return QString("%1.%2.%3")
    .arg(day, 2, 10, QChar('0'))
        .arg(month, 2, 10, QChar('0'))
        .arg(year);
}

QString MainWindow::GetFormatType2(int day, int month, int year)
{
    return QString("%1/%2/%3")
    .arg(month, 2, 10, QChar('0'))
        .arg(day, 2, 10, QChar('0'))
        .arg(year);
}

QString MainWindow::GetFormatType3(int day, int month, int year)
{
    const std::vector<QString> months = {
        QStringLiteral("января"), QStringLiteral("февраля"),
        QStringLiteral("марта"), QStringLiteral("апреля"),
        QStringLiteral("мая"), QStringLiteral("июня"),
        QStringLiteral("июля"), QStringLiteral("августа"),
        QStringLiteral("сентября"), QStringLiteral("октября"),
        QStringLiteral("ноября"), QStringLiteral("декабря"),
    };

    return QString("%1 %2 %3 года")
        .arg(day, 2, 10, QChar('0'))
        .arg(months[month-1])
        .arg(year);
}

QString MainWindow::GetStrNumDays(int num_days, int year)
{
    return QString("Это %1 день в %2 году")
        .arg(num_days)
        .arg(year);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Установка маски для поля даты
    ui->le_date->setInputMask("00.00.0000");

    // Установка валидаторов
    ui->le_day->setValidator(new QIntValidator(1, 31, this));
    ui->le_month->setValidator(new QIntValidator(1, 12, this));
    ui->le_year->setValidator(new QIntValidator(1, 9999, this));

    CheckValidity(ui->le_day);
    CheckValidity(ui->le_month);
    CheckValidity(ui->le_year);

    SetError("Некорректная дата");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::ShowFormattedDate()
{
    // Проверка валидности всех полей
    CheckValidity(ui->le_day);
    CheckValidity(ui->le_month);
    CheckValidity(ui->le_year);

    if(!ui->le_day->hasAcceptableInput() ||
        !ui->le_month->hasAcceptableInput() ||
        !ui->le_year->hasAcceptableInput() ) {
        SetError("Некорректная дата");
        return;
    }

    int day = ui->le_day->text().toInt();
    int month = ui->le_month->text().toInt();
    int year = ui->le_year->text().toInt();

    // Дополнительная проверка корректности даты
    if (day < 1 || month < 1 || year < 1 ||
        month > 12 || day > DaysPerMonth(month, year)) {
        SetError("Некорректная дата");
        return;
    }

    // Отображение отформатированных дат
    ui->lbl_format_type1->setText(GetFormatType1(day, month, year));
    ui->lbl_format_type2->setText(GetFormatType2(day, month, year));
    ui->lbl_format_type3->setText(GetFormatType3(day, month, year));

    // Отображение информации о дне года
    int days_count = CalculateDaysFromStartYear(day, month, year);
    ui->lbl_message->setText(GetStrNumDays(days_count, year));
}

void MainWindow::SetError(const QString& err_text)
{
    ui->lbl_format_type1->clear();
    ui->lbl_format_type2->clear();
    ui->lbl_format_type3->clear();
    ui->lbl_message->setText(err_text);
}

void MainWindow::CheckValidity(QLineEdit* elem)
{
    if(elem->hasAcceptableInput()){
        elem->setStyleSheet("border:1px solid transparent");
    }
    else{
        elem->setStyleSheet("border:1px solid red");
    }
}

void MainWindow::on_le_day_textChanged(const QString&)
{
    CheckValidity(ui->le_day);
    ShowFormattedDate();
}

void MainWindow::on_le_month_textChanged(const QString&)
{
    CheckValidity(ui->le_month);
    ShowFormattedDate();
}

void MainWindow::on_le_year_textChanged(const QString&)
{
    CheckValidity(ui->le_year);
    ShowFormattedDate();
}
