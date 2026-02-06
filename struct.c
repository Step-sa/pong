#include<stdio.h>
#define SIZE_P 3
#define WIDTH 80
#define HIGHT 25

void draw_field(int ball_x, int ball_y, int paddle_1_y, int paddle_2_y, int score_1, int score_2);


int main() {
    int ball_x = 20;
    int ball_y = 20;
    int paddle_1_y = 19;
    int paddle_2_y = 10;
    int score_1 = 1;
    int score_2 = 30;
    draw_field(ball_x, ball_y, paddle_1_y, paddle_2_y, score_1, score_2);
    
    return 0;
}

void draw_field(int ball_x, int ball_y, int paddle_1_y, int paddle_2_y, int score_1, int score_2) {
    for (int i = 0; i < HIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int printed = 0;
            if (i == 0 || i == HIGHT - 1) {
                putchar(45);  // '-'
                printed = 1;
            }
            // разметка 
            else if (j == WIDTH / 2 - 1 || j == WIDTH / 2) {
                if (i % 2 == 1) {
                    putchar(124);  // '|'
                    printed = 1;
                }
            }
            // Мяч
            else if (j == ball_x && i == ball_y) {
                putchar(64);  // '@'
                printed = 1;
            }
            // Левая ракетка
            else if (j == 4) {
                if (i >= paddle_1_y && i <= paddle_1_y + SIZE_P - 1) {
                    putchar(35);  // '#'
                    printed = 1;
                }
            }
            // Правая ракетка 
            else if (j == WIDTH - 5) {
                if (i >= paddle_2_y && i <= paddle_2_y + SIZE_P- 1) {
                    putchar(35);  // '#'
                    printed = 1;
                }
            }
            // Счет 
            else if (i == HIGHT - 2) {
                if (j == 1) {
                    if (score_1 < 10) {
                        putchar(48);  // '0'
                        putchar(48 + score_1);
                    } else {
                        putchar(48 + score_1 / 10);
                        putchar(48 + score_1 % 10);
                    }
                    j++;
                    printed = 1;
                }
                else if (j == WIDTH - 3) {
                    if (score_2 < 10) {
                        putchar(48);  // '0'
                        putchar(48 + score_2);
                    } else {
                        putchar(48 + score_2 / 10);
                        putchar(48 + score_2 % 10);
                    }
                    j++;
                    printed = 1;
                }
            }
            
            if (!printed) {
                putchar(32);  // пробел
            }
        }
        putchar(10);  // \n
    }
}