#ifndef HASHMAP_H
#define HASHMAP_H

#include <stdint.h>

#define GROESSE 31

struct Ort {
    char name[40];
    char name_it[40];
    int64_t postleitzahl;
    int64_t einwohner;
    int64_t hoehe;
    char bezirk[30];
    char sprache[12];
};

struct Knoten {
    char key[40];
    struct Ort wert;
    struct Knoten *next;
};

struct Hashmap {
    struct Knoten *buckets[GROESSE];
};

void hm_init(struct Hashmap *hm);
int64_t hm_summe(const char *key);
int64_t hm_hash(const char *key);
int64_t hm_einfuegen(struct Hashmap *hm, struct Ort ort);
void hm_ausgeben(const struct Hashmap *hm);
struct Ort *hm_suchen(const struct Hashmap *hm, const char *key);
int64_t hm_loeschen(struct Hashmap *hm, const char *key);
void hm_statistik(const struct Hashmap *hm);
void hm_freigeben(struct Hashmap *hm);

#endif
