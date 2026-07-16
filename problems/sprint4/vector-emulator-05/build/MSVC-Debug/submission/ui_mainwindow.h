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
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayout_6;
    QListWidget *list_widget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_3;
    QLineEdit *txt_elem_content;
    QPushButton *pb_edit;
    QPushButton *pb_find;
    QHBoxLayout *horizontalLayout_5;
    QLineEdit *le_count;
    QPushButton *pb_count;
    QLabel *lbl_count;
    QLabel *label;
    QGridLayout *gridLayout;
    QPushButton *pb_increment;
    QPushButton *pb_pop_back;
    QPushButton *pb_clear;
    QPushButton *pb_begin;
    QLabel *label_4;
    QPushButton *pb_insert;
    QPushButton *pb_min_element;
    QPushButton *pb_reverse;
    QPushButton *pb_push_back;
    QFormLayout *formLayout;
    QLabel *label_2;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *pb_days_of_week;
    QPushButton *pb_months;
    QPushButton *pb_sOrT;
    QLabel *label_6;
    QPushButton *pb_sort;
    QPushButton *pb_unique;
    QPushButton *pb_end;
    QPushButton *pb_decrement;
    QPushButton *pb_erase;
    QPushButton *pb_max_element;
    QPushButton *pb_shuffle;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_5;
    QLineEdit *txt_capacity;
    QPushButton *pb_reserve;
    QHBoxLayout *horizontalLayout;
    QLabel *label_3;
    QLineEdit *txt_size;
    QPushButton *pb_resize;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(868, 759);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        horizontalLayout_6 = new QHBoxLayout(centralwidget);
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        list_widget = new QListWidget(centralwidget);
        list_widget->setObjectName("list_widget");

        horizontalLayout_6->addWidget(list_widget);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        txt_elem_content = new QLineEdit(centralwidget);
        txt_elem_content->setObjectName("txt_elem_content");

        horizontalLayout_3->addWidget(txt_elem_content);

        pb_edit = new QPushButton(centralwidget);
        pb_edit->setObjectName("pb_edit");

        horizontalLayout_3->addWidget(pb_edit);

        pb_find = new QPushButton(centralwidget);
        pb_find->setObjectName("pb_find");

        horizontalLayout_3->addWidget(pb_find);


        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        le_count = new QLineEdit(centralwidget);
        le_count->setObjectName("le_count");

        horizontalLayout_5->addWidget(le_count);

        pb_count = new QPushButton(centralwidget);
        pb_count->setObjectName("pb_count");

        horizontalLayout_5->addWidget(pb_count);

        lbl_count = new QLabel(centralwidget);
        lbl_count->setObjectName("lbl_count");
        lbl_count->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_5->addWidget(lbl_count);

        horizontalLayout_5->setStretch(0, 5);
        horizontalLayout_5->setStretch(1, 1);
        horizontalLayout_5->setStretch(2, 1);

        verticalLayout->addLayout(horizontalLayout_5);

        label = new QLabel(centralwidget);
        label->setObjectName("label");

        verticalLayout->addWidget(label);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        pb_increment = new QPushButton(centralwidget);
        pb_increment->setObjectName("pb_increment");

        gridLayout->addWidget(pb_increment, 10, 1, 1, 1);

        pb_pop_back = new QPushButton(centralwidget);
        pb_pop_back->setObjectName("pb_pop_back");

        gridLayout->addWidget(pb_pop_back, 0, 0, 1, 1);

        pb_clear = new QPushButton(centralwidget);
        pb_clear->setObjectName("pb_clear");

        gridLayout->addWidget(pb_clear, 3, 0, 1, 1);

        pb_begin = new QPushButton(centralwidget);
        pb_begin->setObjectName("pb_begin");

        gridLayout->addWidget(pb_begin, 11, 0, 1, 1);

        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 9, 0, 1, 1);

        pb_insert = new QPushButton(centralwidget);
        pb_insert->setObjectName("pb_insert");

        gridLayout->addWidget(pb_insert, 1, 1, 1, 1);

        pb_min_element = new QPushButton(centralwidget);
        pb_min_element->setObjectName("pb_min_element");

        gridLayout->addWidget(pb_min_element, 5, 1, 1, 1);

        pb_reverse = new QPushButton(centralwidget);
        pb_reverse->setObjectName("pb_reverse");

        gridLayout->addWidget(pb_reverse, 7, 1, 1, 1);

        pb_push_back = new QPushButton(centralwidget);
        pb_push_back->setObjectName("pb_push_back");

        gridLayout->addWidget(pb_push_back, 0, 1, 1, 1);

        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");

        formLayout->setWidget(0, QFormLayout::LabelRole, label_2);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        formLayout->setItem(0, QFormLayout::FieldRole, horizontalSpacer);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        pb_days_of_week = new QPushButton(centralwidget);
        pb_days_of_week->setObjectName("pb_days_of_week");

        horizontalLayout_2->addWidget(pb_days_of_week);

        pb_months = new QPushButton(centralwidget);
        pb_months->setObjectName("pb_months");

        horizontalLayout_2->addWidget(pb_months);


        formLayout->setLayout(1, QFormLayout::SpanningRole, horizontalLayout_2);


        gridLayout->addLayout(formLayout, 12, 0, 1, 2);

        pb_sOrT = new QPushButton(centralwidget);
        pb_sOrT->setObjectName("pb_sOrT");

        gridLayout->addWidget(pb_sOrT, 6, 1, 1, 1);

        label_6 = new QLabel(centralwidget);
        label_6->setObjectName("label_6");

        gridLayout->addWidget(label_6, 4, 0, 1, 1);

        pb_sort = new QPushButton(centralwidget);
        pb_sort->setObjectName("pb_sort");

        gridLayout->addWidget(pb_sort, 6, 0, 1, 1);

        pb_unique = new QPushButton(centralwidget);
        pb_unique->setObjectName("pb_unique");

        gridLayout->addWidget(pb_unique, 7, 0, 1, 1);

        pb_end = new QPushButton(centralwidget);
        pb_end->setObjectName("pb_end");

        gridLayout->addWidget(pb_end, 11, 1, 1, 1);

        pb_decrement = new QPushButton(centralwidget);
        pb_decrement->setObjectName("pb_decrement");

        gridLayout->addWidget(pb_decrement, 10, 0, 1, 1);

        pb_erase = new QPushButton(centralwidget);
        pb_erase->setObjectName("pb_erase");

        gridLayout->addWidget(pb_erase, 1, 0, 1, 1);

        pb_max_element = new QPushButton(centralwidget);
        pb_max_element->setObjectName("pb_max_element");

        gridLayout->addWidget(pb_max_element, 5, 0, 1, 1);

        pb_shuffle = new QPushButton(centralwidget);
        pb_shuffle->setObjectName("pb_shuffle");

        gridLayout->addWidget(pb_shuffle, 8, 0, 1, 1);


        verticalLayout->addLayout(gridLayout);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        label_5 = new QLabel(centralwidget);
        label_5->setObjectName("label_5");

        horizontalLayout_4->addWidget(label_5);

        txt_capacity = new QLineEdit(centralwidget);
        txt_capacity->setObjectName("txt_capacity");

        horizontalLayout_4->addWidget(txt_capacity);

        pb_reserve = new QPushButton(centralwidget);
        pb_reserve->setObjectName("pb_reserve");

        horizontalLayout_4->addWidget(pb_reserve);

        horizontalLayout_4->setStretch(0, 1);
        horizontalLayout_4->setStretch(1, 7);
        horizontalLayout_4->setStretch(2, 1);

        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setSizeConstraint(QLayout::SizeConstraint::SetDefaultConstraint);
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");

        horizontalLayout->addWidget(label_3);

        txt_size = new QLineEdit(centralwidget);
        txt_size->setObjectName("txt_size");

        horizontalLayout->addWidget(txt_size);

        pb_resize = new QPushButton(centralwidget);
        pb_resize->setObjectName("pb_resize");

        horizontalLayout->addWidget(pb_resize);

        horizontalLayout->setStretch(0, 1);
        horizontalLayout->setStretch(1, 7);
        horizontalLayout->setStretch(2, 1);

        verticalLayout->addLayout(horizontalLayout);


        horizontalLayout_6->addLayout(verticalLayout);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "std::vector demo", nullptr));
        pb_edit->setText(QCoreApplication::translate("MainWindow", "Edit", nullptr));
        pb_find->setText(QCoreApplication::translate("MainWindow", "find", nullptr));
        pb_count->setText(QCoreApplication::translate("MainWindow", "count", nullptr));
        lbl_count->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\320\234\320\265\321\202\320\276\320\264\321\213", nullptr));
        pb_increment->setText(QCoreApplication::translate("MainWindow", "++", nullptr));
        pb_pop_back->setText(QCoreApplication::translate("MainWindow", "pop_back", nullptr));
        pb_clear->setText(QCoreApplication::translate("MainWindow", "clear", nullptr));
        pb_begin->setText(QCoreApplication::translate("MainWindow", "begin", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "\320\230\321\202\320\265\321\200\320\260\321\202\320\276\321\200", nullptr));
        pb_insert->setText(QCoreApplication::translate("MainWindow", "insert", nullptr));
        pb_min_element->setText(QCoreApplication::translate("MainWindow", "min_element", nullptr));
        pb_reverse->setText(QCoreApplication::translate("MainWindow", "reverse", nullptr));
        pb_push_back->setText(QCoreApplication::translate("MainWindow", "push_back", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\263\320\260\321\202\320\276\320\262\320\272\320\270", nullptr));
        pb_days_of_week->setText(QCoreApplication::translate("MainWindow", "= \320\264\320\275\320\270 \320\275\320\265\320\264\320\265\320\273\320\270", nullptr));
        pb_months->setText(QCoreApplication::translate("MainWindow", "= \320\274\320\265\321\201\321\217\321\206\321\213", nullptr));
        pb_sOrT->setText(QCoreApplication::translate("MainWindow", "sOrT", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "\320\220\320\273\320\263\320\276\321\200\320\270\321\202\320\274\321\213", nullptr));
        pb_sort->setText(QCoreApplication::translate("MainWindow", "sort", nullptr));
        pb_unique->setText(QCoreApplication::translate("MainWindow", "unique", nullptr));
        pb_end->setText(QCoreApplication::translate("MainWindow", "end", nullptr));
        pb_decrement->setText(QCoreApplication::translate("MainWindow", "--", nullptr));
        pb_erase->setText(QCoreApplication::translate("MainWindow", "erase", nullptr));
        pb_max_element->setText(QCoreApplication::translate("MainWindow", "max_element", nullptr));
        pb_shuffle->setText(QCoreApplication::translate("MainWindow", "shuffle", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "capacity(): ", nullptr));
        pb_reserve->setText(QCoreApplication::translate("MainWindow", "reserve", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "size():", nullptr));
        pb_resize->setText(QCoreApplication::translate("MainWindow", "resize", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
