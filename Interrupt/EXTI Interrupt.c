/*
 * EXTI INTERRUPT
 *
 * PA6  -> Push Button 1
 * PB10 -> Push Button 2
 * PC14 -> LED
 *
 * PA6  pressed  -> LED ON
 * PB10 pressed  -> LED OFF
 */

#include "stm32f4xx.h"


int main(void)
{
    /*------------------------------------------------------
      1. Enable GPIOA, GPIOB and GPIOC clocks
    ------------------------------------------------------*/
    RCC->AHB1ENR |= (1U << 0);     // GPIOA clock
    RCC->AHB1ENR |= (1U << 1);     // GPIOB clock
    RCC->AHB1ENR |= (1U << 2);     // GPIOC clock


    /*------------------------------------------------------
      2. Configure PC14 as output
    ------------------------------------------------------*/
    GPIOC->MODER &= ~(3U << 28);
    GPIOC->MODER |=  (1U << 28);


    /*------------------------------------------------------
      3. Configure PA6 and PB10 as input
    ------------------------------------------------------*/
    GPIOA->MODER &= ~(3U << 12);    // PA6 input
    GPIOB->MODER &= ~(3U << 20);    // PB10 input


    /*------------------------------------------------------
      Enable internal pull-up for PA6 and PB10
    ------------------------------------------------------*/
    GPIOA->PUPDR &= ~(3U << 12);
    GPIOA->PUPDR |=  (1U << 12);     // PA6 pull-up

    GPIOB->PUPDR &= ~(3U << 20);
    GPIOB->PUPDR |=  (1U << 20);     // PB10 pull-up


    /*------------------------------------------------------
      4. Enable SYSCFG clock
    ------------------------------------------------------*/
    RCC->APB2ENR |= (1U << 14);


    /*------------------------------------------------------
      5. Configure EXTI6 for PA6
    ------------------------------------------------------*/

    /* Clear EXTI6 source selection */
    SYSCFG->EXTICR[1] &= ~(0xFU << 8);

    /* 0000 = GPIOA
       Therefore EXTI6 is connected to PA6 */
    SYSCFG->EXTICR[1] |= (0x0U << 8);


    /*------------------------------------------------------
      Configure EXTI10 for PB10
    ------------------------------------------------------*/

    /* Clear EXTI10 source selection */
    SYSCFG->EXTICR[2] &= ~(0xFU << 8);

    /* 0001 = GPIOB
       Therefore EXTI10 is connected to PB10 */
    SYSCFG->EXTICR[2] |= (0x1U << 8);


    /*------------------------------------------------------
      6. Enable EXTI interrupt lines
    ------------------------------------------------------*/
    EXTI->IMR |= (1U << 6);          // Enable EXTI6
    EXTI->IMR |= (1U << 10);         // Enable EXTI10


    /*------------------------------------------------------
      7. Select falling-edge trigger
    ------------------------------------------------------*/
    EXTI->FTSR |= (1U << 6);         // PA6 falling edge
    EXTI->FTSR |= (1U << 10);        // PB10 falling edge


    /*------------------------------------------------------
      8. Enable interrupts in NVIC
    ------------------------------------------------------*/
    NVIC_EnableIRQ(EXTI9_5_IRQn);     // EXTI5 to EXTI9
    NVIC_EnableIRQ(EXTI15_10_IRQn);   // EXTI10 to EXTI15


    /*------------------------------------------------------
      Main loop
      CPU waits for interrupts
    ------------------------------------------------------*/
    while (1)
    {
        /* Nothing required here */
    }
}


/*==========================================================
  EXTI9_5 INTERRUPT HANDLER
  Handles PA6 / EXTI6
==========================================================*/
void EXTI9_5_IRQHandler(void)
{
    /* Check whether EXTI6 caused the interrupt */
    if (EXTI->PR & (1U << 6))
    {
        /* Clear pending interrupt */
        EXTI->PR |= (1U << 6);

        /* PA6 pressed -> LED ON */
        GPIOC->ODR |= (1U << 14);
    }
}


/*==========================================================
  EXTI15_10 INTERRUPT HANDLER
  Handles PB10 / EXTI10
==========================================================*/
void EXTI15_10_IRQHandler(void)
{
    /* Check whether EXTI10 caused the interrupt */
    if (EXTI->PR & (1U << 10))
    {
        /* Clear pending interrupt */
        EXTI->PR |= (1U << 10);

        /* PB10 pressed -> LED OFF */
        GPIOC->ODR &= ~(1U << 14);
    }
}