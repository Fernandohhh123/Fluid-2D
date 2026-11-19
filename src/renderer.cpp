#include <iostream>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics.hpp>

#include "../include/renderer.hpp"

Renderer::Renderer() {

}

// - - - - - - - - - - - -

void Renderer::draw_grid(sf::RenderWindow& window, const Grid& grid){
	sf::Vector2u w_size = window.getSize();

	float area_size = calculate_area_size(static_cast<float>(w_size.y));

	//calculando el tamanno de cada celda
	float cell_size = calculate_cell_size(area_size, grid);

	sf::Vector2f offset = render_area_position;

	for(int i = 1; i <= grid.get_rows(); i++){
		for(int j = 1; j <= grid.get_columns(); j++){

			draw_cell(window, offset, cell_size);

			offset.x = offset.x + cell_size;

		} //for

		offset.x = render_area_position.x;
		offset.y = offset.y + cell_size;
	
	} // for
} // draw_grid

// - - - - - - - - - - - -

float Renderer::calculate_area_size(float height){

	float total_margin = render_area_margin * 2;

    return height - total_margin;
}

// - - - - - - - - - - - -

float Renderer::calculate_cell_size(float grid_size, const Grid& grid){
	return grid_size / static_cast<float>(grid.get_rows());
}

// - - - - - - - - - - - -

// Esta funcion dibuja el area que ocupa la malla en su representacion visual
void Renderer::draw_grid_area(sf::RenderWindow& window){
	
	sf::Vector2u w_size = window.getSize();

	float window_height = calculate_area_size(static_cast<float>(w_size.y));
	
	sf::RectangleShape grid_area (sf::Vector2f(window_height, window_height));
	
	grid_area.setPosition(render_area_position);
	grid_area.setFillColor(sf::Color::Blue);

	window.draw(grid_area);
}

// - - - - - - - - - - - -

void Renderer::set_area_position(sf::Vector2f position){
	render_area_position = position;
}

// - - - - - - - - - - - -

void Renderer::set_area_margin(float margin){
	render_area_margin = margin;
}

// - - - - - - - - - - - -

void Renderer::draw_cell(sf::RenderWindow& window, sf::Vector2f position, float cell_size){
	
	sf::Vertex cell_line[] = {
		
		// Linea suerior
		sf::Vertex(sf::Vector2f(position.x, position.y), sf::Color::White),
   		sf::Vertex(sf::Vector2f(position.x + cell_size, position.y), sf::Color::White),

		// Linea izquierda
		sf::Vertex(sf::Vector2f(position.x, position.y), sf::Color::White),
		sf::Vertex(sf::Vector2f(position.x, position.y + cell_size), sf::Color::White),

		// Linea inferior
		sf::Vertex(sf::Vector2f(position.x, position.y + cell_size), sf::Color::White),
		sf::Vertex(sf::Vector2f(position.x + cell_size, position.y + cell_size), sf::Color::White),

		// Linea Derecha
		sf::Vertex(sf::Vector2f(position.x + cell_size, position.y), sf::Color::White),
		sf::Vertex(sf::Vector2f(position.x + cell_size, position.y + cell_size), sf::Color::White)
    
	}; //Vertex

	window.draw(cell_line, 8, sf::Lines);
}
