#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include "vuemenue.h"
#include "vuepartie.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onLancerPartie(); // Slot qui recevra le signal du menu

private:
    QStackedWidget* stackedWidget; // Pour changer de page
    VueMenu* vueMenu;
    VuePartie* vuePartie;
};
