#include "ldr.h"
#include "adc.h"


void LDR_init()
{
	GPIO_setupPinDirection(LDR_PORT_ID, LDR_PIN, PIN_INPUT) ;
}

uint8 LDR_getLightIntensity()
{
	uint16 ADC_Value = ADC_ReadChannel(ADC_CHANNEL_0) ;
	float32 volt = ADC_Resolution() * ADC_Value ;
	return volt*100/LDR_SENSOR_MAX_VOLT_VALUE ;
}


