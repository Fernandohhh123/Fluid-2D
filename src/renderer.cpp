
#include <SFML/Graphics/RenderWindow.hpp>

#include "../include/renderer.hpp"

Renderer::Renderer(unsigned int grid_size) :
                          grid_size (grid_size){

}

void Renderer::draw_grid(sf::RenderWindow& window, const Grid& grid){
    sf::Vertex line[] = {
        sf::Vertex(sf::Vector2f(100.f, 100.f), sf::Color::White),
        sf::Vertex(sf::Vector2f(100.f, 500.f), sf::Color::White)
    };

    window.draw(line, 2, sf::Lines);
}

unsigned int Renderer::get_grid_size(unsigned int height){

    unsigned int percentage = 20;
    
    percentage = percentage * height;
    percentage = percentage / 100;
    
    return height - percentage;
}