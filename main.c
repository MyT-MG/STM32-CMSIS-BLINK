#include "stm32f1xx.h"   // CMSIS device header

void delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms * 800; i++)
        __NOP();   // simple software delay
}

int main(void)
{
    // 1. Enable clock for GPIOA
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    // 2. Configure PA1 as output (2 MHz push-pull)
    GPIOA->CRL &= ~(0xF << (1 * 4));  // clear bits
    GPIOA->CRL |=  (0x2 << (1 * 4));  // MODE=10, CNF=00

    while (1)
    {
        GPIOA->BSRR = (1 << 1);  // Set PA1 HIGH
        delay_ms(500);
        GPIOA->BRR  = (1 << 1);  // Set PA1 LOW
        delay_ms(500);
    }
}
