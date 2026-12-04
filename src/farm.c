#include "farm.h"

#include <stddef.h>

unsigned int distance(const char *s) {
    const unsigned letter_dict[] = {
        ['r'] = 0, ['o'] = 1, ['y'] = 2,
        ['g'] = 3, ['b'] = 4, ['v'] = 5
    };

    unsigned int res = 0;

    char c = 'r';
    const char *pch = s;
    for ( ; *pch; pch++) {
        if (letter_dict[*pch] <= letter_dict[c]) {
            res += 6 - letter_dict[c] + letter_dict[*pch];
        } else {
            res += letter_dict[*pch] - letter_dict[c];
        }

        c = *pch;
    }

    return res;
}

unsigned int max_distance(const char *s) {
    const char rainbow[] = "rvbgyo";
    const size_t indices[] = {
        ['r'] = 0, ['o'] = 1, ['y'] = 2,
        ['g'] = 3, ['b'] = 4, ['v'] = 5
    };

    unsigned letter_dict[] = {
        ['r'] = 0, ['o'] = 0, ['y'] = 0,
        ['g'] = 0, ['b'] = 0, ['v'] = 0
    };

    const char *pch = s;
    for ( ; *pch; pch++) {
        letter_dict[*pch]++;
    }

    unsigned int res = 0;
    char c = 'r';
    for (pch = rainbow; *pch; pch++) {
        if (letter_dict[*pch] != 0) {
            if (c == 'r') {
                if (*pch == 'r') {
                    res += 6 * letter_dict['r'];
                } else {
                    res += indices[*pch] + 6 * (letter_dict[*pch] - 1);
                }
            } else {
                res += 6 - indices[c] + indices[*pch] + 6 * (letter_dict[*pch] - 1);
            }

            c = *pch;
        }
    }

    return res;
}

