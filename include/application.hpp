#ifndef _APPLICATION_HPP_
#define _APPLICATION_HPP_

#include <SFML/Graphics.hpp>

#include "grid.hpp"

void main_loop(sf::RenderWindow& window);
void setup_simulation(Grid &grid);

#endif // _APPLICATION_HPP_