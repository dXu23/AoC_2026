#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

#define HT_EXP 10
#define HT_SIZE (1 << HT_EXP)

uint16_t hash(uint16_t key) {
    uint32_t hash = (40507u * key) & ((1u << 16) - 1);
    return hash >> (16 - HT_EXP);
}

struct kv {
    uint16_t num;
    unsigned int count;
};

struct bucket {
    struct kv pair;
    struct bucket *next;
};

int kv_compar(const void *a, const void *b) {
    struct kv *kva = (struct kv *) a;
    struct kv *kvb = (struct kv *) b;

    if (kva->count < kvb->count) {
        return -1;
    } else if (kva->count == kvb->count) {
        return 0;
    } else {
        return 1;
    }
}

void panic(const char *msg) {
    fprintf(stderr, "abort message: %s\n", msg);
    fprintf(stderr, "file %s, function %s, line %d\n", __FILE__, __func__, __LINE__);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *f = fopen(argv[1], "r");
    if (f == NULL) {
        panic("Failed to open file");
    }

    struct bucket * ht[HT_SIZE] = { 0 };
    size_t total_keys = 0;

    char buf[512] = { 0 };
    while (fgets(buf, 5, f) != NULL) {
        buf[strcspn(buf, "\n")] = '\0';
        // printf("buf: %s\n", buf);
        long num = strtol(buf, NULL, 10);
        uint16_t ndx = hash((uint16_t) num);
        struct bucket *p = ht[ndx];
        for ( ; p && p->pair.num != num; p = p->next);

        // Seen number before
        if (p != NULL) {
            p->pair.count++;
        } else {
            struct bucket *b = malloc(sizeof(struct bucket));
            b->pair.num = num;
            b->pair.count = 1;
            b->next = ht[ndx];
            ht[ndx] = b;
            total_keys++;
        }
    }

    struct kv *pairs = malloc(total_keys * sizeof(struct kv));
    size_t j = 0;
    for (size_t i = 0; i < HT_SIZE; i++) {
        struct bucket *p = ht[i], *ptmp;
        while (p != NULL) {
            memcpy(&pairs[j++], &p->pair, sizeof(struct kv));
            ptmp = p;
            p = p->next;
            free(ptmp);
        }
    }

    qsort(pairs, total_keys, sizeof(struct kv), kv_compar);

    /*
    for (size_t i = 0; i < total_keys; i++) {
        printf("num: %u, count: %u\n", pairs[i].num, pairs[i].count);
    }
    */

    unsigned int res = pairs[0].num * pairs[1].num * pairs[2].num;

    printf("Product: %u\n", res);

    free(pairs);

    fclose(f);

    return EXIT_SUCCESS;
}
