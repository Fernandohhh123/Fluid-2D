#include <iostream>

#include <SFML/System/Time.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/Event.hpp>

#include "../include/grid.hpp"
#include "../include/renderer.hpp"
#include "../include/application.hpp"
#include "../include/solver.hpp"

void setup_simulation(Grid &grid){

#ifdef _DEBUG_
	std::cout << "Celdas en X: " << grid.get_size_x() << "\n";
	std::cout << "Celdas en Y: " << grid.get_size_y() << "\n";
	std::cout << "Total de celdas: " << grid.get_total_size() << "\n";
#endif // _DEBUG_

	// ponemos u = 1 en todas las celdas	
	for (unsigned int i = 0; i < grid.get_total_size(); i++){
		grid.u.at(i) = (30.0f);
	}

	// ponemos v 	
	for (unsigned int i = 0; i < grid.get_total_size(); i++){
		grid.v.at(i) = (3.0f);
	}

	for (unsigned int i = 0; i < grid.get_total_size(); i++){
		grid.density.at(i) = (0.0f);
	}

	// hacemos un cuadrado de 5x5 con d = 1
	int x0 = 1; // columna
	int y0 = 1; // fila
	for (int i = y0; i < y0 + 5; i++){
		for (int j = x0; j < x0 + 5; j++){
			grid.Density(j, i) = 2.0f;
		}
	}
}

void main_loop(sf::RenderWindow& window){


	sf::Clock clock;


	// Preparacion	
	Grid grid(230, 180);

	setup_simulation(grid);

	Renderer renderer(window,
					  sf::Vector2f(10.0f, 10.0f),
					  40.f,
					  grid.get_size_x(),
					  grid.get_size_y());

	//- ----------------------------------------------------

#ifdef _DEBUG_
	std::cout << "Entrando al main loop..." << "\n";
#endif // _DEBUG_

	// main loop
	while(window.isOpen()){

		//---------

		// _______/ Procesador de eventos \_______
		sf::Event event;
		while(window.pollEvent(event)){
			if(event.type == sf::Event::Closed){
				window.close();
			}
		}

		// -------------------------------------------

		// ________/ Posible Procesamiento del mouse \________

		//----------------------------------------------------

		// ________/ Procesamiento del teclado \________

		// Para cerrar el programa con ctl + q
		if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Q)) &&
			 sf::Keyboard::isKeyPressed(sf::Keyboard::LControl)){
			window.close();
		} else if(sf::Keyboard::isKeyPressed(sf::Keyboard::R)){
			setup_simulation(grid);
		}

		//______________________________________________
		
		//---------

		// obteniendo delta time (dt)
		sf::Time time1 = clock.getElapsedTime();
		float dt = time1.asSeconds();
		//std::cout << "Tiempo: " << dt << std::endl;
		clock.restart();

		//---------

		// Calculamos los nuevos valores

		// Calculamos la adveccion
		solver::advection(grid, dt);

		// Actualizamos los valores de como se deben mostrar las cosas
		//  en pantalla
		renderer.update(grid);


		// Renderizamos las cosas
		window.clear(sf::Color (30,30,50)); //Limpiamos la pantalla

		// Ponemos en orden las cosas que queremos dibujas
		renderer.draw_field(window);
		//renderer.draw_grid(window, grid);
		//renderer.draw_layout(window);

		// Mostramos las cosas en pantalla
		window.display();

	} // while

} // main_loop
