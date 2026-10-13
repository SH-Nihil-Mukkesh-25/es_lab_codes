#include "stm32f4xx.h"
#include <stdint.h>

void USART2_SendChar(char ch)
{
    while(!(USART2->SR & (1<<7))) {}

    USART2->DR = ch;
}

void USART2_SendString(char *str)
{
    while(*str)
    {
        USART2_SendChar(*str);
        str++;
    }
}

void USART2_SendNumber(uint16_t num)
{
    char buffer[6];
    int i = 0;

    if(num == 0)
    {
        USART2_SendChar('0');
        return;
    }

    while(num > 0)
    {
        buffer[i++] = (num % 10) + '0';
        num = num / 10;
    }

    while(i > 0)
    {
        USART2_SendChar(buffer[--i]);
    }
}

int main()
{
    uint16_t adc_value;

    RCC->AHB1ENR |= (1<<0);

    GPIOA->MODER |= (3<<0); // AN0

    GPIOA->MODER &= ~(3<<4);
    GPIOA->MODER |=  (2<<4); // PA5 -> TX2

    GPIOA->MODER &= ~(3<<6);
    GPIOA->MODER |=  (2<<6); // PA6 -> RX2

    GPIOA->AFR[0] &= ~(0xFF00);
    GPIOA->AFR[0] |=  (7<<8) | (7<<12);

    RCC->APB1ENR |= (1<<17);

    USART2->BRR = 0x0683;

    USART2->CR1 |= (1<<2);
    USART2->CR1 |= (1<<3);
    USART2->CR1 |= (1<<13);

    RCC->APB2ENR |= (1<<8);

    ADC1->SQR1 = 0;
    ADC1->SQR3 = 0;

    ADC1->CR2 |= (1<<0);

    while(1)
    {
        ADC1->CR2 |= (1<<30);

        while(!(ADC1->SR & (1<<1))) {}

        adc_value = ADC1->DR;

        USART2_SendString("POT Value = ");
        USART2_SendNumber(adc_value);
        USART2_SendString("\r\n");

        for(volatile uint32_t i = 0; i < 500000; i++);
    }
}