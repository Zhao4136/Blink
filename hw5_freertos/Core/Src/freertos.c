/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "adc.h"
#include "tim.h"
#include "usart.h" 
#include <stdio.h> 
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
uint8_t CRC8_Calc(uint8_t *data, uint8_t len);
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
volatile uint8_t g_mode=0;
volatile uint8_t g_adc_angle=0;
volatile uint8_t g_uart_angle = 90;
volatile uint8_t g_rx_byte = 0;
/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for InputTask */
osThreadId_t InputTaskHandle;
const osThreadAttr_t InputTask_attributes = {
  .name = "InputTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for ServoTask */
osThreadId_t ServoTaskHandle;
const osThreadAttr_t ServoTask_attributes = {
  .name = "ServoTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for LedTask */
osThreadId_t LedTaskHandle;
const osThreadAttr_t LedTask_attributes = {
  .name = "LedTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for UartTask */
osThreadId_t UartTaskHandle;
const osThreadAttr_t UartTask_attributes = {
  .name = "UartTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartInputTask(void *argument);
void StartServoTask(void *argument);
void StartLedTask(void *argument);
void StartUartTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of InputTask */
  InputTaskHandle = osThreadNew(StartInputTask, NULL, &InputTask_attributes);

  /* creation of ServoTask */
  ServoTaskHandle = osThreadNew(StartServoTask, NULL, &ServoTask_attributes);

  /* creation of LedTask */
  LedTaskHandle = osThreadNew(StartLedTask, NULL, &LedTask_attributes);

  /* creation of UartTask */
  UartTaskHandle = osThreadNew(StartUartTask, NULL, &UartTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartInputTask */
/**
* @brief Function implementing the InputTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartInputTask */
void StartInputTask(void *argument)
{
  /* USER CODE BEGIN StartInputTask */
  /* Infinite loop */
	uint16_t adc_raw=0;
	uint8_t key_cnt=0;
  for(;;)
  {
    HAL_ADC_Start (&hadc1);
		HAL_ADC_PollForConversion (&hadc1,10);
		adc_raw =(uint16_t)HAL_ADC_GetValue (&hadc1 );
		g_adc_angle =(uint8_t)(adc_raw *180/4095);
		if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == GPIO_PIN_RESET)
		{
			if(key_cnt<3)key_cnt ++;
			if(key_cnt ==3)
			{
				g_mode =(g_mode +1)%3;
				key_cnt =4;
			}
		
		}
		else {key_cnt =0;}
		vTaskDelay (20);
		
  }
  /* USER CODE END StartInputTask */
}

/* USER CODE BEGIN Header_StartServoTask */
/**
* @brief Function implementing the ServoTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartServoTask */
void StartServoTask(void *argument)
{
  /* USER CODE BEGIN StartServoTask */
	TickType_t lask_wake=0;
	uint8_t  cur_angle=90;
	uint8_t target=90;
	uint16_t ccr=0;
	__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2,1500);
	HAL_TIM_PWM_Start (&htim2 ,TIM_CHANNEL_2 );
	
  /* Infinite loop */
  for(;;)
  {
		 if(g_mode ==1)    target =g_adc_angle ;
		else if(g_mode ==2)target=g_uart_angle;
		else               {target =90;}
		
		 if(cur_angle < target) cur_angle++;
		 if(cur_angle > target) cur_angle--;
		 ccr = (uint16_t)(500 + cur_angle * 2000 / 180);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, ccr); 
		vTaskDelayUntil (&lask_wake ,20);
  }
  /* USER CODE END StartServoTask */
}

/* USER CODE BEGIN Header_StartLedTask */
/**
* @brief Function implementing the LedTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartLedTask */
void StartLedTask(void *argument)
{
  /* USER CODE BEGIN StartLedTask */
  /* Infinite loop */
  for(;;)
  {
   if(g_mode ==0)
	 {
			HAL_GPIO_TogglePin (GPIOA,GPIO_PIN_5 );
		 vTaskDelay (500);
	 }
	 else if(g_mode ==1)
	 {
		 HAL_GPIO_WritePin (GPIOA,GPIO_PIN_5,GPIO_PIN_SET );
		 vTaskDelay (50);
	 }
	 else
	 {
		 HAL_GPIO_TogglePin (GPIOA,GPIO_PIN_5 );
		 vTaskDelay (100);
	 }
	 }
  
  /* USER CODE END StartLedTask */
}

/* USER CODE BEGIN Header_StartUartTask */
/**
* @brief Function implementing the UartTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartUartTask */
void StartUartTask(void *argument)
{
  /* USER CODE BEGIN StartUartTask */
	uint8_t rx_byte=0;
	uint8_t buf[3];
	uint8_t cnt=0;
	char tx[16];
	int n=0;
	 HAL_UART_Receive_IT(&huart1, (uint8_t *)&g_rx_byte, 1);
  /* Infinite loop */
  for(;;)
  {	ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
		rx_byte = g_rx_byte;
		if(cnt==0&&rx_byte!=0xA5)
		continue;
		buf[cnt++]=rx_byte;
		if(cnt<3)continue;
		cnt=0;
		if((CRC8_Calc(buf ,2))==buf[2]&&(buf[1]<=180))
		{
			g_uart_angle =buf[1];
			n=sprintf (tx,"ANG=%d\r\n",buf[1]);
			HAL_UART_Transmit(&huart1 ,(uint8_t*)tx,(uint16_t)n,10);
		}
  }
  /* USER CODE END StartUartTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  BaseType_t woken = pdFALSE;

  if (huart->Instance == USART1)
  {
    vTaskNotifyGiveFromISR(UartTaskHandle, &woken);         
    HAL_UART_Receive_IT(&huart1, (uint8_t *)&g_rx_byte, 1);  
  }

  portYIELD_FROM_ISR(woken);
}
uint8_t CRC8_Calc(uint8_t *data, uint8_t len)
{
  uint8_t crc = 0x00;    
  uint8_t i;
  uint8_t j;

  for (i = 0; i < len; i++)
  {
    crc = (uint8_t)(crc ^ data[i]);   
    for (j = 0; j < 8; j++)          
    {
      if (crc & 0x80)                
      {
        crc = (uint8_t)((crc << 1) ^ 0x07);    }
      else                            
      {
        crc = (uint8_t)(crc << 1);             }
    }
  }

  return crc;
}
/* USER CODE END Application */

