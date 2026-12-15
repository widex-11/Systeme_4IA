#include "hashmap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static int64_t gleich(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == *b;
}

void hm_init(struct Hashmap *hm) {
    for (int64_t i = 0; i < GROESSE; i++) {
        hm->buckets[i] = NULL;
    }
}

int64_t hm_hash(const char *key) {
    int64_t summe = 0;
    for (int64_t i = 0; key[i] != '\0'; i++) {
        summe += tolower((unsigned char)key[i]);
    }
    return summe % GROESSE;
}