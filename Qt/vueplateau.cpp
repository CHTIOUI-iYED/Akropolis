#include "VuePlateau.h"
#include <QPolygonF>
#include <cmath> // pour cos, sin
#include <QPainter>

// --- Implémentation de l'Item Hexagone ---
HexagoneItem::HexagoneItem(int x, int y, int size) {
    QPolygonF hexagon;
    // Création géométrique de l'hexagone
    for (int i = 0; i < 6; ++i) {
        double angle_deg = 60 * i - 30;
        double angle_rad = M_PI / 180 * angle_deg;
        hexagon << QPointF(size * cos(angle_rad), size * sin(angle_rad));
    }
    setPolygon(hexagon);

    // Calcul de la position écran (coord axiales vers pixels)
    // C'est une approx, à ajuster selon votre classe Coordonnee
    double w = size * sqrt(3);
    double h = size * 2;
    // Décalage basique pour l'exemple
    setPos(x * w + (y % 2) * (w / 2), y * (h * 0.75));

    setBrush(Qt::lightGray); // Couleur par défaut
    setPen(QPen(Qt::black, 2));
}

void HexagoneItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QGraphicsPolygonItem::paint(painter, option, widget);
    // Ici on pourra dessiner "C", "M", "H" au centre
    painter->drawText(boundingRect(), Qt::AlignCenter, "H"); // Exemple H pour Habitation
}

// --- Implémentation de la Vue ---
VuePlateau::VuePlateau(QWidget* parent) : QGraphicsView(parent) {
    scene = new QGraphicsScene(this);
    setScene(scene);
    setRenderHint(QPainter::Antialiasing); // Pour que ce soit joli (pas pixelisé)
    setBackgroundBrush(QBrush(QColor(50, 50, 50))); // Fond gris foncé

    // Test : Ajoutons quelques hexagones pour voir le rendu
    scene->addItem(new HexagoneItem(0, 0));
    scene->addItem(new HexagoneItem(1, 0));
    scene->addItem(new HexagoneItem(0, 1));
}
