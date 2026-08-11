#include "ring_buffer.h"

void ring_buf_init(ring_buff_t* ring){
	ring->head = 0;
	ring->tail = 0;
	ring->size = BUFFER_SIZE;
}

bool ring_buf_put(ring_buff_t* ring, uint8_t data){
	if(((ring->head + 1) & (ring->size - 1)) == ring->tail){
		return false;
	}
	ring->ring_buff[ring->head] = data;
	ring->head = (ring->head + 1) & (ring->size - 1);

	return true;
}

bool ring_buf_get(ring_buff_t* ring, uint8_t *data){
	if(ring->head == ring->tail){
		return false;
	}
	*data = ring->ring_buff[ring->tail];
	ring->tail = (ring->tail + 1) & (ring->size - 1);

	return true;
}