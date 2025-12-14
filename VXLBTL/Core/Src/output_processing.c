/*
 * output_processing.c
 *
 *  Created on: Dec 11, 2025
 *      Author: ACER
 */

#include "output_processing.h"
#include "main.h"
#include "input_reading.h"
#include "traffic_led.h"
#include "lcd_task.h"

// Định nghĩa chu kỳ gọi FSM trong Scheduler (ms)
#define FSM_CYCLE 50

// MODE DEFINITIONS
#define MODE_NORMAL     0
#define MODE_MOD_RED    1
#define MODE_MOD_AMBER  2
#define MODE_MOD_GREEN  3
#define MODE_NIGHT      4
#define MODE_MANUAL     5

int Mode = MODE_NORMAL;

// Biến lưu giá trị khi chỉnh sửa
uint8_t counter_mode2 = 1, counter_mode3 = 1, counter_mode4 = 1;

// Cờ nút nhấn (chống dội logic)
static uint8_t buttonflag[4] = {0, 0, 0, 0};

// Biến đếm thời gian
static uint16_t timer_traffic = 0;
static uint16_t timer_blink = 0;
static uint8_t is_traffic_init = 0;

// Biến phụ cho Mode Manual
// 0: Ổn định, 1: Đang chuyển L1 sang Xanh (L2 Vàng), 2: Đang chuyển L2 sang Xanh (L1 Vàng)
static uint8_t manual_phase = 0;

