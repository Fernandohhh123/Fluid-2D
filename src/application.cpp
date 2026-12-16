#include <iostream>

#include <SFML/System/Time.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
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
		grid.u.at(i) = (10.0f);
	}

	// ponemos v 	
	for (unsigned int i = 0; i < grid.get_total_size(); i++){
		grid.v.at(i) = (7.0f);
	}

	for (unsigned int i = 0; i < grid.get_total_size(); i++){
		grid.density.at(i) = (0.0f);
	}

	// hacemos un cuadrado de 5x5 con d = 1
	int x0 = 1; // columna
	int y0 = 1; // fila
	for (int i = y0; i < y0 + 1; i++){
		for (int j = x0; j < x0 + 1; j++){
			grid.Density(j, i) = 5.0f;
		}
	}
}

//--------

void main_loop(sf::RenderWindow& window){

	sf::Clock clock;

	// Preparacion	
	Grid grid(64, 40);

	setup_simulation(grid);

	Renderer renderer(window,
					  sf::Vector2f(10.0f, 20.0f),
					  60.f,
					  grid.get_size_x(),
					  grid.get_size_y());

	//---

	sf::Font font;
	// *La ruta es relativa a la ubicación del ejcutable*
	const std::string ruta_fuente = "assets/fonts/Monofonto/monofonto-rg.otf";
	if (!font.loadFromFile(ruta_fuente)){
		std::cerr << "No se pudo cargar la fuente\n";
		exit(EXIT_FAILURE);
	}

#ifdef _DEBUG_
	std::cout << "Fuente cargada: " << ruta_fuente << "\n";
#endif

	sf::Text tex_prueba("Agua de mango", font);
	tex_prueba.setCharacterSize(20);
	tex_prueba.setFillColor(sf::Color::White);
	tex_prueba.setPosition(10.f, 10.f);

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
		//------------------------------------

		// --- Calculamos los nuevos valores ---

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
		window.draw(tex_prueba);

		// Mostramos las cosas en pantalla
		window.display();

	} // while

} // main_loop
