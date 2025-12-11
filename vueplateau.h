#pragma once
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPolygonItem>

// Classe interne pour dessiner un hexagone
class HexagoneItem : public QGraphicsPolygonItem {
public:
    HexagoneItem(int x, int y, int size = 30);
protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
};

class VuePlateau : public QGraphicsView {
    Q_OBJECT
private:
    QGraphicsScene* scene;
public:
    VuePlateau(QWidget* parent = nullptr);
    void ajouterHexagone(int x, int y, QString type); // Méthode de test
};
