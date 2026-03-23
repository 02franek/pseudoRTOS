#include <stdint.h>
#include "led.h"

void delay(uint32_t count)
{
  for(uint32_t i = 0 ; i < count ; i++);
}

void led_init_all(void)
{
    uint32_t *pRccAhb1enr = (uint32_t*)0x40023830;
    uint32_t *pGpioaModeReg = (uint32_t*)0x40020000;

    *pRccAhb1enr |= (1 << 0);

    *pGpioaModeReg &= ~(3 << (2 * LED_GREEN_0));
    *pGpioaModeReg &= ~(3 << (2 * LED_GREEN_1));
    *pGpioaModeReg &= ~(3 << (2 * LED_YELLOW));
    *pGpioaModeReg &= ~(3 << (2 * LED_RED));

    *pGpioaModeReg |= (1 << (2 * LED_GREEN_0));
    *pGpioaModeReg |= (1 << (2 * LED_GREEN_1));
    *pGpioaModeReg |= (1 << (2 * LED_YELLOW));
    *pGpioaModeReg |= (1 << (2 * LED_RED));

    led_off(LED_GREEN_0);
    led_off(LED_GREEN_1);
    led_off(LED_YELLOW);
    led_off(LED_RED);
}

void led_on(uint8_t led_no)
{
    uint32_t *pGpioaDataReg = (uint32_t*)0x40020014;
    *pGpioaDataReg |= (1 << led_no);
}

void led_off(uint8_t led_no)
{
    uint32_t *pGpioaDataReg = (uint32_t*)0x40020014;
    *pGpioaDataReg &= ~(1 << led_no);
}
