#include<stdio.h>
#include <unistd.h>
#define SIZE_P 3
#define WIDTH 80
#define HIGHT 25
#define paddle_space 4
#define START_POS_LEFT 12
#define START_POS_RIGHT 12
#define START_BALL_X 40
#define START_BALL_Y 12
// самого старта игры нет и нет ограничения на перемещение и менять направление при начале нового раунда
void draw_field(int ball_x, int ball_y, int paddle_1_y, int paddle_2_y, int score_1, int score_2);
int ball_direction(int direction, int ball_x, int ball_y, int paddle_1_y, int paddle_2_y);
int move_ball_x (int direction);
int move_ball_y (int direction);
int move_left_paddle(char move);
int move_right_paddle(char move);
char input_system(int turn);
int game_end(int score_1, int score_2);
void draw_win(int win);


int main() {
    int ball_x = 10;
    int ball_y = 10;
    int direction = 1; // может нужно старт дирекшн
    int paddle_1_y = 9;
    int paddle_2_y = 9;
    int score_1 = 0;
    int score_2 = 0;
    char move;
    int turn = 1;
    int play_game = 1;
    // самого старта игры нет
    draw_field(ball_x, ball_y, paddle_1_y, paddle_2_y, score_1, score_2);
    while (1) {
        printf("%d\n", turn);
        // перемещение падл
        move = input_system(turn);
        if (move == 'A' || move == 'a' || move == 'Z' || move == 'z') {
            paddle_1_y += move_left_paddle(move);
            turn = 2;
        }
        else if (move == 'K' || move == 'k' || move == 'M' || move == 'm') {
            paddle_2_y += move_right_paddle(move);
            turn = 1;
        }
        else if (move == 'e' || move == 'E') {
            break;
        }
        else if (move == ' '){}
        else {
            play_game = 0;
        }
        if (play_game == 1) {
            // перемещение шара
            direction = ball_direction(direction, ball_x, ball_y, paddle_1_y, paddle_2_y);
            ball_x += move_ball_x(direction);
            ball_y += move_ball_y(direction);
            // получение очков
            if (ball_x == paddle_space) {
                score_1++;
                turn = 2;
                // старт руанда
                paddle_1_y = START_POS_LEFT;
                paddle_2_y = START_POS_RIGHT;
                ball_x = START_BALL_X;
                ball_y = START_BALL_Y;
            }
            else if(ball_x == WIDTH - paddle_space - 1) {
                score_2++;
                turn = 1;
                // старт руанда
                paddle_1_y = START_POS_LEFT;
                paddle_2_y = START_POS_RIGHT;
                ball_x = START_BALL_X;
                ball_y = START_BALL_Y;
            }
            if (game_end(score_1, score_2) == 1) { break; } 
            draw_field(ball_x, ball_y, paddle_1_y, paddle_2_y, score_1, score_2);
        }
    }
    
    return 0;
}

int move_left_paddle(char move) {
    int direction;
    if (move == 'A' || move == 'a') {
        direction = -1;
    } else if (move == 'Z' || move == 'z') {
        direction = 1;
    }
    return direction;
}

int move_right_paddle(char move) {
    int direction;
    if (move == 'K' || move == 'k') {
        direction = -1;
    } else if (move == 'M' || move == 'm') {
        direction = 1;
    }
    return direction;
}

char input_system(int turn) {
    char ch;
    scanf("%c", &ch);
        printf("Текущий введенный символ %c\n", ch);
        if (turn == 1) {
            switch (ch) {
                case 'A':
                    break;
                case 'a':
                    break;
                case 'Z':
                    break;
                case 'z':
                    break;
                case 'E':
                    break;
                case 'e':
                    break;
                case ' ':
                    break;
                default:
                    printf("Игрок %d а ты помнишь управление??\n", turn);
            }
        }
        if (turn == 2) {
            switch (ch) {
                case 'K':
                    break;
                case 'k':
                    break;
                case 'M':
                    break;
                case 'm':
                    break;
                case 'E':
                    break;
                case 'e':
                    break;
                case ' ':
                    break;
                default:
                    printf("Игрок %d а ты помнишь управление??\n", turn);
            }
        }
    while (getchar() != '\n');
    return ch;
}


