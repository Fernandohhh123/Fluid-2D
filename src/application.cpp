#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window/Mouse.hpp>

#include "../include/grid.hpp"
#include "../include/renderer.hpp"
#include "../include/application.hpp"

void main_loop(sf::RenderWindow& window){

	Grid grid(4);
	Renderer renderer;
	renderer.set_grid_margin(50.f);
	renderer.set_grid_position(sf::Vector2f(80, 10));

	while(window.isOpen()){
		window.clear();

		renderer.draw_grid(window, grid);

		sf::Event event;
		while(window.pollEvent(event)){
			if(event.type == sf::Event::Closed){
				window.close();
			}
		}

		window.display();
	}

}
