/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
uint8_t button_flag = 0;
/* USER CODE END Variables */
osThreadId defaultTaskHandle;
osThreadId Led_GreenHandle;
osThreadId Led_RedHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void const * argument);
void led_green(void const * argument);
void led_red(void const * argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
  /* place for user code */
}
/* USER CODE END GET_IDLE_TASK_MEMORY */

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
  /* definition and creation of defaultTask */
  osThreadDef(defaultTask, StartDefaultTask, osPriorityNormal, 0, 128);
  defaultTaskHandle = osThreadCreate(osThread(defaultTask), NULL);

  /* definition and creation of Led_Green */
  osThreadDef(Led_Green, led_green, osPriorityIdle, 0, 128);
  Led_GreenHandle = osThreadCreate(osThread(Led_Green), NULL);

  /* definition and creation of Led_Red */
  osThreadDef(Led_Red, led_red, osPriorityIdle, 0, 128);
  Led_RedHandle = osThreadCreate(osThread(Led_Red), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_led_green */
/**
* @brief Function implementing the Led_Green thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_led_green */
void led_green(void const * argument)
{
  /* USER CODE BEGIN led_green */
  /* Infinite loop */
  for(;;)
  {
    HAL_GPIO_TogglePin(GPIOG,Led_green_Pin);
    osDelay(100);
  }
  /* USER CODE END led_green */
}

/* USER CODE BEGIN Header_led_red */
/**
* @brief Function implementing the Led_Red thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_led_red */
void led_red(void const * argument)
{
  /* USER CODE BEGIN led_red */
  /* Infinite loop */
  for(;;)
  {
    if( HAL_GPIO_ReadPin(GPIOA,Button_Pin) == GPIO_PIN_SET && button_flag == 0)
    {
        vTaskDelay(50);
        if( HAL_GPIO_ReadPin(GPIOA,Button_Pin) == GPIO_PIN_SET)
        {
            button_flag = 1;
            HAL_GPIO_WritePin(GPIOG,Led_red_Pin,GPIO_PIN_SET);
        }
    }
    if( HAL_GPIO_ReadPin(GPIOA,Button_Pin) == GPIO_PIN_RESET && button_flag == 1)
    {
        vTaskDelay(50);
        if( HAL_GPIO_ReadPin(GPIOA,Button_Pin) == GPIO_PIN_RESET)
        {
            button_flag = 0;
            HAL_GPIO_WritePin(GPIOG,Led_red_Pin,GPIO_PIN_RESET);
        }
    }
    osDelay(1);
  }
  /* USER CODE END led_red */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */
