#pragma once
#include <cstddef>
#include "../abstract/Construction.h"

enum class Variante : std::size_t {
    Habitation = 0,
    Marche = 1,
    Caserne = 2,
    Temple = 3,
    Jardin = 4,
    Count
};

constexpr std::size_t NB_VARIANTES = static_cast<std::size_t>(Variante::Count);

constexpr std::size_t idx(Variante v) {
    return static_cast<std::size_t>(v);
}


// Conversion vers un nom lisible
inline const char* to_string(Variante v) {
    switch (v) {
        case Variante::Habitation: return "Habitation";
        case Variante::Marche:     return "Marche";
        case Variante::Caserne:    return "Caserne";
        case Variante::Temple:     return "Temple";
        case Variante::Jardin:     return "Jardin";
        default:                   return "Inconnue";
    }
}

inline int string_to_variante(const std::string& t, Variante& out) { // Renvoi 1 pour un Quartier, 2 pour une Place et 0 pour une Carrière
    if (t == "Habitation") { out = Variante::Habitation; return 1; }
    if (t == "Marche") { out = Variante::Marche;     return 1; }
    if (t == "Caserne") { out = Variante::Caserne;    return 1; }
    if (t == "Temple") { out = Variante::Temple;     return 1; }
    if (t == "Jardin") { out = Variante::Jardin;     return 1; }

    if (t == "bleu") { out = Variante::Habitation; return 2; }
    if (t == "jaune") { out = Variante::Marche;     return 2; }
    if (t == "rouge") { out = Variante::Caserne;    return 2; }
    if (t == "violet") { out = Variante::Temple;     return 2; }
    if (t == "vert") { out = Variante::Jardin;     return 2; }

    if (t == "carriere") { return 0; }

    else { return -1; }
}
