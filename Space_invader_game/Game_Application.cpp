


#include "Game_Application.h"



ly::Application* Get_Application(void){

	return new ly::Game_App{};

/*
 *
 * Notice that Get_Application() retunrn a pointer to object
 * of type Applicaiton*, which is a class
 *
 * - However, Get_Application() return an object of type "Game_App",
 * which is a subclass of "Application"
 * 	- recall that this know as polymorphism, where the child class
 * 	is treated as a parent class
 *
 *
 *
 * */


} // End GetApplication()


namespace ly{


} // End namespace ly

