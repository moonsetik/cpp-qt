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
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayout;
    QListWidget *list_widget;
    QGridLayout *gridLayout_2;
    QPushButton *btn_erase;
    QSpacerItem *verticalSpacer;
    QPushButton *btn_clear;
    QPushButton *btn_dec_iterator;
    QPushButton *btn_words;
    QPushButton *btn_end;
    QPushButton *btn_begin;
    QPushButton *btn_books;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_4;
    QLineEdit *txt_size;
    QSpacerItem *verticalSpacer_2;
    QSpacerItem *verticalSpacer_4;
    QPushButton *btn_inc_iterator;
    QPushButton *btn_set_by_key;
    QSpacerItem *verticalSpacer_3;
    QLabel *label_5;
    QLabel *label_6;
    QLabel *label_2;
    QGridLayout *gridLayout;
    QLabel *label_3;
    QLineEdit *txt_elem_value;
    QLabel *label;
    QLineEdit *txt_elem_key;
    QPushButton *btn_find;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(592, 595);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        horizontalLayout = new QHBoxLayout(centralwidget);
        horizontalLayout->setObjectName("horizontalLayout");
        list_widget = new QListWidget(centralwidget);
        list_widget->setObjectName("list_widget");

        horizontalLayout->addWidget(list_widget);

        gridLayout_2 = new QGridLayout();
        gridLayout_2->setObjectName("gridLayout_2");
        gridLayout_2->setSizeConstraint(QLayout::SetDefaultConstraint);
        btn_erase = new QPushButton(centralwidget);
        btn_erase->setObjectName("btn_erase");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(btn_erase->sizePolicy().hasHeightForWidth());
        btn_erase->setSizePolicy(sizePolicy);

        gridLayout_2->addWidget(btn_erase, 5, 1, 1, 1);

        verticalSpacer = new QSpacerItem(20, 98, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_2->addItem(verticalSpacer, 14, 0, 1, 1);

        btn_clear = new QPushButton(centralwidget);
        btn_clear->setObjectName("btn_clear");
        sizePolicy.setHeightForWidth(btn_clear->sizePolicy().hasHeightForWidth());
        btn_clear->setSizePolicy(sizePolicy);

        gridLayout_2->addWidget(btn_clear, 6, 0, 1, 1);

        btn_dec_iterator = new QPushButton(centralwidget);
        btn_dec_iterator->setObjectName("btn_dec_iterator");

        gridLayout_2->addWidget(btn_dec_iterator, 9, 0, 1, 1);

        btn_words = new QPushButton(centralwidget);
        btn_words->setObjectName("btn_words");

        gridLayout_2->addWidget(btn_words, 13, 1, 1, 1);

        btn_end = new QPushButton(centralwidget);
        btn_end->setObjectName("btn_end");

        gridLayout_2->addWidget(btn_end, 10, 1, 1, 1);

        btn_begin = new QPushButton(centralwidget);
        btn_begin->setObjectName("btn_begin");

        gridLayout_2->addWidget(btn_begin, 10, 0, 1, 1);

        btn_books = new QPushButton(centralwidget);
        btn_books->setObjectName("btn_books");

        gridLayout_2->addWidget(btn_books, 13, 0, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");

        horizontalLayout_2->addWidget(label_4);

        txt_size = new QLineEdit(centralwidget);
        txt_size->setObjectName("txt_size");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(3);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(txt_size->sizePolicy().hasHeightForWidth());
        txt_size->setSizePolicy(sizePolicy1);

        horizontalLayout_2->addWidget(txt_size);


        gridLayout_2->addLayout(horizontalLayout_2, 15, 0, 1, 2);

        verticalSpacer_2 = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        gridLayout_2->addItem(verticalSpacer_2, 3, 0, 1, 1);

        verticalSpacer_4 = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        gridLayout_2->addItem(verticalSpacer_4, 11, 0, 1, 1);

        btn_inc_iterator = new QPushButton(centralwidget);
        btn_inc_iterator->setObjectName("btn_inc_iterator");

        gridLayout_2->addWidget(btn_inc_iterator, 9, 1, 1, 1);

        btn_set_by_key = new QPushButton(centralwidget);
        btn_set_by_key->setObjectName("btn_set_by_key");
        sizePolicy.setHeightForWidth(btn_set_by_key->sizePolicy().hasHeightForWidth());
        btn_set_by_key->setSizePolicy(sizePolicy);

        gridLayout_2->addWidget(btn_set_by_key, 5, 0, 1, 1);

        verticalSpacer_3 = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        gridLayout_2->addItem(verticalSpacer_3, 7, 0, 1, 1);

        label_5 = new QLabel(centralwidget);
        label_5->setObjectName("label_5");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Maximum);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy2);

        gridLayout_2->addWidget(label_5, 8, 0, 1, 1);

        label_6 = new QLabel(centralwidget);
        label_6->setObjectName("label_6");
        sizePolicy2.setHeightForWidth(label_6->sizePolicy().hasHeightForWidth());
        label_6->setSizePolicy(sizePolicy2);

        gridLayout_2->addWidget(label_6, 12, 0, 1, 1);

        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");
        sizePolicy2.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy2);

        gridLayout_2->addWidget(label_2, 4, 0, 1, 1);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        gridLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");
        sizePolicy2.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy2);

        gridLayout->addWidget(label_3, 1, 0, 1, 1);

        txt_elem_value = new QLineEdit(centralwidget);
        txt_elem_value->setObjectName("txt_elem_value");
        txt_elem_value->setEnabled(true);
        sizePolicy2.setHeightForWidth(txt_elem_value->sizePolicy().hasHeightForWidth());
        txt_elem_value->setSizePolicy(sizePolicy2);

        gridLayout->addWidget(txt_elem_value, 1, 1, 1, 1);

        label = new QLabel(centralwidget);
        label->setObjectName("label");
        sizePolicy2.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy2);

        gridLayout->addWidget(label, 0, 0, 1, 1);

        txt_elem_key = new QLineEdit(centralwidget);
        txt_elem_key->setObjectName("txt_elem_key");
        sizePolicy2.setHeightForWidth(txt_elem_key->sizePolicy().hasHeightForWidth());
        txt_elem_key->setSizePolicy(sizePolicy2);

        gridLayout->addWidget(txt_elem_key, 0, 1, 1, 1);

        gridLayout->setColumnStretch(1, 1);

        gridLayout_2->addLayout(gridLayout, 2, 0, 1, 2);

        btn_find = new QPushButton(centralwidget);
        btn_find->setObjectName("btn_find");

        gridLayout_2->addWidget(btn_find, 6, 1, 1, 1);

        gridLayout_2->setRowStretch(14, 1);
        gridLayout_2->setColumnStretch(0, 1);
        gridLayout_2->setColumnStretch(1, 1);

        horizontalLayout->addLayout(gridLayout_2);

        horizontalLayout->setStretch(0, 4);
        horizontalLayout->setStretch(1, 3);
        MainWindow->setCentralWidget(centralwidget);
        QWidget::setTabOrder(list_widget, txt_elem_key);
        QWidget::setTabOrder(txt_elem_key, txt_elem_value);
        QWidget::setTabOrder(txt_elem_value, btn_set_by_key);
        QWidget::setTabOrder(btn_set_by_key, btn_erase);
        QWidget::setTabOrder(btn_erase, btn_clear);
        QWidget::setTabOrder(btn_clear, btn_find);
        QWidget::setTabOrder(btn_find, btn_dec_iterator);
        QWidget::setTabOrder(btn_dec_iterator, btn_inc_iterator);
        QWidget::setTabOrder(btn_inc_iterator, btn_begin);
        QWidget::setTabOrder(btn_begin, btn_end);
        QWidget::setTabOrder(btn_end, btn_books);
        QWidget::setTabOrder(btn_books, btn_words);
        QWidget::setTabOrder(btn_words, txt_size);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "std::map demo", nullptr));
        btn_erase->setText(QCoreApplication::translate("MainWindow", "erase", nullptr));
        btn_clear->setText(QCoreApplication::translate("MainWindow", "clear", nullptr));
        btn_dec_iterator->setText(QCoreApplication::translate("MainWindow", "--", nullptr));
        btn_words->setText(QCoreApplication::translate("MainWindow", "= \321\201\320\273\320\276\320\262\320\260\321\200\321\214", nullptr));
        btn_end->setText(QCoreApplication::translate("MainWindow", "end", nullptr));
        btn_begin->setText(QCoreApplication::translate("MainWindow", "begin", nullptr));
        btn_books->setText(QCoreApplication::translate("MainWindow", "= \320\272\320\275\320\270\320\263\320\270", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "size():", nullptr));
        btn_inc_iterator->setText(QCoreApplication::translate("MainWindow", "++", nullptr));
        btn_set_by_key->setText(QCoreApplication::translate("MainWindow", "\320\230\320\267\320\274\320\265\320\275\320\270\321\202\321\214", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "\320\230\321\202\320\265\321\200\320\260\321\202\320\276\321\200", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\263\320\276\321\202\320\276\320\262\320\272\320\270", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\320\234\320\265\321\202\320\276\320\264\321\213", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\320\227\320\275\320\260\321\207\320\265\320\275\320\270\320\265", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\320\232\320\273\321\216\321\207", nullptr));
        btn_find->setText(QCoreApplication::translate("MainWindow", "find", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
