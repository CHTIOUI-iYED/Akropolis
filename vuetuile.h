#pragma once
#include <QWidget>
#include <QHBoxLayout>
#include "plateau/Tuile.h"

class VueTuile : public QWidget {
    Q_OBJECT
public:
    explicit VueTuile(Tuile* tuile, QWidget *parent = nullptr);
    Tuile* getTuileModel() const { return tuileModele; }

signals:
    void tuileClicked(VueTuile* moi);

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    Tuile* tuileModele;
};
