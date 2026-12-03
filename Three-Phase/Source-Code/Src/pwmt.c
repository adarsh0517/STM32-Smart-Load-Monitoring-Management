#include "pwmt.h"
#include "lcd_3.h"
#include <math.h>
#include <stdio.h>
#include "main_3.h"

extern uint8_t show_power_limit;
extern uint16_t Power_Limit;
static float prevPowerTotal = 0.0f;
float tempLimit = 0;
uint8_t settingMode = 0;
uint32_t rawVA = 0,rawIA = 0;
uint32_t rawVB = 0,rawIB = 0;
uint32_t rawVC = 0,rawIC = 0;
#define ADC_BUFFER_SIZE 100

#define ADC_RES 4095.0f
#define VREF 3.3f
#define POWER_THRESHOLD      5.0f     // Adjust as needed
#define VOLTAGE_THRESHOLD    1.0f
#define CURRENT_THRESHOLD    0.1f
#define CURRENT_THRESHOLDA    0.1f

extern ADC_HandleTypeDef hadc1;
uint16_t adcBuffer[ADC_BUFFER_SIZE];

char dbg[32];
float OFFSET_VA = 0.0f, OFFSET_VB = 0.0f, OFFSET_VC = 0.0f;
float OFFSET_IA = 0.0f , OFFSET_IB = 0.0f , OFFSET_IC = 0.0f;  // current midpoint
float NOISE_IA = 0.0f , NOISE_IB = 0.0f , NOISE_IC = 0.0f;      // auto-calibrated noise floor

float ApparentPower_VAA = 0.0f , ApparentPower_VAB = 0.0f , ApparentPower_VAC = 0.0f;
float PowerFactorA = 0.0f , PowerFactorB = 0.0f , PowerFactorC = 0.0f;
float Energy_WhA = 0.0f , Energy_WhB = 0.0f , Energy_WhC = 0.0f;

float Voltage_RMSA = 0.0f ,Current_RMSA = 0.0f,Power_WattA = 0.0f;
float Voltage_RMSB = 0.0f ,Current_RMSB = 0.0f,Power_WattB = 0.0f;
float Voltage_RMSC = 0.0f ,Current_RMSC = 0.0f,Power_WattC = 0.0f;

float prevVoltageA = -1, prevVoltageB = -1, prevVoltageC = -1;
float prevCurrentA = -1, prevCurrentB = -1, prevCurrentC = -1;


