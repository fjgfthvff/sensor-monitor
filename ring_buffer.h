#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>

#define RB_SIZE 8

typedef struct {
    uint32_t time_ms;
    uint16_t raw;       /* ADC value: 0 to 1023 */
} Reading;

typedef struct {
    Reading data[RB_SIZE];
    uint8_t head;       /* next slot to write */
    uint8_t count;      /* number of stored readings */
} RingBuffer;

#ifdef __cplusplus
extern "C" {
#endif

void rb_init(RingBuffer *rb);
void rb_push(RingBuffer *rb, const Reading *r);
const Reading *rb_get(const RingBuffer *rb, uint8_t i);  /* 0 = oldest */
uint16_t rb_average(const RingBuffer *rb);

#ifdef __cplusplus
}
#endif

#endif