#include "foggy.h"

unsigned int num_squares(size_t n, char map[n][n]) {
    size_t i, j, k;
    unsigned int res = 0;

    for (i = 1; i < n; i++) {
        for (j = 0; j < n - i; j++) {
            for (k = 0; k < n - i; k++) {
                if (
                    map[j][k] == '#' &&
                    map[j + i][k] == '#' &&
                    map[j][k + i] == '#' &&
                    map[j + i][k + i] == '#'
                ) {
                    res++;
                }
            }
        }
    }

    return res;
}

unsigned int num_rotated_squares(size_t n, char map[n][n]) {
    size_t i, j;
    unsigned int res = 0;

    for (i = 1; i < n; i++) {
        for (j = 0; j < i; j++) {
            size_t delta_y = j, delta_x = i - j;
            for (size_t y = 0; y < n - i; y++) {
                for (size_t x = delta_y; x < n - delta_x; x++) {
                    if (
                        map[y][x] == '#' &&
                        map[y + delta_y][x + delta_x] == '#' &&
                        map[y + i][x + delta_x - delta_y] == '#' &&
                        map[y + delta_x][x - delta_y] == '#'
                    ) {
                        res += 1;
                    }
                }
            }
        }
    }

    return res;

}