void PowerMeter_Init(void)
{
	float sumVA = 0.0f, sumVB = 0.0f, sumVC = 0.0f;
	uint32_t sumIA = 0.0f, sumIB = 0.0f, sumIC = 0.0f;
    ADC_ChannelConfTypeDef sConfig = {0};
    const int samplesOffset = 100;
    HAL_Delay(1000);
    for(int i=0; i<samplesOffset; i++)
    	{
			// ======== PHASE A ========
			sConfig.Channel = ADC_CHANNEL_0; // Voltage
			sConfig.Rank = ADC_REGULAR_RANK_1;
			sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
			HAL_ADC_ConfigChannel(&hadc1, &sConfig);
			HAL_ADC_Start(&hadc1);
			HAL_ADC_PollForConversion(&hadc1, 10);
			sumVA += HAL_ADC_GetValue(&hadc1);
			HAL_ADC_Stop(&hadc1);
			HAL_Delay(1); // small delay for signal to settle


			// ======== Currents  ========
			sConfig.Channel = ADC_CHANNEL_1; // Current A
			sConfig.Rank = ADC_REGULAR_RANK_2;
			HAL_ADC_ConfigChannel(&hadc1, &sConfig);
			HAL_Delay(1);
			HAL_ADC_Start(&hadc1);
			HAL_ADC_PollForConversion(&hadc1, 10);
			sumIA += HAL_ADC_GetValue(&hadc1);
			HAL_ADC_Stop(&hadc1);
			HAL_Delay(1);


			// ======== PHASE B ========
			sConfig.Channel = ADC_CHANNEL_2; // Voltage
			sConfig.Rank = ADC_REGULAR_RANK_3;
			HAL_ADC_ConfigChannel(&hadc1, &sConfig);
			HAL_ADC_Start(&hadc1);
			HAL_ADC_PollForConversion(&hadc1, 10);
			sumVB += HAL_ADC_GetValue(&hadc1);
			HAL_ADC_Stop(&hadc1);
			HAL_Delay(1);

			// ======== Currents  ========
			sConfig.Channel = ADC_CHANNEL_3;
			sConfig.Rank = ADC_REGULAR_RANK_4;
			HAL_ADC_ConfigChannel(&hadc1, &sConfig);
			HAL_ADC_Start(&hadc1);
			HAL_ADC_PollForConversion(&hadc1, 10);
			sumIB += HAL_ADC_GetValue(&hadc1);
			HAL_ADC_Stop(&hadc1);
			HAL_Delay(1);

			// ======== PHASE C ========
			sConfig.Channel = ADC_CHANNEL_4; // Voltage
			sConfig.Rank = ADC_REGULAR_RANK_5;
			HAL_ADC_ConfigChannel(&hadc1, &sConfig);
			HAL_ADC_Start(&hadc1);
			HAL_ADC_PollForConversion(&hadc1, 10);
			sumVC += HAL_ADC_GetValue(&hadc1);
			HAL_ADC_Stop(&hadc1);
			HAL_Delay(1);

			// ======== Currents  ========
			sConfig.Channel = ADC_CHANNEL_5;
			//sConfig.Rank = ADC_REGULAR_RANK_6;
			HAL_ADC_ConfigChannel(&hadc1, &sConfig);
			HAL_ADC_Start(&hadc1);
			HAL_ADC_PollForConversion(&hadc1, 10);
			sumIC += HAL_ADC_GetValue(&hadc1);
			HAL_ADC_Stop(&hadc1);
			HAL_Delay(1);


    }

    OFFSET_VA = sumVA / (float)samplesOffset;
    OFFSET_VB = sumVB / (float)samplesOffset;
    OFFSET_VC = sumVC / (float)samplesOffset;
    OFFSET_IA = sumIA / (float)samplesOffset;
	OFFSET_IB = sumIB / (float)samplesOffset;
	OFFSET_IC = sumIC / (float)samplesOffset;

	const int noiseSamples = 200; /* CHANGED: more samples for stable noise estimate */
	float noiseSumA = 0.0f, noiseSumB = 0.0f, noiseSumC = 0.0f;
	//uint16_t rawIA , rawIB , rawIC;

	// Current A noise (in voltage)
	sConfig.Channel = ADC_CHANNEL_1;
	sConfig.Rank = ADC_REGULAR_RANK_2;
	HAL_ADC_ConfigChannel(&hadc1, &sConfig);
	for(int i=0;i<noiseSamples;i++){
		HAL_ADC_Start(&hadc1);
		HAL_ADC_PollForConversion(&hadc1, 10);
		int rawIA = HAL_ADC_GetValue(&hadc1);
		HAL_ADC_Stop(&hadc1);
		float vA = ((int)rawIA - (int)OFFSET_IA) * (VREF / ADC_RES); /* CHANGED: convert to volts around midpoint */
		noiseSumA += vA * vA;
		HAL_Delay(1);
	}
	// Current B noise
	sConfig.Channel = ADC_CHANNEL_3;
	sConfig.Rank = ADC_REGULAR_RANK_4;
	HAL_ADC_ConfigChannel(&hadc1, &sConfig);
	for(int i=0;i<noiseSamples;i++){
		HAL_ADC_Start(&hadc1);
		HAL_ADC_PollForConversion(&hadc1, 10);
		int rawIB = HAL_ADC_GetValue(&hadc1);
		HAL_ADC_Stop(&hadc1);
		float vB = ((int)rawIB - (int)OFFSET_IB) * (VREF / ADC_RES); /* CHANGED */
		noiseSumB += vB * vB;
		HAL_Delay(1);
	}
	// Current C noise
	sConfig.Channel = ADC_CHANNEL_5;
	sConfig.Rank = ADC_REGULAR_RANK_6;
	HAL_ADC_ConfigChannel(&hadc1, &sConfig);
	for(int i=0;i<noiseSamples;i++){
		HAL_ADC_Start(&hadc1);
		HAL_ADC_PollForConversion(&hadc1, 10);
		int rawIC = HAL_ADC_GetValue(&hadc1);
		HAL_ADC_Stop(&hadc1);
		float vC = ((int)rawIC - (int)OFFSET_IC) * (VREF / ADC_RES); /* CHANGED */
		noiseSumC += vC * vC;
		HAL_Delay(1);
	}

	/// reduce scaling to make noise threshold smaller
	NOISE_IA = sqrt(noiseSumA / (float)noiseSamples) * 60;
	NOISE_IB = sqrt(noiseSumB / (float)noiseSamples) * 30;
	NOISE_IC = sqrt(noiseSumC / (float)noiseSamples) * 30;

}