int game_end(int score_1, int score_2) { // поменять на 21...
    int end = 0;
    if (score_1 == 2) {
        end = 1;
        draw_win(1);
    }
    else if (score_2 == 2) {
        end = 1;
        draw_win(2);
    }
    return end;
}
void draw_win(int win) {
    if (win == 1){
        printf("W   W III N   N        1\n");
        printf("W   W  I  NN  N       11\n");
        printf("W W W  I  N N N        1\n");
        printf("W W W  I  N  NN        1\n");
        printf(" W W  III N   N       111\n");
    } else if(win == 2) {
        printf("W   W III N   N        222 \n");
        printf("W   W  I  NN  N       2   2\n");
        printf("W W W  I  N N N         22 \n");
        printf("W W W  I  N  NN        2   \n");
        printf(" W W  III N   N       22222\n");
    }
}

int move_ball_x (int direction) {
    int x;
    switch (direction) {
        case 1:
            x = 1;
            break;
        case 2:
            x = 1;
            break;
        case 3:
            x = -1;
            break;
        case 4:
            x = -1;
            break;
        default:
            x = 0;
    }
    return x;
}

int move_ball_y (int direction) {
    int y;
    switch (direction) {
        case 1:
            y = -1;
            break;
        case 2:
            y = 1;
            break;
        case 3:
            y = 1;
            break;
        case 4:
            y = -1;
            break;
        default:
            y = 0;
    }
    return y;
}

int ball_direction(int direction, int ball_x, int ball_y, int paddle_1_y, int paddle_2_y) {
    if (direction == 1) {
        if (ball_y == 1) {
            direction = 2;
        }
        else if (ball_x == WIDTH - paddle_space - 2 && ball_y >= paddle_2_y && ball_y <= paddle_2_y + SIZE_P - 1) {
            direction = 4;
        }
    }
    else if (direction == 2) {
        if (ball_y == HIGHT - 2) {
            direction = 1;
        }
        else if (ball_x == WIDTH - paddle_space - 2 && ball_y >= paddle_2_y && ball_y <= paddle_2_y + SIZE_P - 1) {
            direction = 3;
        }
    }
    else if (direction == 3) {
        if (ball_y == HIGHT - 2) {
            direction = 4;
        }
        else if (ball_x == WIDTH - paddle_space - 2 && ball_y >= paddle_2_y && ball_y <= paddle_2_y + SIZE_P - 1) {
            direction = 2;
        }
    }
    else if (direction == 4) {
        if (ball_y == 1) {
            direction = 3;
        }
        else if (ball_x == WIDTH - paddle_space - 2 && ball_y >= paddle_2_y && ball_y <= paddle_2_y + SIZE_P - 1) {
            direction = 1;
        }
    }
    return direction;
    
}

void draw_field(int ball_x, int ball_y, int paddle_1_y, int paddle_2_y, int score_1, int score_2) {
    for (int i = 0; i < HIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int printed = 0;
            if (i == 0 || i == HIGHT - 1) {
                putchar(45);  // '-'
                printed = 1;
            }
            // Мяч
            else if (j == ball_x && i == ball_y) {
                putchar(64);  // '@'
                printed = 1;
            }
            // разметка 
            else if (j == WIDTH / 2 - 1 || j == WIDTH / 2) {
                if (i % 2 == 1) {
                    putchar(124);  // '|'
                    printed = 1;
                }
            }
            // Левая ракетка
            else if (j == paddle_space) {
                if (i >= paddle_1_y && i <= paddle_1_y + SIZE_P - 1) {
                    putchar(35);  // '#'
                    printed = 1;
                }
            }
            // Правая ракетка 
            else if (j == WIDTH - paddle_space - 1) {
                if (i >= paddle_2_y && i <= paddle_2_y + SIZE_P - 1) {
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
