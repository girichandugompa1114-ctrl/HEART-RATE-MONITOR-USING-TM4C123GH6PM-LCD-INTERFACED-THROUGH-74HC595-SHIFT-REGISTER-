/*
 * HEART RATE MONITOR USING TM4C123GH6PM
 * LCD INTERFACED THROUGH 74HC595 SHIFT REGISTER
 * IDE : KEIL uVISION5
 */

#include <stdint.h>
#include "tm4c123gh6pm.h"



#define GREEN_LED  0x08      // PF3
#define RED_LED    0x02      // PF1

#define BUZZER     0x08      // PB3

#define SW1        0x10      // PF4
#define SW2        0x01      // PF0

#define NORMAL_LOW   60
#define NORMAL_HIGH  100

/*74HC595 CONNECTIONS
 */

#define DS      0x04     // PF2
#define SHCP    0x08     // PF3
#define STCP    0x20     // PE5

/*BPM ARRAY
 */

uint32_t bpm_array[1024] =
{
94,119,38,84,81,92,105,59,76,88,121,45,98,72,110,65,
87,95,41,78,102,67,115,53,90,83,126,49,97,74,108,61,
85,91,39,80,100,69,117,57,89,86,123,47,96,71,112,63,
82,93,43,77,104,66,118,55,88,84,124,48,99,73,109,62,
86,90,40,79,101,68,116,56,91,85,122,46,95,70,111,64,
83,92,42,75,103,67,120,54,87,82,125,50,98,72,107,60,
84,94,44,78,105,69,119,58,90,86,121,45,97,71,113,65,
81,93,41,76,102,66,117,52,89,85,123,47,96,74,110,63,
88,91,39,80,100,68,118,55,92,84,124,49,95,73,112,61,
85,90,43,77,103,67,116,57,87,83,122,46,99,70,109,64,
94,119,38,84,81,92,105,59,76,88,121,45,98,72,110,65,
87,95,41,78,102,67,115,53,90,83,126,49,97,74,108,61,
85,91,39,80,100,69,117,57,89,86,123,47,96,71,112,63,
82,93,43,77,104,66,118,55,88,84,124,48,99,73,109,62,
86,90,40,79,101,68,116,56,91,85,122,46,95,70,111,64,
83,92,42,75,103,67,120,54,87,82,125,50,98,72,107,60,
84,94,44,78,105,69,119,58,90,86,121,45,97,71,113,65,
81,93,41,76,102,66,117,52,89,85,123,47,96,74,110,63,
88,91,39,80,100,68,118,55,92,84,124,49,95,73,112,61,
85,90,43,77,103,67,116,57,87,83,122,46,99,70,109,64,
94,119,38,84,81,92,105,59,76,88,121,45,98,72,110,65,
87,95,41,78,102,67,115,53,90,83,126,49,97,74,108,61,
85,91,39,80,100,69,117,57,89,86,123,47,96,71,112,63,
82,93,43,77,104,66,118,55,88,84,124,48,99,73,109,62,
86,90,40,79,101,68,116,56,91,85,122,46,95,70,111,64,
83,92,42,75,103,67,120,54,87,82,125,50,98,72,107,60,
84,94,44,78,105,69,119,58,90,86,121,45,97,71,113,65,
81,93,41,76,102,66,117,52,89,85,123,47,96,74,110,63,
88,91,39,80,100,68,118,55,92,84,124,49,95,73,112,61,
85,90,43,77,103,67,116,57,87,83,122,46,99,70,109,64,
94,119,38,84,81,92,105,59,76,88,121,45,98,72,110,65,
87,95,41,78,102,67,115,53,90,83,126,49,97,74,108,61,
85,91,39,80,100,69,117,57,89,86,123,47,96,71,112,63,
82,93,43,77,104,66,118,55,88,84,124,48,99,73,109,62,
86,90,40,79,101,68,116,56,91,85,122,46,95,70,111,64,
83,92,42,75,103,67,120,54,87,82,125,50,98,72,107,60,
84,94,44,78,105,69,119,58,90,86,121,45,97,71,113,65,
81,93,41,76,102,66,117,52,89,85,123,47,96,74,110,63,
88,91,39,80,100,68,118,55,92,84,124,49,95,73,112,61,
85,90,43,77,103,67,116,57,87,83,122,46,99,70,109,64,
94,119,38,84,81,92,105,59,76,88,121,45,98,72,110,65,
87,95,41,78,102,67,115,53,90,83,126,49,97,74,108,61,
85,91,39,80,100,69,117,57,89,86,123,47,96,71,112,63,
82,93,43,77,104,66,118,55,88,84,124,48,99,73,109,62,
86,90,40,79,101,68,116,56,91,85,122,46,95,70,111,64,
83,92,42,75,103,67,120,54,87,82,125,50,98,72,107,60,
84,94,44,78,105,69,119,58,90,86,121,45,97,71,113,65,
81,93,41,76,102,66,117,52,89,85,123,47,96,74,110,63,
88,91,39,80,100,68,118,55,92,84,124,49,95,73,112,61,
85,90,43,77,103,67,116,57,87,83,122,46,99,70,109,64
};

