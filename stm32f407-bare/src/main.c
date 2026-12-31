#include <stdint.h>
#include "armarchexp.h"


#define REG32(a)      (*(volatile uint32_t *)(a))
#define RCC_AHB1ENR   REG32(0x40023830u)
#define GPIOD_MODER   REG32(0x40020C00u)
#define GPIOD_BSRR    REG32(0x40020C18u)
#define SYST_CSR      REG32(0xE000E010u)
#define SYST_RVR      REG32(0xE000E014u)
#define SYST_CVR      REG32(0xE000E018u)

#define LED_FIRST     12u            /* PD12..PD15: green, orange, red, blue */
#define CPU_HZ        16000000u      /* HSI, the reset default */

static volatile uint32_t ticks;

void SysTick_Handler(void)
{
    ticks++;
}

static void delay_ms(uint32_t ms)
{
    uint32_t start = ticks;
    while ((ticks - start) < ms) {
        __asm volatile ("wfi");
    }
}

int main(void)
{
    test_function();
    RCC_AHB1ENR |= (1u << 3);        /* GPIOD clock */
    (void)RCC_AHB1ENR;               /* wait for the clock to take effect */

    for (uint32_t pin = LED_FIRST; pin < LED_FIRST + 4u; pin++) {
        GPIOD_MODER = (GPIOD_MODER & ~(3u << (pin * 2u))) | (1u << (pin * 2u));
    }

    SYST_RVR = (CPU_HZ / 1000u) - 1u;
    SYST_CVR = 0u;
    SYST_CSR = 7u;                   /* core clock, interrupt, enable */

    uint32_t i = 0u;
    for (;;) {
        uint32_t pin = LED_FIRST + (i++ % 4u);
        GPIOD_BSRR = 1u << pin;          /* set */
        delay_ms(150u);
        GPIOD_BSRR = 1u << (pin + 16u);  /* reset */
    }
}
