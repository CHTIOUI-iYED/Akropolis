#pragma once
#include "../abstract/Construction.h"

#pragma once
#include "../abstract/Construction.h"
#include <vector>
enum class TypeConstruction {
    K,
    J,
    M,
    C,
    T,
    H,
    PB,
    PV,
    PR,
    PJ,
    PP
};


class Tuile {
private:
    int id_tuile;
    std::vector<Construction*> agencement;
    Construction* creerConstruction(TypeConstruction t);
public:
    void afficher_tuile();
    void rotation_tuile(int nb_rota);
    int get_id() const { return id_tuile; }
    bool operator==(const Tuile& autre) const;
    Construction* get_constru(int rang) { return agencement[rang]; }
    Tuile(int id, TypeConstruction t1, TypeConstruction t2, TypeConstruction t3) :id_tuile(id) 
    {
        agencement.push_back(creerConstruction(t1));
        agencement.push_back(creerConstruction(t2));
        agencement.push_back(creerConstruction(t3));
    };
    ~Tuile() {
        for (auto c : agencement)
            delete c;
    }
};





