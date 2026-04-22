


#pragma once

#include <SFML/Graphics.hpp>


namespace ly{

	class Application{

	private:

		// object "m_window" of type sf::RenderWindow class
		sf::RenderWindow m_window;

		float m_frame_rate_target;

		// Utility class that measures the elapsed time
		// ref: https://www.sfml-dev.org/documentation/3.1.0/classsf_1_1Clock.html
		sf::Clock m_clock;


	public:
		Application(); // default constructor

		void run(void);

	}; // End class Application


} // End namespace ly









