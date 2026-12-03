/*
 * lcd_check.c
 *
 *  Created on: Oct 11, 2025
 *      Author: Adarsh Maurya
 */
/*
 * LCD.c
 *
 *  Created on: Sep 9, 2025
 *      Author: Adarsh Maurya
 */

#include "lcd_3.h"
#include "stm32f1xx_hal.h"

// Small delay
static void LCD_Delay(uint32_t delay)
{
    HAL_Delay(delay);
}

// Pulse Enable pin
static void LCD_Enable(void)
{
    HAL_GPIO_WritePin(LCD_EN_GPIO_Port, LCD_EN_Pin, GPIO_PIN_SET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(LCD_EN_GPIO_Port, LCD_EN_Pin, GPIO_PIN_RESET);
    HAL_Delay(1);
}

// Send 4 bits
static void LCD_Send4Bits(uint8_t data)
{
    HAL_GPIO_WritePin(LCD_D4_GPIO_Port, LCD_D4_Pin, (data >> 0) & 0x01);
    HAL_GPIO_WritePin(LCD_D5_GPIO_Port, LCD_D5_Pin, (data >> 1) & 0x01);
    HAL_GPIO_WritePin(LCD_D6_GPIO_Port, LCD_D6_Pin, (data >> 2) & 0x01);
    HAL_GPIO_WritePin(LCD_D7_GPIO_Port, LCD_D7_Pin, (data >> 3) & 0x01);
    LCD_Enable();
}

// Send command
static void LCD_SendCmd(uint8_t cmd)
{
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);
    LCD_Send4Bits(cmd >> 4);
    LCD_Send4Bits(cmd & 0x0F);
}

// Send data (character)
void LCD_SendChar(char c)
{
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);
    LCD_Send4Bits(c >> 4);
    LCD_Send4Bits(c & 0x0F);
}

// Init sequence
void LCD_Init(void)
{
    HAL_Delay(50);  // Wait for LCD power up

    // --- Initialize in 4-bit mode ---
    LCD_Send4Bits(0x03);
    HAL_Delay(5);
    LCD_Send4Bits(0x03);
    HAL_Delay(1);
    LCD_Send4Bits(0x03);
    LCD_Send4Bits(0x02); // Switch to 4-bit mode

    // --- Function set: 4-bit, 2-line (works for 16x4 too) ---
    LCD_SendCmd(0x28);

    // --- Display control: display ON, cursor OFF, blink OFF ---
    LCD_SendCmd(0x0C);

    // --- Entry mode: increment cursor ---
    LCD_SendCmd(0x06);

    // --- Clear the display ---
    LCD_Clear();

    // --- Turn ON backlight (if connected) ---
    HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_SET);
}


void LCD_Clear(void)
{
    LCD_SendCmd(0x01); // Clear display
    HAL_Delay(2);
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t row_offsets[] = {0x00, 0x40, 0x10, 0x50};
    if (row > 3) row = 3; // limit to 4 rows max
    LCD_SendCmd(0x80 | (col + row_offsets[row]));
}


void LCD_SendString(char *str)
{
    while (*str)
    {
        LCD_SendChar(*str++);
    }
}
