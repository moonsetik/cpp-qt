#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QComboBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QList<QPushButton*> digitButtons = {
        ui->tb_zero, ui->tb_one, ui->tb_two, ui->tb_three, ui->tb_four,
        ui->tb_five, ui->tb_six, ui->tb_seven, ui->tb_eight, ui->tb_nine
    };

    for (QPushButton* button : digitButtons) {
        connect(button, &QPushButton::clicked, this, &MainWindow::onDigitClicked);
    }

    connect(ui->tb_add, &QPushButton::clicked, this, &MainWindow::onOperationClicked);
    connect(ui->tb_substract, &QPushButton::clicked, this, &MainWindow::onOperationClicked);
    connect(ui->tb_multiplicate, &QPushButton::clicked, this, &MainWindow::onOperationClicked);
    connect(ui->tb_divide, &QPushButton::clicked, this, &MainWindow::onOperationClicked);
    connect(ui->tb_power, &QPushButton::clicked, this, &MainWindow::onOperationClicked);

    connect(ui->tb_equal, &QPushButton::clicked, this, &MainWindow::onControlClicked);
    connect(ui->tb_reset, &QPushButton::clicked, this, &MainWindow::onControlClicked);
    connect(ui->tb_ms, &QPushButton::clicked, this, &MainWindow::onControlClicked);
    connect(ui->tn_mr, &QPushButton::clicked, this, &MainWindow::onControlClicked);
    connect(ui->tb_mc, &QPushButton::clicked, this, &MainWindow::onControlClicked);
    connect(ui->tb_negate, &QPushButton::clicked, this, &MainWindow::onControlClicked);
    connect(ui->tb_backspace, &QPushButton::clicked, this, &MainWindow::onControlClicked);

    connect(ui->tb_extra, &QPushButton::clicked, this, &MainWindow::onControlClicked);

    connect(ui->cmb_controller, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onControllerChanged);

    // Initialize UI state
    SetInputText("0");
    SetFormulaText("");
    SetMemText("");
    SetExtraKey(std::nullopt);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::SetInputText(const std::string& text) {
    ui->l_result->setStyleSheet("");
    ui->l_result->setText(QString::fromStdString(text));
}

void MainWindow::SetErrorText(const std::string& text) {
    ui->l_result->setStyleSheet("color: red;");
    ui->l_result->setText(QString::fromStdString(text));
}

void MainWindow::SetFormulaText(const std::string& text) {
    ui->l_formula->setText(QString::fromStdString(text));
}

void MainWindow::SetMemText(const std::string& text) {
    ui->l_memory->setText(QString::fromStdString(text));
}

void MainWindow::SetExtraKey(const std::optional<std::string>& key) {
    if (key) {
        ui->tb_extra->setText(QString::fromStdString(*key));
        ui->tb_extra->show();
    } else {
        ui->tb_extra->hide();
    }
}

void MainWindow::SetDigitKeyCallback(std::function<void(int)> cb) {
    digitCallback_ = cb;
}

void MainWindow::SetProcessOperationKeyCallback(std::function<void(Operation)> cb) {
    operationCallback_ = cb;
}

void MainWindow::SetProcessControlKeyCallback(std::function<void(ControlKey)> cb) {
    controlCallback_ = cb;
}

void MainWindow::SetControllerCallback(std::function<void(ControllerType)> cb) {
    controllerCallback_ = cb;
}

void MainWindow::onDigitClicked() {
    if (!digitCallback_) return;

    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    QString buttonText = button->text();
    bool ok;
    int digit = buttonText.toInt(&ok);

    if (ok) {
        digitCallback_(digit);
    }
}

void MainWindow::onOperationClicked() {
    if (!operationCallback_) return;

    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    Operation op = Operation::ADDITION; // default

    if (button == ui->tb_add) {
        op = Operation::ADDITION;
    } else if (button == ui->tb_substract) {
        op = Operation::SUBTRACTION;
    } else if (button == ui->tb_multiplicate) {
        op = Operation::MULTIPLICATION;
    } else if (button == ui->tb_divide) {
        op = Operation::DIVISION;
    } else if (button == ui->tb_power) {
        op = Operation::POWER;
    }

    operationCallback_(op);
}

void MainWindow::onControlClicked() {
    if (!controlCallback_) return;

    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    ControlKey key;

    if (button == ui->tb_equal) {
        key = ControlKey::EQUALS;
    } else if (button == ui->tb_reset) {
        key = ControlKey::CLEAR;
    } else if (button == ui->tb_ms) {
        key = ControlKey::MEM_SAVE;
    } else if (button == ui->tn_mr) {
        key = ControlKey::MEM_LOAD;
    } else if (button == ui->tb_mc) {
        key = ControlKey::MEM_CLEAR;
    } else if (button == ui->tb_negate) {
        key = ControlKey::PLUS_MINUS;
    } else if (button == ui->tb_backspace) {
        key = ControlKey::BACKSPACE;
    } else if (button == ui->tb_extra) {
        key = ControlKey::EXTRA_KEY;
    } else {
        return;
    }

    controlCallback_(key);
}

void MainWindow::onControllerChanged() {
    if (!controllerCallback_) return;

    QString currentType = ui->cmb_controller->currentText();
    ControllerType type;

    if (currentType == "double") {
        type = ControllerType::DOUBLE;
    } else if (currentType == "float") {
        type = ControllerType::FLOAT;
    } else if (currentType == "uint8_t") {
        type = ControllerType::UINT8_T;
    } else if (currentType == "int") {
        type = ControllerType::INT;
    } else if (currentType == "int64_t") {
        type = ControllerType::INT64_T;
    } else if (currentType == "size_t") {
        type = ControllerType::SIZE_T;
    } else if (currentType == "Rational") {
        type = ControllerType::RATIONAL;
    } else {
        return;
    }

    controllerCallback_(type);
}
