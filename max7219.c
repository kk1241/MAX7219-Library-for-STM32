//
// Created by Kostya on 29.08.2025.
//

#include "max7219.h"

#include "main.h"

// Передача одного байта на одну матрицу
void max7219_transmit(uint8_t addr, uint8_t data) {
    uint16_t packed = (addr << 8) | data;
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, (uint8_t*) &packed, 1, 0xFFFF);
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);
}

// Передача байта на все матрицы
void max7219_transmit_all(uint8_t addr, uint8_t data) {
    uint16_t packets[4];

    for (int i = 0; i < 4; i++) {
        packets[i] = (addr << 8 | data);
    }

    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, (uint8_t*)packets, 8, 0xFFFF);
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);

}

//включает все микросхемы, настраивает яркость, отключает decode, очищает дисплей.
void max7219_init(void){
    max7219_transmit(MAX7219_DECODE_MODE, 0x00);
    max7219_transmit(MAX7219_INTENSITY, 0x0F);
    max7219_transmit(MAX7219_SCAN_LIMIT, 0x07);
    max7219_transmit(MAX7219_SHUTDOWN, 0x01);
    max7219_transmit(MAX7219_DISPLAY_TEST, 0x01);
    HAL_Delay(2000);
    max7219_transmit(MAX7219_DISPLAY_TEST, 0x00);
}
// Очистка одной матрицы
void max7219_clear(void) {
    for (uint8_t i = 0; i < 8; i++) {
        max7219_transmit(i + 1, 0x00);
    }
}

// Очистка всех матриц
void max7219_clear_all(void) {
    for (uint8_t i = 1; i <= 8; i++) {
        max7219_transmit_all(i, 0x00);
    }
}





















