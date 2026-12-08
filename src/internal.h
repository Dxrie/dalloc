#ifndef INTERNAL_H
#define INTERNAL_H

#include <stddef.h>
#include <stdint.h>

typedef struct heapchunk_t heapchunk_t;
typedef struct heaplinks_t heaplinks_t;
typedef struct arena_t arena_t;

struct heapchunk_t {
  size_t prev_size;
  size_t size;
};

struct heaplinks_t {
  heapchunk_t *next;
  heapchunk_t *prev;
};

struct arena_t {
  void *memory;
  size_t size;
  heapchunk_t *head;
  arena_t *next;
};

#endif
