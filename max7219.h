/*
* max7219.h
 *
 *  Created on: Aug 25, 2025
 *      Author: Kostya Kolganov
 */

#ifndef INC_MAX7219_H_
#define INC_MAX7219_H_

#include "stdint.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_spi.h"

extern SPI_HandleTypeDef hspi1;

/*Register Address*/
#define MAX7219_DIGIT0 0x01
#define MAX7219_DIGIT1 0x02
#define MAX7219_DIGIT2 0x03
#define MAX7219_DIGIT3 0x04
#define MAX7219_DIGIT4 0x05
#define MAX7219_DIGIT5 0x06
#define MAX7219_DIGIT6 0x07
#define MAX7219_DIGIT7 0x08

#define MAX7219_DECODE_MODE 0x09
#define MAX7219_INTENSITY 0x0A
#define MAX7219_SCAN_LIMIT 0x0B
#define MAX7219_SHUTDOWN 0x0C
#define MAX7219_DISPLAY_TEST 0x0F

/*Function*/

//включает все микросхемы, настраивает яркость, отключает decode, очищает дисплей.
void max7219_init(void);


void max7219_transmit(uint8_t addr, uint8_t data);

// Очистка дисплея.Очистка всех чипов (все строки в 0).
void max7219_clear(void);




#endif /* INC_MAX7219_H_ */
