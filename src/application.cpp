#include <iostream>

#include <SFML/System/Time.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window/Mouse.hpp>

#include "../include/grid.hpp"
#include "../include/renderer.hpp"
#include "../include/application.hpp"
#include "../include/solver.hpp"

void main_loop(sf::RenderWindow& window){


	sf::Clock clock;

	// Preparacion	
	Grid grid(64);


	// ponemos u = 1 en todas las celdas	
	for (int i = 0; i < grid.get_size()*grid.get_size(); i++){
		grid.u.at(i) = (1.f);
	}



	// hacemos un cuadrado de 5x5 con d = 1
	int x0 = 5; // columna
	int y0 = 30; // fila
	for (int i = y0; i < y0 + 5; i++){
		for (int j = x0; j < x0 + 5; j++){
			grid.Density(j, i) = 1.0f;
		}
	}


	Renderer renderer(window, sf::Vector2f(10.0f, 10.0f), 20.f, grid.get_size());

	// main loop
	while(window.isOpen()){

		sf::Event event;
		while(window.pollEvent(event)){
			if(event.type == sf::Event::Closed){
				window.close();
			}
		}


		// obteniendo delta time (dt)
		sf::Time time1 = clock.getElapsedTime();
		float dt = time1.asSeconds();
		//std::cout << "Tiempo: " << dt << std::endl;
		clock.restart();


		// Calculamos la adveccion
		solver::advection(grid, dt);

		// Actualizamos los valores de como se deben mostrar las cosas
		//  en pantalla
		renderer.update(grid);

		window.clear();

		renderer.draw_field(window, grid);
		//renderer.draw_grid(window, grid);

		window.display();
	}

}
