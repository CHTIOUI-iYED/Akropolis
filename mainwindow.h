#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include "VueMenue.h"
#include "VuePartie.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
private:
    QStackedWidget* stackedWidget;
    VueMenu* vueMenu;
    VuePartie* vuePartie;

public:
    MainWindow(QWidget *parent = nullptr);

public slots:
    void lancerPartie(); // Slot pour changer de vue
};
