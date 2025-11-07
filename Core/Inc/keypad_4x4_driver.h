//
// Created by Matthew Oduamafu on 07/11/2025.
//
/*
 * keypad_4x4_driver.h
 * Driver for 4x4 matrix keypad
 */

#ifndef KEYPAD_4X4_DRIVER_H
#define KEYPAD_4X4_DRIVER_H

#include "stm32f0xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

#define KEYPAD_ROWS    4
#define KEYPAD_COLS    4

// Key codes
#define KEY_1          '1'
#define KEY_2          '2'
#define KEY_3          '3'
#define KEY_A          'A'
#define KEY_4          '4'
#define KEY_5          '5'
#define KEY_6          '6'
#define KEY_B          'B'
#define KEY_7          '7'
#define KEY_8          '8'
#define KEY_9          '9'
#define KEY_C          'C'
#define KEY_STAR       '*'
#define KEY_0          '0'
#define KEY_HASH       '#'
#define KEY_D          'D'
#define KEY_NONE       '\0'

// Keypad configuration
typedef struct {
    GPIO_TypeDef *row_ports[KEYPAD_ROWS];
    uint16_t row_pins[KEYPAD_ROWS];
    GPIO_TypeDef *col_ports[KEYPAD_COLS];
    uint16_t col_pins[KEYPAD_COLS];
    char keymap[KEYPAD_ROWS][KEYPAD_COLS];
    uint32_t debounce_time;
    uint32_t last_press_time;
    char last_key;
} Keypad_Handle;

// Function prototypes
void Keypad_Init(Keypad_Handle *hkeypad);
char Keypad_GetKey(Keypad_Handle *hkeypad);
char Keypad_WaitForKey(Keypad_Handle *hkeypad);
bool Keypad_IsPressed(Keypad_Handle *hkeypad, char key);
void Keypad_SetDebounceTime(Keypad_Handle *hkeypad, uint32_t ms);

#endif //KEYPAD_4X4_DRIVER_H