#include <iostream>
#include <algorithm>

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Vertex.hpp>

#include "../include/renderer.hpp"

Renderer::Renderer(sf::RenderWindow &window,
					sf::Vector2f position,
					float margin,
					int grid_size):
					render_area_margin(margin * 2),
					render_area_position(position),
					ver_arr(sf::Quads, grid_size*grid_size*4)
					{
	sf::Vector2u w_size = window.getSize();
	render_area_size = w_size.y - render_area_margin;
	px_cell_size = render_area_size / static_cast<float>(grid_size);

	setup_cells_position(grid_size);
}

// - - - - - - - - - - - -

void Renderer::draw_grid(sf::RenderWindow& window, const Grid& grid){
	sf::Vector2u w_size = window.getSize();

	float grid_size = render_area_size; 	

	float offset = grid_size / static_cast<float>(grid.get_size());
	sf::Vector2f position = render_area_position;

	// Lineas horizontales
	for(int i = 0; i <= grid.get_size(); i++){
		sf::Vertex vertices [] = {
			// x, y
			sf::Vertex(sf::Vector2f(render_area_position.x, position.y), sf::Color::White),
			sf::Vertex(sf::Vector2f(render_area_position.x + grid_size, position.y), sf::Color::White)
		};
	
		window.draw(vertices, 2, sf::Lines);
		position.y += offset;
	}

	position = render_area_position;
	// Lineas verticales
	for(int i = 0; i <= grid.get_size(); i++){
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

//- - - - - - - - - - - - - - - - - - - - - - - -

void Renderer::update(const Grid& grid){
	// Tamaño de la cuadricula
	int g_size = grid.get_size();

	for (int i = 0; i < grid.get_size() * grid.get_size(); i++){
		float value = std::min(std::max(grid.u[i], 0.0f), 1.0f);
		uint8_t c = static_cast<uint8_t>(value * 255);

		sf::Color color(c, c, 200);
		sf::Vertex* cuadrado = &ver_arr[i * 4];
		cuadrado[0].color = cuadrado[1].color = cuadrado[2].color = cuadrado[3].color = color;
	}
}

//-- - -- - -- - -- - -- - -- - -- - -- - -- - -- - -- -

void Renderer::draw_field (sf::RenderWindow& window, const Grid& grid){
	// conocer la posicion de la malla
	// conocer el tamaño de cada celda
	// dibujar las celdas segun la informacion que actualizo renderer en update

	window.draw(ver_arr);
	
} //draw_field

//-- -- -- -- -- -- - -- - -- - -- - -- - -- - -- - -- - -- - -- - - - -

void Renderer::setup_cells_position(int grid_size){

	sf::Vector2f offset = render_area_position;

	int counter = 0;

	for(int i = 0; i < grid_size * grid_size; i++){
		sf::Vertex* esquinas = &ver_arr[i*4];
		esquinas[0].position = sf::Vector2f(offset.x, offset.y);
		esquinas[1].position = sf::Vector2f(offset.x + px_cell_size, offset.y);
		esquinas[2].position = sf::Vector2f(offset.x + px_cell_size, offset.y + px_cell_size);
		esquinas[3].position = sf::Vector2f(offset.x, offset.y + px_cell_size);

		++counter;

		if(counter >= grid_size){
			offset.x = render_area_position.x;
			offset.y += px_cell_size;
			counter = 0;
		} else{
			offset.x += px_cell_size;
		}
	}
}
