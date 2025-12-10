#include "VueHexagone.h"
#include <cmath>
#include <QPainter>

VueHexagone::VueHexagone(int x, int y, int size, QGraphicsItem* parent)
    : QGraphicsPolygonItem(parent), coordX(x), coordY(y)
{
    // 1. Création de la forme hexagonale
    QPolygonF hexagon;
    for (int i = 0; i < 6; ++i) {
        double angle_deg = 60 * i - 30;
        double angle_rad = M_PI / 180 * angle_deg;
        hexagon << QPointF(size * cos(angle_rad), size * sin(angle_rad));
    }
    setPolygon(hexagon);

    // 2. Positionnement sur l'écran (Conversion Axiale -> Pixels)
    double w = size * sqrt(3);
    double h = size * 2;

    //  On utilise w et h, et on ne déclare pixelX/Y qu'une seule fois
    double pixelX = w * (x + y/2.0);
    double pixelY = h * 0.75 * y;

    setPos(pixelX, pixelY);

    // 3. Style par défaut (Vide)
    setType("Vide");
    setPen(QPen(Qt::black, 1));
}

void VueHexagone::setType(QString nouveauType) {
    type = nouveauType;
    if (type == "Habitation") setBrush(QBrush(Qt::blue));
    else if (type == "Pierre") setBrush(QBrush(Qt::gray));
    else if (type == "Marche") setBrush(QBrush(Qt::yellow));
    else if (type == "Caserne") setBrush(QBrush(Qt::red));
    else if (type == "Temple") setBrush(QBrush(Qt::magenta));
    else if (type == "Jardin") setBrush(QBrush(Qt::green));
    else setBrush(QBrush(Qt::lightGray)); // Vide

    update(); // Redessine
}

void VueHexagone::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QGraphicsPolygonItem::paint(painter, option, widget);

    // Affiche les coordonnées pour le débogage (très utile !)
    painter->setPen(Qt::white);
    painter->drawText(boundingRect(), Qt::AlignCenter, QString("%1,%2").arg(coordX).arg(coordY));
}
