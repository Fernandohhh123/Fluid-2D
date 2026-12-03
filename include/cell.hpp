#ifndef _CELL_HPP_
#define _CELL_HPP_

/* Esta estructura de datos forma parte de la clase Grid
	su funcion es almacenar datos en celdas que forman parte de Grid
	
	Grid->Cell->Data(velocity(x, y), pressure)*/
struct Cell {
	float velocity_x;
	float velocity_y;
	float pressure;
};


#endif // _CELL_HPP_