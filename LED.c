
#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
// LaunchPad.h defines all the indices into the PINCM table

// initialize your LEDs
void LED_Init(void){
    GPIOA->DOE31_0 |= (1<<28) | (1<<27); // Set PA2B and PA27 as outputs
    GPIOA->DOUTCLR31_0 = (1<<28) | (1<<27);
    
}
// data specifies which LED to turn on
void LED_On(uint32_t data){
        GPIOA->DOUTSET31_0 = (1<<28);      // D1 (Player 1)
         GPIOA->DOUTSET31_0 = (1<<27);

}

// data specifies which LED to turn off
void LED_Off(uint32_t data){
     
        GPIOA->DOUTCLR31_0 = (1<<28);      // D1 (Player 1)
         GPIOA->DOUTCLR31_0 = (1<<27);
}

// data specifies which LED to toggle
void LED_Toggle(uint32_t data){
    // write this
    // use DOUTTGL31_0 register so it does not interfere with other GPIO
 
}
