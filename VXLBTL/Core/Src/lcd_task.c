/*
 * lcd_task.c
 *
 *  Created on: Dec 11, 2025
 *      Author: ACER
 */

#include "main.h"
#include "lcd_task.h"
#include "i2c-lcd.h"
#include "traffic_led.h"
#include <stdio.h>

// Lấy biến từ output_processing.c
extern int Mode;
extern uint8_t counter_mode2, counter_mode3, counter_mode4;

// Tăng kích thước buffer để tránh lỗi warning sprintf
char lcd_buffer[20];

void LCD_Task_Init(void) {
    lcd_init();
    lcd_clear_display();
}

void LCD_Task_Run(void) {
    // Dòng 1: Hiển thị Chế độ
    lcd_goto_XY(1, 0);

    if (Mode == 0) { // NORMAL MODE (Chạy tự động)

        // Dòng 1: Hiển thị tiêu đề "TRAFFIC MODE"
        // Thêm 4 dấu cách phía sau để đủ 16 ký tự -> Xóa sạch các chữ cũ (nếu có)
        lcd_send_string("TRAFFIC MODE    ");

        // Dòng 2: Hiển thị cả T1 và T2 cùng lúc
        // Format: "T1:xx   T2:xx   "
        lcd_goto_XY(2, 0);
        sprintf(lcd_buffer, "T1:%02d   T2:%02d   ", counter_lane1, counter_lane2);
        lcd_send_string(lcd_buffer);
    }
    // MODE 4 NIGHT (BAN ĐÊM)
	else if (Mode == 4) {
		lcd_send_string("MODE: NIGHT     ");
		lcd_goto_XY(2, 0);
		lcd_send_string("CAUTION - BLINK ");
	}
	// MODE 5 MANUAL (THỦ CÔNG)
	else if (Mode == 5) {
		lcd_send_string("MODE: MANUAL    ");
		lcd_goto_XY(2, 0);
		// Hiển thị trạng thái hiện tại
		if (status_lane1 == COLOR_GREEN) {
			lcd_send_string("LANE 1: GREEN   ");
		} else if (status_lane2 == COLOR_GREEN) {
			lcd_send_string("LANE 2: GREEN   ");
		} else {
			lcd_send_string("WARNING...      "); // Đang chuyển vàng
		}
	}
    else {
        // CÁC CHẾ ĐỘ CHỈNH SỬA (Mode 1, 2, 3)
        // Phần này giữ nguyên, chỉ đảm bảo độ dài chuỗi đủ để xóa chữ cũ

        if (Mode == 1) lcd_send_string("MODE: MODIFY RED"); // 16 ký tự
        if (Mode == 2) lcd_send_string("MODE: MODIFY YEL");
        if (Mode == 3) lcd_send_string("MODE: MODIFY GRE");

        lcd_goto_XY(2, 0);

        // Lấy giá trị tương ứng
        uint8_t val = 0;
        if (Mode == 1) val = counter_mode2; // Thời gian đỏ
        if (Mode == 2) val = counter_mode3; // Thời gian vàng
        if (Mode == 3) val = counter_mode4; // Thời gian xanh

        // Hiển thị giá trị đang chỉnh
        sprintf(lcd_buffer, "VALUE: %02d       ", val);
        lcd_send_string(lcd_buffer);
    }
}
