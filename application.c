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

uint8 number = 0 ;

uint8 value = 0 ;
int main()
{
    application_initialize();
    while (1){
        ret = keypad_get_value(&keypad_1, &value);
    }
    return (EXIT_SUCCESS);
}

void application_initialize(void)
{
   ecu_layer_initialize();
}

