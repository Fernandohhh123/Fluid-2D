#pragma once

#include <vector>

#include "cell.hpp"

/*
 La clase Grid define cuantas celdas <Cell> van a haber en la pantalla
*/
class Grid{
private:
	unsigned int size_x;
	unsigned int size_y;
	unsigned int total_size;
	
public:

	explicit Grid(unsigned int x, unsigned int y);
	~Grid();

	// u = velocidad X, v = y, p = presion
	int index(int x, int y) const;

	std::vector<float> u, v, pressure, density;

	float& U(int x, int y);
	float& V(int x, int y);
	float& Pressure(int x, int y);
	float& Density(int x, int y);

	const float& U(int x, int y)const;
	const float& V(int x, int y)const;
	const float& Pressure(int x, int y)const;
	const float& Density(int x, int y) const;

	unsigned int get_size_x() const;
	unsigned int get_size_y() const;
	unsigned int get_total_size() const;
};

