//
// Created by Matthew Oduamafu on 07/11/2025.
//
/*
 * keypad_4x4_driver.c
 * Implementation of 4x4 matrix keypad driver
 */

#include "keypad_4x4_driver.h"


// Initialize keypad
void Keypad_Init(Keypad_Handle *hkeypad) {
    // Default keymap
    char default_keymap[KEYPAD_ROWS][KEYPAD_COLS] = {
        {'1', '2', '3', 'A'},
        {'4', '5', '6', 'B'},
        {'7', '8', '9', 'C'},
        {'*', '0', '#', 'D'}
    };

    // Copy default keymap
    for (int i = 0; i < KEYPAD_ROWS; i++) {
        for (int j = 0; j < KEYPAD_COLS; j++) {
            hkeypad->keymap[i][j] = default_keymap[i][j];
        }
    }

    // Pin configuration - Rows: PA0, PA1, PA4, PA5 (Output)
    hkeypad->row_ports[0] = GPIOA;
    hkeypad->row_pins[0] = GPIO_PIN_0;
    hkeypad->row_ports[1] = GPIOA;
    hkeypad->row_pins[1] = GPIO_PIN_1;
    hkeypad->row_ports[2] = GPIOA;
    hkeypad->row_pins[2] = GPIO_PIN_4;
    hkeypad->row_ports[3] = GPIOA;
    hkeypad->row_pins[3] = GPIO_PIN_5;

    // Cols: PA6, PA7, PB0, PB1 (Input with pull-up)
    hkeypad->col_ports[0] = GPIOA;
    hkeypad->col_pins[0] = GPIO_PIN_6;
    hkeypad->col_ports[1] = GPIOA;
    hkeypad->col_pins[1] = GPIO_PIN_7;
    hkeypad->col_ports[2] = GPIOB;
    hkeypad->col_pins[2] = GPIO_PIN_0;
    hkeypad->col_ports[3] = GPIOB;
    hkeypad->col_pins[3] = GPIO_PIN_1;

    hkeypad->debounce_time = 50; // 50ms default debounce
    hkeypad->last_press_time = 0;
    hkeypad->last_key = KEY_NONE;
}

// Get pressed key (non-blocking)
char Keypad_GetKey(Keypad_Handle *hkeypad) {
    uint32_t current_time = HAL_GetTick();

    // Debouncing
    if (current_time - hkeypad->last_press_time < hkeypad->debounce_time) {
        return KEY_NONE;
    }

    // Scan rows
    for (int row = 0; row < KEYPAD_ROWS; row++) {
        // Set current row LOW, others HIGH
        for (int i = 0; i < KEYPAD_ROWS; i++) {
            if (i == row) {
                HAL_GPIO_WritePin(hkeypad->row_ports[i], hkeypad->row_pins[i], GPIO_PIN_RESET);
            } else {
                HAL_GPIO_WritePin(hkeypad->row_ports[i], hkeypad->row_pins[i], GPIO_PIN_SET);
            }
        }

        // Small delay for signal to settle
        for (volatile int i = 0; i < 100; i++);

        // Check columns
        for (int col = 0; col < KEYPAD_COLS; col++) {
            if (HAL_GPIO_ReadPin(hkeypad->col_ports[col], hkeypad->col_pins[col]) == GPIO_PIN_RESET) {
                char key = hkeypad->keymap[row][col];

                // Wait for key release
                while (HAL_GPIO_ReadPin(hkeypad->col_ports[col], hkeypad->col_pins[col]) == GPIO_PIN_RESET) {
                    HAL_Delay(1);
                }

                hkeypad->last_press_time = HAL_GetTick();
                hkeypad->last_key = key;

                // Reset all rows to HIGH
                for (int i = 0; i < KEYPAD_ROWS; i++) {
                    HAL_GPIO_WritePin(hkeypad->row_ports[i], hkeypad->row_pins[i], GPIO_PIN_SET);
                }

                return key;
            }
        }
    }

    // Reset all rows to HIGH
    for (int i = 0; i < KEYPAD_ROWS; i++) {
        HAL_GPIO_WritePin(hkeypad->row_ports[i], hkeypad->row_pins[i], GPIO_PIN_SET);
    }

    return KEY_NONE;
}

// Wait for key press (blocking)
char Keypad_WaitForKey(Keypad_Handle *hkeypad) {
    char key = KEY_NONE;
    while (key == KEY_NONE) {
        key = Keypad_GetKey(hkeypad);
        HAL_Delay(10);
    }
    return key;
}

// Check if specific key is pressed
bool Keypad_IsPressed(Keypad_Handle *hkeypad, char key) {
    char pressed = Keypad_GetKey(hkeypad);
    return (pressed == key);
}

// Set debounce time
void Keypad_SetDebounceTime(Keypad_Handle *hkeypad, uint32_t ms) {
    hkeypad->debounce_time = ms;
}