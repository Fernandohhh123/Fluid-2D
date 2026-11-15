#ifndef _RENDERER_HPP_
#define _RENDERER_HPP_

#include <SFML/Graphics.hpp>

#include "grid.hpp"

class Renderer{
private:
    unsigned int grid_size;

public:
    Renderer(unsigned int grid_size);

    /* Funcion para dibujar la malla, la malla, pero no las celdas */
    void draw_grid(sf::RenderWindow& window, const Grid& grid);

    /* Esta funcion devuelve el tamaño de la malla en pixeles.
       Recibe la altura en pixeles de la ventana para ajustar el tamaño.
       A la malla se le resta un 20% de su tamaño en pixeles, esto para dejar un borde
        superior e inferior entre la malla y el borde de la ventana.
    */
    unsigned int get_grid_size(unsigned int height);
};

#endif //_RENDERER_HPP_