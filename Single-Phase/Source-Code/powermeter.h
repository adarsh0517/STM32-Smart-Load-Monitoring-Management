/*
 * Power_meter.h
 *
 *  Created on: Sep 9, 2025
 *      Author: Adarsh Maurya
 */

#ifndef INC_POWERMETER_H_
#define INC_POWERMETER_H_
#define Voltage_RMS Vrms
#define Current_RMS Irms
#define Power_Watt  Power_W
//#define rawi
//#define rawv
#include "main.h"
#include "stm32f1xx_hal.h"

// === Variables ===
extern uint16_t rawi;
extern uint16_t rawv;
extern float Vrms;
extern float Irms;
extern float Power_W;
extern float ApparentPower_VA;
extern float PowerFactor;
extern float Energy_Wh;
extern uint16_t Power_Limit;
//extern uint16_t sumI;
//extern float rawi;
//extern float rawv;

// === Functions ===
void PowerMeter_Init(void);
void PowerMeter_Task(void);
void Buttons_Task(void);
void RelayBuzzer_Task(void);
void PowerMeter_DebugRaw(void);


// DMA callback
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc);



#endif /* INC_POWERMETER_H_ */
