/* 
 * File:   ecu_chr_lcd.c
 * Author: Mohamed Ibrahim
 *
 * Created on November 4, 2026, 6:34 PM
 */

#include "ecu_chr_lcd.h"

static Std_ReturnType lcd_send_4bits(const chr_lcd_4bit_t *lcd, uint8 _data_command);
static Std_ReturnType lcd_4bit_send_enable_signal(const chr_lcd_4bit_t *lcd);
static Std_ReturnType lcd_8bit_send_enable_signal(const chr_lcd_8bit_t *lcd);
static Std_ReturnType lcd_8bit_set_cursor(const chr_lcd_8bit_t *lcd, uint8 row, uint8 column);
static Std_ReturnType lcd_4bit_set_cursor(const chr_lcd_4bit_t *lcd, uint8 row, uint8 column);

Std_ReturnType lcd_4bit_initialize(const chr_lcd_4bit_t *lcd){
    Std_ReturnType ret = E_OK;
    uint8 l_data_pins_counter = 0 ; 
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        ret = gpio_pin_initialize(&(lcd->lcd_rs));
        ret = gpio_pin_initialize(&(lcd->lcd_en));
        for(l_data_pins_counter = 0 ; l_data_pins_counter < 4 ; l_data_pins_counter++){
            ret = gpio_pin_initialize(&(lcd->lcd_data[l_data_pins_counter]));
        }
        __delay_ms(20);
        ret = lcd_4bit_send_command(lcd, _LCD_8BIT_MODE_2_LINE);
        __delay_ms(5);
        ret = lcd_4bit_send_command(lcd, _LCD_8BIT_MODE_2_LINE);
        __delay_us(150);
        ret = lcd_4bit_send_command(lcd, _LCD_8BIT_MODE_2_LINE);
        ret = lcd_4bit_send_command(lcd, _LCD_CLEAR);
        ret = lcd_4bit_send_command(lcd, _LCD_RETURN_HOME);
        ret = lcd_4bit_send_command(lcd, _LCD_ENTRY_MODE);
        ret = lcd_4bit_send_command(lcd, _LCD_CURSOR_OFF_DISPLAY_ON);
        ret = lcd_4bit_send_command(lcd, _LCD_4BIT_MODE_2_LINE);    
        ret = lcd_4bit_send_command(lcd, _LCD_DDRAM_START);         // Just Validation           
    }    
    return ret ;
}


Std_ReturnType lcd_4bit_send_command(const chr_lcd_4bit_t *lcd, uint8 command){
    Std_ReturnType ret = E_OK;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        ret = gpio_pin_write_logic(&(lcd->lcd_rs), GPIO_LOW);  // CLEAR RS TO SEND COMMANDS 
        ret = lcd_send_4bits(lcd, command >> 4);               // SHIFT DATA TO GET HIGH NIBBLE
        ret = lcd_4bit_send_enable_signal(lcd);                // ENABLE SIGNAL
        ret = lcd_send_4bits(lcd, command);                    // SEND LOW NIBBLE
        ret = lcd_4bit_send_enable_signal(lcd);                // ENABLE SIGNAL        
    }    
    return ret ;
}


Std_ReturnType lcd_4bit_send_char_data(const chr_lcd_4bit_t *lcd, uint8 data){
    Std_ReturnType ret = E_OK;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        ret = gpio_pin_write_logic(&(lcd->lcd_rs), GPIO_HIGH);  // SET RS TO SEND DATA 
        ret = lcd_send_4bits(lcd, data >> 4);                   // SHIFT DATA TO GET HIGH NIBBLE
        ret = lcd_4bit_send_enable_signal(lcd);                 // ENABLE SIGNAL
        ret = lcd_send_4bits(lcd, data);                        // SEND LOW NIBBLE
        ret = lcd_4bit_send_enable_signal(lcd);                 // ENABLE SIGNAL   
    }    
    return ret ;
}


