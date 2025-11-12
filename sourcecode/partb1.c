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

#define A_ON_MS      150
#define A_PERIOD_MS  750
#define B_ON_MS      300
#define B_PERIOD_MS 1200
#define C_ON_MS      450
#define C_PERIOD_MS 1500

static void TaskA(void *pvParameters) {
    const TickType_t period = pdMS_TO_TICKS(A_PERIOD_MS);
    const TickType_t ontime = pdMS_TO_TICKS(A_ON_MS);
    TickType_t last = xTaskGetTickCount();

    for (;;) {
        uart_println("Task A: start");
        led_on(PB0);

        vTaskDelay(ontime); 

        led_off(PB0);
        uart_println("Task A: end");

        vTaskDelayUntil(&last, period);
    }
}

static void TaskB(void *pvParameters) {
    const TickType_t period = pdMS_TO_TICKS(B_PERIOD_MS);
    const TickType_t ontime = pdMS_TO_TICKS(B_ON_MS);
    TickType_t last = xTaskGetTickCount();

    for (;;) {
        uart_println("Task B: start");
        led_on(PB1);

        vTaskDelay(ontime);

        led_off(PB1);
        uart_println("Task B: end");

        vTaskDelayUntil(&last, period);
    }
}

static void TaskC(void *pvParameters) {
    const TickType_t period = pdMS_TO_TICKS(C_PERIOD_MS);
    const TickType_t ontime = pdMS_TO_TICKS(C_ON_MS);
    TickType_t last = xTaskGetTickCount();

    for (;;) {
        uart_println("Task C: start");
        led_on(PB2);

        vTaskDelay(ontime);

        led_off(PB2);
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

    const UBaseType_t prioA = 3;
    const UBaseType_t prioB = 2;
    const UBaseType_t prioC = 1;
    const configSTACK_DEPTH_TYPE stackDepth = 256;

    xTaskCreate(TaskA, "TaskA", stackDepth, NULL, prioA, NULL);
    xTaskCreate(TaskB, "TaskB", stackDepth, NULL, prioB, NULL);
    xTaskCreate(TaskC, "TaskC", stackDepth, NULL, prioC, NULL);

    vTaskStartScheduler(); 

    for (;;) { }
}
