#include "vuetuile.h"
#include "vuehexagone.h"
#include <QMouseEvent>

VueTuile::VueTuile(Tuile* t, QWidget *parent) : QWidget(parent), tuileModele(t) {
    // On agrandit un tout petit peu la zone pour être sûr que ça rentre
    setFixedSize(120, 110);

    for(int i=0; i<3; ++i) {
        Construction* c = (t != nullptr) ? t->get_constru(i) : nullptr;
        VueConstruction* vh = new VueConstruction(c, this);

        // Taille standard d'un hexagone
        vh->setFixedSize(54, 60); // Légèrement plus grand pour bien se toucher

        // --- POSITIONNEMENT "COLLÉ" ---
        // Les coordonnées ci-dessous sont calculées pour emboîter les hexagones

        if (i == 0) {
            // HAUT
            vh->move(33, 0);
        }
        else if (i == 1) {
            // BAS GAUCHE
            // On le remonte un peu (Y=42 au lieu de 45) pour qu'il touche celui du haut
            // On le décale à gauche (X=5)
            vh->move(5, 42);
        }
        else if (i == 2) {
            // BAS DROITE
            // On le remonte un peu (Y=42)
            // On le colle à celui de gauche (X=61)
            vh->move(61, 42);
        }
    }

    // Style au survol (Optionnel : juste une légère surbrillance)
    setCursor(Qt::PointingHandCursor);
    // On enlève les bordures de la tuile elle-même pour ne voir que la forme
    setStyleSheet("VueTuile:hover { background-color: rgba(255,255,255,50); border-radius: 15px; }");
}

void VueTuile::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        // On émet le signal avec 'this' (ou change pour 'emit tuileClicked();' si tu as modifié le signal)
        emit tuileClicked(this);
    }
    QWidget::mousePressEvent(event);
}
