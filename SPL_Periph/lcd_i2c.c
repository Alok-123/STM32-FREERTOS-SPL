#include "lcd_i2c.h"
#include "stm32f4xx_i2c.h"

#define LCD_BACKLIGHT 0x08
#define LCD_ENABLE    0x04
#define LCD_RS        0x01

extern void I2C1_Init(void);

static void DelayMs(uint32_t ms)
{
    volatile uint32_t i,j;

    for(i=0;i<ms;i++)
    {
        for(j=0;j<8000;j++);
    }
}

static void LCD_I2C_Write(uint8_t data)
{
    while(I2C_GetFlagStatus(I2C1, I2C_FLAG_BUSY));

    I2C_GenerateSTART(I2C1, ENABLE);

    while(!I2C_CheckEvent(I2C1,
           I2C_EVENT_MASTER_MODE_SELECT));

    I2C_Send7bitAddress(I2C1,
                        LCD_ADDR<<1,
                        I2C_Direction_Transmitter);

    while(!I2C_CheckEvent(I2C1,
           I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

    I2C_SendData(I2C1, data);

    while(!I2C_CheckEvent(I2C1,
           I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    I2C_GenerateSTOP(I2C1, ENABLE);
}

static void LCD_Pulse(uint8_t data)
{
    LCD_I2C_Write(data | LCD_ENABLE);
    DelayMs(1);

    LCD_I2C_Write(data & ~LCD_ENABLE);
    DelayMs(1);
}

static void LCD_Send4Bit(uint8_t data)
{
    LCD_I2C_Write(data);
    LCD_Pulse(data);
}

static void LCD_SendCmd(uint8_t cmd)
{
    uint8_t high, low;

    high = cmd & 0xF0;
    low  = (cmd << 4) & 0xF0;

    LCD_Send4Bit(high | LCD_BACKLIGHT);
    LCD_Send4Bit(low  | LCD_BACKLIGHT);

    DelayMs(2);
}

static void LCD_SendData(uint8_t data)
{
    uint8_t high, low;

    high = data & 0xF0;
    low  = (data << 4) & 0xF0;

    LCD_Send4Bit(high | LCD_RS | LCD_BACKLIGHT);
    LCD_Send4Bit(low  | LCD_RS | LCD_BACKLIGHT);

    DelayMs(1);
}

void LCD_Init(void)
{
    DelayMs(50);

    LCD_Send4Bit(0x30);
    DelayMs(5);

    LCD_Send4Bit(0x30);
    DelayMs(5);

    LCD_Send4Bit(0x30);
    DelayMs(5);

    LCD_Send4Bit(0x20);
    DelayMs(5);

    LCD_SendCmd(0x28);
    LCD_SendCmd(0x0C);
    LCD_SendCmd(0x06);
    LCD_SendCmd(0x01);

    DelayMs(5);
}

void LCD_Clear(void)
{
    LCD_SendCmd(0x01);
    DelayMs(5);
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t addr;

    if(row == 0)
        addr = 0x80 + col;
    else
        addr = 0xC0 + col;

    LCD_SendCmd(addr);
}

void LCD_Print(char *str)
{
    while(*str)
    {
        LCD_SendData(*str++);
    }
}