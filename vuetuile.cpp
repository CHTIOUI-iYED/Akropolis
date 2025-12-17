#include "vuetuile.h"
#include "vuehexagone.h"
#include <QMouseEvent>

VueTuile::VueTuile(Tuile* t, QWidget *parent) : QWidget(parent), tuileModele(t) {
    // On agrandit un tout petit peu la zone pour être sûr que ça rentre
    setFixedSize(100, 100);

    for(int i=0; i<3; ++i) {
        Construction* c = (t != nullptr) ? t->get_constru(i) : nullptr;
        VueConstruction* vh = new VueConstruction(c, this);

        // Taille standard d'un hexagone
        vh->setFixedSize(50, 44); // Légèrement plus grand pour bien se toucher

        // --- POSITIONNEMENT "COLLÉ" ---
        // Les coordonnées ci-dessous sont calculées pour emboîter les hexagones

        vh->setAttribute(Qt::WA_TransparentForMouseEvents);

        int margeX = 5;
        int margeY = 5;

        if (i == 0) {
            // HAUT GAUCHE
            vh->move(margeX, margeY);
        }
        else if (i == 1) {
            // BAS GAUCHE
            // Juste en dessous du premier (Y + Hauteur)
            vh->move(margeX, margeY + 44);
        }
        else if (i == 2) {
            // DROITE (Au milieu)
            // X = Marge + (Largeur * 0.75) = 5 + 37 = 42
            // Y = Marge + (Hauteur / 2) = 5 + 22 = 27
            vh->move(margeX + 37, margeY + 22);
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
