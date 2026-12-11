#include <vector>
#include <algorithm>

#include "../include/solver.hpp"

// Formula semi-lagraniana:
//  d(x, y) = d0( x - u·dt , y - v·dt )
void solver::advection(Grid &grid, float delta_time){
	
	// declaramos una copia vieja del arreglo
	std::vector<float> density0 = grid.density;

	int g_size = grid.get_size();

	for (int y = 0; y < g_size; y++){
		for (int x = 0; x < g_size; x++){

			// Puntos de origen de la celda
			float p_origen_x = x - (grid.U(x, y) * delta_time);
			float p_origen_y = y - (grid.V(x, y) * delta_time);

			// Proteccion para no salirse de la malla
			p_origen_x = std::max(0.0f, std::min(p_origen_x, g_size - 1.001f));
			p_origen_y = std::max(0.0f, std::min(p_origen_y, g_size - 1.001f));

			// celdas que rodean mi punto
			int x_left = static_cast<int>(p_origen_x);
			int y_up = static_cast<int>(p_origen_y);
			int x_right = x_left + 1;
			int y_down = y_up + 1;

			// Calculando cuanto nos alejamos de (x_left, y_up)
			float dif_x = p_origen_x - x_left;
			float dif_y = p_origen_y - y_up;

			// Mezcla en x y luego en y
			float arriba = (1 - dif_x) * density0[grid.index(x_left, y_up)] +
							  (dif_x * density0[grid.index(x_right, y_up)]);

			float abajo = (1 - dif_x) * density0[grid.index(x_left, y_down)] +
							  (dif_x * density0[grid.index(x_right, y_down)]);

			grid.Density(x, y) = ((1 - dif_y) * arriba) + (dif_y * abajo);

		} // for X
	} // for Y

} // adveccion
