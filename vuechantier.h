#pragma once
#include <QWidget>
#include <QHBoxLayout>
#include <QScrollArea>
#include "plateau/Chantier.h"
#include "vuetuile.h"

class VueChantier : public QWidget {
    Q_OBJECT
public:
    explicit VueChantier(QWidget *parent = nullptr);
    void updateChantier();
signals:
    // NOUVEAU : On prévient VuePartie qu'on a cliqué sur l'index X
    void tuileSelectionnee(int index);

private slots:
    // CORRECTION : On prend un int maintenant (pour matcher avec le code du .cpp)
    void onTuileSelectionnee(int index);

private:
    QHBoxLayout* layoutChantier;
    std::vector<VueTuile*> listeVueTuiles;
};
