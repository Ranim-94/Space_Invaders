

#include "Entery_Point.h"

#include "framework/Application.h"

int main(){

	ly::Application* app = Get_Application();

	/*
	 * Get_Application() is implemented in some game project
	 * 	- it returns an pointer to an object of some sub_class
	 *
	 * 	- However, we store it as "Application*" (so the base class)
	 * 		- we can doe that since every child class is a parent class
	 * 			(polymorphism)
	 * 		- Read "Entry_Point.md" to understand more the architecture concept
	 *
	 * */


	app->run();

	delete app;


} // End main()
