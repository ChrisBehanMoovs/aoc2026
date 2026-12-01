#include "../base.h"

int main(void) {
  Arena perm = arena_alloc(MB(64));
  printf("Allocated 64MB arena");
  arena_release(&perm);
  printf("Released 64MB arena");

  char *file_path = "sample.txt";
  Str8 input = file_read_all(&perm, file_path);
  Str8List lines = str8_split(&perm, input, '\n');
}

int part1(Str8List input_lines) {
  // count occurences of each id
}
