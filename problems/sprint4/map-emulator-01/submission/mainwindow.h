#pragma once

#include <QMainWindow>
#include <QStringListModel>
#include <QListWidgetItem>

#include "model.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void OnSelectionChanged();
    void OnSetByKey();
    void OnErase();
    void OnClear();
    void OnFind();
    void OnIncIterator();
    void OnDecIterator();
    void OnBegin();
    void OnEnd();
    void OnBooks();
    void OnWords();

private:
    void ApplyModel();
    void ApplyIterator();
    void UpdateSize();

private:
    Model map_model_;
    Ui::MainWindow *ui;
};