Std_ReturnType lcd_4bit_send_char_data_pos(const chr_lcd_4bit_t *lcd, uint8 row, uint8 column, uint8 data){
    Std_ReturnType ret = E_OK;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        ret = lcd_4bit_set_cursor(lcd , row, column);
        ret = lcd_4bit_send_char_data(lcd, data);        
    }    
    return ret ;
}


Std_ReturnType lcd_4bit_send_string(const chr_lcd_4bit_t *lcd, uint8 *str){
    Std_ReturnType ret = E_OK;
    if( (NULL == lcd) || (NULL == str) ){
        ret = E_NOT_OK;
    }
    else{ 
        while(*str){
            ret = lcd_4bit_send_char_data(lcd, *str++);
        }
    }    
    return ret ;
}


Std_ReturnType lcd_4bit_send_string_pos(const chr_lcd_4bit_t *lcd, uint8 row, uint8 column, uint8 *str){
    Std_ReturnType ret = E_OK;
    if( (NULL == lcd) || (NULL == str) ){
        ret = E_NOT_OK;
    }
    else{ 
        ret = lcd_4bit_set_cursor(lcd , row, column);
        while(*str){
            ret = lcd_4bit_send_char_data(lcd, *str++);
        }
    }    
    return ret ;
}


Std_ReturnType lcd_4bit_send_custom_char(const chr_lcd_4bit_t *lcd, uint8 row, uint8 column, const uint8 _char[], uint8 mem_pos){
    Std_ReturnType ret = E_OK;
    uint8 l_lcd_counter = 0;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        ret = lcd_4bit_send_command(lcd, (_LCD_CGRAM_START + (mem_pos * 8)) );
        for (l_lcd_counter = 0 ; l_lcd_counter < 8 ; l_lcd_counter++ ) {
            ret = lcd_4bit_send_char_data(lcd, _char[l_lcd_counter]);
        }
        ret = lcd_4bit_send_char_data_pos(lcd , row , column , mem_pos);
    }    
    return ret ;
}

/*====================================================================================================================================*/

Std_ReturnType lcd_8bit_initialize(const chr_lcd_8bit_t *lcd){
    Std_ReturnType ret = E_OK;
    uint8 l_data_pins_counter = 0;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        ret = gpio_pin_initialize(&(lcd->lcd_rs));
        ret = gpio_pin_initialize(&(lcd->lcd_en));
        for(l_data_pins_counter = 0 ; l_data_pins_counter < 8 ; l_data_pins_counter++){
            ret = gpio_pin_initialize(&(lcd->lcd_data[l_data_pins_counter]));
        }
        __delay_ms(20);
        ret = lcd_8bit_send_command(lcd, _LCD_8BIT_MODE_2_LINE);
        __delay_ms(5);
        ret = lcd_8bit_send_command(lcd, _LCD_8BIT_MODE_2_LINE);
        __delay_us(150);
        ret = lcd_8bit_send_command(lcd, _LCD_8BIT_MODE_2_LINE);
        ret = lcd_8bit_send_command(lcd, _LCD_CLEAR);
        ret = lcd_8bit_send_command(lcd, _LCD_RETURN_HOME);
        ret = lcd_8bit_send_command(lcd, _LCD_ENTRY_MODE);
        ret = lcd_8bit_send_command(lcd, _LCD_CURSOR_OFF_DISPLAY_ON);
        ret = lcd_8bit_send_command(lcd, _LCD_8BIT_MODE_2_LINE); // Just Validation
        ret = lcd_8bit_send_command(lcd, _LCD_DDRAM_START); // Just Validation 
    }    
    return ret ;
}


