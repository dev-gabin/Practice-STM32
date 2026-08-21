#include "apMain.h"
#include "myAdc.h"
#include "myUart.h"
#include "myDht11.h"
#include "stm32f4xx_hal_adc.h"
#include "myI2c.h"
#include "myMpu6050.h"
#include "mySsd1306.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h> // bool 타입을 위해 추가
#include "mylcd1602.h"

static mpu6050Data_t mpu_data={0};
extern ADC_HandleTypeDef hadc1;

void apInit(void)
{
    uartInit();
    adcInit();
    dht11Init();
    
    lcd1602Init();
    lcd1602Clear();
    i2cScan();
    mpu6050Init();
    ssd1306Init();
}

float internal_temp=0;
dht11Data_t dht_data={0};
bool dht_status = false;

void apMain(void)
{
    uint32_t tick_1000 = 0;
    uint32_t tick_250 = 0;
    uint32_t tick_100 = 0;
    uint32_t tick_50 = 0;
    uint32_t current_tick = 0;
    

    ssd1306Clear();
    ssd1306DrawRect(0, 0, SSD1306_WIDTH, SSD1306_HEIGHT, SSD1306_COLOR_WHITE);
    ssd1306DrawString(8, 3, "STM32 MULIT_SENSOR", SSD1306_COLOR_WHITE);
    ssd1306DrawLine(4, 13, 124, 13, SSD1306_COLOR_WHITE);
 
    

        ssd1306Update();

    while (1)
    {
        current_tick = HAL_GetTick(); 
        
        // 1000ms 주기
        if(current_tick - tick_1000 >= 1000){
             tick_1000 = current_tick;
        }
        
        // 250ms 주기
        if(current_tick - tick_250 >= 250){ 
            tick_250 = current_tick;
            
            adcUpdate();
            dht_status = dht11Read(&dht_data);
            internal_temp = adcGetTemp();

            lcd1602Clear();
            lcd1602Cursor(0, 0);
            lcd1602Printf("Temp %.2f/%.2f", internal_temp, dht_data.temperature);
            lcd1602Cursor(1, 0);
            lcd1602Printf("Humi %.2f", dht_data.humidity);
        } // <--- 수정됨: 250ms if문의 닫는 중괄호를 여기에 추가했습니다!
        
        // 100ms 주기
        if(current_tick - tick_100 >= 100){
             tick_100 = current_tick;
             
             if(mpu6050Read(&mpu_data)){
                 printf(">acc_x:%.3f\r\n>acc_y:%.3f\r\n>acc_z:%.3f\r\n>gyro_x:%.3f\r\n>gyro_y:%.3f\r\n>gyro_z:%.3f\r\n",
                    mpu_data.accel_x,
                    mpu_data.accel_y,
                    mpu_data.accel_z,
                    mpu_data.gyro_x,
                    mpu_data.gyro_y,
                    mpu_data.gyro_z
                 );
                char oled_buf[20];

                ssd1306Clear();

                ssd1306DrawRect(0, 0, SSD1306_WIDTH, SSD1306_HEIGHT, SSD1306_COLOR_WHITE);
                ssd1306DrawString(8, 3, "STM32 MULIT_SENSOR", SSD1306_COLOR_WHITE);
                ssd1306DrawLine(4, 13, 124, 13, SSD1306_COLOR_WHITE);
                
                ssd1306DrawEmoji(2,  17, 0);
                ssd1306DrawEmoji(14, 17, 1);
                ssd1306DrawEmoji(26, 17, 2);
                ssd1306DrawEmoji(38, 17, 3);
                ssd1306DrawEmoji(50, 17, 4);
                ssd1306DrawEmoji(62, 17, 5);
                ssd1306DrawEmoji(74, 17, 6);
                ssd1306DrawEmoji(86, 17, 7);
                ssd1306DrawEmoji(98, 17, 8);

                ssd1306DrawHeart(112, 17);
                
                snprintf(oled_buf, sizeof(oled_buf), "GX: %.2f", mpu_data.gyro_x);
                ssd1306DrawString(5, 33, oled_buf, SSD1306_COLOR_WHITE);

                snprintf(oled_buf, sizeof(oled_buf), "GY: %.2f", mpu_data.gyro_y);
                ssd1306DrawString(5, 43, oled_buf, SSD1306_COLOR_WHITE);

                snprintf(oled_buf, sizeof(oled_buf), "GZ: %.2f", mpu_data.gyro_z);
                ssd1306DrawString(5, 53, oled_buf, SSD1306_COLOR_WHITE);

                ssd1306Update();
                        
                    }
                }
        
        // 50ms 주기
        if(current_tick - tick_50 >= 50){
             tick_50 = current_tick;
        }
    }
}