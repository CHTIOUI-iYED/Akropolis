#include "vueplateau.h"
#include <QPainter>
// Ici, on inclut le vrai fichier car on en a besoin pour le code
#include "plateau/Cite.h"

VuePlateau::VuePlateau(QWidget *parent) : QWidget(parent), cite(nullptr) {
    // Initialisation
}

void VuePlateau::setCite(Cite* c) {
    cite = c;      // On stocke le pointeur
    rafraichir();  // On met à jour
}

void VuePlateau::rafraichir() {
    update(); // Demande à Qt de redessiner (appellera paintEvent)
}

void VuePlateau::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    // Dessine un fond gris pour voir la zone
    painter.fillRect(rect(), Qt::lightGray);

    // (Plus tard, le code de ton pote ira ici pour dessiner les hexagones de 'cite')
}
