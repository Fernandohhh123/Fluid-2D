#include <iostream>
#include <stdexcept>
#include <cstddef>

#include "../include/grid.hpp"

Grid::Grid(unsigned int rows, unsigned int columns) : 
			rows (rows),
			columns (columns),
			cells (rows * columns){

}

unsigned int Grid::get_rows() const {
	return rows;
}

unsigned int Grid::get_columns() const {
	return columns;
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
	if ((row >= rows) || (column >= columns)){
		throw std::out_of_range("Indice de malla (Grid) fuera de rango");
	}

	std::size_t index = row;
	index = index * columns;
	index = index + column;
	return index;
}