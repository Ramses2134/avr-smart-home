#include "adc_setup.h"
#include "adc.h"

void ADC_setup()
{
	ADC_init(INTERNAL,  ADC_PRESCALER_128) ;
}

