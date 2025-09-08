#include <stdint.h>

#define SYSCTL_RCGCGPIO_R   (*((volatile uint32_t *)0x400FE608))
#define SYSCTL_PRGPIO_R     (*((volatile uint32_t *)0x400FEA08))
#define GPIO_PORTF_LOCK_R   (*((volatile uint32_t *)0x40025520))
#define GPIO_PORTF_CR_R     (*((volatile uint32_t *)0x40025524))
#define GPIO_PORTF_DEN_R    (*((volatile uint32_t *)0x4002551C))
#define GPIO_PORTF_DIR_R    (*((volatile uint32_t *)0x40025400))
#define GPIO_PORTF_DATA_R   (*((volatile uint32_t *)0x400253FC))

#define RED_LED   (1U << 1)
#define PORTF_CLK 0x20
#define GPIO_LOCK_KEY 0x4C4F434B
#define STCTRL    (*((volatile uint32_t *)0xE000E010))
#define STRELOAD  (*((volatile uint32_t *)0xE000E014))
#define STCURRENT (*((volatile uint32_t *)0xE000E018))
#define ENABLE    (1 << 0)
#define CLK_SRC   (1 << 2)
#define COUNT     (1 << 16)

int main(void)
{
    SYSCTL_RCGCGPIO_R |= PORTF_CLK;
    while((SYSCTL_PRGPIO_R & PORTF_CLK) == 0) {}
    GPIO_PORTF_LOCK_R = GPIO_LOCK_KEY;
    GPIO_PORTF_CR_R = 0x1F;
    GPIO_PORTF_DIR_R |= RED_LED;
    GPIO_PORTF_DEN_R |= RED_LED;

    while(1)
    {
        GPIO_PORTF_DATA_R ^= RED_LED;
        STRELOAD = 8000000 - 1;
        STCURRENT = 0;
        STCTRL = ENABLE | CLK_SRC;
        while((STCTRL & COUNT) == 0);
    }
}
