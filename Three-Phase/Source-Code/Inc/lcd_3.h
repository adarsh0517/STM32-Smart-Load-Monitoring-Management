/*
 * lcd_3.h
 *
 *  Created on: Oct 22, 2025
 *      Author: Adarsh Maurya
 */

#ifndef INC_LCD_3_H_
#define INC_LCD_3_H_
#include "main_3.h"

// LCD pin mapping
#define LCD_RS_GPIO_Port GPIOA
#define LCD_RS_Pin       GPIO_PIN_12

#define LCD_EN_GPIO_Port GPIOA
#define LCD_EN_Pin       GPIO_PIN_15

#define LCD_D4_GPIO_Port GPIOA
#define LCD_D4_Pin       GPIO_PIN_6

#define LCD_D5_GPIO_Port GPIOA
#define LCD_D5_Pin       GPIO_PIN_7

#define LCD_D6_GPIO_Port GPIOB
#define LCD_D6_Pin       GPIO_PIN_0

#define LCD_D7_GPIO_Port GPIOB
#define LCD_D7_Pin       GPIO_PIN_1

#define LCD_BL_GPIO_Port GPIOB
#define LCD_BL_Pin       GPIO_PIN_12

// Functions
void LCD_Init(void);
void LCD_Clear(void);
void LCD_SendString(char *str);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_SendChar(char c);


#endif /* INC_LCD_3_H_ */
