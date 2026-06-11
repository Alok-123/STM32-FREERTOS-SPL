#ifndef __LCD_I2C_H
#define __LCD_I2C_H

#include "stm32f4xx.h"

#define LCD_ADDR 0x27

void LCD_Init(void);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Print(char *str);

#endif