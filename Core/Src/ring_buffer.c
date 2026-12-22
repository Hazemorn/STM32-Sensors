#include "ring_buffer.h"

void rb_init(RingBuffer *rb) {
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

bool rb_push(RingBuffer *rb, uint8_t byte) {
    if (rb->count== BUFFER_SIZE) {
        return false;
    }
    rb->data[rb->head] = byte;

    if (rb->head == BUFFER_SIZE - 1) {
        rb->head = 0;
    }else {
        rb->head++;
    }
    rb->count++;
    return true; 
}

bool rb_pop(RingBuffer *rb, uint8_t *byte) {
    if (rb->count == 0) {
        return false;
    }
    *byte = rb->data[rb->tail];
    if (rb->tail == BUFFER_SIZE - 1) {
        rb->tail = 0;
    }else {
        rb->tail++;
    }
    rb->count--;
    return true;
   
}

uint8_t rb_available(const RingBuffer *rb){
    return rb->count;
}
