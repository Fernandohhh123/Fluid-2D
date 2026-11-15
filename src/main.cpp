#include <iostream>
#include <SFML/Graphics.hpp>

#include "../include/grid.hpp"
#include "../include/renderer.hpp"

int main(
			/*int argc, char* argv[]*/
	    )
{


	unsigned int window_height = 720;
	unsigned int window_lenght = 1280;

	// Objeto para dibujar las cosas de nuestro simulador
	Renderer renderer(renderer.get_grid_size(window_height));

	Grid grid(4, 4);
	std::cout << "Tamaño de la malla: " << renderer.get_grid_size(window_height) << std::endl;
	std::cout << "Filas: " << grid.get_rows() << std::endl;
	std::cout << "Columnas: " << grid.get_columns() << std::endl;
	//

	grid.get_cell(3,3).velocity_x = 2.4f;
	//
	const Cell& cell = grid.get_cell(3,3);
	std::cout << "Velocity_x = " << cell.velocity_x << std::endl;

	sf::RenderWindow window(sf::VideoMode(window_lenght, window_height), "Fluid2D");

	
	while(window.isOpen()){
		sf::Event event;

		while(window.pollEvent(event)){
			if(event.type == sf::Event::Closed){
				window.close();
			}
		}


		window.clear();

		renderer.draw_grid(window, grid);

		window.display();
	}

	return 0;
}
