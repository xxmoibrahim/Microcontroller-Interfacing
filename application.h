/* 
 * File:   application.h
 * Author: Mohamed Ibrahim
 *
 * Created on November 4, 2026, 6:41 PM
 */

#ifndef APPLICATION_H
#define	APPLICATION_H



/* ============================================================================================ */

/* Section: Includes */ 

#include "ECU_Layer/ecu_layer_init.h"

/* Section : Macro Declarations */ 

/* Section : Macro Functions Declarations */ 

/* Section : Data Type Declarations */ 
extern chr_lcd_8bit_t lcd_2;
extern chr_lcd_4bit_t lcd_1;
/* Section : Function Prototype */ 
void application_initialize (void);
/* */  /* */

/* ============================================================================================ */


#endif	/* APPLICATION_H */

