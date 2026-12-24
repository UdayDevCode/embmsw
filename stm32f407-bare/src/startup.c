#include <stdint.h>

/* Symbols from the linker script */
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;

int main(void);
void Reset_Handler(void);
void Default_Handler(void);

#define ALIAS __attribute__((weak, alias("Default_Handler")))
void NMI_Handler(void)        ALIAS;
void HardFault_Handler(void)  ALIAS;
void MemManage_Handler(void)  ALIAS;
void BusFault_Handler(void)   ALIAS;
void UsageFault_Handler(void) ALIAS;
void SVC_Handler(void)        ALIAS;
void DebugMon_Handler(void)   ALIAS;
void PendSV_Handler(void)     ALIAS;
void SysTick_Handler(void)    ALIAS;

typedef void (*vector_t)(void);

/* 16 core exceptions + 82 device IRQs. The table needs two GNU C extensions. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
__attribute__((section(".isr_vector"), used))
const vector_t vector_table[16 + 82] = {
    (vector_t)&_estack,
    Reset_Handler,
    NMI_Handler,
    HardFault_Handler,
    MemManage_Handler,
    BusFault_Handler,
    UsageFault_Handler,
    0, 0, 0, 0,
    SVC_Handler,
    DebugMon_Handler,
    0,
    PendSV_Handler,
    SysTick_Handler,
    [16 ... 97] = Default_Handler,
};
#pragma GCC diagnostic pop

void Reset_Handler(void)
{
    /* Enable CP10/CP11 (FPU) before any FP instruction can run */
    *(volatile uint32_t *)0xE000ED88u |= (0xFu << 20);
    __asm volatile ("dsb\n isb");

    const uint32_t *src = &_sidata;
    for (uint32_t *dst = &_sdata; dst < &_edata; ) *dst++ = *src++;
    for (uint32_t *dst = &_sbss;  dst < &_ebss;  ) *dst++ = 0u;

    (void)main();
    for (;;) {}
}

void Default_Handler(void)
{
    for (;;) {}
}
