#include <stdio.h>
#include <unistd.h>
#include <stdint.h>

#include "system.h"
#include "io.h"
#include "altera_avalon_pio_regs.h"
#include "altera_avalon_uart_regs.h"

// ===== Базы периферии =====
#define TRIG        TRIG_BASE
#define ECHO        ECHO_BASE

#define HEX_0       HEX_0_BASE
#define HEX_1       HEX_1_BASE
#define HEX_2       HEX_2_BASE
#define HEX_3       HEX_3_BASE
#define HEX_4       HEX_4_BASE
#define HEX_5       HEX_5_BASE

#define UART_PC     UART_BASE      // в компьютер
#define UART_ARDU   UART_0_BASE    // в Arduino (угол)

// ===== HC-SR04: измерение расстояния =====

uint32_t measure_distance_cm() {

    uint32_t count = 0;

    // TRIG LOW
    IOWR_ALTERA_AVALON_PIO_DATA(TRIG, 0);
    for (volatile int i = 0; i < 50; i++);

    // TRIG HIGH ~10 мкс
    IOWR_ALTERA_AVALON_PIO_DATA(TRIG, 1);
    for (volatile int i = 0; i < 500; i++);
    IOWR_ALTERA_AVALON_PIO_DATA(TRIG, 0);

    // Ждём ECHO HIGH
    uint32_t timeout = 50000;
    while (IORD_ALTERA_AVALON_PIO_DATA(ECHO) == 0) {
        if (--timeout == 0) return 0;
    }

    // Измеряем длительность HIGH
    count = 0;
    timeout = 50000;
    while (IORD_ALTERA_AVALON_PIO_DATA(ECHO) == 1) {
        count++;
        if (--timeout == 0) break;
    }

    // Калиброванный коэффициент (ты уже подбирал свой — подставь свой)
    // Пример: distance ≈ count * K
    // Здесь просто оставим твой подобранный вариант:
    uint32_t distance = (count * 16) / 1000;   // <-- подставь свой коэффициент, если нужно точнее

    return distance;
}

// ===== HEX: таблица сегментов (активный 0) =====

uint8_t hex_digit_to_7seg(uint8_t d) {
    switch (d) {
        case 0x0: return 0x40;
        case 0x1: return 0x79;
        case 0x2: return 0x24;
        case 0x3: return 0x30;
        case 0x4: return 0x19;
        case 0x5: return 0x12;
        case 0x6: return 0x02;
        case 0x7: return 0x78;
        case 0x8: return 0x00;
        case 0x9: return 0x10;
        case 0xA: return 0x08;
        case 0xB: return 0x03;
        case 0xC: return 0x46;
        case 0xD: return 0x21;
        case 0xE: return 0x06;
        case 0xF: return 0x0E;
        default:  return 0x7F; // пусто
    }
}

void clear_other_hex() {
    IOWR_8DIRECT(HEX_2, 0, 0x7F);
    IOWR_8DIRECT(HEX_3, 0, 0x7F);
    IOWR_8DIRECT(HEX_4, 0, 0x7F);
    IOWR_8DIRECT(HEX_5, 0, 0x7F);
}

void display_angle_hex(uint32_t angle) {
    uint8_t hi = (angle >> 4) & 0xF;
    uint8_t lo = angle & 0xF;

    IOWR_8DIRECT(HEX_1, 0, hex_digit_to_7seg(hi));
    IOWR_8DIRECT(HEX_0, 0, hex_digit_to_7seg(lo));
}

// ===== UART в ПК (UART_BASE) =====

void uart_pc_send_char(char c) {
    IOWR_ALTERA_AVALON_UART_TXDATA(UART_PC, c);
    usleep(1000);
}

void uart_pc_send_str(const char *s) {
    while (*s) {
        uart_pc_send_char(*s++);
    }
}

void uart_pc_send_uint(uint32_t v) {
    char buf[16];
    int len = snprintf(buf, sizeof(buf), "%lu", (unsigned long)v);
    for (int i = 0; i < len; i++) {
        uart_pc_send_char(buf[i]);
    }
}

// ===== UART в Arduino (UART_0_BASE) — только угол =====

void uart_ardu_send_angle(uint8_t angle) {
    IOWR_ALTERA_AVALON_UART_TXDATA(UART_ARDU, angle);
    usleep(1000);
}

// ===== main =====

int main() {

    clear_other_hex();

    while (1) {

        uint32_t distance = measure_distance_cm();

        // Логика угла
        uint32_t angle = 20;
        if (distance < 20) {
            angle = 100;
        } else if (distance > 50) {
            angle = 20;
        }

        // 1) Вывод угла на HEX в виде HEX-числа
        display_angle_hex(angle);

        // 2) Отправка расстояния и угла в ПК через UART_BASE
        uart_pc_send_str("Distance=");
        uart_pc_send_uint(distance);
        uart_pc_send_str(" cm, Angle=");
        uart_pc_send_uint(angle);
        uart_pc_send_str("\n");

        // 3) Отправка угла в Arduino через UART_0_BASE
        uart_ardu_send_angle((uint8_t)angle);

        usleep(300000); // 300 мс
    }

    return 0;
}
