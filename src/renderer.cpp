#include <iostream>

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics.hpp>

#include "../include/renderer.hpp"

Renderer::Renderer() {
	
}

// - - - - - - - - - - - -

void Renderer::draw_grid(sf::RenderWindow& window, const Grid& grid){
	sf::Vector2u w_size = window.getSize();

	float grid_size = calculate_area_size(w_size.y);
	
	float grid_rows = static_cast<float>(grid.get_size());

	float offset = grid_size / grid_rows;
	sf::Vector2f position = render_area_position;

	// Lineas horizontales
	for(int i = 0; i <= grid_rows; i++){
		sf::Vertex vertices [] = {
			// x, y
			sf::Vertex(sf::Vector2f(render_area_position.x, position.y), sf::Color::White),
			sf::Vertex(sf::Vector2f(render_area_position.x + grid_size, position.y), sf::Color::White)
		};
	
		window.draw(vertices, 2, sf::Lines);
		position.y += offset;
	}

	position = render_area_position;
	// Lineas horizontales
	for(int i = 0; i <= grid_rows; i++){
		sf::Vertex vertices [] = {
			// x, y
			sf::Vertex(sf::Vector2f(position.x, render_area_position.y), sf::Color::White),
			sf::Vertex(sf::Vector2f(position.x, render_area_position.y + grid_size), sf::Color::White)
		};
	
		window.draw(vertices, 2, sf::Lines);
		position.x += offset;
	}

	
} // draw_grid

// - - - - - - - - - - - -

float Renderer::calculate_area_size(float height){

	float total_margin = render_area_margin * 2;

    return height - total_margin;
}

// - - - - - - - - - - - -
void Renderer::set_grid_margin(float _margin_){
	render_area_margin = _margin_;
}

//------------------------

void Renderer::draw_cell(sf::RenderWindow& window, sf::Vector2f position, float cell_size, sf::Color color){
	
	sf::Vertex cell_line[] = {
		
		// Linea suerior
		sf::Vertex(sf::Vector2f(position.x, position.y), color),
   		sf::Vertex(sf::Vector2f(position.x + cell_size, position.y), color),

		// Linea izquierda
		sf::Vertex(sf::Vector2f(position.x, position.y), color),
		sf::Vertex(sf::Vector2f(position.x, position.y + cell_size), color),

		// Linea inferior
		sf::Vertex(sf::Vector2f(position.x, position.y + cell_size), color),
		sf::Vertex(sf::Vector2f(position.x + cell_size, position.y + cell_size), color),

		// Linea Derecha
		sf::Vertex(sf::Vector2f(position.x + cell_size, position.y), color),
		sf::Vertex(sf::Vector2f(position.x + cell_size, position.y + cell_size), color)
    
	}; //Vertex

	window.draw(cell_line, 8, sf::Lines);
}

void Renderer::set_grid_position(sf::Vector2f position){
	render_area_position = position;	
}