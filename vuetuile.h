#pragma once
#include <QWidget>
#include <QHBoxLayout>
#include "plateau/Tuile.h"

class VueTuile : public QWidget {
    Q_OBJECT
public:
    explicit VueTuile(Tuile* tuile, QWidget *parent = nullptr);
    Tuile* getTuileModel() const { return tuileModele; }
    void setSelectionnee(bool etat) {
        estSelectionnee = etat;
        update(); // Force le widget à se redessiner
    }

signals:
    void tuileClicked(VueTuile* moi);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    Tuile* tuileModele;
    bool estSelectionnee;
};
