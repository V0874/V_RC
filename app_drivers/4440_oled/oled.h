#include <stdint.h>


// basic commands for setting up the display

#define SET_CONTRAST 0x81 // write a function, takes 0x01- 0x07 as an argument to set the contrast // double byte command
#define ENTIRE_DISPLAY_ON_RESET 0xA4
#define ENTIRE_DISPLAY_ON 0xA5 
#define NORMAL_DISPLAY 0xA6
#define INVERSE_DISPLAY 0xA7
#define DISPLAY_OFF 0xAE
#define DISPLAY_ON 0xAF

/*

scrolling commands

write a function for each scrolling commmand, as we don't want to let the user handle this themselves.

we just want to provide a general command table and handle the inner workings ourselves to a degree.

for the contrast function, obviously we will allow an argument to be passed for the contrast, but the rest needs to be handled by the API
since the multi byte commands will quickly become convoluted

also, come back to these and go over how we will handle them from a driver perspective


*/

// continuous horizontal scroll setup

#define RIGHT_HORIZONTAL_SCROLL 0x26 // right horizontal scroll and left horizontal scroll are multi byte commands
#define LEFT_HORIZONTAL_SCROLL 0x27

// continuous vertical and horizontal scroll setup

#define VERTICAL_RIGHT_HORIZONTAL_SCROLL 0x29
#define VERTICAL_LEFT_HORIZONTAL_SCROLL 0x2A

// set vertical scroll area

#define SET_VERTICAL_SCROLL_AREA 0xA3

// addressing settings

#define SET_MEMORY_ADDRESSING_MODE 0x20 // write a function for this for api

/*

lets the user select an addressing mode from this  list:

horizontal addressing mode - 0x00
vertical addressing mode - 0x01
page addressing mode - 0x02 (automatically in page addressing mode upon reset)

*/

/*

page addressing settings: 

need a few functions here - must be set in page addressing mode to use these commands

set lower column start address for page addressing mode - accepts values of 0x00 - 0x0F

set higher column start address for page addressing mode - accepts values of 0x10 - 0x1F

set gddram page start address - accepts values of 0xB0 - 0xB7

*/



#define SET_COLUMN_ADDRESS 0x21

/*

horizontal or vertical addressing settings 

must be in horizontal or vertical addressing mode in order to access this command

this is a multi byte command

you must send the set column address, then subsequently send a column address start range, and end range

accepts values from 0x00 - 0x7F for both column start and end address


*/

#define SET_PAGE_ADDRESS 0x22

/*

must be in horizontal or vertical addressing mode in order to access this command

this is a multi byte command

you must send the set page address, then the page start address, and the page end address

accepts values from 0x00 - 0x07

*/


// hardware configuration commands

// need some functions here

// set display RAM display start line register - accepts values from 0x40 - 0x7F

#define SET_SEGMENT_REMAP_0 0xA0 // column address 0 is mapped to SEG0
#define SET_SEGMENT_REMAP_127 0xA1 // column address 127 is mapped to SEG0

#define SET_MULTIPLEX_RATIO 0xA8 // set multiplex ratio from 16MUX to 64MUX - accepts values from 0x0F - 0x3F

#define SET_COM_OUTPUT_SCAN_NORMAL 0xC0 // normal mode - scan from COM0 to COM[N-1]
#define SET_COM_OUTPUT_SCAN_REMAPPED 0xC8 // remapped mode - scan from COM[N-1] to COM0

#define SET_DISPLAY_OFFSET 0xD3 // set vertical shift by COM - write a function for this - accepts values from 0x00 - 0x3F

#define SET_COM_PINS 0xDA // set com pin configuration - write a function for this - accepts values of 0x02, 0x12, 0x22, 0x32

// timing and driving scheme commands

#define SET_DISPLAY_CLOCK_RATIO_FOSC 0xD5 // sets the clock divide ratio of the display clocks, as well as the oscillator frequency
                                          // these are individual bit fields separated by nibbles
                                          // clock divide ratio is bits 0-3, and oscillator frequency is bits 4-7, and are evaluated as such
                                          // accepts values from 0x01 to 0x0F for each nibble


#define SET_PRE_CHARGE_PERIOD 0xD9 // sets the phase 1 and phase 2 period - these are individual bit fields separated by nibbles
                                   // phase 1 is bits 0-3 and phase 2 is bits 4-7, and are evaluated as such
                                   // accepts values from 0x01 to 0x0F for each nibble

#define SET_VCOM_DESELECT_LEVEL 0xDB // sets the V_COMH deselect level - accepts values 0x00, 0x20, 0x30
                                     // 0x00 - 0.65 x Vcc
                                     // 0x20 - 0.77 x Vcc
                                     // 0x30 - 0.83 x Vcc







