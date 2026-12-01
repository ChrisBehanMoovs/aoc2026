#ifndef BASE_H // Pre-processor guard to prevent double pasting of this header
               // file in the case that is is imported by multiple compiled
               // files
#define BASE_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Unsigned integer types
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

// Signed integer types
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;

// floating point types
typedef float f32;
typedef double f64;

// boolean type
typedef int32_t b32;

// pointer size type
typedef ptrdiff_t isize;

// Utility Macros
#define ArrayCount(a) ((isize)(sizeof(a) / sizeof((a)[0])))
#define Min(a, b) ((a) <= (b) ? (a) : (b))
#define Max(a, b) ((a) >= (b) ? (a) : (b))
#define Clamp(x, low, high) (Min(Max((x), (low)), (high)))
#define Abs(x) (((x) < 0) ? -(x) : (x))

// sizes
#define KB(n) (((u64)(n)) << 10)
#define MB(n) (((u64)(n)) << 20)
#define GB(n) (((u64)(n)) << 30)

// Assertions & Memory Helpers
#define internal static

#define Assert(c)                                                              \
  do {                                                                         \
    if (!(c)) {                                                                \
      fprintf(stderr, "ASSERT FAILED (%s:%d): %s\n", __FILE__, __LINE__, #c);  \
      abort();                                                                 \
    }                                                                          \
  } while (0)

#define MemoryZero(p, size) memset((p), 0, (size))
#define MemoryZeroStruct(p) MemoryZero((p), sizeof(*(p)))
#define MemoryCopy(dst, src, size) memcpy((dst), (src), (size))

#define IsPow2(x) (((x) != 0) && (((x) & ((x) - 1)) == 0))
#define AlignPow2(x, b) (((u64)(x) + ((u64)(b) - 1)) & (~((u64)(b) - 1)))

// Arena Allocator
#define ARENA_DEFAULT_ALIGN (sizeof(void *) * 2) // 16 bytes on 64-bit

typedef struct Arena {
  u8 *base;
  u64 cap;
  u64 pos;
} Arena;

typedef struct Temp {
  Arena *arena;
  u64 pos;
} Temp;

internal Arena arena_alloc(u64 cap) {
  u8 *mem = malloc((size_t)cap);
  Assert(mem != NULL);
  return (Arena){
      .base = mem,
      .cap = cap,
      .pos = 0,
  };
}

internal void arena_release(Arena *arena) {
  free(arena->base);
  *arena = (Arena){0};
}

internal void *arena_push_no_zero(Arena *arena, u64 size, u64 align) {
  Assert(IsPow2(align));
  u64 pos_aligned = AlignPow2(arena->pos, align);
  if (pos_aligned > arena->cap || size > arena->cap - pos_aligned) {
    fprintf(stderr, "ARENA OOM: requested %llu bytes (pos=%llu, cap=%llu)\n",
            (unsigned long long)size, (unsigned long long)arena->pos,
            (unsigned long long)arena->cap);
    abort();
  }
  void *result = arena->base + pos_aligned;
  arena->pos = pos_aligned + size;
  return result;
}

internal void *arena_push(Arena *arena, u64 size, u64 align) {
  void *result = arena_push_no_zero(arena, size, align);
  MemoryZero(result, (size_t)size);
  return result;
}

internal void arena_pop_to(Arena *arena, u64 pos) {
  Assert(pos <= arena->pos);
  arena->pos = pos;
}

internal void arena_clear(Arena *arena) { arena_pop_to(arena, 0); }

internal Temp temp_begin(Arena *arena) {
  return (Temp){
      .arena = arena,
      .pos = arena->pos,
  };
}

internal void temp_end(Temp temp) { arena_pop_to(temp.arena, temp.pos); }

#define push_array_no_zero(a, T, count)                                        \
  ((T *)arena_push_no_zero((a), sizeof(T) * (u64)(count), ARENA_DEFAULT_ALIGN))
#define push_array(a, T, count)                                                \
  ((T *)arena_push((a), sizeof(T) * (u64)(count), ARENA_DEFAULT_ALIGN))
#define push_struct(a, T) push_array((a), T, 1)

// Length prefixed strings
typedef struct Str8 {
  u8 *str;
  u64 size;
} Str8;

typedef struct Str8Node {
  struct Str8Node *next;
  Str8 string;
} Str8Node;

typedef struct Str8List {
  Str8Node *first;
  Str8Node *last;
  u64 node_count;
  u64 total_size;
} Str8List;

#define str8_lit(s) ((Str8){.str = (u8 *)(s), .size = sizeof(s) - 1})
#define str8_varg(s) (int)(s).size, (char *)(s).str

internal Str8 str8(u8 *str, u64 size) {
  return (Str8){.str = str, .size = size};
}

internal Str8 str8_cstr(const char *cstr) {
  return (Str8){.str = (u8 *)cstr, .size = (u64)strlen(cstr)};
}

internal Str8 str8_prefix(Str8 s, u64 size) {
  u64 clamped = Min(size, s.size);
  return (Str8){.str = s.str, .size = clamped};
}

internal Str8 str8_skip(Str8 s, u64 amt) {
  u64 clamped = Min(amt, s.size);
  return (Str8){.str = s.str + clamped, .size = s.size - clamped};
}

internal Str8 str8_chop(Str8 s, u64 amt) {
  u64 clamped = Min(amt, s.size);
  return (Str8){.str = s.str, .size = s.size - clamped};
}

internal Str8 str8_substr(Str8 s, u64 min, u64 max) {
  u64 lo = Min(min, s.size);
  u64 hi = Min(max, s.size);
  if (hi < lo) {
    hi = lo;
  }
  return (Str8){.str = s.str + lo, .size = hi - lo};
}

internal b32 str8_match(Str8 a, Str8 b) {
  if (a.size != b.size) {
    return 0;
  }
  return (a.size == 0) || (memcmp(a.str, b.str, (size_t)a.size) == 0);
}

internal Str8 str8_copy(Arena *arena, Str8 s) {
  u8 *buf = push_array_no_zero(arena, u8, s.size + 1);
  MemoryCopy(buf, s.str, (size_t)s.size);
  buf[s.size] = 0; // null-terminate as a courtesy for C APIs
  return (Str8){.str = buf, .size = s.size};
}

internal void str8_list_push(Arena *arena, Str8List *list, Str8 s) {
  Str8Node *node = push_struct(arena, Str8Node);
  node->string = s;
  if (list->last) {
    list->last->next = node;
  } else {
    list->first = node;
  }
  list->last = node;
  list->node_count += 1;
  list->total_size += s.size;
}

internal Str8List str8_split(Arena *arena, Str8 s, u8 delim) {
  Str8List list = {0};
  u64 start = 0;
  for (u64 i = 0; i <= s.size; i += 1) {
    if (i == s.size || s.str[i] == delim) {
      Str8 part = str8_substr(s, start, i);
      str8_list_push(arena, &list, part);
      start = i + 1;
    }
  }
  return list;
}

// File I/O & timing
internal Str8 file_read_all(Arena *arena, const char *path) {
  Str8 result = {0};
  FILE *f = fopen(path, "rb");
  if (!f) {
    return result;
  }

  if (fseek(f, 0, SEEK_END) == 0) {
    long file_size = ftell(f);
    if (file_size >= 0) {
      rewind(f);
      u64 size = (u64)file_size;
      u8 *buf = push_array_no_zero(arena, u8, size + 1);
      u64 bytes_read = (u64)fread(buf, 1, (size_t)size, f);
      buf[bytes_read] = 0;
      result = str8(buf, bytes_read);
    }
  }

  fclose(f);
  return result;
}

internal b32 file_write_all(const char *path, Str8 data) {
  FILE *f = fopen(path, "wb");
  if (!f) {
    return 0;
  }
  u64 written = (u64)fwrite(data.str, 1, (size_t)data.size, f);
  fclose(f);
  return written == data.size;
}

#endif
