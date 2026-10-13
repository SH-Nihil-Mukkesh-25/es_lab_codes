
#include "stm32f4xx.h"  // STM32F4 register definitions
#include <stdint.h>     // Provides uint32_t

// Define the three operating states of the system.
typedef enum
{
    STOPPED,             // System is stopped
    RUNNING,             // Normal blinking mode
    EMERGENCY            // Emergency blinking mode
} State;

// Shared variables modified by interrupt handlers must be volatile.
volatile State state = STOPPED;  // Start in STOPPED state
volatile uint32_t tick = 0;       // Counts SysTick interrupts

int main(void)
{
    // --------------------------------------------------
    // 1. ENABLE GPIO CLOCKS
    // --------------------------------------------------

    RCC->AHB1ENR |= (1U << 0);    // Enable GPIOA clock
    RCC->AHB1ENR |= (1U << 1);    // Enable GPIOB clock
    RCC->AHB1ENR |= (1U << 2);    // Enable GPIOC clock

    // --------------------------------------------------
    // 2. CONFIGURE LED PINS AS OUTPUTS
    // MODER: 00 = input, 01 = output, 10 = alternate,
    //        11 = analog
    // --------------------------------------------------

    GPIOC->MODER &= ~(3U << 26);  // Clear PC13 mode bits
    GPIOC->MODER |=  (1U << 26);  // PC13 = output

    GPIOC->MODER &= ~(3U << 28);  // Clear PC14 mode bits
    GPIOC->MODER |=  (1U << 28);  // PC14 = output

    GPIOB->MODER &= ~(3U << 18);  // Clear PB9 mode bits
    GPIOB->MODER |=  (1U << 18);  // PB9 = output

    // --------------------------------------------------
    // 3. CONFIGURE BUTTON PINS AS INPUTS
    // PA0 = Emergency, PA6 = Start, PB10 = Stop
    // --------------------------------------------------

    GPIOA->MODER &= ~(3U << 0);   // PA0 = input
    GPIOA->MODER &= ~(3U << 12);  // PA6 = input
    GPIOB->MODER &= ~(3U << 20);  // PB10 = input

    // --------------------------------------------------
    // 4. ENABLE INTERNAL PULL-UP RESISTORS
    // PUPDR: 01 = pull-up
    // Buttons are assumed to connect the pin to GND
    // when pressed, producing a falling edge.
    // --------------------------------------------------

    GPIOA->PUPDR &= ~(3U << 0);   // Clear PA0 pull setting
    GPIOA->PUPDR |=  (1U << 0);   // PA0 pull-up

    GPIOA->PUPDR &= ~(3U << 12);  // Clear PA6 pull setting
    GPIOA->PUPDR |=  (1U << 12);  // PA6 pull-up

    GPIOB->PUPDR &= ~(3U << 20);  // Clear PB10 pull setting
    GPIOB->PUPDR |=  (1U << 20);  // PB10 pull-up

    // --------------------------------------------------
    // 5. INITIALISE THE LED OUTPUTS
    // Assumption: PC13 LED is active-low.
    // PC14 and PB9 are assumed active-high.
    // --------------------------------------------------

    GPIOC->ODR |=  (1U << 13);    // PC13 OFF
    GPIOC->ODR &= ~(1U << 14);   // PC14 OFF
    GPIOB->ODR &= ~(1U << 9);    // PB9 OFF

    // --------------------------------------------------
    // 6. ENABLE SYSCFG CLOCK
    // SYSCFG connects GPIO ports to EXTI lines.
    // --------------------------------------------------

    RCC->APB2ENR |= (1U << 14);  // Enable SYSCFG clock

    // EXTI0 must use PA0: port selection value 0000.
    SYSCFG->EXTICR[0] &= ~(0xFU << 0);

    // EXTI6 must use PA6: port selection value 0000.
    SYSCFG->EXTICR[1] &= ~(0xFU << 8);

    // EXTI10 must use PB10: port selection value 0001.
    SYSCFG->EXTICR[2] &= ~(0xFU << 8);
    SYSCFG->EXTICR[2] |=  (0x1U << 8);

    // --------------------------------------------------
    // 7. CONFIGURE EXTI INTERRUPTS
    // IMR enables interrupt requests.
    // FTSR selects falling-edge triggering.
    // --------------------------------------------------

    EXTI->IMR |= (1U << 0);       // Unmask EXTI0
    EXTI->IMR |= (1U << 6);       // Unmask EXTI6
    EXTI->IMR |= (1U << 10);      // Unmask EXTI10

    EXTI->RTSR &= ~(1U << 0);     // Disable rising edge
    EXTI->RTSR &= ~(1U << 6);     // Disable rising edge
    EXTI->RTSR &= ~(1U << 10);    // Disable rising edge

    EXTI->FTSR |= (1U << 0);      // PA0 falling edge
    EXTI->FTSR |= (1U << 6);      // PA6 falling edge
    EXTI->FTSR |= (1U << 10);     // PB10 falling edge

    // Clear any old pending interrupt flags.
    EXTI->PR = (1U << 0);
    EXTI->PR = (1U << 6);
    EXTI->PR = (1U << 10);

    // --------------------------------------------------
    // 8. ENABLE INTERRUPTS IN THE NVIC
    // --------------------------------------------------

    NVIC_EnableIRQ(EXTI0_IRQn);      // Emergency: PA0
    NVIC_EnableIRQ(EXTI9_5_IRQn);    // Start: PA6
    NVIC_EnableIRQ(EXTI15_10_IRQn); // Stop: PB10

    // --------------------------------------------------
    // 9. CONFIGURE SYSTICK
    // Assumes the processor clock is 16 MHz.
    // 800000 clock cycles = 50 ms.
    // CTRL = 7 enables counter, interrupt and processor clock.
    // --------------------------------------------------

    SysTick->LOAD = 800000U - 1U;  // Generate a 50 ms period
    SysTick->VAL  = 0U;            // Reset current counter
    SysTick->CTRL = 7U;             // Enable SysTick + interrupt

    // --------------------------------------------------
    // 10. MAIN LOOP
    // Interrupt handlers do the work, so the main loop
    // can remain empty.
    // --------------------------------------------------

    while (1)
    {
        // Wait for interrupts.
    }
}

