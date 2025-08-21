/*
 * STATE_LOOP.h
 *
 *  Created on: 05-May-2025
 *      Author: Software4
 */
#include "LPC55S16.h"
#ifndef STATE_LOOP_H_
#define STATE_LOOP_H_
extern uint16_t TCF_pressure[4];


#endif /* STATE_LOOP_H_ */


// Class declaration for homemanager.
// It follows the principles of Object-Oriented Programming such as encapsulation, abstraction, and modular design.
class homemanager
{
public:
    // Constructor: This is called when an object of the class is created.
    // It initializes the class member variables to their default values.
    homemanager(); // Constructor declaration

    void home_settings();

    uint8_t sel_GARM;// Public member variable that stores the currently selected garment.// A value of 0 means none is selected, 1 = thigh, 2 = calf, 3 = foot.
    uint16_t TCF_pressure[4];
    uint8_t chamber[4];
    uint8_t  chamber_sel=0;
    uint16_t TCF_MAX_limit[4];
    uint16_t TCF_MIN_limit[4];

private:
    // Private method used internally to initialize the home screen and its UI elements.
    // Not accessible outside the class, supporting encapsulation.
    void initialization();
    void handlekeys();
    uint8_t loop;
    uint8_t g_count;
};

// Declaration of a global object of the homemanager class.
// This allows the rest of the program to interact with the home screen logic through this single instance.
// Follows a singleton-like approach in embedded systems where only one instance manages the screen.
extern homemanager home;



