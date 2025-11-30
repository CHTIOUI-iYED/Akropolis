#pragma once
#include "../abstract/Construction.h"
#include <string>


class Carriere : public Construction  {
public:
	std::string get_type_construction() const override {return "carriere"; }
	bool est_valide(const std::vector<Construction*>& voisins) const override { return false; }

	using Construction::Construction;
	//Carriere(const Carriere& c);
	//Carriere& operator=(const Carriere& c); /*erreur sur cette ligne*/
	//~Carriere() = default;


};
