#include "vuehexagone.h"
#include <QPainter>
#include <QVBoxLayout>

// Constructeur pour TA VueTuile
VueHexagone::VueHexagone(Construction* c, QWidget *parent) : QWidget(parent) {
    setFixedSize(60, 65); // Taille forcée pour bien voir dans le chantier

    // IMPORTANT : On affiche ta VueConstruction pour que tu puisses tester tes couleurs !
    vueConstruction = new VueConstruction(c, this);
    vueConstruction->setGeometry(0, 0, 60, 65); // On le force à remplir l'hexagone
}

// Constructeur pour le Plateau (inutilisé pour ton test, mais nécessaire pour compiler)
VueHexagone::VueHexagone(Coordonnee c, Hexagone* h, QWidget *parent) : QWidget(parent) {
    // Vide
}

void VueHexagone::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // On dessine juste un contour noir pour voir la forme de l'hexagone
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(Qt::black, 2));
    painter.drawRect(rect().adjusted(1,1,-1,-1)); // Juste un rectangle pour l'instant

    // Ta VueConstruction se dessinera par dessus
}
