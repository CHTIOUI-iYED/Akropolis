#pragma once
#include <string>
#include <vector>
class Construction {
protected:
	int id_tuile_mere;
public:
	virtual std::string get_type_construction() const = 0;
	virtual void afficher_construction() const = 0;
	//virtual bool est_valide(std::vector<Construction*>& voisins) const = 0;
	int get_id_mere() const { return id_tuile_mere;}
	virtual bool est_valide(const std::vector<Construction*>& voisins) const = 0;
	virtual bool est_valide_variante(const std::vector<Construction*>& voisins, const int etage) const = 0;

	Construction(int id) : id_tuile_mere(id) {}
	//Construction(const Construction& c) {;
	//Construction& operator=(const Construction& c);
	virtual ~Construction() = default;
};
