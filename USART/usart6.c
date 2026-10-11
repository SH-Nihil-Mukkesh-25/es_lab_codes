#include "stm32f4xx.h"
#include <stdint.h>

uint8_t data;

int main()
{
    RCC->AHB1ENR |= (1<<2);

    GPIOC->MODER &= ~(3<<12);
    GPIOC->MODER |=  (2<<12);

    GPIOC->MODER &= ~(3<<14);
    GPIOC->MODER |=  (2<<14);

    GPIOC->AFR[0] &= ~(0xFF000000);
    GPIOC->AFR[0] |=  (8<<24) | (8<<28);

    GPIOC->MODER &= ~(3<<26);
    GPIOC->MODER |=  (1<<26);

    GPIOC->ODR |= (1<<13);

    RCC->APB2ENR |= (1<<5);

    USART6->BRR = 0x0683;

    USART6->CR1 |= (1<<2);
    USART6->CR1 |= (1<<3);
    USART6->CR1 |= (1<<13);

    while(1)
    {
        while(!(USART6->SR & (1<<5))) {}

        data = USART6->DR;

        if(data == 'A')
        {
            GPIOC->ODR &= ~(1<<13);
        }
        else if(data == 'B')
        {
            GPIOC->ODR |= (1<<13);
        }

        while(!(USART6->SR & (1<<7))) {}
        USART6->DR = data;
    }
}