// ======================================================
// EXTI6 HANDLER: START BUTTON (PA6)
// ======================================================

void EXTI9_5_IRQHandler(void)
{
    if (EXTI->PR & (1U << 6))       // Check EXTI6 pending flag
    {
        EXTI->PR = (1U << 6);       // Clear EXTI6 flag

        state = RUNNING;            // Change to RUNNING
        tick = 0U;                  // Reset timing counter

        GPIOC->ODR &= ~(1U << 14);  // PC14 starts OFF
        GPIOC->ODR |=  (1U << 13);  // PC13 OFF (active-low)
        GPIOB->ODR &= ~(1U << 9);   // PB9 OFF
    }
}

// ======================================================
// EXTI10 HANDLER: STOP BUTTON (PB10)
// ======================================================

void EXTI15_10_IRQHandler(void)
{
    if (EXTI->PR & (1U << 10))      // Check EXTI10 flag
    {
        EXTI->PR = (1U << 10);      // Clear EXTI10 flag

        state = STOPPED;            // Change to STOPPED
        tick = 0U;                  // Reset counter

        GPIOC->ODR &= ~(1U << 14);  // PC14 OFF
        GPIOC->ODR &= ~(1U << 13);  // PC13 ON (active-low)
        GPIOB->ODR &= ~(1U << 9);   // PB9 OFF
    }
}

// ======================================================
// EXTI0 HANDLER: EMERGENCY BUTTON (PA0)
// ======================================================

void EXTI0_IRQHandler(void)
{
    if (EXTI->PR & (1U << 0))       // Check EXTI0 flag
    {
        EXTI->PR = (1U << 0);       // Clear EXTI0 flag

        state = EMERGENCY;          // Change to EMERGENCY
        tick = 0U;                  // Reset counter

        GPIOC->ODR &= ~(1U << 14);  // PC14 OFF
        GPIOC->ODR |=  (1U << 13);  // PC13 OFF (active-low)
        GPIOB->ODR &= ~(1U << 9);   // PB9 starts OFF
    }
}

// ======================================================
// SYSTICK HANDLER: EXECUTES EVERY 50 ms
// ======================================================

void SysTick_Handler(void)
{
    if (state == RUNNING)           // Normal running mode
    {
        tick++;                     // Count 50 ms intervals

        if (tick >= 10U)            // 10 x 50 ms = 500 ms
        {
            GPIOC->ODR ^= (1U << 14); // Toggle PC14
            tick = 0U;               // Restart counting
        }
    }
    else if (state == EMERGENCY)    // Emergency mode
    {
        tick++;                     // Count 50 ms intervals

        if (tick >= 1U)             // Toggle every 50 ms
        {
            GPIOB->ODR ^= (1U << 9); // Toggle PB9
            tick = 0U;               // Restart counting
        }
    }
    else                            // STOPPED mode
    {
        tick = 0U;                  // Keep counter reset
        GPIOC->ODR &= ~(1U << 14); // Ensure PC14 OFF
        GPIOC->ODR &= ~(1U << 13); // PC13 ON (active-low)
        GPIOB->ODR &= ~(1U << 9);  // Ensure PB9 OFF
    }
}
