#include "apMain.h"
#include "myAdc.h"
#include "myUart.h"
#include "myDht11.h"
#include "stm32f4xx_hal_adc.h"
#include "myI2c.h"




#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "mylcd1602.h"


extern ADC_HandleTypeDef hadc1;
void apInit(void){
     uartInit();
     adcInit();
     dht11Init();
     i2cScan();
    lcd1602Init();
     lcd1602Clear();

}

float internal_temp=0;
dht11Data_t dht_data={0};
bool dht_status = false;



void apMain(void)
{
    
        char lcd_buf[17];

        lcd1602Cursor(0, 0);
        lcd1602Print("Hello World");

        lcd1602Cursor(1, 5);
        lcd1602Print("world");

        HAL_Delay(1000);
        lcd1602Clear();


    while (1)
    {
        adcUpdate();



        internal_temp = adcGetTemp();

        dht_status = dht11Read(&dht_data);

        if (dht_status == true)
        {
            lcd1602Cursor(0, 0);
            snprintf(lcd_buf, sizeof(lcd_buf),
                     "Temp: %.1f C",
                     dht_data.temperature);
            lcd1602Print(lcd_buf);

            lcd1602Cursor(1, 0);
            snprintf(lcd_buf, sizeof(lcd_buf),
                     "Humi: %.1f%%",
                     dht_data.humidity);
            lcd1602Print(lcd_buf);
        }
        else
        {
            lcd1602Cursor(0, 0);
            lcd1602Print("DHT11 FAIL      ");

            lcd1602Cursor(1, 0);
            lcd1602Print("Check sensor    ");
        }

        HAL_Delay(1000);
    }
}