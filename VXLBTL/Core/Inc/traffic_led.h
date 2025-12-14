/*
 * traffic_led.h
 *
 *  Created on: Dec 11, 2025
 *      Author: ACER
 */

#ifndef INC_TRAFFIC_LED_H_
#define INC_TRAFFIC_LED_H_

#include "main.h"

// Định nghĩa màu dựa trên bảng chân lý trên mạch:
// A=0, B=0 -> OFF
// A=0, B=1 -> YELLOW
// A=1, B=0 -> GREEN
// A=1, B=1 -> RED
#define COLOR_OFF    0
#define COLOR_YELLOW 1
#define COLOR_GREEN  2
#define COLOR_RED    3

void Traffic_Light_Init(void);
void Set_Traffic_Light(uint8_t light_id, uint8_t color); // light_id: 1 hoặc 2
void LED_TRAFFIC_LOAD_BUFFER(void);
void LED_TRAFFIC_STORE_BUFFER(uint8_t time, uint8_t index);
void LED_TRAFFIC_RUN(void); // Hàm này được gọi bởi FSM

// Biến toàn cục để LCD hiển thị đếm ngược
extern uint8_t counter_lane1;
extern uint8_t counter_lane2;

extern uint8_t status_lane1;
extern uint8_t status_lane2;

#endif /* INC_TRAFFIC_LED_H_ */
