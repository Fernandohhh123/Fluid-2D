#include <iostream>
#include <stdexcept>
#include <cstddef>

#include "../include/grid.hpp"

Grid::Grid(unsigned int size) : 
			size (size),
			u (size*size),
			v (size*size),
			p (size*size){

}

int Grid::index(int x, int y) const {
	int index = y * size;
	return index + x;
}

//- - - - - - - - - - - - - - - - 

float& Grid::U(int x, int y){
	return u[index(x, y)]; 
}

float& Grid::V(int x, int y){
	return v[index(x, y)];
}

float& Grid::P(int x, int y){
	return p[index(x, y)];
}

//----------

const float& Grid::U(int x, int y)const {
	return u[index(x, y)]; 
}

const float& Grid::V(int x, int y)const {
	return v[index(x, y)];
}

const float& Grid::P(int x, int y)const {
	return p[index(x, y)];
}

//- - - - - - - - - - - - - - - - - - 

unsigned int Grid::get_size() const {
	return size;
}