void PowerMeter_Task(void)
{
    static uint32_t lastCalc = 0;
    if (HAL_GetTick() - lastCalc < 100) return;  // update every 100ms
    lastCalc = HAL_GetTick();

    float sumVA=0.0f, sumVB=0.0f, sumVC=0.0f;
    float sumIA=0.0f, sumIB=0.0f, sumIC=0.0f;
    float sumPA=0.0f, sumPB=0.0f, sumPC=0.0f;

    ADC_ChannelConfTypeDef sConfig = {0};

    for (int i = 0; i < ADC_BUFFER_SIZE; i++)
    {

        // === Phase A ===
        sConfig.Channel = ADC_CHANNEL_0;
        sConfig.Rank = ADC_REGULAR_RANK_1;
        sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);

        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1,10);
		HAL_ADC_GetValue(&hadc1);
		HAL_ADC_Stop(&hadc1);

        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, 10);
        uint16_t rawVA = HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);



        // === Phase B ===
        sConfig.Channel = ADC_CHANNEL_2;
        sConfig.Rank = ADC_REGULAR_RANK_3;
        sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1,10);
		HAL_ADC_GetValue(&hadc1);
		HAL_ADC_Stop(&hadc1);

        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, 10);
        uint16_t rawVB = HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);

        sConfig.Channel = ADC_CHANNEL_3;
        sConfig.Rank = ADC_REGULAR_RANK_4;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1,10);
		HAL_ADC_GetValue(&hadc1);
		HAL_ADC_Stop(&hadc1);

        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, 20);
        uint16_t rawIB = HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);

        // === Phase C ===
        sConfig.Channel = ADC_CHANNEL_4;
        sConfig.Rank = ADC_REGULAR_RANK_5;
        sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        HAL_ADC_Start(&hadc1);

        HAL_ADC_PollForConversion(&hadc1,10);
        HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1); // dummy

        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, 10);
        uint16_t rawVC = HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);

        sConfig.Channel = ADC_CHANNEL_5;
        sConfig.Rank = ADC_REGULAR_RANK_6;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1,10);
		HAL_ADC_GetValue(&hadc1);
		HAL_ADC_Stop(&hadc1);

        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, 20);
        uint16_t rawIC = HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);

        // === Convert to real units ===
        float vA = ((int)rawVA - (int)OFFSET_VA) * VREF / ADC_RES;
        float vB = ((int)rawVB - (int)OFFSET_VB) * VREF / ADC_RES ;
        float vC = ((int)rawVC - (int)OFFSET_VC) * VREF / ADC_RES;

        float cA = ((int)rawIA - (int)OFFSET_IA) * VREF / ADC_RES ;
        //float cA = 100.0f;
        float cB = ((int)rawIB - (int)OFFSET_IB) * VREF / ADC_RES ;
        float cC = ((int)rawIC - (int)OFFSET_IC) * VREF / ADC_RES ;

        if(fabsf(cA) < NOISE_IA) cA = 0;
        if(fabsf(cB) < NOISE_IB) cB = 0;
        if(fabsf(cC) < NOISE_IC) cC = 0;


        // === Accumulate ===
        sumVA += vA*vA;  sumVB += vB*vB;  sumVC += vC*vC;
        sumIA += cA*cA;  sumIB += cB*cB;  sumIC += cC*cC;
        sumPA += vA*cA;  sumPB += vB*cB;  sumPC += vC*cC;
    }

    // === RMS ===
    Voltage_RMSA = sqrtf(sumVA / ADC_BUFFER_SIZE) * 250;
    Voltage_RMSB = sqrtf(sumVB / ADC_BUFFER_SIZE) * 250;
    Voltage_RMSC = sqrtf(sumVC / ADC_BUFFER_SIZE) * 250;

    // Convert AC voltage at CT output to actual current
    Current_RMSA = sqrtf(sumIA / ADC_BUFFER_SIZE) * 60.0f;  // 60A/1V
    Current_RMSB = sqrtf(sumIB / ADC_BUFFER_SIZE) * 30.0f;  // 30A/1V
    Current_RMSC = sqrtf(sumIC / ADC_BUFFER_SIZE) * 30.0f;  // 30A/1V

    // True Power
    Power_WattA = sumPA / ADC_BUFFER_SIZE * 60.0f;  // multiply by CT ratio
    Power_WattB = sumPB / ADC_BUFFER_SIZE * 30.0f;
    Power_WattC = sumPC / ADC_BUFFER_SIZE * 30.0f;

    // === Energy integration ===
    static uint32_t lastEnergyUpdate = 0;
    if (HAL_GetTick() - lastEnergyUpdate >= 1000) // every 1s
    {
        lastEnergyUpdate = HAL_GetTick();
        Energy_WhA += Power_WattA / 3600.0f;
        Energy_WhB += Power_WattB / 3600.0f;
        Energy_WhC += Power_WattC / 3600.0f;
    }
}


