



#include "../core/Application.h"


namespace ly {

	Application::Application():
	m_window{sf::VideoMode({1024,600}),"Light Years"}
	{


	} // End Application() default constructor



void Application::run(void){

    while (this->m_window.isOpen()){

    	// instantiate an event
    	sf::Event window_event;

    	// we keep track window_event using polling
    	while(this->m_window.pollEvent(window_event)){

    		// if we hit x on the window
    		if (window_event.type == sf::Event::EventType::Closed)
    			this->m_window.close();


    	} // End inner while() tracking window_event


    } // End outer while() window is Open

} // End run()



} // End namespace ly
