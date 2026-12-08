#include "dalloc.h"
#include "internal.h"
#include <alloca.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#define ARENA_SIZE (1024 * 1024)
#define ALIGN_UP(x, align)                                                     \
  (((x) + (size_t)(align) - 1) & ~((size_t)(align) - 1))

static arena_t global_arena = {0};
static arena_t *arena_list_head = NULL;

static inline heaplinks_t *chunk_free_links(heapchunk_t *chunk) {
  return (heaplinks_t *)(chunk + 1);
}

static inline void chunk_set_links(heapchunk_t *chunk, heapchunk_t *next,
                                   heapchunk_t *prev) {
  heaplinks_t *links = chunk_free_links(chunk);
  links->next = next;
  links->prev = prev;
}

static void arena_init() {
  if (global_arena.memory)
    return;

  global_arena.memory = mmap(NULL, ARENA_SIZE, PROT_WRITE | PROT_READ,
                             MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

  if (global_arena.memory == MAP_FAILED) {
    perror("mmap");
    exit(EXIT_FAILURE);
  }

  heapchunk_t *top_chunk = (heapchunk_t *)global_arena.memory;
  top_chunk->prev_size = 0;
  top_chunk->size = ARENA_SIZE - sizeof(heapchunk_t);
  chunk_set_links(top_chunk, NULL, NULL);

  global_arena.size = ARENA_SIZE;
  global_arena.head = top_chunk;
  global_arena.next = NULL;
}

static void allocate_new_arena() {
  void *memory = mmap(NULL, ARENA_SIZE, PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANON, -1, 0);

  if (memory == MAP_FAILED) {
    perror("mmap");
    exit(EXIT_FAILURE);
  }
}

void *dalloc_malloc(size_t size) {
  if (size <= 0)
    return NULL;

  arena_init();

  size = ALIGN_UP(size, 8);

  if (global_arena.size)
    return NULL;

  return NULL;
}
