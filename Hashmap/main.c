#include <stdio.h>
#include "hashmap.h"

int main(void) {
    struct Hashmap hm;
    hm_init(&hm);
    printf("Hash Bozen = %lld\n", (long long)hm_hash("Bozen"));
    printf("Hash bozen = %lld\n", (long long)hm_hash("bozen"));
    printf("Hash Lana  = %lld\n", (long long)hm_hash("Lana"));
    printf("Hash Laan  = %lld\n", (long long)hm_hash("Laan"));
    printf("Hash Meran = %lld\n", (long long)hm_hash("Meran"));
    return 0;
}