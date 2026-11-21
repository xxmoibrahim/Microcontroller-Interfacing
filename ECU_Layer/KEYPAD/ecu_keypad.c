/* 
 * File:   ecu_keypad.c
 * Author: Mohamed Ibrahim
 *
 * Created on November 4, 2026, 6:34 PM
 */

#include "ecu_keypad.h"

static const uint8 btn_values[ECU_KEYPAD_ROWS][ECU_KEYPAD_COLUMNS] = {
                                                        {'7' , '8' , '9' , '/'},
                                                        {'4' , '5' , '6' , '*'},
                                                        {'1' , '2' , '3' , '-'},
                                                        {'#' , '0' , '=' , '+'},
                                                    };

Std_ReturnType keypad_initialize(const keypad_t * _keypad){
    Std_ReturnType ret = E_OK;
    uint8 rows_counter = 0 ;
    uint8 columns_counter = 0 ;
    if(NULL == _keypad){
        ret = E_NOT_OK;
    }
    else{
        for(rows_counter = 0 ;rows_counter < ECU_KEYPAD_ROWS ; rows_counter++){
            ret = gpio_pin_initialize(&(_keypad->keypad_rows_pins[rows_counter])); // OUTPUT 
        }
        for(columns_counter = 0 ;columns_counter < ECU_KEYPAD_COLUMNS ; columns_counter++){
            ret = gpio_pin_direction_initialize(&(_keypad->keypad_columns_pins[columns_counter])); // INPUT
        }
        
    }    
    return ret ;
}


Std_ReturnType keypad_get_value(const keypad_t * _keypad, uint8 * value){
    Std_ReturnType ret = E_OK;
    uint8 rows_counter = 0 ;
    uint8 columns_counter = 0 ;  
    uint8 i = 0;
    logic_t _logic = GPIO_LOW ; 
    if( (NULL == _keypad) || (NULL == value) ){
        ret = E_NOT_OK;
    }
    else{ // Scanning The Matrix
        for(rows_counter = 0 ; rows_counter < ECU_KEYPAD_ROWS ; rows_counter++){
            for (i = 0 ; i < ECU_KEYPAD_ROWS ; i++){
                gpio_pin_write_logic(&(_keypad->keypad_rows_pins[i]), GPIO_LOW);
            }
            gpio_pin_write_logic(&(_keypad->keypad_rows_pins[rows_counter]), GPIO_HIGH);
            __delay_ms(10);
                for(columns_counter = 0 ; columns_counter < ECU_KEYPAD_COLUMNS ; columns_counter++){
                    ret = gpio_pin_read_logic(&(_keypad->keypad_columns_pins[columns_counter]), &_logic);
                    if (GPIO_HIGH == _logic){
                        *value = btn_values[rows_counter][columns_counter];
                        //return ret;
                    }
                }
        }
    }    
    return ret ;
}