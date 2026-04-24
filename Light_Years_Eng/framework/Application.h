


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


		// Adding some private methods as some helpers

		void render_internall(void);

		virtual void render(void);
		// this one is supposed to be written by child classes


	public:
		Application(); // default constructor

		void run(void);

	}; // End class Application


} // End namespace ly









