#include <stddef.h>
#include "ring_buffer.h"

void rb_init(RingBuffer *rb)
{
    rb->head = 0;
    rb->count = 0;
}

void rb_push(RingBuffer *rb, const Reading *r)
{
    rb->data[rb->head] = *r;            /* overwrites the oldest when full */
    rb->head = (rb->head + 1) % RB_SIZE;
    if (rb->count < RB_SIZE) {
        rb->count++;
    }
}

const Reading *rb_get(const RingBuffer *rb, uint8_t i)
{
    if (i >= rb->count) {
        return NULL;
    }
    uint8_t oldest = (rb->head + RB_SIZE - rb->count) % RB_SIZE;
    return &rb->data[(oldest + i) % RB_SIZE];
}

uint16_t rb_average(const RingBuffer *rb)
{
    uint32_t sum = 0;
    for (uint8_t i = 0; i < rb->count; i++) {
        sum += rb_get(rb, i)->raw;
    }
    return rb->count ? (uint16_t)(sum / rb->count) : 0;
}