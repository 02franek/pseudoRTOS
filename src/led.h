/*
 * led.h
 *
 * For STM32F446RE (Nucleo) Port A
 */

#ifndef LED_H_
#define LED_H_

#include <stdint.h>

#define LED_GREEN_0 5
#define LED_GREEN_1 6
#define LED_YELLOW  7
#define LED_RED     8

void led_init_all(void);
void led_on(uint8_t led_no);
void led_off(uint8_t led_no);
void delay(uint32_t count);

#endif /* LED_H_ */
