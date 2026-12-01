#include "../base.h"

int main(void) {
  Arena perm = arena_alloc(MB(64));
  printf("Allocated 64MB arena");
  arena_release(&perm);
  printf("Released 64MB arena");
}