void PowerMeter_Display3Phase_16x4(void)
{
    char line[32];
    float totalPower = Power_WattA  + Power_WattC;

    // Line 0: Total Power
    if(fabs(totalPower - prevPowerTotal) > POWER_THRESHOLD)
    {
        prevPowerTotal = totalPower;
    }
    snprintf(line, sizeof(line), "P:%5.0f", totalPower);
	LCD_SetCursor(0, 0);
	LCD_SendString(line);
	HAL_Delay(1000);

    // Line 1: Phase A
    if(fabs(Voltage_RMSA - prevVoltageA) > VOLTAGE_THRESHOLD || fabs(Current_RMSA - prevCurrentA) > CURRENT_THRESHOLD)
    {
        snprintf(line, sizeof(line), "A:%3.0f I:%4.1f", Voltage_RMSA, Current_RMSA);
        LCD_SetCursor(1, 0);
        LCD_SendString(line);
        prevVoltageA = Voltage_RMSA;
        prevCurrentA = Current_RMSA;
    }

    // Line 2: Phase B
    if(fabs(Voltage_RMSB - prevVoltageB) > VOLTAGE_THRESHOLD || fabs(Current_RMSB - prevCurrentB) > CURRENT_THRESHOLD)
    {
        snprintf(line, sizeof(line), "B:%3.0f I:%4.1f", Voltage_RMSB, Current_RMSB);
        LCD_SetCursor(2, 0);
        LCD_SendString(line);
        prevVoltageB = Voltage_RMSB;
        prevCurrentB = Current_RMSB;
    }

    // Line 3: Phase C
    if(fabs(Voltage_RMSC - prevVoltageC) > VOLTAGE_THRESHOLD || fabs(Current_RMSC - prevCurrentC) > CURRENT_THRESHOLD)
    {
        snprintf(line, sizeof(line), "C:%3.0f I:%4.1f", Voltage_RMSC, Current_RMSC);
        LCD_SetCursor(3, 0);
        LCD_SendString(line);
        prevVoltageC = Voltage_RMSC;
        prevCurrentC = Current_RMSC;
    }
}
// Handle button presses
void ButtonPressed_Task(void)
{
    // Reset button
    if(HAL_GPIO_ReadPin(Reset_GPIO_Port, Reset_Pin) == GPIO_PIN_RESET)
    {
        show_power_limit = 1;       // Show the limit
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_SET);
        HAL_Delay(50);
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET);
    }

    // Increase button
    if(HAL_GPIO_ReadPin(Increase_GPIO_Port, Increase_Pin) == GPIO_PIN_RESET)
    {
        Power_Limit += 500;
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_SET);
        HAL_Delay(50);
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET);
    }

    // Decrease button
    if(HAL_GPIO_ReadPin(Decrease_GPIO_Port, Decrease_Pin) == GPIO_PIN_RESET)
    {
        if(Power_Limit >= 500) Power_Limit -= 200;
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_SET);
        HAL_Delay(50);
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET);
    }

    // OK button
    if(HAL_GPIO_ReadPin(Ok_Select_GPIO_Port, Ok_Select_Pin) == GPIO_PIN_RESET)
    {
        show_power_limit = 0;       // Stop showing limit
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_SET);
        HAL_Delay(50);
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET);
        LCD_Clear();
    }
}

void RelayBuzzer_Task(void)
{
	float totalPower = Power_WattA + Power_WattB + Power_WattC;
    if(totalPower > Power_Limit)
    {
        HAL_GPIO_WritePin(Relay_module_GPIO_Port, Relay_module_Pin, GPIO_PIN_RESET);
        HAL_GPIO_TogglePin(Buzzer_GPIO_Port, Buzzer_Pin);
    }
    else
    {
        HAL_GPIO_WritePin(Relay_module_GPIO_Port, Relay_module_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET);
    }
}
