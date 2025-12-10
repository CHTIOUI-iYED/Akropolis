#pragma once
#include <QWidget>
#include <QHBoxLayout>
#include <vector>
#include "VueTuile.h"

class VueChantier : public QWidget {
    Q_OBJECT
private:
    QHBoxLayout* layoutTuiles;
    std::vector<VueTuile*> tuiles; // Stocke les vues

public:
    explicit VueChantier(QWidget *parent = nullptr);
    void initialiserChantier(int nbTuiles); // Créera des fausses tuiles pour tester

public slots:
    void gestionClicTuile(int id); // Gère la sélection unique
};
