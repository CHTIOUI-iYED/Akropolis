#pragma once
#include <QWidget>
#include "abstract/Construction.h"

class VueConstruction : public QWidget {
    Q_OBJECT
public:
    // On reçoit le pointeur vers la donnée brute
    explicit VueConstruction(Construction* c, QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Construction* construction;

    // Helpers pour garder le code propre
    QColor determinerCouleur() const;
    int getNombreEtoiles() const; // Renvoie 0 si ce n'est pas une Place
};
