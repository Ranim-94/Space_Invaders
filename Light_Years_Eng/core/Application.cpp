


#include <iostream>

#include "../core/Application.h"


namespace ly {

	Application::Application():
	m_window{sf::VideoMode({1024,600}),"Light Years"},
	m_frame_rate_target{60.f}
	{


	} // End Application() default constructor





void Application::run(void){


	this->m_clock.restart();
	 

	// variable to measure and store elapsed time
	float accum_time = 0;

	// recall that time = 1/frequency
	// frequency in our case is the frame rate
	float target_delta_time = 1.f/this->m_frame_rate_target;

    while(this->m_window.isOpen()){

    	// instantiate an event
    	sf::Event window_event;

    	// we keep track window_event using polling
    	while(this->m_window.pollEvent(window_event)){

    		// if we hit x on the window
    		if (window_event.type == sf::Event::EventType::Closed)
    			this->m_window.close();


    	} // End inner while() tracking "window_event"


    	// computing time elapsed when the window is opened
    	accum_time += this->m_clock.restart().asSeconds();

    	if(accum_time > target_delta_time){


    		/*
    		   * Logging the "accum_time" in terms of frame rate,
    		   * to see if our "accum_freq_rate" match our
    		   * "m_frame_rate_target"
    		 * */

    		std::cout<<"\t -> Ticking at estimated frame rate "<<
    		    				1.0f/accum_time<<std::endl;

    		// eliminate delta time
    		accum_time -= target_delta_time;





    	}// End if(checking time)


    } // End outer while() window is Open

} // End run()



} // End namespace ly
