#pragma once
#include "../abstract/Quartier.h"
#include <vector>

class Jardin : public Quartier {
public:
    using Quartier::Quartier;    //Jardin(const Jardin& q);
    //Jardin& operator=(const Jardin& q);
    bool lac(std::vector<Construction*>& voisins);
    std::string get_type_construction() const override;
    bool est_valide(std::vector<Construction*>& voisins) override;

};