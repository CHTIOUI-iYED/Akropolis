#pragma once
#include "../plateau/Cite.h"

class Score {
private:
    int valeur_score;
    int points_quartiers[5]; //Ordre : Habitation, Marche, Caserne, Temple, Jardin
    int etoiles_places[5]; //Ordre : bleu, jaune, rouge, violet, vert
public:

    Score() : valeur_score(0) { reset_points_quartiers(); reset_etoiles_places(); };

    void reset_points_quartiers() {
       for (int i = 0; i < 5; i++) {
           points_quartiers[i] = 0;
       }
   }
   void incrementer_points_quartiers(int i, int etage){ (points_quartiers[i])+= 1+etage; }
   const int* get_points_quartiers() const { return points_quartiers; }

   void reset_etoiles_places() {
       for (int i = 0; i < 5; i++) {
           etoiles_places[i] = 0;
       }
   }

   void reset_score() {
       valeur_score = 0;
       reset_points_quartiers();
       reset_etoiles_places();
   }

   void incrementer_etoiles_places(int i, int nb_etoiles){ (etoiles_places[i])+= nb_etoiles; }
   const int* get_etoiles_places() const { return etoiles_places; }

   void maj_score(const Cite* cite, const bool variantes[5]);

   int get_valeur_score() const { return valeur_score; }
   void set_valeur_score(int val) { valeur_score = val; }

   void afficher_score() const;
};
