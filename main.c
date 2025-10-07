#include <stdint.h> 
#define SYSCTL_BASE
       0x400FE000 
#define GPIO_PORTF_BASE   0x40025000 
#define NVIC_BASE        
 0xE000E100 
#define SYSTICK_BASE   
   0xE000E010 
#define SYSCTL_RCGCGPIO   (*((volatile uint32_t *)(SYSCTL_BASE + 0x608))) 
#define GPIO_PORTF_DATA   (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x3FC))) 
#define GPIO_PORTF_DIR    (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x400))) 
#define GPIO_PORTF_DEN    (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x51C))) 
#define GPIO_PORTF_PUR    (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x510))) 
#define GPIO_PORTF_LOCK   (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x520))) 
#define GPIO_PORTF_CR     (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x524))) 
#define GPIO_PORTF_IS     (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x404))) 
#define GPIO_PORTF_IBE    (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x408))) 
#define GPIO_PORTF_IEV    (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x40C))) 
#define GPIO_PORTF_ICR    (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x41C))) 
#define GPIO_PORTF_IM     (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x410))) 
#define GPIO_PORTF_RIS    (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x414))) 
#define NVIC_EN0       
   (*((volatile uint32_t *)(NVIC_BASE + 0x000))) 
 
#define NVIC_ST_CTRL      (*((volatile uint32_t *)(SYSTICK_BASE + 0x00))) 
#define NVIC_ST_RELOAD    (*((volatile uint32_t *)(SYSTICK_BASE + 0x04))) 
#define NVIC_ST_CURRENT   (*((volatile uint32_t *)(SYSTICK_BASE + 0x08))) 
 
void gpioInit(void) { 
    SYSCTL_RCGCGPIO |= 0x20; 
    while((SYSCTL_RCGCGPIO & 0x20) == 0); 
 
 
    GPIO_PORTF_LOCK = 0x4C4F434B; 
    GPIO_PORTF_CR   = 0x1F; 
    GPIO_PORTF_DIR  = 0x0E; 
    GPIO_PORTF_PUR  = 0x11; 
    GPIO_PORTF_DEN  = 0x1F; 
    GPIO_PORTF_IS  &= ~0x11; 
    GPIO_PORTF_IBE &= ~0x11; 
    GPIO_PORTF_IEV &= ~0x11; 
    GPIO_PORTF_ICR  =  0x11; 
    GPIO_PORTF_IM  |=  0x11; 
    NVIC_EN0 |= (1 << 30); 
} 
 
void SysTick_Init(uint32_t ticks) { 
    NVIC_ST_CTRL = 0; 
    NVIC_ST_RELOAD = ticks - 1; 
    NVIC_ST_CURRENT = 0; 
    NVIC_ST_CTRL = 0x07; 
void SysTick_Handler(void) { 
    GPIO_PORTF_DATA ^= 0x08; 
} 
 
void GPIOF_Handler(void) { 
    if (GPIO_PORTF_RIS & 0x10) { 
        GPIO_PORTF_ICR = 0x10; 
        GPIO_PORTF_DATA ^= 0x04; 
    } 
 
    if (GPIO_PORTF_RIS & 0x01) { 
        GPIO_PORTF_ICR = 0x01; 
        GPIO_PORTF_DATA ^= 0x02; 
    } 
} 
int main(void) { 
    gpioInit(); 
    SysTick_Init(8000000); 
 
    while(1) { 
 
    } 
}
