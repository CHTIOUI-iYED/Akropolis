#pragma once
#include <QWidget>
#include "vueconstruction.h"
#include "abstract/Construction.h"
// On triche : on n'inclut pas Hexagone.h ni Coordonnee.h car tu ne les as peut-être pas
// Si tu as les fichiers headers du backend, garde les includes, sinon commente-les.
#include "plateau/Hexagone.h"
#include "plateau/Coordonnee.h"

class VueHexagone : public QWidget {
    Q_OBJECT
public:
    // Constructeur que TA VueTuile utilise
    explicit VueHexagone(Construction* c, QWidget *parent = nullptr);

    // Constructeur que VuePlateau utiliserait (on le met juste pour pas que ça plante si tu l'appelles)
    explicit VueHexagone(Coordonnee c, Hexagone* h, QWidget *parent = nullptr);

    // Méthodes vides pour satisfaire les appels éventuels
    void setSelectionne(bool b) {}
    void setEtage(int e) {}

signals:
    void hexClicked(Coordonnee c); // Signal vide

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    VueConstruction* vueConstruction;
};
