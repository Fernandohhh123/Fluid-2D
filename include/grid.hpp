#pragma once

#include <vector>

#include "cell.hpp"

/*
 La clase Grid define cuantas celdas <Cell> van a haber en la pantalla
*/
class Grid{
private:
	unsigned int size;
	
public:
	// u = velocidad X, v = y, p = presion
	int index(int x, int y) const;

	std::vector<float> u, v, p;
	float& U(int x, int y);
	float& V(int x, int y);
	float& P(int x, int y);

	const float& U(int x, int y)const;
	const float& V(int x, int y)const;
	const float& P(int x, int y)const;

	explicit Grid(unsigned int size);

	unsigned int get_size() const;
};

