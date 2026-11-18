#include <iostream>
#include <SFML/Graphics/RenderWindow.hpp>

#include "../include/renderer.hpp"

Renderer::Renderer() {

}

void Renderer::draw_grid(sf::RenderWindow& window, const Grid& grid){
	sf::Vector2u w_size = window.getSize();

	unsigned int grid_size = calculate_grid_size(w_size.y);

	//calculando el tamanno de cada celda
	unsigned int cell_size = calculate_cell_size(w_size.y, grid);

	sf::Vertex line[] = {
        sf::Vertex(sf::Vector2f(100.f, 100.f), sf::Color::White),
        sf::Vertex(sf::Vector2f(130.f, 500.f), sf::Color::White)
    };

    window.draw(line, 2, sf::Lines);
}

unsigned int Renderer::calculate_grid_size(unsigned int height){

    unsigned int percentage = 20;
    
    percentage = percentage * height;
    percentage = percentage / 100;
    
    return height - percentage;
}

unsigned int Renderer::calculate_cell_size(unsigned int grid_size, const Grid& grid){
	return grid_size / grid.get_rows();
}
