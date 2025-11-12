#include <avr/io.h>
#include <avr/interrupt.h>
#include "FreeRTOS.h"
#include "task.h"

static void uart_init(void) {
    uint16_t ubrr = 103;  
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr & 0xFF);
    UCSR0B = (1 << TXEN0);                 
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); 
}

static void uart_putc(char c) {
    while (!(UCSR0A & (1 << UDRE0))) { }
    UDR0 = c;
}

static void uart_print(const char *s) {
    while (*s) { uart_putc(*s++); }
}

static void uart_println(const char *s) {
    uart_print(s);
    uart_putc('\r');
    uart_putc('\n');
}

static inline void led_init(void) {
    DDRB |= (1 << DDB0) | (1 << DDB1) | (1 << DDB2);
}

static inline void led_on(uint8_t pin) {
    PORTB |= (1 << pin);
}

static inline void led_off(uint8_t pin) {
    PORTB &= ~(1 << pin);
}

static void busy_delay_ms(uint16_t ms) {
    for (uint32_t i = 0; i < (F_CPU / 4000UL) * ms; i++) {
        asm volatile("nop");
    }
}

#define A_ON_MS      150
#define A_PERIOD_MS  750
#define B_ON_MS      300
#define B_PERIOD_MS 1200
#define C_ON_MS     1400
#define C_PERIOD_MS 1500

static void TaskA(void *pvParameters) {
    const TickType_t period = pdMS_TO_TICKS(A_PERIOD_MS);
    TickType_t last = xTaskGetTickCount();

    for (;;) {
        uart_println("Task A: start");
        vTaskSuspendAll();
        led_on(PB0);
        busy_delay_ms(A_ON_MS);
        led_off(PB0);
        xTaskResumeAll();
        uart_println("Task A: end");
        vTaskDelayUntil(&last, period);
    }
}

static void TaskB(void *pvParameters) {
    const TickType_t period = pdMS_TO_TICKS(B_PERIOD_MS);
    TickType_t last = xTaskGetTickCount();

    for (;;) {
        uart_println("Task B: start");
        vTaskSuspendAll();
        led_on(PB1);
        busy_delay_ms(B_ON_MS);
        led_off(PB1);
        xTaskResumeAll();
        uart_println("Task B: end");
        vTaskDelayUntil(&last, period);
    }
}

static void TaskC(void *pvParameters) {
    const TickType_t period = pdMS_TO_TICKS(C_PERIOD_MS);
    TickType_t last = xTaskGetTickCount();

    for (;;) {
        uart_println("Task C: start");
        vTaskSuspendAll();
        led_on(PB2);
        busy_delay_ms(C_ON_MS);
        led_off(PB2);
        xTaskResumeAll();
        uart_println("Task C: end");
        vTaskDelayUntil(&last, period);
    }
}

int main(void) {
    cli();
    uart_init();
    led_init();
    sei();

    uart_println("System start");

    xTaskCreate(TaskA, "TaskA", 256, NULL, 3, NULL);
    xTaskCreate(TaskB, "TaskB", 256, NULL, 2, NULL);
    xTaskCreate(TaskC, "TaskC", 256, NULL, 1, NULL);

    vTaskStartScheduler();

    for (;;) {}
}