Std_ReturnType lcd_8bit_send_command(const chr_lcd_8bit_t *lcd, uint8 command){
    Std_ReturnType ret = E_OK;
    uint8 l_pin_counter = 0;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        ret = gpio_pin_write_logic(&(lcd->lcd_rs), GPIO_LOW);               // CLEAR RS TO SEND COMMANDS 
        for(l_pin_counter = 0 ; l_pin_counter < 8 ; l_pin_counter++){       // SEND DATA 
            ret = gpio_pin_write_logic(&(lcd->lcd_data[l_pin_counter]), (command >> l_pin_counter) & (uint8)(0x01) );
        }                   
        ret = lcd_8bit_send_enable_signal(lcd);                              // ENABLE SIGNAL
    }    
    return ret ;
}


Std_ReturnType lcd_8bit_send_char_data(const chr_lcd_8bit_t *lcd, uint8 data){
    Std_ReturnType ret = E_OK;
    uint8 l_pin_counter = 0;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        ret = gpio_pin_write_logic(&(lcd->lcd_rs), GPIO_HIGH);              // SET RS TO SEND DATA 
        for(l_pin_counter = 0 ; l_pin_counter < 8 ; l_pin_counter++){       // SEND DATA 
            ret = gpio_pin_write_logic(&(lcd->lcd_data[l_pin_counter]), (data >> l_pin_counter) & (uint8)(0x01) );
        }                        
        ret = lcd_8bit_send_enable_signal(lcd);                               // ENABLE SIGNAL
    }    
    return ret ;
}


Std_ReturnType lcd_8bit_send_char_data_pos(const chr_lcd_8bit_t *lcd, uint8 row, uint8 column, uint8 data){
    Std_ReturnType ret = E_OK;
    if( (NULL == lcd) ){ 
        ret = E_NOT_OK;
    }
    else{ 
        ret = lcd_8bit_set_cursor(lcd , row, column);
        ret = lcd_8bit_send_char_data(lcd, data);
    }    
    return ret ;
}


Std_ReturnType lcd_8bit_send_string(const chr_lcd_8bit_t *lcd,uint8 *str){
    Std_ReturnType ret = E_OK;
    if( ( NULL == lcd || (NULL == str)) ){
        ret = E_NOT_OK;
    }
    else{ 
        while(*str){
            ret = lcd_8bit_send_char_data(lcd, *str++);
        }
    }    
    return ret ;
}


Std_ReturnType lcd_8bit_send_string_pos(const chr_lcd_8bit_t *lcd, uint8 row, uint8 column,uint8 *str){
    Std_ReturnType ret = E_OK;
    if( (NULL == lcd) || (NULL == str) ){
        ret = E_NOT_OK;
    }
    else{
        ret = lcd_8bit_set_cursor(lcd , row, column);
        while(*str){
            ret = lcd_8bit_send_char_data(lcd, *str++);
        }
    }    
    return ret ;
}


Std_ReturnType lcd_8bit_send_custom_char(const chr_lcd_8bit_t *lcd, uint8 row, uint8 column, const uint8 _char[], uint8 mem_pos){
    Std_ReturnType ret = E_OK;
    uint8 l_lcd_counter = 0 ;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        ret = lcd_8bit_send_command(lcd, (_LCD_CGRAM_START + (mem_pos * 8)) );
        for (l_lcd_counter = 0 ; l_lcd_counter < 8 ; l_lcd_counter++ ) {
            ret = lcd_8bit_send_char_data(lcd, _char[l_lcd_counter]);
        }
        ret = lcd_8bit_send_char_data_pos(lcd , row , column , mem_pos);
    }    
    return ret ;
}


/*====================================================================================================================================*/
Std_ReturnType convert_uint8_to_string(uint8 value, uint8 *str){
    Std_ReturnType ret = E_OK;
    if( (NULL == str) ){
        ret = E_NOT_OK;
    }
    else{ 
        memset(str, '\0' , 4);
        sprintf(str, "%i", value);
    }    
    return ret ;    
}


