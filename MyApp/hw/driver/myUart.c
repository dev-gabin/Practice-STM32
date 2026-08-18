#include "myUart.h"
#include <stdio.h>
#include <string.h>


#ifdef __GNUC__
  #define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
  #define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif

PUTCHAR_PROTOTYPE
{
  /* Polling 방식으로 1바이트 전송 (전송 완료될 때까지 대기) */
  HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, 0xFFFF);
  return ch;
}


#define RX_BUF_SIZE 128

uint8_t rx_data;
uint8_t rx_buf[RX_BUF_SIZE];
uint8_t rx_buf_2[RX_BUF_SIZE];
//Enter추가

uint8_t input_buf[RX_BUF_SIZE];
uint16_t input_length = 0;



void uartInit(void){
  // HAL_UART_Receive_IT(&huart2,&rx_data,1);
  
  HAL_UARTEx_ReceiveToIdle_DMA(&huart2,rx_buf,RX_BUF_SIZE);

}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
  if (huart->Instance==USART2){
      if(rx_data=='a')
        printf("Hello STM32 Cortex-M4 USART Polling!\r\n");
      else 
        HAL_UART_Transmit(&huart2, rx_buf,RX_BUF_SIZE ,100);
      
       HAL_UART_Receive_DMA(&huart2,rx_buf, RX_BUF_SIZE);
   
  }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){
HAL_UART_Receive_DMA(&huart2,rx_buf, RX_BUF_SIZE);
}
  




void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
  
  if (huart->Instance==USART2) //pc에서 받아서 상대방 1으로 전송
  {
    
        
      
      // HAL_UART_Transmit(&huart1, rx_buf,Size ,100);
      for(uint16_t i=0;i<Size;i++)
      {
        if(rx_buf[i]=='\b' || rx_buf[i]==0x7F)
        {
          if(input_length>0)
          {
            input_length--;

            // HAL_UART_Transmit(
            // &huart2,
            // (uint8_t *)"\b \b",
            // 3,
            // 100
        // );
          }
        }
        
        
        else if(rx_buf[i]=='\r' || rx_buf[i]=='\n')
        { 
          if(input_length>0)
          {
            
            HAL_UART_Transmit(&huart1,input_buf,input_length ,100);
            input_length =0;}
          }

          else if(input_length<RX_BUF_SIZE)
          {
            input_buf[input_length]=rx_buf[i];
            input_length++;


        }
      }
           
      
      //  HAL_UART_DMAStop(&huart1);
      // memset(rx_buf, 0, Size);
      HAL_UARTEx_ReceiveToIdle_DMA(&huart2,rx_buf, RX_BUF_SIZE); 
  }

}