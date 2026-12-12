/*
 * File:   application.c
 * Author: Muhammed Ibrahim
 *
 * Created on November 4, 2026, 5:47 PM
 */
/*=================================================================================================*/
#include "application.h"
/*=================================================================================================*/

Std_ReturnType ret = E_NOT_OK;

const uint8 customChar[] = {
  0x0E,
  0x0A,
  0x11,
  0x11,
  0x11,
  0x11,
  0x1F,
  0x00
};

int main()
{
    application_initialize();
    
    while (1){
        ret = lcd_8bit_send_custom_char(&lcd_2,1, 20, customChar, 0);
        ret = lcd_4bit_send_custom_char(&lcd_1,1, 20, customChar, 0);
    }
    return (EXIT_SUCCESS);
}

void application_initialize(void)
{
   ecu_layer_initialize();
}

