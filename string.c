#include <assert.h>
#include <stdlib.h>

#define NULL_TERMINATOR '\0'

typedef struct {
  const char *data;
  int length;
} String;

String StringNew(const char *str) {
  assert(str != NULL && "String pointer should not be null");

  String string = {.data = str, .length = 0};

  int i = 0;
  while (string.data[i] != '\0') {
    i++;
  }
  string.length = i;

  return string;
}

int StringLength(String *str) { return str->length; }

char StringAt(String *str, int index) {
  assert(str != NULL && "String pointer should not be null");
  assert(index < str->length && index >= -str->length && "Index out of bounds");

  return str->data[index];
}
