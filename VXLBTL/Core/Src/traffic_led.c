/*
 * traffic_led.c
 *
 *  Created on: Dec 11, 2025
 *      Author: ACER
 */

#include "traffic_led.h"
#include "main.h"

#define RED_INDEX 0
#define AMBER_INDEX 1
#define GREEN_INDEX 2

// Buffer lưu cài đặt thời gian (Mặc định: Đỏ 5, Vàng 2, Xanh 3)
static uint8_t bufferTimer[3] = {5, 2, 3};

// Biến đếm ngược thời gian thực (để hiển thị lên LCD)
uint8_t counter_lane1 = 0;
uint8_t counter_lane2 = 0;

// Biến trạng thái màu hiện tại
uint8_t status_lane1 = COLOR_RED;
uint8_t status_lane2 = COLOR_GREEN;

// Biến đếm nội bộ cho logic chuyển đèn
static uint8_t temp_counter1 = 0;
static uint8_t temp_counter2 = 0;

void Traffic_Light_Init(void) {
    // Tắt hết đèn ban đầu
    Set_Traffic_Light(1, COLOR_OFF);
    Set_Traffic_Light(2, COLOR_OFF);

    // Reset bộ đếm
    LED_TRAFFIC_LOAD_BUFFER();
}

// Hàm điều khiển GPIO theo logic A-B của mạch ACLAB
void Set_Traffic_Light(uint8_t light_id, uint8_t color) {
    GPIO_TypeDef* portA = (light_id == 1) ? TL1_A_GPIO_Port : TL2_A_GPIO_Port;
    uint16_t pinA       = (light_id == 1) ? TL1_A_Pin : TL2_A_Pin;
    GPIO_TypeDef* portB = (light_id == 1) ? TL1_B_GPIO_Port : TL2_B_GPIO_Port;
    uint16_t pinB       = (light_id == 1) ? TL1_B_Pin : TL2_B_Pin;

    uint8_t bitA = 0, bitB = 0;

    switch(color) {
        case COLOR_OFF:    bitA = 0; bitB = 0; break; // 00
        case COLOR_YELLOW: bitA = 0; bitB = 1; break; // 01
        case COLOR_GREEN:  bitA = 1; bitB = 0; break; // 10
        case COLOR_RED:    bitA = 1; bitB = 1; break; // 11
    }

    HAL_GPIO_WritePin(portA, pinA, bitA ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(portB, pinB, bitB ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void LED_TRAFFIC_LOAD_BUFFER(void) {
    // Khởi tạo trạng thái ban đầu: 1 Đỏ, 2 Xanh
    status_lane1 = COLOR_RED;
    status_lane2 = COLOR_GREEN;

    temp_counter1 = bufferTimer[RED_INDEX];
    temp_counter2 = bufferTimer[GREEN_INDEX];

    counter_lane1 = temp_counter1;
    counter_lane2 = temp_counter2;
}

void LED_TRAFFIC_STORE_BUFFER(uint8_t time, uint8_t index) {
    // index: 0=RED, 1=AMBER, 2=GREEN
    if (index == AMBER_INDEX) {
        // Lưu Vàng
        bufferTimer[AMBER_INDEX] = time;
        // Tự động tính lại Đỏ = Xanh + Vàng
        bufferTimer[RED_INDEX] = bufferTimer[GREEN_INDEX] + bufferTimer[AMBER_INDEX];
    }
    else if (index == GREEN_INDEX) {
        // Lưu Xanh
        bufferTimer[GREEN_INDEX] = time;
        // Tự động tính lại Đỏ = Xanh + Vàng
        bufferTimer[RED_INDEX] = bufferTimer[GREEN_INDEX] + bufferTimer[AMBER_INDEX];
    }
    else if (index == RED_INDEX) {
        // Và cưỡng ép tính lại Đỏ chuẩn theo công thức
        bufferTimer[RED_INDEX] = bufferTimer[GREEN_INDEX] + bufferTimer[AMBER_INDEX];
    }
}

void LED_TRAFFIC_RUN(void) {
    // Xử lý Lane 1
    temp_counter1--;
    if (temp_counter1 <= 0) {
        if (status_lane1 == COLOR_RED) {
            status_lane1 = COLOR_GREEN;
            temp_counter1 = bufferTimer[GREEN_INDEX];
        } else if (status_lane1 == COLOR_GREEN) {
            status_lane1 = COLOR_YELLOW;
            temp_counter1 = bufferTimer[AMBER_INDEX];
        } else if (status_lane1 == COLOR_YELLOW) {
            status_lane1 = COLOR_RED;
            temp_counter1 = bufferTimer[RED_INDEX];
        }
    }
    counter_lane1 = temp_counter1; // Update biến global để hiển thị
    Set_Traffic_Light(1, status_lane1);

    // Xử lý Lane 2
    temp_counter2--;
    if (temp_counter2 <= 0) {
        if (status_lane2 == COLOR_RED) {
            status_lane2 = COLOR_GREEN;
            temp_counter2 = bufferTimer[GREEN_INDEX];
        } else if (status_lane2 == COLOR_GREEN) {
            status_lane2 = COLOR_YELLOW;
            temp_counter2 = bufferTimer[AMBER_INDEX];
        } else if (status_lane2 == COLOR_YELLOW) {
            status_lane2 = COLOR_RED;
            temp_counter2 = bufferTimer[RED_INDEX];
        }
    }
    counter_lane2 = temp_counter2; // Update biến global để hiển thị
    Set_Traffic_Light(2, status_lane2);
}
