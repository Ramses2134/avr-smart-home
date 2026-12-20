#include "lcd.h"
#include "led.h"
#include "buzzer.h"
#include "motor.h"
#include "flame.h"
#include "lm35.h"
#include "ldr.h"
#include "adc_setup.h"								//Service Layer as the ADC can be initalized 1 time and we have 2 ADC sensors
#include <util/delay.h>


void LCD_displaySetup() ;

uint8 g_lightintenisty = 0 ;
uint8 g_temp = 0 ;

const char on[] = "ON " ;
const char off[] = "OFF" ;
const char *statePtr = off ;


void system_INIT()
{
	ADC_setup() ;
	DcMotor_Init() ;
	LM35_init() ;
	LDR_init() ;
	LEDS_init() ;
	LCD_init();
	FlameSensor_init() ;
	Buzzer_init() ;
	LCD_displaySetup() ;
}

void LCD_displaySetup()
{
	LCD_displayString("   Fan is ") ;
	LCD_moveCursor(1,0) ;
	LCD_displayString("Temp=   LDR=  ");
}

void LCD_displayTemp()
{
	LCD_moveCursor(1,5) ;
	LCD_intgerToString(g_temp) ;
}

void LCD_displayLighetIntenisty()
{
	LCD_moveCursor(1,12) ;
	LCD_intgerToString(g_lightintenisty) ;
	LCD_displayString("% ") ;
}

void display()
{
	LCD_moveCursor(0,10) ;
	LCD_displayString(statePtr) ;
	LCD_displayTemp() ;
	LCD_displayLighetIntenisty() ;
}


void lightingControl()
{
	g_lightintenisty = LDR_getLightIntensity() ;
	if(g_lightintenisty < 15)
	{
		LED_on(RED) ;
		LED_on(BLUE) ;
		LED_on(GREEN) ;
	}
	else if(g_lightintenisty < 51)
	{
		LED_on(RED) ;
		LED_off(BLUE) ;
		LED_on(GREEN) ;
	}
	else if(g_lightintenisty < 71)
	{
		LED_on(RED) ;
		LED_off(BLUE) ;
		LED_off(GREEN) ;
	}
	else
	{
		LED_off(RED) ;
		LED_off(BLUE) ;
		LED_off(GREEN) ;
	}
}


void fanControl()
{
	g_temp = LM35_readTemperature() ;
	if(g_temp >= 40)
	{
		DcMotor_Rotate(CCW,100) ;
		statePtr = on ;
	}
	else if(g_temp >= 35)
	{
		DcMotor_Rotate(CCW,75) ;
		statePtr = on ;
	}
	else if(g_temp >= 30)
	{
		DcMotor_Rotate(CCW,50) ;
		statePtr = on ;
	}
	else if(g_temp >= 25)
	{
		DcMotor_Rotate(CCW,25) ;
		statePtr = on ;
	}
	else
	{
		DcMotor_Rotate(STOP,0) ;
		statePtr = off ;
	}
}

void alertMode()
{
	LCD_clearScreen() ;
	LCD_displayString(" Critical alert!") ;
	Buzzer_on() ;
	while(FlameSensor_getValue()) ;
	Buzzer_off() ;
	LCD_clearScreen() ;
	LCD_displaySetup() ;
}



int main(void)
{
	system_INIT() ;
	while(TRUE)
	{
		if(FlameSensor_getValue())
		{
			alertMode() ;
		}
		fanControl() ;
		lightingControl() ;
		display() ;

		_delay_ms(10) ;
	}
}






