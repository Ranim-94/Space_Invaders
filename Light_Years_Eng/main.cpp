

#include <iostream>
#include <memory>

#include "core/Application.h"



int main(){

	std::cout<<"Welcome to Space Invader Game in C++"<<std::endl<<std::endl;


	// Instantiating a pointer app
	std::unique_ptr<ly::Application> app =
			std:: make_unique<ly::Application>();

	app->run();


}// End main()
