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

/* USER CODE BEGIN PV */
const uint8_t LED_CODE[] = {
    0x3F << 1, // 0
    0x06 << 1, // 1
    0x5B << 1, // 2
    0x4F << 1, // 3
    0x66 << 1, // 4
    0x6D << 1, // 5
    0x7D << 1, // 6
    0x07 << 1, // 7
    0x7F << 1, // 8
    0x6F << 1  // 9
};

uint8_t count = 0;         // Biến lưu giá trị đồng hồ (0 - 99)
uint8_t isRunning = 0;     // Trạng thái đồng hồ: 0 (Đang dừng), 1 (Đang chạy)

// Các biến lưu mốc thời gian để chạy đa nhiệm (không dùng HAL_Delay)
uint32_t last_tick_count = 0;
uint32_t last_tick_btn1 = 0;
uint32_t last_tick_btn2 = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void LED7SEG_Display(uint8_t value) {
    uint8_t hang_chuc = value / 10;
    uint8_t hang_don_vi = value % 10;

    // --- BẬT SỐ BÊN TRÁI (HÀNG CHỤC) ---
    // 1. Tắt cả 2 chữ số để chống lem màu
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_9 | GPIO_PIN_10, GPIO_PIN_SET);

    // 2. Xóa dữ liệu cũ trên PD1-PD8 và xuất mã chữ số hàng chục ra Port D
    uint32_t odr = GPIOD->ODR;
    odr &= ~(0x01FE); // Xóa bit từ PD1 đến PD8
    odr |= LED_CODE[hang_chuc];
    GPIOD->ODR = odr;

    // 3. Kéo chân PD9 xuống LOW để bật số bên trái
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_9, GPIO_PIN_RESET);
    HAL_Delay(2); // Giữ sáng 2ms

    // --- BẬT SỐ BÊN PHẢI (HÀNG ĐƠN VỊ) ---
    // 1. Tắt cả 2 chữ số
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_9 | GPIO_PIN_10, GPIO_PIN_SET);

    // 2. Xóa dữ liệu cũ và xuất mã chữ số hàng đơn vị ra Port D
    odr = GPIOD->ODR;
    odr &= ~(0x01FE);
    odr |= LED_CODE[hang_don_vi];
    GPIOD->ODR = odr;

    // 3. Kéo chân PD10 xuống LOW để bật số bên phải
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10, GPIO_PIN_RESET);
    HAL_Delay(2); // Giữ sáng 2ms
}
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

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
// 1. LIÊN TỤC QUÉT LED ĐỂ HIỂN THỊ SỐ
   LED7SEG_Display(count);

   // =================================================================
   // 2. KIỂM TRA NÚT NHẤN 1 (PA0) - START / PAUSE / RESUME
   // =================================================================
   if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET)
   {
	   // Chống dội phím (Debounce): Chỉ nhận diện nút bấm mỗi 200ms
	   if (HAL_GetTick() - last_tick_btn1 > 200)
	   {
		   if (count < 99) // Chỉ cho phép chạy/dừng nếu chưa kịch kim 99
		   {
			   isRunning = !isRunning; // Đảo trạng thái: Đang chạy <-> Dừng
			   if (isRunning == 1) {
				   // Nếu vừa Resume/Start, cập nhật lại mốc thời gian để đếm đủ 1 giây
				   last_tick_count = HAL_GetTick();
			   }
		   }
		   last_tick_btn1 = HAL_GetTick(); // Lưu lại mốc thời gian vừa bấm nút
	   }
   }

   // =================================================================
   // 3. KIỂM TRA NÚT NHẤN 2 (PA1) - RESET
   // =================================================================
   if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1) == GPIO_PIN_RESET)
   {
	   if (HAL_GetTick() - last_tick_btn2 > 200)
	   {
		   count = 0;            // Đưa đồng hồ về 00
		   isRunning = 0;        // Dừng đồng hồ
		   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET); // Tắt còi Buzzer

		   last_tick_btn2 = HAL_GetTick();
	   }
   }

   // =================================================================
   // 4. LOGIC ĐẾM THỜI GIAN VÀ KÍCH HOẠT BUZZER
   // =================================================================
   if (isRunning == 1)
   {
	   // Kiểm tra xem đã trôi qua đủ 1000ms (1 giây) kể từ lần đếm trước chưa
	   if (HAL_GetTick() - last_tick_count >= 1000)
	   {
		   count++; // Tăng thêm 1 giây

		   if (count >= 99)
		   {
			   count = 99; // Chốt ở 99
			   isRunning = 0; // Tự động dừng đếm
			   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET); // Kêu còi Buzzer
		   }

		   last_tick_count = HAL_GetTick(); // Ghi nhận lại mốc thời gian cho giây tiếp theo
	   }
   }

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
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, LED_DP_Pin|LED_A_Pin|LED_B_Pin|LED_C_Pin
                          |LED_D_Pin|LED_E_Pin|LED_F_Pin|LED_G_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, COM_LEFT_Pin|COM_RIGHT_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : BTN_START_Pin BTN_RESET_Pin */
  GPIO_InitStruct.Pin = BTN_START_Pin|BTN_RESET_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : BUZZER_Pin */
  GPIO_InitStruct.Pin = BUZZER_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(BUZZER_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_DP_Pin COM_LEFT_Pin COM_RIGHT_Pin LED_A_Pin
                           LED_B_Pin LED_C_Pin LED_D_Pin LED_E_Pin
                           LED_F_Pin LED_G_Pin */
  GPIO_InitStruct.Pin = LED_DP_Pin|COM_LEFT_Pin|COM_RIGHT_Pin|LED_A_Pin
                          |LED_B_Pin|LED_C_Pin|LED_D_Pin|LED_E_Pin
                          |LED_F_Pin|LED_G_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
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
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
