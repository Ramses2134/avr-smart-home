#include "lm35.h"
#include "adc.h"


void LM35_init()
{
	GPIO_setupPinDirection(LM35_PORT_ID, LM35_PIN, PIN_INPUT) ;
}

uint8 LM35_readTemperature()
{
	uint16 ADC_Value = ADC_ReadChannel(ADC_CHANNEL_1) ;
	float32 volt = ADC_Resolution() * ADC_Value ;
	return volt/(LM35_mvTOC/1000.0) ;
}


