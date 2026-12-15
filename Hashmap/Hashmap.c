#include "Hashmap.h"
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

int64_t hm_summe(const char *key) {
    int64_t summe = 0;
    for (int64_t i = 0; key[i] != '\0'; i++) {
        summe += tolower((unsigned char)key[i]);
    }
    return summe;
}

int64_t hm_hash(const char *key) {
    return hm_summe(key) % GROESSE;
}

int64_t hm_einfuegen(struct Hashmap *hm, struct Ort ort) {
    int64_t index = hm_hash(ort.name);
    for (struct Knoten *k = hm->buckets[index]; k != NULL; k = k->next) {
        if (gleich(k->key, ort.name)) {
            k->wert = ort;
            return 0;
        }
    }
    struct Knoten *neu = malloc(sizeof(struct Knoten));
    if (neu == NULL) {
        return -1;
    }
    strcpy(neu->key, ort.name);
    neu->wert = ort;
    neu->next = NULL;
    if (hm->buckets[index] == NULL) {
        hm->buckets[index] = neu;
    } else {
        struct Knoten *k = hm->buckets[index];
        while (k->next != NULL) {
            k = k->next;
        }
        k->next = neu;
    }
    return 1;
}

void hm_ausgeben(const struct Hashmap *hm) {
    for (int64_t i = 0; i < GROESSE; i++) {
        printf("[%2lld] ", (long long)i);
        for (struct Knoten *k = hm->buckets[i]; k != NULL; k = k->next) {
            printf("%s -> ", k->key);
        }
        printf("NULL\n");
    }
}

struct Ort *hm_suchen(const struct Hashmap *hm, const char *key) {
    int64_t index = hm_hash(key);
    for (struct Knoten *k = hm->buckets[index]; k != NULL; k = k->next) {
        if (gleich(k->key, key)) {
            return &k->wert;
        }
    }
    return NULL;
}

int64_t hm_loeschen(struct Hashmap *hm, const char *key) {
    int64_t index = hm_hash(key);
    struct Knoten *vorher = NULL;
    struct Knoten *k = hm->buckets[index];
    while (k != NULL) {
        if (gleich(k->key, key)) {
            if (vorher == NULL) {
                hm->buckets[index] = k->next;
            } else {
                vorher->next = k->next;
            }
            free(k);
            return 1;
        }
        vorher = k;
        k = k->next;
    }
    return 0;
}

void hm_statistik(const struct Hashmap *hm) {
    int64_t eintraege = 0;
    int64_t leer = 0;
    int64_t laengste = 0;
    for (int64_t i = 0; i < GROESSE; i++) {
        int64_t laenge = 0;
        for (struct Knoten *k = hm->buckets[i]; k != NULL; k = k->next) {
            laenge++;
        }
        if (laenge == 0) {
            leer++;
        }
        if (laenge > laengste) {
            laengste = laenge;
        }
        eintraege += laenge;
    }
    printf("Eintraege:       %lld\n", (long long)eintraege);
    printf("Buckets:         %lld\n", (long long)GROESSE);
    printf("Leere Buckets:   %lld\n", (long long)leer);
    printf("Laengste Kette:  %lld\n", (long long)laengste);
    printf("Fuellgrad:       %lld%%\n", (long long)(eintraege * 100 / GROESSE));
}

void hm_freigeben(struct Hashmap *hm) {
    for (int64_t i = 0; i < GROESSE; i++) {
        struct Knoten *k = hm->buckets[i];
        while (k != NULL) {
            struct Knoten *weg = k;
            k = k->next;
            free(weg);
        }
        hm->buckets[i] = NULL;
    }
}
