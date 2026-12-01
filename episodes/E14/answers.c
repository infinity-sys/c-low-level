// E13 answers: volatile, _Atomic or const?
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>

#define UART_STATUS (*(volatile uint32_t *)0x40001000u) // 1) device

atomic_bool stop;                 // 2) two threads
volatile uint32_t ticks;          // 3) timer interrupt
const uint8_t table[256] = {1, 2, 4, 8};  // 4) fixed

void wait_ready(void) {
    while ((UART_STATUS & 1) == 0) { }  // every pass
}

void request_stop(void) { atomic_store(&stop, true); }

void timer_isr(void) { ticks++; }

uint8_t lookup(uint8_t i) { return table[i]; }
