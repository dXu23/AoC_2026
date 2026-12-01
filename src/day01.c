#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <inttypes.h>

uint32_t hash(uint32_t key) {
    uint64_t hash = (2654435769u * key) & ((UINT64_C(1) << 32) - 1);
    return hash >> 18;
}

int main(void) {
    uint32_t key = 123456;
    printf("key: %" PRId32 ", hash: %" PRId32 "\n", key, hash(key));
    return EXIT_SUCCESS;
}
