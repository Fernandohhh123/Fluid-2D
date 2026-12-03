#include <iostream>
#include <SFML/Graphics.hpp>

#include "../include/application.hpp"

int main(
			/*int argc, char* argv[]*/
	    )
{
	sf::RenderWindow window(sf::VideoMode(1280, 720), "Fluid 2D");
	window.setFramerateLimit(60);

	main_loop(window);

	return EXIT_SUCCESS;
}
