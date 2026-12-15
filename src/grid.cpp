#include <iostream>
#include <stdexcept>
#include <cstddef>

#include "../include/grid.hpp"

Grid::Grid(unsigned int x, unsigned int y) : 
			size_x (x),
			size_y (y),
			u (size_x * size_y),
			v (size_x *size_y ),
			pressure (size_x * size_y),
			density (size_x*size_y),
			total_size (size_x*size_y) {

}

Grid::~Grid(){

}

int Grid::index(int x, int y) const {
	int index = y * size_x;
	return index + x;
}

//- - - - - - - - - - - - - - - - 

float& Grid::U(int x, int y){
	return u[index(x, y)]; 
}

float& Grid::V(int x, int y){
	return v[index(x, y)];
}

float& Grid::Pressure(int x, int y){
	return pressure[index(x, y)];
}

float& Grid::Density(int x, int y){
	return density[index(x, y)];
}

//-------------------------

const float& Grid::U(int x, int y)const {
	return u[index(x, y)]; 
}

const float& Grid::V(int x, int y)const {
	return v[index(x, y)];
}

const float& Grid::Pressure(int x, int y)const {
	return pressure[index(x, y)];
}

const float& Grid::Density(int x, int y)const {
	return density[index(x, y)];
}

//- - - - - - - - - - - - - - - - - - 

unsigned int Grid::get_size_x() const {
	return size_x;
}

unsigned int Grid::get_size_y() const {
	return size_y;
}

unsigned int Grid::get_total_size() const {
	return total_size;
}
