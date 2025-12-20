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

public slots:
    // Slot appelé quand le signal "signalLancerPartie" est émis par le menu
    void onLancerPartie();
    void chargerPartie();

private:
    // Le widget qui gère les "pages" (Menu -> Jeu)
    QStackedWidget* stackedWidget;

    // Tes deux écrans principaux
    VueMenu* vueMenu;
    VuePartie* vuePartie;
};
