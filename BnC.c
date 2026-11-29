#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_ATTEMPTS 12

#define CLEAR "clear"

void rand_gen(int arr[], int len) {
  int *mas;
  mas = (int *)malloc(10 * sizeof(int));
  for (int i = 0; i < 10; i++) {
    mas[i] = i;
  }

  int iterations = 10 + rand() % 10;
  for (int i = 0; i < iterations; i++) {
    int a = rand() % 10;
    int b = rand() % 10;
    if (a != b) {
      int tmp = mas[a];
      mas[a] = mas[b];
      mas[b] = tmp;
    }
  }

  for (int i = 0; i < len; i++) {
    arr[i] = mas[i];
  }

  free(mas);
  mas = NULL;
}

void game() {
  _Bool game_flag = 1;
  int attempts = MAX_ATTEMPTS;
  int len;
  int inp;
  int len_u = 0;
  int *num_mas;
  int bulls = 0;
  int cows = 0;

  srand(time(NULL));

  do {
    printf("Enter lenth of number:\n>> ");
    inp = scanf("%i", &len);
  } while (inp == -1 || len <= 0 || len > 10);

  system(CLEAR);

  num_mas = (int *)malloc(len * sizeof(int));

  rand_gen(num_mas, len);

  /*
  for (int i = 0; i < len; i++) {
      printf("%i", num_mas[i]);
  }
  printf("\n");*/

  while (game_flag && attempts > 0) {
    int u_inp[10] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

    // user input
    while (len_u < len) {
      while ((inp = getchar()) != '\n') {
        inp -= '0';
        _Bool f1 = 1;
        for (int i = 0; i < 10; i++) {
          if (u_inp[i] == inp) {
            f1 = 0;
            break;
          }
        }
        if (f1) { //

          u_inp[len_u] = inp;
          len_u++;

          if (num_mas[len_u - 1] == inp) {
            bulls++;
          } else {
            for (int i = 0; i < len; i++) {
              if (num_mas[i] == inp) {
                cows++;
              }
            }
          }

        } //
      }
    }

    len_u = 0;
    attempts--;
    printf("Bulls: %i\nCows: %i\n\n", bulls, cows);
    if (bulls == len) {
      game_flag = 0;
      printf("You win!\nAttempts: %i\n", MAX_ATTEMPTS - attempts);
    }
    bulls = 0;
    cows = 0;
  }

  free(num_mas);
  num_mas = NULL;
  printf("Game over\n");
}

int main() {
  clock_t time_start = clock();
  game();
  printf("Time passed: %lims\n", clock() - time_start);
  return 0;
}
