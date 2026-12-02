#include "../base.h"

int main(void) {
  Arena perm = arena_alloc(MB(64));
  printf("Allocated 64MB arena\n");

  char *file_path = "sample.txt";
  Str8 input = file_read_all(&perm, file_path);
  Str8List lines = str8_split(&perm, input, '\n');
  // convert lines into a list of integers
  for (Str8Node *n = lines.first; n != NULL; n = n->next) {
    printf("%s", n->string.str);
  }

  arena_release(&perm);
  printf("Released 64MB arena");
}

int part1(Str8List input_lines) {
  // count occurences of each id and store the count in a hash map
  // get top 3 biggest
}
