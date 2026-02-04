#include <stdint.h>
#include <stm32f0xx_hal.h>
#include <stm32f0xx_hal_gpio.h>
/*
void My_HAL_GPIO_Init(GPIO_TypeDef  *GPIOx, GPIO_InitTypeDef *GPIO_Init)
{
}
*/
void My_HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef *GPIO_Init)
{
    uint32_t pin;

    for (pin = 0; pin < 16; pin++)
    {
        if (GPIO_Init->Pin & (1U << pin))
        {
           //MOder
            GPIOx->MODER &= ~(3U << (pin * 2));
            GPIOx->MODER |=  (GPIO_Init->Mode << (pin * 2));

            //Otyper
            GPIOx->OTYPER &= ~(1U << pin);
            GPIOx->OTYPER |=  ((GPIO_Init->Mode >> 4) & 0x1) << pin;

            //OSPEEDR
            GPIOx->OSPEEDR &= ~(3U << (pin * 2));
            GPIOx->OSPEEDR |=  (GPIO_Init->Speed << (pin * 2));

            //PUPDR
            GPIOx->PUPDR &= ~(3U << (pin * 2));
            GPIOx->PUPDR |=  (GPIO_Init->Pull << (pin * 2));
        }
    }
}


/*
void My_HAL_GPIO_DeInit(GPIO_TypeDef  *GPIOx, uint32_t GPIO_Pin)
{
}
*/

/*
GPIO_PinState My_HAL_GPIO_ReadPin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
    return -1;
}
*/

/*
void My_HAL_GPIO_WritePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState)
{
}
*/
void My_HAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState)
{
    if (PinState == GPIO_PIN_SET)
    {
        GPIOx->BSRR = GPIO_Pin;
    }
    else
    {
        GPIOx->BSRR = (uint32_t)GPIO_Pin << 16;
    }
}

/*
void My_HAL_GPIO_TogglePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
}
*/

void My_HAL_GPIO_TogglePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
GPIOx->ODR ^= GPIO_Pin;
}
