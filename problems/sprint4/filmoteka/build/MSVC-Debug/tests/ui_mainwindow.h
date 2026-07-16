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
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QCheckBox *chb_is_done;
    QLabel *label_2;
    QComboBox *cb_list_done;
    QLabel *label_3;
    QLineEdit *le_name;
    QComboBox *cb_genre;
    QPushButton *pb_add;
    QLabel *label_5;
    QLabel *label;
    QSpacerItem *verticalSpacer;
    QComboBox *cb_list_wait;
    QDoubleSpinBox *dsb_rating;
    QLabel *label_4;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(642, 676);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName("gridLayout");
        chb_is_done = new QCheckBox(centralwidget);
        chb_is_done->setObjectName("chb_is_done");

        gridLayout->addWidget(chb_is_done, 4, 0, 1, 1);

        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 2, 0, 1, 1);

        cb_list_done = new QComboBox(centralwidget);
        cb_list_done->setObjectName("cb_list_done");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(cb_list_done->sizePolicy().hasHeightForWidth());
        cb_list_done->setSizePolicy(sizePolicy);

        gridLayout->addWidget(cb_list_done, 9, 2, 1, 1);

        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 3, 0, 1, 1);

        le_name = new QLineEdit(centralwidget);
        le_name->setObjectName("le_name");

        gridLayout->addWidget(le_name, 0, 1, 1, 2);

        cb_genre = new QComboBox(centralwidget);
        cb_genre->addItem(QString());
        cb_genre->addItem(QString());
        cb_genre->addItem(QString());
        cb_genre->addItem(QString());
        cb_genre->addItem(QString());
        cb_genre->addItem(QString());
        cb_genre->setObjectName("cb_genre");

        gridLayout->addWidget(cb_genre, 1, 1, 2, 2);

        pb_add = new QPushButton(centralwidget);
        pb_add->setObjectName("pb_add");

        gridLayout->addWidget(pb_add, 6, 0, 1, 3);

        label_5 = new QLabel(centralwidget);
        label_5->setObjectName("label_5");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(label_5, 9, 0, 1, 2);

        label = new QLabel(centralwidget);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout->addItem(verticalSpacer, 5, 0, 1, 1);

        cb_list_wait = new QComboBox(centralwidget);
        cb_list_wait->setObjectName("cb_list_wait");
        sizePolicy.setHeightForWidth(cb_list_wait->sizePolicy().hasHeightForWidth());
        cb_list_wait->setSizePolicy(sizePolicy);

        gridLayout->addWidget(cb_list_wait, 8, 2, 1, 1);

        dsb_rating = new QDoubleSpinBox(centralwidget);
        dsb_rating->setObjectName("dsb_rating");

        gridLayout->addWidget(dsb_rating, 3, 1, 1, 2);

        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");
        sizePolicy1.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(label_4, 8, 0, 1, 2);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\234\320\276\321\217 \320\244\320\270\320\273\321\214\320\274\320\276\321\202\320\265\320\272\320\260", nullptr));
        chb_is_done->setText(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\276\321\201\320\274\320\276\321\202\321\200\320\265\320\275", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\320\226\320\260\320\275\321\200", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\320\240\320\265\320\271\321\202\320\270\320\275\320\263", nullptr));
        cb_genre->setItemText(0, QCoreApplication::translate("MainWindow", "\320\232\320\276\320\274\320\265\320\264\320\270\321\217", nullptr));
        cb_genre->setItemText(1, QCoreApplication::translate("MainWindow", "\320\221\320\276\320\265\320\262\320\270\320\272", nullptr));
        cb_genre->setItemText(2, QCoreApplication::translate("MainWindow", "\320\224\321\200\320\260\320\274\320\260", nullptr));
        cb_genre->setItemText(3, QCoreApplication::translate("MainWindow", "\320\241\320\272\320\260\320\267\320\272\320\260", nullptr));
        cb_genre->setItemText(4, QCoreApplication::translate("MainWindow", "\320\234\321\203\320\273\321\214\321\202\321\204\320\270\320\273\321\214\320\274", nullptr));
        cb_genre->setItemText(5, QCoreApplication::translate("MainWindow", "\320\243\320\266\320\260\321\201\321\213", nullptr));

        pb_add->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 / \320\240\320\265\320\264\320\260\320\272\321\202\320\270\321\200\320\276\320\262\320\260\321\202\321\214", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "\320\243\320\266\320\265 \320\277\321\200\320\276\321\201\320\274\320\276\321\202\321\200\320\265\320\275:", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \321\204\320\270\320\273\321\214\320\274\320\260:", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\264\320\276 \320\277\320\276\321\201\320\274\320\276\321\202\321\200\320\265\321\202\321\214:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
