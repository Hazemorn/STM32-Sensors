#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stdbool.h>

#define BUFFER_SIZE 64U

typedef struct {
    uint8_t data[BUFFER_SIZE];
    uint8_t head;
    uint8_t tail;
    volatile uint8_t count;
} RingBuffer;

void rb_init(RingBuffer *rb);
bool rb_push(RingBuffer *rb, uint8_t byte);
bool rb_pop(RingBuffer *rb, uint8_t *byte);
uint8_t rb_available(const RingBuffer *rb);

#endif /* RING_BUFFER_H */