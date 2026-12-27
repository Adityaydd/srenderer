#include <stdio.h>
int main(int argc, char *argv[]) {
  int e1 = 1;
  int e2 = 1;
  int e3 = 1;

  int r = !((e1 | e2 | e3) & 0x80000000U);

  printf("%d",r);

  return 0;
}
