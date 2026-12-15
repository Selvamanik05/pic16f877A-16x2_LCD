#include <xc.h>

#define _XTAL_FREQ 20000000

// Configuration bits
#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

// LCD connections
#define RS RD0
#define EN RD2

void LCD_Enable(void)
{
    EN = 1;
    __delay_us(2);
    EN = 0;
    __delay_us(100);
}

void LCD_Send4Bit(unsigned char data)
{
    RD4 = (data >> 4) & 1;
    RD5 = (data >> 5) & 1;
    RD6 = (data >> 6) & 1;
    RD7 = (data >> 7) & 1;

    LCD_Enable();
}

void LCD_Command(unsigned char cmd)
{
    RS = 0;

    LCD_Send4Bit(cmd);
    LCD_Send4Bit(cmd << 4);

    __delay_ms(2);
}

void LCD_Char(unsigned char data)
{
    RS = 1;

    LCD_Send4Bit(data);
    LCD_Send4Bit(data << 4);

    __delay_us(100);
}

void LCD_String(const char *str)
{
    while(*str)
    {
        LCD_Char(*str);
        str++;
    }
}

void LCD_Init(void)
{
    TRISD = 0x00;

    RS = 0;
    EN = 0;

    __delay_ms(20);

    // LCD 4-bit initialization
    RD4 = 1;
    RD5 = 1;
    RD6 = 0;
    RD7 = 0;
    LCD_Enable();

    __delay_ms(5);

    LCD_Enable();
    __delay_us(150);

    LCD_Enable();

    RD4 = 0;
    RD5 = 1;
    RD6 = 0;
    RD7 = 0;
    LCD_Enable();

    LCD_Command(0x28);
    LCD_Command(0x0C);
    LCD_Command(0x06);
    LCD_Command(0x01);

    __delay_ms(2);
}

void main(void)
{
    LCD_Init();

    LCD_Command(0x80);
    LCD_String("hi livewire");

    LCD_Command(0xC0);
    LCD_String("1000000");

    while(1)
    {
    }
}