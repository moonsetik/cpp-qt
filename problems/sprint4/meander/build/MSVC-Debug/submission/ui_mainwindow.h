/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QLineEdit *le_wavelength;
    QWidget *widget;
    QLineEdit *le_cycle;
    QLabel *label_3;
    QLabel *label_4;
    QLineEdit *le_amplitude;
    QLineEdit *le_duration;
    QLabel *label;
    QLabel *label_2;
    QHBoxLayout *horizontalLayout;
    QComboBox *cb_type;
    QPushButton *btn_play;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName("gridLayout");
        le_wavelength = new QLineEdit(centralwidget);
        le_wavelength->setObjectName("le_wavelength");

        gridLayout->addWidget(le_wavelength, 1, 1, 1, 1);

        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(widget->sizePolicy().hasHeightForWidth());
        widget->setSizePolicy(sizePolicy);

        gridLayout->addWidget(widget, 6, 0, 1, 2);

        le_cycle = new QLineEdit(centralwidget);
        le_cycle->setObjectName("le_cycle");

        gridLayout->addWidget(le_cycle, 2, 1, 1, 1);

        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 2, 0, 1, 1);

        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 3, 0, 1, 1);

        le_amplitude = new QLineEdit(centralwidget);
        le_amplitude->setObjectName("le_amplitude");

        gridLayout->addWidget(le_amplitude, 3, 1, 1, 1);

        le_duration = new QLineEdit(centralwidget);
        le_duration->setObjectName("le_duration");

        gridLayout->addWidget(le_duration, 0, 1, 1, 1);

        label = new QLabel(centralwidget);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setSizeConstraint(QLayout::SetNoConstraint);
        cb_type = new QComboBox(centralwidget);
        cb_type->addItem(QString());
        cb_type->addItem(QString());
        cb_type->addItem(QString());
        cb_type->addItem(QString());
        cb_type->setObjectName("cb_type");

        horizontalLayout->addWidget(cb_type);

        btn_play = new QPushButton(centralwidget);
        btn_play->setObjectName("btn_play");

        horizontalLayout->addWidget(btn_play);

        horizontalLayout->setStretch(0, 1);

        gridLayout->addLayout(horizontalLayout, 4, 0, 1, 2);

        gridLayout->setRowStretch(6, 1);
        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        le_wavelength->setText(QCoreApplication::translate("MainWindow", "200", nullptr));
        le_cycle->setText(QCoreApplication::translate("MainWindow", "0.5", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\320\241\320\272\320\262\320\260\320\266\320\275\320\276\321\201\321\202\321\214", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "\320\243\321\200\320\276\320\262\320\265\320\275\321\214 \321\201\320\270\320\263\320\275\320\260\320\273\320\260", nullptr));
        le_amplitude->setText(QCoreApplication::translate("MainWindow", "10000", nullptr));
        le_duration->setText(QCoreApplication::translate("MainWindow", "48000", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\273\320\270\321\207\320\265\321\201\321\202\320\262\320\276 \321\201\320\265\320\274\320\277\320\273\320\276\320\262", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\320\224\320\273\320\270\320\275\320\260 \320\262\320\276\320\273\320\275\321\213", nullptr));
        cb_type->setItemText(0, QCoreApplication::translate("MainWindow", "-", nullptr));
        cb_type->setItemText(1, QCoreApplication::translate("MainWindow", "\320\241\320\270\320\275\321\203\321\201", nullptr));
        cb_type->setItemText(2, QCoreApplication::translate("MainWindow", "\320\232\320\276\321\201\320\270\320\275\321\203\321\201", nullptr));
        cb_type->setItemText(3, QCoreApplication::translate("MainWindow", "\320\234\320\265\320\260\320\275\320\264\321\200", nullptr));

        btn_play->setText(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\276\320\270\320\263\321\200\320\260\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
