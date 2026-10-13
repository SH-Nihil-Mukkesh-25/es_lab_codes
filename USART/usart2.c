#include "stm32f4xx.h"
#include <stdint.h>

uint8_t data;

int main()
{
    RCC->AHB1ENR |= (1<<0);
    RCC->AHB1ENR |= (1<<2);

    GPIOA->MODER &= ~(3<<4);
    GPIOA->MODER |=  (2<<4);

    GPIOA->MODER &= ~(3<<6);
    GPIOA->MODER |=  (2<<6);

    GPIOA->AFR[0] &= ~(0xFF);
    GPIOA->AFR[0] |=  (7<<8) | (7<<12);

    GPIOC->MODER &= ~(3<<26);
    GPIOC->MODER |=  (1<<26);

    GPIOC->ODR |= (1<<13);

    RCC->APB1ENR |= (1<<17);

    USART2->BRR = 0x0683;

    USART2->CR1 |= (1<<2);
    USART2->CR1 |= (1<<3);
    USART2->CR1 |= (1<<13);

    while(1)
    {
        while(!(USART2->SR & (1<<5))) {}
        
        data = USART2->DR;

        if(data == 'A')
        {
            GPIOC->ODR &= ~(1<<13);
        }
        else if(data == 'B')
        {
            GPIOC->ODR |= (1<<13);
        }

        while(!(USART2->SR & (1<<7))) {}
        USART2->DR = data;
    }
}