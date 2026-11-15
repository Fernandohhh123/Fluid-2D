#pragma once

#include <vector>

#include "cell.hpp"

/*
 La clase Grid define cuantas celdas <Cell> van a haber en la pantalla
*/
class Grid{
private:
	unsigned int rows;
	unsigned int columns;

	/* Vector para almacenar las celdas de la malla */
	std::vector<Cell> cells;

	/* Metodo privado para hacer la conversion de la coordenada de una celda
	    al indice del vector donde se almacena */
	std::size_t get_index (unsigned int row, unsigned int column) const;

public:
	Grid(unsigned int rows, unsigned int columns);

	unsigned int get_rows() const;
	unsigned int get_columns() const;

	/* Metodo para modificar datos de una celda */
	Cell& get_cell(unsigned int rows, unsigned int columns);

	/* Metodo para consultar datos de una celda*/
	const Cell& get_cell(unsigned int rows, unsigned int columns) const;
};

