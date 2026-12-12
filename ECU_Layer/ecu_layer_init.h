/* 
 * File:   ecu_layer_init.h
 * Author: Mohamed Ibrahim
 *
 * Created on November 21, 2026, 7:39 PM
 */

#ifndef ECU_LAYER_INIT_H
#define	ECU_LAYER_INIT_H

/* ============================================================================================ */

/* Section: Includes */ 
#include "LED/ecu_led.h"
#include "BUTTON/ecu_button.h"
#include "RELAY/ecu_relay.h"
#include "DC_MOTOR/ecu_dc_motor.h"
#include "7_SEGMENT/ecu_seven_segment.h"
#include "KEYPAD/ecu_keypad.h"
#include "CHR_LCD/ecu_chr_lcd.h"
/* Section : Macro Declarations */ 

/* Section : Macro Functions Declarations */ 

/* Section : Data Type Declarations */ 


/* Section : Function Prototype */ 
void ecu_layer_initialize(void);
/* */  /* */

/* ============================================================================================ */

#endif	/* ECU_LAYER_INIT_H */

