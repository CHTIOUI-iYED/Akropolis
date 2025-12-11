#include "VueTuile.h"
#include <QPainter>
#include <QMouseEvent>

VueTuile::VueTuile(int id, int cout, QWidget *parent)
    : QWidget(parent), idTuile(id), coutPierre(cout), estSelectionnee(false)
{
    setFixedSize(100, 120); // Taille fixe pour le chantier
    // Simulation de types pour l'affichage squelette
    types = {"Habitation", "Pierre", "Marche"};
}

void VueTuile::setSelectionnee(bool val) {
    estSelectionnee = val;
    update(); // Force le redessin pour afficher la bordure de sélection
}

void VueTuile::mousePressEvent(QMouseEvent *event) {
    emit tuileClicked(idTuile); // Prévient le chantier qu'on a cliqué
    QWidget::mousePressEvent(event);
}

void VueTuile::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // 1. Fond et bordure
    if (estSelectionnee) {
        painter.setBrush(QColor(200, 230, 255)); // Bleu clair si sélectionné
        painter.setPen(QPen(Qt::blue, 3));
    } else {
        painter.setBrush(Qt::white);
        painter.setPen(QPen(Qt::gray, 1));
    }
    painter.drawRect(rect());

    // 2. Dessin simplifié des 3 hexagones (Forme en V)
    // C'est juste visuel pour le menu, pas besoin de maths complexes ici
    int size = 15;
    QPoint centers[3] = { QPoint(50, 40), QPoint(30, 70), QPoint(70, 70) };
    QColor colors[3] = { Qt::blue, Qt::gray, Qt::yellow }; // Couleurs simulées

    for(int i=0; i<3; ++i) {
        painter.setBrush(colors[i]);
        painter.setPen(Qt::black);
        // Dessin d'un petit hexagone
        QPolygon poly;
        for (int j = 0; j < 6; ++j) {
            poly << QPoint(centers[i].x() + size * cos(j * 3.14 / 3),
                           centers[i].y() + size * sin(j * 3.14 / 3));
        }
        painter.drawPolygon(poly);
    }

    // 3. Affichage du Coût
    painter.setPen(Qt::black);
    painter.drawText(rect().adjusted(0, 0, 0, -5), Qt::AlignBottom | Qt::AlignHCenter,
                     "Coût: " + QString::number(coutPierre));
}
