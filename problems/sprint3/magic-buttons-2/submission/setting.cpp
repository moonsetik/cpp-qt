#include "setting.h"
#include "ui_setting.h"

#include <prac/QInputDialog>

Setting::Setting(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Setting)
{
    ui->setupUi(this);

    setWindowFlags(Qt::WindowStaysOnTopHint);

    for (const auto& action : actions_) {
        ui->cb_action->addItem(action.name);
    }
}

Setting::~Setting() {
    delete ui;
}

void Setting::on_pb_save_clicked() {
    auto index = ui->cb_action->currentIndex();
    if (index < 0 || static_cast<size_t>(index) >= actions_.size()) {
        return;
    }

    if (index == 5) {
        QString url = prac::QInputDialog::getText(this, "Введите URL", "URL:");
        if (!url.isEmpty()) {
            auto action = [url]() { OpenCustomUrl(url); };
            signalSetAction(current_button_idx_, "Открыть URL", action);
        }
    }
    else if (index == 6) {
        QString path = prac::QInputDialog::getText(this, "Введите путь к папке", "Путь:");
        if (!path.isEmpty()) {
            auto action = [path]() { OpenCustomDirectory(path); };
            signalSetAction(current_button_idx_, "Открыть папку", action);
        }
    }
    else {
        signalSetAction(current_button_idx_, actions_[index].name, actions_[index].action);
    }

    ui->cb_action->setCurrentIndex(0);
    this->close();
}
