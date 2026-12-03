#include <iostream>
#include <stdexcept>
#include <cstddef>

#include "../include/grid.hpp"

Grid::Grid(unsigned int size) : 
			size (size),
			cells (size * size){

}

unsigned int Grid::get_size() const {
	return size;
}

/* Metodo para modificar datos de una celda */
Cell& Grid::get_cell(unsigned int row, unsigned int column){
	return cells.at(get_index(row, column));
}

/* Metodo para consultar datos de una celda */
const Cell& Grid::get_cell(unsigned int row, unsigned int column) const {
	return cells.at(get_index(row, column));
}

std::size_t Grid::get_index (unsigned int row, unsigned int column) const {
	if ((row >= size) || (column >= size)){
		throw std::out_of_range("Indice de malla (Grid) fuera de rango");
	}

	std::size_t index = row;
	index = index * size;
	index = index + column;
	return index;
}