uint32_t index_value = 0;

uint8_t lcd_data = 0x00;

/* DELAY FUNCTION
 */

void delay_ms(uint32_t ms)
{
    uint32_t i,j;

    for(i=0;i<ms;i++)
    {
        for(j=0;j<3180;j++)
        {
            __asm("NOP");
        }
    }
}

/* GPIO INITIALIZATION
 */

void GPIO_Init(void)
{
    volatile uint32_t delay;

    /* ENABLE PORT B, E, F CLOCK */

    SYSCTL_RCGCGPIO_R |= 0x32;

    delay = SYSCTL_RCGCGPIO_R;

    /*
      PORT F
      PF1 -> RED LED
      PF2 -> DS
      PF3 -> SHCP
      PF4 -> SW1
      PF0 -> SW2
   */

    GPIO_PORTF_LOCK_R = 0x4C4F434B;

    GPIO_PORTF_CR_R = 0x1F;

    GPIO_PORTF_AMSEL_R = 0x00;

    GPIO_PORTF_PCTL_R = 0x00000000;

    GPIO_PORTF_AFSEL_R = 0x00;

    GPIO_PORTF_PUR_R = 0x11;

    GPIO_PORTF_DEN_R = 0x1F;

    GPIO_PORTF_DIR_R = 0x0E;

    GPIO_PORTF_DATA_R = 0x00;

    /*
      PORT B
      PB3 -> BUZZER
   */

    GPIO_PORTB_AMSEL_R = 0x00;

    GPIO_PORTB_PCTL_R = 0x00000000;

    GPIO_PORTB_AFSEL_R = 0x00;

    GPIO_PORTB_DEN_R |= 0x08;

    GPIO_PORTB_DIR_R |= 0x08;

    GPIO_PORTB_DATA_R &= ~0x08;

    /*
      PORT E
      PE1 PE2 PE3 PE4 -> STEPPER
      PE5 -> STCP
   */

    GPIO_PORTE_AMSEL_R = 0x00;

    GPIO_PORTE_PCTL_R = 0x00000000;

    GPIO_PORTE_AFSEL_R = 0x00;

    GPIO_PORTE_DEN_R |= 0x3E;

    GPIO_PORTE_DIR_R |= 0x3E;

    GPIO_PORTE_DATA_R = 0x00;
}

/*SHIFT REGISTER SEND
 */

void Shift595_Send(uint8_t data)
{
    int i;

    for(i=0;i<8;i++)
    {
        /* SEND MSB FIRST */

        if(data & 0x80)
            GPIO_PORTF_DATA_R |= DS;
        else
            GPIO_PORTF_DATA_R &= ~DS;

        /* SHIFT CLOCK */

        GPIO_PORTF_DATA_R |= SHCP;

        delay_ms(1);

        GPIO_PORTF_DATA_R &= ~SHCP;

        data <<= 1;
    }

    /* LATCH CLOCK */

    GPIO_PORTE_DATA_R |= STCP;

    delay_ms(1);

    GPIO_PORTE_DATA_R &= ~STCP;
}

/*LCD FUNCTIONS
 */

void LCD_Nibble(uint8_t nibble)
{
    lcd_data &= 0x0F;

    if(nibble & 0x01)
        lcd_data |= 0x10;

    if(nibble & 0x02)
        lcd_data |= 0x20;

    if(nibble & 0x04)
        lcd_data |= 0x40;

    if(nibble & 0x08)
        lcd_data |= 0x80;

    Shift595_Send(lcd_data);
}

void LCD_Enable(void)
{
    lcd_data |= 0x04;

    Shift595_Send(lcd_data);

    delay_ms(1);

    lcd_data &= ~0x04;

    Shift595_Send(lcd_data);

    delay_ms(1);
}

void LCD_Send(uint8_t data,uint8_t rs)
{
    /* RS */

    if(rs)
        lcd_data |= 0x01;
    else
        lcd_data &= ~0x01;

    /* RW = 0 */

    lcd_data &= ~0x02;

    /* HIGH NIBBLE */

    LCD_Nibble((data>>4)&0x0F);

    LCD_Enable();

    /* LOW NIBBLE */

    LCD_Nibble(data&0x0F);

    LCD_Enable();
}

