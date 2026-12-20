#ifndef ADC_H_
#define ADC_H_

/*----------------------------------------------INCLUDES----------------------------------------------*/

#include "std_types.h"
#include "common_macros.h"
#include <avr/io.h>

/*------------------------------------------------END-------------------------------------------------*/

/*--------------------------------------------Definitions---------------------------------------------*/

#define AREF_VOLT 5
#define AVCC_VOLT 5
#define INTERNAL_VOLT 2.56

#define ADC_CHANNEL_0 0
#define ADC_CHANNEL_1 1
#define ADC_CHANNEL_2 2
#define ADC_CHANNEL_3 3
#define ADC_CHANNEL_4 4
#define ADC_CHANNEL_5 5
#define ADC_CHANNEL_6 6
#define ADC_CHANNEL_7 7


/*------------------------------------------------END-------------------------------------------------*/

/*-----------------------------------------Types Declaration------------------------------------------*/

typedef enum{
	AREF, AVCC, INTERNAL
}ADC_ReferenceVoltage;

typedef enum{
	ADC_PRESCALER_2, ADC_PRESCALER_4, ADC_PRESCALER_8, ADC_PRESCALER_16, ADC_PRESCALER_32, ADC_PRESCALER_64, ADC_PRESCALER_128
}ADC_PRESCALER;


/*------------------------------------------------END-------------------------------------------------*/

/*--------------------------------------Extern Global Variables---------------------------------------*/ /*END*/

/*---------------------------------------Functions Like Macros----------------------------------------*/

static inline void ADC_Enable(void)
{
	SET_BIT(ADCSRA,ADEN) ;
}

static inline void ADC_SetRightAdjustment(void)
{
	CLEAR_BIT(ADMUX,ADLAR) ;
}

static inline void ADC_SetVoltageReferenceAREF(void)
{
	CLEAR_BIT(ADMUX,REFS0) ;
	CLEAR_BIT(ADMUX,REFS1) ;
}

static inline void ADC_SetVoltageReferenceAVCC(void)
{
	SET_BIT(ADMUX,REFS0) ;
	CLEAR_BIT(ADMUX,REFS1) ;
}

static inline void ADC_SetVoltageReferenceInternal(void)
{
	SET_BIT(ADMUX,REFS0) ;
	SET_BIT(ADMUX,REFS1) ;
}

static inline void ADC_Set_PSC_2()
{
	SET_BIT(ADCSRA,ADPS0) ;
}

static inline void ADC_Set_PSC_4()
{
	SET_BIT(ADCSRA,ADPS1) ;
}

static inline void ADC_Set_PSC_8()
{
	SET_BIT(ADCSRA,ADPS0) ;
	SET_BIT(ADCSRA,ADPS1) ;
}

static inline void ADC_Set_PSC_16()
{
	SET_BIT(ADCSRA,ADPS2) ;
}

static inline void ADC_Set_PSC_32()
{
	SET_BIT(ADCSRA,ADPS0) ;
	SET_BIT(ADCSRA,ADPS2) ;
}

static inline void ADC_Set_PSC_64()
{
	SET_BIT(ADCSRA,ADPS1) ;
	SET_BIT(ADCSRA,ADPS2) ;
}

static inline void ADC_Set_PSC_128()
{
	SET_BIT(ADCSRA,ADPS0) ;
	SET_BIT(ADCSRA,ADPS1) ;
	SET_BIT(ADCSRA,ADPS2) ;
}

static inline void ADC_SelectChannel(uint8 channel)
{
  ADMUX = (ADMUX & 0xE0) | (channel & 0x1F);
}

static inline void ADC_StartConversion()
{
	SET_BIT(ADCSRA, ADSC) ;
}

static inline uint8 ADC_NotFinished()
{
	return BIT_IS_CLEAR(ADCSRA,ADIF) ;
}

static inline void ADC_ClearFlag()
{
	SET_BIT(ADCSRA,ADIF) ;
}

/*------------------------------------------------END-------------------------------------------------*/

/*----------------------------------------Functions Prototypes----------------------------------------*/

void ADC_init(ADC_ReferenceVoltage RV, ADC_PRESCALER PSC) ;

float32 ADC_Resolution() ;

uint16 ADC_ReadChannel(uint8 ADC_Channel) ;

/*------------------------------------------------END-------------------------------------------------*/



#endif /* ADC_H_ */