void fsm_for_output_processing(void){
    timer_traffic += FSM_CYCLE;
    timer_blink += FSM_CYCLE;

    switch (Mode){
    case MODE_NORMAL:
        // Logic chuyển mode (Nút 0)
        if (is_button_pressed(0)){
            if(buttonflag[0] == 0) {
                buttonflag[0] = 1;
                Mode = MODE_MOD_RED;
                counter_mode2 = 1; // Reset giá trị chỉnh Đỏ về 1
                Traffic_Light_Init(); // Tắt đèn để vào chế độ chỉnh
            }
        } else buttonflag[0] = 0;

        // Logic chạy đèn tự động
        if (is_traffic_init == 0) {
            Traffic_Light_Init();
            is_traffic_init = 1;
        }
        if (timer_traffic >= 1000){
            LED_TRAFFIC_RUN();
            timer_traffic = 0;
        }
        break;

    case MODE_MOD_RED:
        // Nháy đèn Đỏ
        if (timer_blink >= 250) {
            static uint8_t state = 0;
            state = !state;
            Set_Traffic_Light(1, state ? COLOR_RED : COLOR_OFF);
            Set_Traffic_Light(2, state ? COLOR_RED : COLOR_OFF);
            timer_blink = 0;
        }

        // Button 0: Chuyển sang Vàng
        if (is_button_pressed(0)){
            if(buttonflag[0] == 0) {
                buttonflag[0] = 1;
                Mode = MODE_MOD_AMBER;
                counter_mode3 = 1; // Reset giá trị chỉnh Vàng
            }
        } else buttonflag[0] = 0;

        // Button 1: Tăng
        if (is_button_pressed(1)){
            if(buttonflag[1] == 0) {
                buttonflag[1] = 1;
                counter_mode2++;
                if(counter_mode2 > 99) counter_mode2 = 1;
            }
        } else buttonflag[1] = 0;

        // Button 2: Lưu Đỏ (Index 0)
        if (is_button_pressed(2)){
            if(buttonflag[2] == 0) {
                buttonflag[2] = 1;
                LED_TRAFFIC_STORE_BUFFER(counter_mode2, 0);
            }
        } else buttonflag[2] = 0;

        // Button 3: Giảm
        if (is_button_pressed(3)){
            if(buttonflag[3] == 0) {
                buttonflag[3] = 1;
                if(counter_mode2 > 1) counter_mode2--; else counter_mode2 = 99;
            }
        } else buttonflag[3] = 0;
        break;

    case MODE_MOD_AMBER:
        // Nháy đèn Vàng
        if (timer_blink >= 250) {
            static uint8_t state = 0; state = !state;
            Set_Traffic_Light(1, state ? COLOR_YELLOW : COLOR_OFF);
            Set_Traffic_Light(2, state ? COLOR_YELLOW : COLOR_OFF);
            timer_blink = 0;
        }

        // Button 0: Chuyển sang Xanh
        if (is_button_pressed(0)){
             if(buttonflag[0] == 0) {
                 buttonflag[0] = 1;
                 Mode = MODE_MOD_GREEN;
                 counter_mode4 = 1; // Reset giá trị chỉnh Xanh
             }
        } else buttonflag[0] = 0;

        // Button 1: Tăng (counter_mode3)
        if (is_button_pressed(1)){
             if(buttonflag[1] == 0) {
                 buttonflag[1] = 1;
                 counter_mode3++;
                 if(counter_mode3 > 99) counter_mode3 = 1;
             }
        } else buttonflag[1] = 0;

        // Button 2: Lưu Vàng (Index 1)
        if (is_button_pressed(2)){
             if(buttonflag[2] == 0) {
                 buttonflag[2] = 1;
                 LED_TRAFFIC_STORE_BUFFER(counter_mode3, 1);
             }
        } else buttonflag[2] = 0;

        // Button 3: Giảm (counter_mode3)
        if (is_button_pressed(3)){
             if(buttonflag[3] == 0) {
                 buttonflag[3] = 1;
                 if(counter_mode3 > 1) counter_mode3--; else counter_mode3 = 99;
             }
        } else buttonflag[3] = 0;
        break;

    case MODE_MOD_GREEN:
        // Nháy đèn Xanh
        if (timer_blink >= 250) {
            static uint8_t state = 0; state = !state;
            Set_Traffic_Light(1, state ? COLOR_GREEN : COLOR_OFF);
            Set_Traffic_Light(2, state ? COLOR_GREEN : COLOR_OFF);
            timer_blink = 0;
        }

        // Button 0: Về lại Normal
        if (is_button_pressed(0)){
            if(buttonflag[0] == 0) {
            	buttonflag[0] = 1;
                Mode = MODE_NORMAL;
                LED_TRAFFIC_LOAD_BUFFER();
                timer_traffic = 1000;
                is_traffic_init = 1;
            }
        } else buttonflag[0] = 0;

        // Button 1: Tăng (counter_mode4)
        if (is_button_pressed(1)){
             if(buttonflag[1] == 0) {
                 buttonflag[1] = 1;
                 counter_mode4++;
                 if(counter_mode4 > 99) counter_mode4 = 1;
             }
        } else buttonflag[1] = 0;

        // Button 2: Lưu Xanh (Index 2)
        if (is_button_pressed(2)){
             if(buttonflag[2] == 0) {
                 buttonflag[2] = 1;
                 LED_TRAFFIC_STORE_BUFFER(counter_mode4, 2);
             }
        } else buttonflag[2] = 0;

        // Button 3: Giảm (counter_mode4)
        if (is_button_pressed(3)){
             if(buttonflag[3] == 0) {
                 buttonflag[3] = 1;
                 if(counter_mode4 > 1) counter_mode4--; else counter_mode4 = 99;
             }
        } else buttonflag[3] = 0;
        break;

    // MODE 4 BAN ĐÊM (NHÁY VÀNG)
	case MODE_NIGHT:
		// Nháy Vàng 1Hz (500ms ON, 500ms OFF)
		if (timer_blink >= 500) {
			static uint8_t state = 0;
			state = !state;
			if (state) {
				Set_Traffic_Light(1, COLOR_YELLOW);
				Set_Traffic_Light(2, COLOR_YELLOW);
			} else {
				Set_Traffic_Light(1, COLOR_OFF);
				Set_Traffic_Light(2, COLOR_OFF);
			}
			timer_blink = 0;
		}

		// Button 0: Chuyển sang MANUAL MODE
		if (is_button_pressed(0)){
			if(buttonflag[0] == 0) {
				buttonflag[0] = 1;
				Mode = MODE_MANUAL;

				// Khởi tạo trạng thái ban đầu cho Manual: L1 Xanh, L2 Đỏ
				status_lane1 = COLOR_GREEN;
				status_lane2 = COLOR_RED;
				Set_Traffic_Light(1, status_lane1);
				Set_Traffic_Light(2, status_lane2);

				manual_phase = 0; // Trạng thái ổn định
				timer_traffic = 0;
			}
		} else buttonflag[0] = 0;
		break;

	// MODE 5 ĐIỀU KHIỂN THỦ CÔNG
	case MODE_MANUAL:
		// Button 0: Quay về NORMAL
		if (is_button_pressed(0)){
			if(buttonflag[0] == 0) {
				buttonflag[0] = 1;
				Mode = MODE_NORMAL;
				LED_TRAFFIC_LOAD_BUFFER();
				timer_traffic = 1000;
				is_traffic_init = 1;
			}
		} else buttonflag[0] = 0;

		// LOGIC CHUYỂN LÀN AN TOÀN

		// Nếu đang ở trạng thái ổn định (Phase 0)
		if (manual_phase == 0) {

			// Button 1 (Tăng): Muốn Lane 1 XANH
			if (is_button_pressed(1)) {
				if (buttonflag[1] == 0) {
					buttonflag[1] = 1;
					// Nếu Lane 2 đang Xanh -> Phải chuyển Lane 2 sang Vàng trước
					if (status_lane2 == COLOR_GREEN) {
						status_lane2 = COLOR_YELLOW;
						Set_Traffic_Light(2, COLOR_YELLOW);

						// Bắt đầu đếm lùi 2 giây
						timer_traffic = 0;
						manual_phase = 1; // Phase 1: Chờ L2 Vàng
					}
					// Nếu Lane 1 đã Xanh rồi thì thôi, không làm gì
				}
			} else buttonflag[1] = 0;

			// Button 3 (Giảm): Muốn Lane 2 XANH
			if (is_button_pressed(3)) {
				if (buttonflag[3] == 0) {
					buttonflag[3] = 1;
					// Nếu Lane 1 đang Xanh -> Phải chuyển Lane 1 sang Vàng trước
					if (status_lane1 == COLOR_GREEN) {
						status_lane1 = COLOR_YELLOW;
						Set_Traffic_Light(1, COLOR_YELLOW);

						// Bắt đầu đếm lùi 2 giây
						timer_traffic = 0;
						manual_phase = 2; // Phase 2: Chờ L1 Vàng
					}
				}
			} else buttonflag[3] = 0;
		}

		// Xử lý đếm ngược 2 Giây Vàng
		else if (manual_phase == 1) {
			// Đang chờ Lane 2 Vàng
			if (timer_traffic >= 2000) { // Đủ 2 giây
				status_lane2 = COLOR_RED;   // Lane 2 Đỏ
				status_lane1 = COLOR_GREEN; // Lane 1 Xanh
				Set_Traffic_Light(1, status_lane1);
				Set_Traffic_Light(2, status_lane2);

				manual_phase = 0; // Về trạng thái ổn định
			}
		}
		else if (manual_phase == 2) {
			// Đang chờ Lane 1 Vàng
			if (timer_traffic >= 2000) { // Đủ 2 giây
				status_lane1 = COLOR_RED;   // Lane 1 Đỏ
				status_lane2 = COLOR_GREEN; // Lane 2 Xanh
				Set_Traffic_Light(1, status_lane1);
				Set_Traffic_Light(2, status_lane2);

				manual_phase = 0; // Về trạng thái ổn định
			}
		}
		break;
    }
}
