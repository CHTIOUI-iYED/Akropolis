#pragma once
#include <map>
#include <vector>
#include <string>
#include "plateau/Tuile.h"
#include <nlohmann/json.hpp>

// alias
using json = nlohmann::json;


struct TuileSave {
    int id;
    int type;
    int orientation;
    std::vector<HexPos> hexs;
};

// JSON (de)serializers pour HexPos et TuileSave
inline void to_json(json& j, const HexPos& p) {
    j = json{ {"q", p.q}, {"r", p.r}, {"niveau", p.niveau} };
}
inline void from_json(const json& j, HexPos& p) {
    p.q = j.at("q").get<int>();
    p.r = j.at("r").get<int>();
    p.niveau = j.at("niveau").get<int>();
}

inline void to_json(json& j, const TuileSave& t) {
    j = json{
        {"id", t.id},
        {"type", t.type},
        {"orientation", t.orientation},
        {"hexs", t.hexs}
    };
}
inline void from_json(const json& j, TuileSave& t) {
    t.id = j.at("id").get<int>();
    t.type = j.at("type").get<int>();
    t.orientation = j.at("orientation").get<int>();
    t.hexs = j.at("hexs").get<std::vector<HexPos>>();
}


class Memento {
private:
    int joueurEnCours;

    // état principal
    std::map<int, int> stockPierresParJoueur;                    // joueurID -> nb pierres
    std::map<int, std::vector<TuileSave>> citesJoueurs;         // joueurID -> liste de tuiles posées
    std::map<int, TuileSave> chantierDetails;                  // joueurID -> tuile en chantier (si présente)
    std::vector<TuileSave> piocheRestante;                     // tuiles restantes dans la pioche (ordre conservé)
    std::map<int, std::string> nomsIDJoueurs;                  // joueurID -> nom

    friend class Partie;
    friend class Sauvegarde;

public:
    Memento(int joueurID,
        const std::map<int, int>& pierres,
        const std::map<int, std::vector<TuileSave>>& cites,
        const std::map<int, TuileSave>& chantier,
        const std::vector<TuileSave>& pioche,
        const std::map<int, std::string>& noms)
        : joueurEnCours(joueurID),
        stockPierresParJoueur(pierres),
        citesJoueurs(cites),
        chantierDetails(chantier),
        piocheRestante(pioche),
        nomsIDJoueurs(noms)
    {
    }
    // constructeur par défaut utile pour chargement si besoin
    Memento() = default;
};
