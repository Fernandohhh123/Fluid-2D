#ifndef _RENDERER_HPP_
#define _RENDERER_HPP_

#include <SFML/Graphics.hpp>

#include "grid.hpp"

class Renderer{
private:

    //float render_area_size;
    sf::Vector2f render_area_position;
    float render_area_margin;

	/* Esta funcion le asigna a grid_size el tamaño de la malla en pixeles.
       Recibe la altura en pixeles de la ventana para ajustar el tamaño.
       A la malla se le resta un 20% de su tamaño en pixeles, esto para dejar un borde
        superior e inferior entre la malla y el borde de la ventana. */
    float calculate_area_size(float height);
	float calculate_cell_size(float grid_size, const Grid& grid);

public:
    Renderer();

    /* Funcion para dibujar la malla, la malla, pero no las celdas */
    void draw_grid(sf::RenderWindow& window, const Grid& grid);
    void draw_grid_area(sf::RenderWindow& window);
    void set_area_position(sf::Vector2f position);
    void set_area_margin(float margin);
    void draw_cell(sf::RenderWindow& window, sf::Vector2f position, float cell_size);
};

#endif //_RENDERER_HPP_
