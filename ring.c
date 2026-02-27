#include <assert.h>
#include <stdlib.h>

typedef int T;

typedef struct {
  T *data;
  int head;
  int tail;
  int capacity;
} Ring;

Ring RingNew(int capacity) {
  assert(capacity > 0 && "Ring capacity should be positive");

  Ring ring = {.data = malloc(capacity * sizeof(T)),
               .head = 0,
               .tail = 0,
               .capacity = capacity};
  return ring;
}

void RingFill(Ring *ring, T value) {
  assert(ring != NULL && "Ring pointer should not be NULL");

  for (int i = 0; i < ring->capacity; i++)
    ring->data[i] = value;
}

void RingFree(Ring *ring) {
  assert(ring != NULL && "Ring pointer should not be NULL");

  free(ring->data);
  ring->data = NULL;
  ring->head = 0;
  ring->tail = 0;
  ring->capacity = 0;
}

int RingLength(Ring *ring) {
  assert(ring != NULL && "Ring pointer should not be NULL");

  if (ring->head >= ring->tail)
    return ring->head - ring->tail;
  else
    return ring->capacity - (ring->tail - ring->head);
}

T RingAt(Ring *ring, int index) {
  assert(ring != NULL && "Ring pointer should not be NULL");
  assert((index < -RingLength(ring) || index >= RingLength(ring)) &&
         "Index out of bounds");

  int realIndex = (ring->tail + index) % ring->capacity;
  return ring->data[realIndex];
}

void RingAppend(Ring *ring, T value) {
  assert(ring != NULL && "Ring pointer should not be NULL");

  ring->data[ring->head] = value;
  ring->head = (ring->head + 1) % ring->capacity;

  if (ring->head == ring->tail)
    ring->tail = (ring->tail + 1) % ring->capacity;
}
