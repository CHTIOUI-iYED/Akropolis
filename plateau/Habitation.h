#pragma once
#include "../abstract/Quartier.h"
#include <vector>

class Habitation : public Quartier {
private:
    int id_chaine_mere;
public:
 
    Habitation(int id);
    //Habitation(const Habitation& q);
    //Habitation& operator=(const Habitation& q);
    bool habitation_voisine(std::vector<Construction*>& voisins) const;
    std::string get_type_construction() const override;
    void afficher_construction() const override;
    virtual bool est_valide(const std::vector<Construction*>& voisins)const  { return false; }
    int getChaineMere() const { return id_chaine_mere; }
    void setChaineMere(int id) { id_chaine_mere = id; }
};