#include <iostream>
#include <random>

using namespace std;

int main() {
    const int n = 4;
    //APPLE
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(0, n - 1);

    int apple_row = dist(gen);
    int apple_col = dist(gen);
    //SNAKE
    int snake_row = 0;
    int snake_col = 0;
    int snake_body[100] = {};
    int snake_size = 0;
    int prev_position = 0;

    //Starting position
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (snake_col == i && snake_row == j) {
                cout << "S ";
            } else if (apple_col == i && apple_row == j) {
                cout << "O ";
            } else {
                cout << ". ";
            }
        }
        cout << "\n";
    }

    char move = 'a';
    while (cin >> move) {
        if (move == 'L') {
            snake_row -= 1;
        } else if (move == 'R') {
            snake_row += 1;
        } else if (move == 'U') {
            snake_col -= 1;
        } else if (move == 'D') {
            snake_col += 1;
        } else {
            break;
        }

        //end the game if the snake hits a wall
        if (snake_col < 0 || snake_col > n - 1) {
            cout << "The Snake Hit a wall " << "\n";
            break;
        }
        if (snake_row < 0 || snake_row > n - 1) {
            cout << "The Snake Hit a wall " << "\n";
            break;
        }
        //end the game if the head meats the body
        for (int i = 0; i < snake_size; ++i) {
            if (snake_body[i] == snake_col * n + snake_row) {
                cout << "The snake ate herself \n";
                return 0;
            }
        }

        //check if the snake ate the apple
        if (snake_col == apple_col && snake_row == apple_row) {
            //generate new apple
            apple_row = dist(gen);
            apple_col = dist(gen);
            //check if the apple is in the body or the head or the previous body or previous head
            for (int k = 0; k < snake_size; k++) {
                if (snake_body[k] == apple_col * n + apple_row || prev_position == apple_col * n + apple_row ||
                    (snake_col == apple_col && snake_row == apple_row)) {
                    //check again if it is in the body
                    k = -1;
                    apple_row = dist(gen);
                    apple_col = dist(gen);
                }
            }
            //make the snake bigger
            snake_size++;
        }

        //move the body of the snake
        for (int i = snake_size; i > 0; --i) {
            snake_body[i] = snake_body[i - 1];
        }
        snake_body[0] = prev_position;

        //Print new game
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {

                int square_id = i * n + j;
                bool flag = false;
                for (int k = 0; k < snake_size; ++k) {
                    if (square_id == snake_body[k]) {
                        flag = true;
                        break;
                    }
                }

                if (snake_col == i && snake_row == j) {
                    cout << "S ";
                } else if (flag) {
                    cout << "/ ";
                } else if (apple_col == i && apple_row == j) {
                    cout << "O ";
                } else {
                    cout << ". ";
                }
            }
            cout << "\n";
        }

        prev_position = snake_col * n + snake_row;
    }
    return 0;
}