#pragma once
#include "Construction.h"
#include <vector>

class Quartier : public Construction {
protected:
	virtual bool est_valide(std::vector<Construction*>& voisins) = 0;
	virtual std::string get_type_construction() const  = 0;
public:
	using Construction::Construction;
	//Quartier(const Quartier& q);
	//Quartier& operator=(const Quartier& q);

};
