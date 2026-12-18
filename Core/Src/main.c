/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "adc.h"
#include "dac.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "fsmc.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "bsp_led.h"
#include "bsp_key.h"
#include "bsp_usart.h"
#include "bsp_adc.h"
#include "bsp_lcd.h"
#include "bsp_spectrum.h"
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

/* USER CODE BEGIN PV */

volatile uint32_t u32Tick = 0; // System Tick
uint16_t uChangeable_Resistor_Voltage = 0;
uint16_t uTestValue = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */


/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  
  // uint32_t u32LED0_Tick = 0; // 紀錄上一次LED0動作的時間
  ekeyKeyEvent ekeyEvent0; // 紀錄key0事件
  ekeyKeyEvent ekeyEvent1; // 紀錄key1事件
  eusartUSART_Cmd eusartCMD; // 紀錄串口RX收到什麼指令

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
  LL_SYSTICK_EnableIT();
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART1_UART_Init();
  MX_TIM3_Init();
  MX_ADC1_Init();
  MX_FSMC_Init();
  MX_DAC_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */

  // LL_TIM_EnableARRPreload(TIM3);
  LL_TIM_CC_EnableChannel(TIM3,LL_TIM_CHANNEL_CH2);
  LL_TIM_EnableCounter(TIM3);  
  LL_TIM_EnableCounter(TIM2);

  vusartUSART_Init();
  vusartUSART_TX_By_DMA_Init();
  vusartUSART_RX_By_DMA_Init();
  vspectrumDAC_DMA_Init();
  // vusartUSART_StartRX();

  vkeyKey_Init(KEY0_GPIO_Port, KEY0_Pin, ACTIVE_LOW, &tKey0);
  vkeyKey_Init(KEY1_GPIO_Port, KEY1_Pin, ACTIVE_LOW, &tKey1);

  // vadcADC1_Init();
  // vadcADC1_Read();

  vlcdLCD_Init();
  lvgl_Port_Init();
  // vspectrumDrawGrid();
  // lv_init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {        
    #ifdef TEST_LVGL
    lv_obj_t *label = lv_label_create(lv_screen_active());
    lv_label_set_text(label, "Hello LVGL");
    lv_obj_center(label);
    lv_timer_handler();
    LL_mDelay(5);
    #else
    /* 接收串口訊息並執行動作 */
    eusartCMD = eusartUSART_Poll();
    switch (eusartCMD)
    {
    case USART_CMD_LED_ON:
        vledLed_On(&LED1);
        vusartUSART_Print("RX test success!!!");
      break;
    case USART_CMD_UNKNOWN:
        vusartUSART_Print("unknown!");
        vusartUSART_Print("speed test");
        TRACE("trace test!!");
      break;
    default:        
      break;
    }
    /* key0 key1狀態讀取以及事件發生時要執行什麼動作 */
    vkeyKey_Tick(&tKey0);
    vkeyKey_Tick(&tKey1);
    ekeyEvent0 = ekeyKey_GetEvent(&tKey0);
    ekeyEvent1 = ekeyKey_GetEvent(&tKey1);

    switch (ekeyEvent0)
    {
    case KEY_EVENT_PRESS:
      vledLed_Toggle(&LED0);
      vledLed_Toggle(&LED1);
      // vledLed_PWM_CCR_Change(0);
      // vlcdLCD_Draw_Line(0, 0, 238, 3, GREEN);
      // vspectrumUpdate_Waveform(uspectrumSin_Table);
      // vlcdLCD_Clear(BLUE);
      // vusartUSART_Print("voltage : %d mV", uChangeable_Resistor_Voltage);
      // vusartUSART_Print("Test Value : %d", uTestValue); // if value = 255 means error existing!      
      break;
    case KEY_EVENT_LONG_PRESS:
      vledLed_Off(&LED0);
      vledLed_Off(&LED1);
      // vledLed_PWM_CCR_Change(100);      
      // vusartUSART_Print("long press test");
      break;
    case KEY_EVENT_RELEASE:
      break;  
    default:
      break;
    }

    switch (ekeyEvent1)
    {
    case KEY_EVENT_PRESS:
      vledLed_Toggle(&LED0);
      vledLed_Toggle(&LED1);
      // vusartUSART_Print("LCD ID : 0x%x", LCD_Info.id);
      // vusartUSART_Print("voltage : %d mV", uChangeable_Resistor_Voltage);
      // vledLed_Off(&LED1);
      break;
    case KEY_EVENT_LONG_PRESS:
      vledLed_Off(&LED0);
      vledLed_Off(&LED1);
      // vledLed_Toggle(&LED1);
      break;
    case KEY_EVENT_RELEASE:
      break;  
    default:
      break;
    }
    
    // uChangeable_Resistor_Voltage = uadcADC1_GetVoltage();
    // vadcADC1_Read();
    #endif
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  LL_FLASH_SetLatency(LL_FLASH_LATENCY_2);
  while(LL_FLASH_GetLatency()!= LL_FLASH_LATENCY_2)
  {
  }
  LL_RCC_HSE_Enable();

   /* Wait till HSE is ready */
  while(LL_RCC_HSE_IsReady() != 1)
  {

  }
  LL_RCC_HSE_EnableCSS();
  LL_RCC_PLL_ConfigDomain_SYS(LL_RCC_PLLSOURCE_HSE_DIV_1, LL_RCC_PLL_MUL_9);
  LL_RCC_PLL_Enable();

   /* Wait till PLL is ready */
  while(LL_RCC_PLL_IsReady() != 1)
  {

  }
  LL_RCC_SetAHBPrescaler(LL_RCC_SYSCLK_DIV_1);
  LL_RCC_SetAPB1Prescaler(LL_RCC_APB1_DIV_2);
  LL_RCC_SetAPB2Prescaler(LL_RCC_APB2_DIV_1);
  LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_PLL);

   /* Wait till System clock is ready */
  while(LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_PLL)
  {

  }
  LL_SetSystemCoreClock(72000000);

   /* Update the time base */
  if (HAL_InitTick (TICK_INT_PRIORITY) != HAL_OK)
  {
    Error_Handler();
  }
  LL_RCC_SetADCClockSource(LL_RCC_ADC_CLKSRC_PCLK2_DIV_8);
}

/* USER CODE BEGIN 4 */

/**
  * @brief Get System Tick
  * @param None
  * @retval None
  */
uint32_t u32GetTick(void){
  return u32Tick;
}

void vIncTick(void){
  u32Tick++;
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
//   /* User can add his own implementation to report the HAL error return state */
  uTestValue = 255;
  // __disable_irq();
//   while (1)
//   {
//   }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
//   /* User can add his own implementation to report the file name and line number,
//      ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
