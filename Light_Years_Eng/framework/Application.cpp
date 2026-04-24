


#include "../framework/Application.h"

#include <iostream>



namespace ly {

	Application::Application():
	m_window{sf::VideoMode({1024,600}),"Light Years"},
	m_frame_rate_target{60.f}
	{


	} // End Application() default constructor





void Application::run(void){

	/* Until now in run()
	 * - we render some shapes (rectangle,circles,...)
	 *
	 * - the rendering is done at a specific frame rate
	 *
	 * */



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

    		// rendering some things
    		this->render_internall();

    		// eliminate delta time
    		accum_time -= target_delta_time;


    	}// End if(checking time)


    } // End outer while() window is Open

} // End run()


void Application::render_internall(){

	/*
	 * this is a template function , not a from a feature point of view
	 * but a programming pattern
	 *
	 * That is, we set up what we want to do before and after
	 * a "step", and this "step" will be taken by our client
	 * where the "step" is some kind of virtual function overwritten
	 * by our client
	 *
	 * So the "step" we should not pay so much attention, but we should take
	 * care about the setup done before and after the "step"
	 *
	 * */

	// clear content previous frame before start drawing
	this->m_window.clear();

	// start drawing shapes: example a rectangle
	this->render();


	// display the content after finish drawing
	this->m_window.display();


} // End render_internall()


void Application::render(void){


	sf::RectangleShape rect{sf::Vector2f{100,100}};

	// coloring the shape
	rect.setFillColor(sf::Color::Green);

	// set the position with respect to the window
	rect.setPosition(this->m_window.getSize().x/2.f,
			this->m_window.getSize().y/2.f);


	this->m_window.draw(rect);


} // End render()



} // End namespace ly
