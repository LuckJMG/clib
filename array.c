#include <stdio.h>
#include <stdlib.h>

typedef int T;

typedef struct {
  T *data;
  int length;
} Array;

Array ArrayNew(int length) {
  Array array = {.data = malloc(sizeof(T) * length), .length = length};
  return array;
}

void ArrayFree(Array *array) {
  free(array->data);
  array->data = NULL;
  array->length = 0;
}

T ArrayAt(Array *array, int index) {
  if (index < 0 || index >= array->length) {
    printf("Index out of bounds: %d\n", index);
    exit(1);
  }

  return array->data[index];
}

void ArraySet(Array *array, int index, T value) {
  if (index < 0 || index >= array->length) {
    printf("Index out of bounds: %d\n", index);
    exit(1);
  }

  array->data[index] = value;
}

int ArrayHas(Array *array, T value) {
  for (int i = 0; i < array->length; i++) {
    if (array->data[i] == value) {
      return 1;
    }
  }

  return 0;
}

Array ArrayFromRaw(T *data, int length) {
  Array array = ArrayNew(length);
  for (int i = 0; i < length; i++) {
    ArraySet(&array, i, data[i]);
  }

  return array;
};

int ArrayLength(Array *array) { return array->length; }

void ArrayFill(Array *array, T value) {
  for (int i = 0; i < array->length; i++) {
    ArraySet(array, i, value);
  }
}
