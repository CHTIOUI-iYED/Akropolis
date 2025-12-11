#pragma once
#include <QGraphicsPolygonItem>
#include <QBrush>
#include <QPen>

class VueHexagone : public QGraphicsPolygonItem {
private:
    QString type;   // Ex: "Habitation", "Carriere"
    int coordX, coordY;

public:
    // Constructeur : on passe les coordonnées axiales (q, r)
    VueHexagone(int x, int y, int size = 30, QGraphicsItem* parent = nullptr);

    // Pour changer l'apparence plus tard quand vous aurez la logique
    void setType(QString nouveauType);

protected:
    // On surcharge le dessin pour ajouter du texte ou des effets
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
};