Std_ReturnType convert_uint16_to_string(uint16 value, uint8 *str){
    Std_ReturnType ret = E_OK;
    if( (NULL == str) ){
        ret = E_NOT_OK;
    }
    else{ 
        memset(str, '\0' , 6);
        sprintf(str, "%i", value);
    }    
    return ret ;    
}


Std_ReturnType convert_uint32_to_string(uint32 value, uint8 *str){
    Std_ReturnType ret = E_OK;
    if( (NULL == str) ){
        ret = E_NOT_OK;
    }
    else{ 
        memset(str, '\0' , 11);
        sprintf(str, "%i", value);
    }    
    return ret ;    
}

static Std_ReturnType lcd_send_4bits(const chr_lcd_4bit_t *lcd, uint8 _data_command){
    Std_ReturnType ret = E_OK;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{
        ret = gpio_pin_write_logic(&(lcd->lcd_data[0]), (_data_command >> 0) & (uint8)(0x01) );
        ret = gpio_pin_write_logic(&(lcd->lcd_data[1]), (_data_command >> 1) & (uint8)(0x01) );
        ret = gpio_pin_write_logic(&(lcd->lcd_data[2]), (_data_command >> 2) & (uint8)(0x01) );
        ret = gpio_pin_write_logic(&(lcd->lcd_data[3]), (_data_command >> 3) & (uint8)(0x01) );
    }    
    return ret ;      
}

static Std_ReturnType lcd_4bit_send_enable_signal(const chr_lcd_4bit_t *lcd){
    Std_ReturnType ret = E_OK;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        ret = gpio_pin_write_logic(&(lcd->lcd_en), GPIO_HIGH);
        __delay_us(5);
        ret = gpio_pin_write_logic(&(lcd->lcd_en), GPIO_LOW);
    }    
    return ret ;
}

static Std_ReturnType lcd_8bit_send_enable_signal(const chr_lcd_8bit_t *lcd){
    Std_ReturnType ret = E_OK;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        ret = gpio_pin_write_logic(&(lcd->lcd_en), GPIO_HIGH);
        __delay_us(5);
        ret = gpio_pin_write_logic(&(lcd->lcd_en), GPIO_LOW);    
    }    
    return ret ;
}

static Std_ReturnType lcd_8bit_set_cursor(const chr_lcd_8bit_t *lcd, uint8 row, uint8 column){
    Std_ReturnType ret = E_OK;
    column--;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        switch(row){
            case ROW1 : 
                ret = lcd_8bit_send_command(lcd, (_LCD_DDRAM_START + column));
                break;
            case ROW2 :
                ret = lcd_8bit_send_command(lcd, (_LCD_DDRAM_START + 0x40 + column));
                break;   
            case ROW3 :
                ret = lcd_8bit_send_command(lcd, (_LCD_DDRAM_START + 0x14 + column));
                break;
            case ROW4 :
                ret = lcd_8bit_send_command(lcd, (_LCD_DDRAM_START + 0x54 + column));
                break;
            default : ;
        }
    }    
    return ret ;
}

static Std_ReturnType lcd_4bit_set_cursor(const chr_lcd_4bit_t *lcd, uint8 row, uint8 column){
    Std_ReturnType ret = E_OK;
    column--;
    if( (NULL == lcd) ){
        ret = E_NOT_OK;
    }
    else{ 
        switch(row){
            case ROW1 : 
                ret = lcd_4bit_send_command(lcd, (_LCD_DDRAM_START + column));
                break;
            case ROW2 :
                ret = lcd_4bit_send_command(lcd, (_LCD_DDRAM_START + 0x40 + column));
                break;   
            case ROW3 :
                ret = lcd_4bit_send_command(lcd, (_LCD_DDRAM_START + 0x14 + column));
                break;
            case ROW4 :
                ret = lcd_4bit_send_command(lcd, (_LCD_DDRAM_START + 0x54 + column));
                break;
            default : ;
        }
    }    
    return ret ;
}