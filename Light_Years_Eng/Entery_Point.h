

#pragma once

namespace ly{

	class Application;


} // End namespace ly

extern ly::Application* Get_Application(void);



/*
 *- Recall "extern" means that GetApplication() will be defined in other file
 *- 	in other words, "extern" tells the compiler  to look for
 *- 	the body of this function in another .cpp translation unit
 *-
 *- GetApplication():
 *-  it returns an object of type Application*
 *
 * */

