/* USER CODE BEGIN Header */
/**
******************************************************************************
* @file : main.c
* @brief : Main program body
******************************************************************************
* @attention
*
* A 5kHz with 25% duty cycle square wave. Output is sent to PA5.
*
******************************************************************************
*/
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
void SystemClock_Config(void);
int main(void)
{
HAL_Init();
SystemClock_Config();
// Configure GPIO (PA5)
RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
GPIOA->MODER &= ~(GPIO_MODER_MODE5); //
GPIOA->MODER |= (1 << GPIO_MODER_MODE5_Pos);
GPIOA->OTYPER &= ~(GPIO_OTYPER_OT5);
GPIOA->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED5);
GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD5);
GPIOA->ODR |= (GPIO_ODR_OD5);
/// Configure TIM2 to interrupt
RCC->APB1ENR1 |= (RCC_APB1ENR1_TIM2EN);
TIM2->DIER |= TIM_DIER_CC1IE;
TIM2->DIER |= (TIM_DIER_UIE); // enable interrupt on update event
TIM2->SR &= ~(TIM_SR_UIF);
// TIM2->PSC = 0; // Set TIM2 prescaler to divide 4 MHz clock by 1
TIM2->ARR = 799; // Set auto-reload register to 799 for 200 µs period
TIM2->CCR1 = 199; // Set capture/compare register 1 to 199 for 50 µs
TIM2->CCER |= (TIM_CCER_CC1E);
TIM2->CR1 |= (TIM_CR1_CEN); //enable clock
NVIC->ISER[0] = (1 << (TIM2_IRQn & 0x1F));
__enable_irq(); // enable interrupts globally
while (1)
{}
}
// Timer 2 ISR
void TIM2_IRQHandler(void)
{
if (TIM2->SR & TIM_SR_CC1IF){
TIM2->SR &= ~(TIM_SR_CC1IF);
}
if (TIM2->SR & TIM_SR_UIF){
TIM2->SR &= ~(TIM_SR_UIF);
}
GPIOA->ODR ^= GPIO_ODR_OD5; // Toggle output pin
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
if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
{
Error_Handler();
}
/** Initializes the RCC Oscillators according to the specified parameters
* in the RCC_OscInitTypeDef structure.
*/
RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
RCC_OscInitStruct.MSIState = RCC_MSI_ON;
RCC_OscInitStruct.MSICalibrationValue = 0;
RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
{
Error_Handler();
}
/** Initializes the CPU, AHB and APB buses clocks
*/
RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
|RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
{
Error_Handler();
}
}
/* USER CODE BEGIN 4 */
/* USER CODE END 4 */
/**
* @brief This function is executed in case of error occurrence.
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
#ifdef USE_FULL_ASSERT
/**
* @brief Reports the name of the source file and the source line number
* where the assert_param error has occurred.
* @param file: pointer to the source file name
* @param line: assert_param error line source number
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
PART B Code
/* USER CODE BEGIN Header */
/**
******************************************************************************
* @file : main.c
* @brief : Main program body
******************************************************************************
* @attention
*
* Copyright (c) 2023 STMicroelectronics.
* All rights reserved.
*
* ISR processing management. Duty cycle set to 50% with the ARR = 0xFFFFFFFF. Output set to PA5
* and ISR execution time set to PA6. MCO is tracked by PA8.
*
******************************************************************************
*/
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
void SystemClock_Config(void);
int main(void)
{
HAL_Init();
SystemClock_Config();
// Configure GPIO (PA5)
RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
GPIOA->MODER &= ~(GPIO_MODER_MODE5); //
GPIOA->MODER |= (1 << GPIO_MODER_MODE5_Pos);
GPIOA->OTYPER &= ~(GPIO_OTYPER_OT5);
GPIOA->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED5);
GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD5);
GPIOA->ODR |= (GPIO_ODR_OD5);
// Configure GPIO (PA6)
GPIOA->MODER &= ~(GPIO_MODER_MODE6);
GPIOA->MODER |= (1 << GPIO_MODER_MODE6_Pos);
GPIOA->OTYPER &= ~(GPIO_OTYPER_OT6);
GPIOA->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED6);
GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD6);
GPIOA->ODR |= (GPIO_ODR_OD6);
/// Configure TIM2 to interrupt
RCC->APB1ENR1 |= (RCC_APB1ENR1_TIM2EN);
TIM2->DIER |= TIM_DIER_CC1IE;
TIM2->ARR = 0xFFFFFFFF; // Set auto-reload register to 799 for 200 µs period
TIM2->CCR1 = 399; // Set capture/compare register 1 to 199 for 50 µs
// Enable MCO, select MSI (4 MHz source)
RCC->CFGR = ((RCC->CFGR & ~(RCC_CFGR_MCOSEL)) | (RCC_CFGR_MCOSEL_0));
RCC->AHB2ENR |= (RCC_AHB2ENR_GPIOAEN);
GPIOA->MODER &= ~(GPIO_MODER_MODE8); // alternate function mode
GPIOA->MODER |= (2 << GPIO_MODER_MODE8_Pos);
GPIOA->OTYPER &= ~(GPIO_OTYPER_OT8); // Push-pull output
GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD8); // no resistor
GPIOA->OSPEEDR |= (GPIO_OSPEEDR_OSPEED8); // high speed
GPIOA->AFR[1] &= ~(GPIO_AFRH_AFSEL8); // select MCO function
TIM2->CCER |= (TIM_CCER_CC1E);
TIM2->CR1 |= (TIM_CR1_CEN); //enable clock
NVIC->ISER[0] = (1 << (TIM2_IRQn & 0x1F));
__enable_irq(); // enable interrupts globally
while (1)
{}
}
// Timer 2 ISR
void TIM2_IRQHandler(void)
{
GPIOA->ODR ^= GPIO_ODR_OD6;
TIM2->SR &= ~(TIM_SR_CC1IF);
TIM2->CCR1 += 400;
GPIOA->ODR ^= GPIO_ODR_OD5;
GPIOA->ODR ^= GPIO_ODR_OD6;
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
if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
{
Error_Handler();
}
/** Initializes the RCC Oscillators according to the specified parameters
* in the RCC_OscInitTypeDef structure.
*/
RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
RCC_OscInitStruct.MSIState = RCC_MSI_ON;
RCC_OscInitStruct.MSICalibrationValue = 0;
RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
{
Error_Handler();
}
/** Initializes the CPU, AHB and APB buses clocks
*/
RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
|RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
{
Error_Handler();
}
}
/* USER CODE BEGIN 4 */
/* USER CODE END 4 */
/**
* @brief This function is executed in case of error occurrence.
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
#ifdef USE_FULL_ASSERT
/**
* @brief Reports the name of the source file and the source line number
* where the assert_param error has occurred.
* @param file: pointer to the source file name
* @param line: assert_param error line source number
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