void LCD_Command(uint8_t cmd)
{
    LCD_Send(cmd,0);

    delay_ms(2);
}

void LCD_Char(char data)
{
    LCD_Send(data,1);
}

void LCD_String(char *str)
{
    while(*str)
    {
        LCD_Char(*str++);
    }
}

void LCD_SetCursor(uint8_t row,uint8_t col)
{
    if(row==0)
        LCD_Command(0x80+col);
    else
        LCD_Command(0xC0+col);
}

void LCD_PrintNumber(uint32_t num)
{
    char arr[5];

    int i=0;

    if(num==0)
    {
        LCD_Char('0');

        return;
    }

    while(num>0)
    {
        arr[i++] = (num%10)+'0';

        num/=10;
    }

    while(i>0)
    {
        LCD_Char(arr[--i]);
    }
}

void LCD_Init(void)
{
    delay_ms(50);

    LCD_Nibble(0x03);

    LCD_Enable();

    delay_ms(5);

    LCD_Nibble(0x03);

    LCD_Enable();

    delay_ms(5);

    LCD_Nibble(0x03);

    LCD_Enable();

    delay_ms(5);

    LCD_Nibble(0x02);

    LCD_Enable();

    LCD_Command(0x28);

    LCD_Command(0x0C);

    LCD_Command(0x06);

    LCD_Command(0x01);

    delay_ms(5);
}

/*LED FUNCTIONS
 */

void Green_LED_ON(void)
{
    GPIO_PORTF_DATA_R &= ~RED_LED;

    GPIO_PORTF_DATA_R |= GREEN_LED;
}

void Red_LED_ON(void)
{
    GPIO_PORTF_DATA_R &= ~GREEN_LED;

    GPIO_PORTF_DATA_R |= RED_LED;
}

/*BUZZER FUNCTIONS
 */

void Buzzer_ON(void)
{
    GPIO_PORTB_DATA_R |= BUZZER;
}

void Buzzer_OFF(void)
{
    GPIO_PORTB_DATA_R &= ~BUZZER;
}

/*STEPPER MOTOR
 */

uint8_t step_array[4] =
{
    0x02,
    0x04,
    0x08,
    0x10
};

void Stepper_Rotate(void)
{
    uint32_t i;

    for(i=0;i<200;i++)
    {
        GPIO_PORTE_DATA_R =
        (GPIO_PORTE_DATA_R & 0x20) | step_array[i%4];

        delay_ms(10);
    }

    GPIO_PORTE_DATA_R &= 0x20;
}

/* DISPLAY BPM
 */

void Display_BPM(uint32_t bpm)
{
    LCD_Command(0x01);

    LCD_SetCursor(0,0);

    LCD_String("HR:");

    LCD_PrintNumber(bpm);

    LCD_String(" BPM");

    LCD_SetCursor(1,0);

    if((bpm>=NORMAL_LOW)&&(bpm<=NORMAL_HIGH))
    {
        LCD_String("NORMAL");
    }
    else if(bpm > NORMAL_HIGH)
    {
        LCD_String("HIGH ALERT");
    }
    else
    {
        LCD_String("LOW ALERT");
    }
}

/*OUTPUT CONTROL
 */

void Handle_Output(uint32_t bpm)
{
    if((bpm>=NORMAL_LOW)&&(bpm<=NORMAL_HIGH))
    {
        Green_LED_ON();

        Buzzer_OFF();

        GPIO_PORTE_DATA_R &= 0x20;
    }
    else
    {
        Red_LED_ON();

        Buzzer_ON();

        Stepper_Rotate();

        delay_ms(300);

        Buzzer_OFF();
    }
}

/*MAIN FUNCTION
 */

int main(void)
{
    uint32_t bpm;

    GPIO_Init();

    LCD_Init();

    LCD_SetCursor(0,0);

    LCD_String("HEART RATE");

    LCD_SetCursor(1,0);

    LCD_String("MONITOR");

    delay_ms(2000);

    while(1)
    {
        bpm = bpm_array[index_value];

        Display_BPM(bpm);

        Handle_Output(bpm);

        /* NEXT BPM VALUE */

        if((GPIO_PORTF_DATA_R & SW1)==0)
        {
            delay_ms(300);

            index_value++;

            if(index_value>=20)
            {
                index_value=0;
            }
        }

        /* RESET BPM */

        if((GPIO_PORTF_DATA_R & SW2)==0)
        {
            delay_ms(300);

            index_value=0;
        }

        delay_ms(500);
    }
}