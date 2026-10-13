#include "stm32f4xx.h"
#include <stdint.h>

uint8_t data;

int main()
{
    RCC->AHB1ENR |= (1<<0);
    RCC->AHB1ENR |= (1<<2);

    GPIOA->MODER &= ~(3<<18);   
    GPIOA->MODER |=  (2<<18);

    GPIOA->MODER &= ~(3<<20);
    GPIOA->MODER |=  (2<<20);

    GPIOA->AFR[1] &= ~(0xFF); 
    GPIOA->AFR[1] |=  (7<<4) | (7<<8);

    GPIOC->MODER &= ~(3<<26); 
    GPIOC->MODER |=  (1<<26);

    GPIOC->ODR |= (1<<13);

    RCC->APB2ENR |= (1<<4); // Rcc enable for usart 1

    USART1->BRR = 0x0683; // for 9600 baud rate

    USART1->CR1 |= (1<<2); // enables receiver
    USART1->CR1 |= (1<<3); // enables transmitter
    USART1->CR1 |= (1<<13); // enables usart

    while(1)
    {
        while(!(USART1->SR & (1<<5))) {} // checks if data is received

        data = USART1->DR;

        if(data == 'A')
        {
            GPIOC->ODR &= ~(1<<13);
        }
        else if(data == 'B')
        {
            GPIOC->ODR |= (1<<13);
        }

        while(!(USART1->SR & (1<<7))) {}
        USART1->DR = data;
    }
}