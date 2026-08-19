#include "apMain.h"
#include "myAdc.h"
#include "myUart.h"
#include "stm32f4xx_hal_adc.h"



#include <stdint.h>
#include <stdio.h>
#include <string.h>


extern ADC_HandleTypeDef hadc1;
void apInit(void){
     uartInit();
     adcInit();
   

}

float internal_temp=0;


void apMain(void){
    while (1)
    {
        adcUpdate();
        internal_temp = adcGetTemp();

        /* Teleplot 형식: plot:변수명=값 */
        printf("plot:temp=%.2f\n", internal_temp);

        HAL_Delay(100);
    }
}

