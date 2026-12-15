#ifndef _RENDERER_HPP_
#define _RENDERER_HPP_

#include <SFML/Graphics.hpp>

#include "grid.hpp"

class Renderer{
private:

    sf::Vector2f px_render_area_size;
    sf::Vector2f render_area_position;
 
    // Vector para guardar el color de las celdas segun los datos de cell en Grid
    sf::VertexArray ver_arr;
    float px_cell_size;

	/* A la malla se le resta el margen*2 de su tamaño en pixeles, esto para dejar un borde
        superior e inferior entre la malla y el borde de la ventana.
        Ejemplo: si el margen es de 20px, su reduccion de tamaño sera de 40px, 20 por cada lado.*/
    float px_render_area_margin;


	void setup_cells_position(unsigned int grid_size_x, unsigned int grid_size_y);

public:
    Renderer(sf::RenderWindow &window, sf::Vector2f position, float margin, unsigned int grid_size_x, unsigned int grid_size_y);

    /* Funcion para dibujar la malla, la malla, pero no las celdas */
    void draw_grid(sf::RenderWindow& window, const Grid& grid);
    void draw_cell(sf::RenderWindow& window, sf::Vector2f position, float cell_size, sf::Color color);
    void set_grid_margin(float _margin_);
    void set_grid_position(sf::Vector2f position);
	void update(const Grid& grid);
	void draw_field (sf::RenderWindow &window);
    void draw_layout (sf::RenderWindow &window);
};

#endif //_RENDERER_HPP_
