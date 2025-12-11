#pragma once
#include "../abstract/Construction.h"
#include <string>
#include<iostream>

class Carriere : public Construction  {
public:
	std::string get_type_construction() const override {return "carriere"; }
	void afficher_construction() const override { std::cout << "K ";return; }
	bool est_valide(const std::vector<Construction*>& voisins) const override { return false; }
	virtual bool est_valide_variante(const std::vector<Construction*>& voisins, const int etage) const override {return false;};

	using Construction::Construction;
	//Carriere(const Carriere& c);
	//Carriere& operator=(const Carriere& c); /*erreur sur cette ligne*/
	~Carriere() = default;


};
