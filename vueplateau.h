#pragma once

#include <QWidget>
#include <map>

#include "plateau/Cite.h"
#include "plateau/Coordonnee.h"
#include "vuehexagone.h"

class VuePlateau : public QWidget
{
    Q_OBJECT

private:
    // Le modèle logique (non possédé)
    Cite* cite;

    // Toutes les vues hexagones
    std::map<Coordonnee, Vuehexagone*> vues_hexagones;

    // Taille graphique d’un hexagone
    int largeur_hex;
    int hauteur_hex;

    std::vector<Coordonnee> selection;


public:
    // Constructeur
    explicit VuePlateau(Cite* c, QWidget* parent = nullptr);

    // Mise à jour graphique complète
    void rafraichir();

    std::vector<Coordonnee> getSelection() const {return selection;}

    void onHexClicked(int x, int y);
    void setCite(Cite* c);
    void recreerInterface();
signals:
    void selectionChanged(int nbSelection);

protected:
    // Gestion du redimensionnement
    void resizeEvent(QResizeEvent* event) override;
};
