#pragma once
#include "Joueur.h"

class IaDiff {
public:
    virtual ~IaDiff() = default;
    virtual void jouer_tour(Joueur& j, Chantier& c, const bool variantes[5]) = 0;
};

class IAFacile : public IaDiff {
public:
    void jouer_tour(Joueur& j, Chantier& c, const bool variantes[5]) override;
};

class IAMoyen : public IaDiff {
public:
    void jouer_tour(Joueur& j, Chantier& c, const bool variantes[5]) override;
};

class IADifficile : public IaDiff {
public:
    void jouer_tour(Joueur& j, Chantier& c, const bool variantes[5]) override;
};
