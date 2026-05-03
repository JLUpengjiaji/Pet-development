#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QCloseEvent>
#include "Pet.h"
#include "StartWidget.h"
#include "MainWidget.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onStartNewPet();
    void onContinueWithPet();
    void onBackToStart();

private:
    void setupUI();
    void setupConnections();
    bool checkSavedData();
    QString getSaveFilePath();
    void savePetData();

    QStackedWidget *m_stackedWidget;
    StartWidget *m_startWidget;
    MainWidget *m_mainWidget;

    Pet *m_pet;
    bool m_hasSavedPet;
};

#endif // MAINWINDOW_H
