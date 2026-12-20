#include "adc.h"

static float32 Vref = 0 ;

void ADC_init(ADC_ReferenceVoltage RV, ADC_PRESCALER PSC)
{
	ADC_Enable() ;
	ADC_SetRightAdjustment() ;
	switch(RV)
	{
		case AREF :
			ADC_SetVoltageReferenceAREF() ;
			Vref = AREF_VOLT ;
			break ;
		case AVCC :
			ADC_SetVoltageReferenceAVCC() ;
			Vref = AVCC_VOLT ;
			break ;
		case INTERNAL :
			ADC_SetVoltageReferenceInternal() ;
			Vref = INTERNAL_VOLT ;
			break ;
	}
	switch(PSC)
	{
		case ADC_PRESCALER_2 :
			ADC_Set_PSC_2() ;
			break ;
		case ADC_PRESCALER_4 :
			ADC_Set_PSC_4() ;
			break ;
		case ADC_PRESCALER_8 :
			ADC_Set_PSC_8() ;
			break ;
		case ADC_PRESCALER_16 :
			ADC_Set_PSC_16() ;
			break ;
		case ADC_PRESCALER_32 :
			ADC_Set_PSC_32() ;
			break ;
		case ADC_PRESCALER_64 :
			ADC_Set_PSC_64() ;
			break ;
		case ADC_PRESCALER_128 :
			ADC_Set_PSC_128() ;
			break ;
	}
}

float32 ADC_Resolution()
{
	return Vref/1024 ;
}

uint16 ADC_ReadChannel(uint8 ADC_Channel)
{
	if(ADC_Channel > ADC_CHANNEL_7)
	{
		return 0 ; /* Do Nothing */
	}
	ADC_SelectChannel(ADC_Channel) ;
	ADC_StartConversion() ;
	while(ADC_NotFinished()) ;
	ADC_ClearFlag() ;

	uint8 low = ADCL;
	uint8 high = ADCH;
	return (low | (high << 8));

}

