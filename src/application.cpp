#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window/Mouse.hpp>

#include "../include/grid.hpp"
#include "../include/renderer.hpp"
#include "../include/application.hpp"

void main_loop(sf::RenderWindow& window){

	// Preparacion	
	Grid grid(64);
	for (int i = 0; i < grid.get_size(); i++){
		grid.U(i, 1) = 1.0f; // Toda la fila 32 con 1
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

		renderer.update(grid);

		window.clear();
				
		renderer.draw_field(window, grid);
		//renderer.draw_grid(window, grid);
		window.display();
	}

}
