#include <stdio.h>
#include <stdlib.h>

int main() {

  size_t col = 0;
  size_t row = 0;
  //
  // int limit = 4;
  // int num = 0;
  // int s = 1;
  //
  // for (int i = 0; i < 9; i++) {
  //   printf("%d\n", num);
  //   if (num == limit) {
  //     s *= -1;
  //   }
  //   num = num + s;
  // }

  int num = 0;
  int s = 1;

  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 4; col++) {
      printf("[%d][%d]\n", row, num);
      num = num + s;
    }
    s *= -1;
    num+=s;
  }

  return 0;
}
