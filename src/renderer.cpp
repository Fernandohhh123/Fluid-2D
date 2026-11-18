#include <iostream>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics.hpp>

#include "../include/renderer.hpp"

Renderer::Renderer() {

}

void Renderer::draw_grid(sf::RenderWindow& window, const Grid& grid){
	sf::Vector2u w_size = window.getSize();

	float grid_size = calculate_grid_size(static_cast<float>(w_size.y));

	//calculando el tamanno de cada celda
	float cell_size = calculate_cell_size(grid_size, grid);

	float origen = 1;

	float offset_x = origen;
	float offset_y = origen;

	for(int i = 1; i <= grid.get_rows(); i++){
		for(int j = 1; j <= grid.get_columns(); j++){
			// Arreglo para cada linea de la celda
			sf::Vertex cell_line[] = {
				// Linea suerior
        		sf::Vertex(sf::Vector2f(offset_x, offset_y), sf::Color::White),
        		sf::Vertex(sf::Vector2f(offset_x + cell_size, offset_y), sf::Color::White),

				// Linea izquierda
				sf::Vertex(sf::Vector2f(offset_x, offset_y), sf::Color::White),
				sf::Vertex(sf::Vector2f(offset_x, offset_y + cell_size), sf::Color::White),

				// Linea inferior
				sf::Vertex(sf::Vector2f(offset_x, offset_y + cell_size), sf::Color::White),
				sf::Vertex(sf::Vector2f(offset_x + cell_size, offset_y + cell_size), sf::Color::White),

				// Linea Derecha
				sf::Vertex(sf::Vector2f(offset_x + cell_size, offset_y), sf::Color::White),
				sf::Vertex(sf::Vector2f(offset_x + cell_size, offset_y + cell_size), sf::Color::White)
    		}; //Vertex

			window.draw(cell_line, 8, sf::Lines);

			offset_x = offset_x + cell_size;

		} //for

		offset_x = origen;
		offset_y = offset_y + cell_size;
	
	} // for
} // draw_grid

//

float Renderer::calculate_grid_size(float height){

    float percentage = 20;

    percentage = percentage * height;
    percentage = percentage / 100;

    return height - percentage;
}

//

float Renderer::calculate_cell_size(float grid_size, const Grid& grid){
	return grid_size / static_cast<float>(grid.get_rows());
}

// Esta funcion dibuja el area que ocupa la malla en su representacion visual
void Renderer::draw_grid_area(sf::RenderWindow& window){
	
	sf::Vector2u w_size = window.getSize();

	float window_height = calculate_grid_size(static_cast<float>(w_size.y));
	
	sf::RectangleShape grid_area (sf::Vector2f(window_height, window_height));
	
	grid_area.setPosition(sf::Vector2f(0.f, 0.f));
	grid_area.setFillColor(sf::Color::Green);

	window.draw(grid_area);
}
