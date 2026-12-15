#include <iostream>
#include <algorithm>

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Vertex.hpp>

#include "../include/renderer.hpp"

Renderer::Renderer(sf::RenderWindow &window,
					sf::Vector2f position,
					float margin,
					unsigned int grid_size_x,
					unsigned int grid_size_y) :
					px_render_area_margin(margin * 2),
					render_area_position(position),
					ver_arr(sf::Quads, grid_size_x*grid_size_y*4)

					{

	sf::Vector2u w_size = window.getSize();

	// Calculamos el tamaño de la malla en Y
	px_render_area_size.y = w_size.y - px_render_area_margin;

	// Calculamos el tamaño de las celdas a partir de Y
	px_cell_size = px_render_area_size.y / static_cast<float>(grid_size_y);

	// Calculamos el tamaño en pixeles de la malla en X a partir de la cantidad
	//  de celdas (no pixeles) que ocupa el eje X
	px_render_area_size.x = px_cell_size * grid_size_x;

	setup_cells_position(grid_size_x, grid_size_y);

} // Constructor de Renderer

// - - - - - - - - - - - -

void Renderer::draw_grid(sf::RenderWindow& window, const Grid& grid){
	
	float px_grid_size_y = px_render_area_size.y;
	float px_grid_size_x = px_render_area_size.x;
	
	// El tamaño de las celdas se calcula con el tamaño de la malla (en pixeles) en Y
	float offset = px_grid_size_y / static_cast<float>(grid.get_size_y());
	sf::Vector2f position = render_area_position;

	// Lineas horizontales (eje Y)
	for(unsigned int i = 0; i <= grid.get_size_y(); i++){
		sf::Vertex vertices [] = {
			// x, y
			sf::Vertex(sf::Vector2f(render_area_position.x, position.y), sf::Color::White),
			sf::Vertex(sf::Vector2f(render_area_position.x + px_grid_size_x, position.y), sf::Color::White)
		};
	
		window.draw(vertices, 2, sf::Lines);
		position.y += offset;
	}

	position = render_area_position;
	// Lineas verticales (eje X)
	for(unsigned int i = 0; i <= grid.get_size_x(); i++){
		sf::Vertex vertices [] = {
			// x, y
			sf::Vertex(sf::Vector2f(position.x, render_area_position.y), sf::Color::White),
			sf::Vertex(sf::Vector2f(position.x, render_area_position.y + px_grid_size_y), sf::Color::White)
		};
	
		window.draw(vertices, 2, sf::Lines);
		position.x += offset;
	}

} // draw_grid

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
	int g_t_size = grid.get_total_size();

	// Resaltando la celocidad del aire
	for (int i = 0; i < g_t_size; i++){
		float value = std::min(std::max(grid.u[i], 0.0f), 1.0f);
		uint8_t c = static_cast<uint8_t>(value * 255);

		sf::Color color(0,0,0);
		sf::Vertex* cuadrado = &ver_arr[i * 4];
		cuadrado[0].color = cuadrado[1].color = cuadrado[2].color = cuadrado[3].color = color;
	}

	// Resaltando la densidad (density)
	for (int i = 0; i < g_t_size; i++){
		float value = std::min(std::max(grid.density[i], 0.0f), 1.0f);
		uint8_t c = static_cast<uint8_t>(value * 255);

		if(c > 0){
			sf::Color color(c, 0, 0);
			sf::Vertex* cuadrado = &ver_arr[i * 4];
			cuadrado[0].color = cuadrado[1].color = cuadrado[2].color = cuadrado[3].color = color;
		}
	}
}

//-- - -- - -- - -- - -- - -- - -- - -- - -- - -- - -- -

void Renderer::draw_field (sf::RenderWindow& window){
	window.draw(ver_arr);
} //draw_field

//-- -- -- -- -- -- - -- - -- - -- - -- - -- - -- - -- - -- - -- - - - -

void Renderer::setup_cells_position(unsigned int grid_size_x, unsigned int grid_size_y) {

	sf::Vector2f offset = render_area_position;

	unsigned int counter = 0;

	for(unsigned int i = 0; i < grid_size_x * grid_size_y; i++){
		sf::Vertex* esquinas = &ver_arr[i*4];
		esquinas[0].position = sf::Vector2f(offset.x, offset.y);
		esquinas[1].position = sf::Vector2f(offset.x + px_cell_size, offset.y);
		esquinas[2].position = sf::Vector2f(offset.x + px_cell_size, offset.y + px_cell_size);
		esquinas[3].position = sf::Vector2f(offset.x, offset.y + px_cell_size);

		++counter;

		if(counter >= grid_size_x){
			offset.x = render_area_position.x;
			offset.y += px_cell_size;
			counter = 0;
		} else{
			offset.x += px_cell_size;
		}
	}
}

void Renderer::draw_layout (sf::RenderWindow &window){
	sf::Vertex esquinas[] = {

		// linea superior
		sf::Vertex(sf::Vector2f(render_area_position.x,
			render_area_position.y),
			sf::Color::White),
		sf::Vertex(sf::Vector2f(render_area_position.x + px_render_area_size.x,
			render_area_position.y),
			sf::Color::White),

		// Linea derecha
		sf::Vertex(sf::Vector2f(render_area_position.x + px_render_area_size.x,
			render_area_position.y),
			sf::Color::White),
		sf::Vertex(sf::Vector2f(render_area_position.x + px_render_area_size.x,
			render_area_position.y + px_render_area_size.y),
			sf::Color::White),

		// linea inferior
		sf::Vertex(sf::Vector2f(render_area_position.x + px_render_area_size.x,
			render_area_position.y + px_render_area_size.y),
			sf::Color::White),
		sf::Vertex(sf::Vector2f(render_area_position.x,
			render_area_position.y + px_render_area_size.y),
			sf::Color::White),

		// linea izquierda
		sf::Vertex(sf::Vector2f(render_area_position.x,
			render_area_position.y + px_render_area_size.y),
			sf::Color::White),
		sf::Vertex(sf::Vector2f(render_area_position.x,
			render_area_position.y),
			sf::Color::White)
	};

	window.draw(esquinas, 8, sf::Lines);
}