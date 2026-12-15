#include <stdio.h>
#include "Hashmap.h"

void ort_zeigen(const struct Ort *o) {
    printf("%s: PLZ %lld, %lld Einwohner, %lld m, %s, %s\n", o->name, (long long)o->postleitzahl,
           (long long)o->einwohner, (long long)o->hoehe, o->bezirk, o->sprache);
}

int main(void) {
    struct Ort gemeinden[] = {
        {"Abtei", 39036, 3600, 1324, "Pustertal", "ladinisch"},
        {"Ahrntal", 39030, 6000, 1050, "Pustertal", "deutsch"},
        {"Aldein", 39040, 1700, 1225, "Ueberetsch-Unterland", "deutsch"},
        {"Algund", 39022, 5100, 376, "Burggrafenamt", "deutsch"},
        {"Altrei", 39040, 400, 1219, "Ueberetsch-Unterland", "deutsch"},
        {"Andrian", 39010, 1100, 283, "Ueberetsch-Unterland", "deutsch"},
        {"Auer", 39040, 4000, 242, "Ueberetsch-Unterland", "deutsch"},
        {"Barbian", 39040, 1800, 830, "Eisacktal", "deutsch"},
        {"Bozen", 39100, 107000, 262, "Bozen", "italienisch"},
        {"Branzoll", 39051, 2900, 241, "Ueberetsch-Unterland", "italienisch"},
        {"Brenner", 39041, 2300, 1098, "Wipptal", "deutsch"},
        {"Brixen", 39042, 23000, 559, "Eisacktal", "deutsch"},
        {"Bruneck", 39031, 17000, 835, "Pustertal", "deutsch"},
        {"Burgstall", 39014, 1900, 285, "Burggrafenamt", "deutsch"},
        {"Corvara", 39033, 1400, 1568, "Pustertal", "ladinisch"},
        {"Deutschnofen", 39050, 4000, 1357, "Salten-Schlern", "deutsch"},
        {"Enneberg", 39030, 3100, 1350, "Pustertal", "ladinisch"},
        {"Eppan", 39057, 15000, 411, "Ueberetsch-Unterland", "deutsch"},
        {"Feldthurns", 39040, 2900, 851, "Eisacktal", "deutsch"},
        {"Franzensfeste", 39045, 1000, 749, "Wipptal", "deutsch"},
        {"Freienfeld", 39040, 2700, 949, "Wipptal", "deutsch"},
        {"Gais", 39030, 3300, 841, "Pustertal", "deutsch"},
        {"Gargazon", 39010, 1800, 267, "Burggrafenamt", "deutsch"},
        {"Glurns", 39020, 900, 907, "Vinschgau", "deutsch"},
        {"Graun im Vinschgau", 39027, 2400, 1520, "Vinschgau", "deutsch"},
        {"Gsies", 39030, 2300, 1355, "Pustertal", "deutsch"},
        {"Hafling", 39010, 800, 1290, "Burggrafenamt", "deutsch"},
        {"Innichen", 39038, 3300, 1175, "Pustertal", "deutsch"},
        {"Jenesien", 39050, 3100, 1087, "Salten-Schlern", "deutsch"},
        {"Kaltern", 39052, 8000, 426, "Ueberetsch-Unterland", "deutsch"},
        {"Karneid", 39053, 3500, 498, "Salten-Schlern", "deutsch"},
        {"Kastelbell-Tschars", 39020, 2400, 586, "Vinschgau", "deutsch"},
        {"Kastelruth", 39040, 7000, 1060, "Salten-Schlern", "deutsch"},
        {"Kiens", 39030, 2800, 784, "Pustertal", "deutsch"},
        {"Klausen", 39043, 5300, 523, "Eisacktal", "deutsch"},
        {"Kuens", 39010, 400, 591, "Burggrafenamt", "deutsch"},
        {"Kurtatsch", 39040, 2300, 333, "Ueberetsch-Unterland", "deutsch"},
        {"Kurtinig", 39040, 650, 212, "Ueberetsch-Unterland", "deutsch"},
        {"Laas", 39023, 4100, 868, "Vinschgau", "deutsch"},
        {"Lajen", 39040, 2700, 1093, "Eisacktal", "deutsch"},
        {"Lana", 39011, 12900, 310, "Burggrafenamt", "deutsch"},
        {"Latsch", 39021, 5200, 639, "Vinschgau", "deutsch"},
        {"Laurein", 39040, 330, 1148, "Burggrafenamt", "deutsch"},
        {"Leifers", 39055, 18000, 255, "Ueberetsch-Unterland", "italienisch"},
        {"Luesen", 39040, 1500, 981, "Eisacktal", "deutsch"},
        {"Mals", 39024, 5300, 1051, "Vinschgau", "deutsch"},
        {"Margreid", 39040, 1300, 241, "Ueberetsch-Unterland", "deutsch"},
        {"Marling", 39020, 2800, 363, "Burggrafenamt", "deutsch"},
        {"Martell", 39020, 850, 1312, "Vinschgau", "deutsch"},
        {"Meran", 39012, 41000, 325, "Burggrafenamt", "deutsch"},
        {"Moelten", 39010, 1700, 1140, "Salten-Schlern", "deutsch"},
        {"Montan", 39040, 1700, 497, "Ueberetsch-Unterland", "deutsch"},
        {"Moos in Passeier", 39013, 2100, 1007, "Burggrafenamt", "deutsch"},
        {"Muehlbach", 39037, 3200, 777, "Eisacktal", "deutsch"},
        {"Muehlwald", 39030, 1450, 1229, "Pustertal", "deutsch"},
        {"Nals", 39010, 1900, 331, "Burggrafenamt", "deutsch"},
        {"Naturns", 39025, 6000, 554, "Burggrafenamt", "deutsch"},
        {"Natz-Schabs", 39040, 3400, 891, "Eisacktal", "deutsch"},
        {"Neumarkt", 39044, 5400, 217, "Ueberetsch-Unterland", "deutsch"},
        {"Niederdorf", 39039, 1600, 1154, "Pustertal", "deutsch"},
        {"Olang", 39030, 3300, 1048, "Pustertal", "deutsch"},
        {"Partschins", 39020, 3900, 626, "Burggrafenamt", "deutsch"},
        {"Percha", 39030, 1600, 973, "Pustertal", "deutsch"},
        {"Pfalzen", 39030, 2700, 1022, "Pustertal", "deutsch"},
        {"Pfatten", 39040, 1100, 216, "Ueberetsch-Unterland", "italienisch"},
        {"Pfitsch", 39049, 3100, 1448, "Wipptal", "deutsch"},
        {"Plaus", 39025, 750, 519, "Burggrafenamt", "deutsch"},
        {"Prad am Stilfserjoch", 39026, 3700, 915, "Vinschgau", "deutsch"},
        {"Prags", 39030, 680, 1206, "Pustertal", "deutsch"},
        {"Prettau", 39030, 530, 1475, "Pustertal", "deutsch"},
        {"Proveis", 39040, 260, 1420, "Burggrafenamt", "deutsch"},
        {"Rasen-Antholz", 39030, 2900, 1030, "Pustertal", "deutsch"},
        {"Ratschings", 39040, 4600, 1000, "Wipptal", "deutsch"},
        {"Riffian", 39010, 1400, 504, "Burggrafenamt", "deutsch"},
        {"Ritten", 39054, 8000, 1154, "Salten-Schlern", "deutsch"},
        {"Rodeneck", 39037, 1300, 885, "Eisacktal", "deutsch"},
        {"Salurn", 39040, 3800, 224, "Ueberetsch-Unterland", "italienisch"},
        {"Sand in Taufers", 39032, 5500, 864, "Pustertal", "deutsch"},
        {"Sarntal", 39058, 7200, 961, "Salten-Schlern", "deutsch"},
        {"Schenna", 39017, 3000, 600, "Burggrafenamt", "deutsch"},
        {"Schlanders", 39028, 6200, 721, "Vinschgau", "deutsch"},
        {"Schluderns", 39020, 1850, 921, "Vinschgau", "deutsch"},
        {"Schnals", 39020, 1300, 1327, "Vinschgau", "deutsch"},
        {"Sexten", 39030, 1900, 1310, "Pustertal", "deutsch"},
        {"St. Christina in Groeden", 39047, 2000, 1428, "Salten-Schlern", "ladinisch"},
        {"St. Leonhard in Passeier", 39015, 3600, 689, "Burggrafenamt", "deutsch"},
        {"St. Lorenzen", 39030, 3900, 810, "Pustertal", "deutsch"},
        {"St. Martin in Passeier", 39010, 3300, 597, "Burggrafenamt", "deutsch"},
        {"St. Martin in Thurn", 39030, 1750, 1127, "Pustertal", "ladinisch"},
        {"St. Pankraz", 39010, 1600, 736, "Burggrafenamt", "deutsch"},
        {"St. Ulrich in Groeden", 39046, 4800, 1236, "Salten-Schlern", "ladinisch"},
        {"Sterzing", 39049, 7000, 948, "Wipptal", "deutsch"},
        {"Stilfs", 39029, 1150, 1310, "Vinschgau", "deutsch"},
        {"Taufers im Muenstertal", 39020, 950, 1240, "Vinschgau", "deutsch"},
        {"Terenten", 39030, 1800, 1210, "Pustertal", "deutsch"},
        {"Terlan", 39018, 4500, 248, "Ueberetsch-Unterland", "deutsch"},
        {"Tiers", 39050, 1000, 1028, "Salten-Schlern", "deutsch"},
        {"Tirol", 39019, 2500, 594, "Burggrafenamt", "deutsch"},
        {"Tisens", 39010, 2000, 635, "Burggrafenamt", "deutsch"},
        {"Toblach", 39034, 3400, 1256, "Pustertal", "deutsch"},
        {"Tramin", 39040, 3400, 276, "Ueberetsch-Unterland", "deutsch"},
        {"Truden", 39040, 1000, 1127, "Ueberetsch-Unterland", "deutsch"},
        {"Tscherms", 39010, 1600, 315, "Burggrafenamt", "deutsch"},
        {"Ulten", 39016, 2900, 1190, "Burggrafenamt", "deutsch"},
        {"Unsere Liebe Frau im Walde-St. Felix", 39010, 800, 1351, "Burggrafenamt", "deutsch"},
        {"Vahrn", 39040, 4400, 671, "Eisacktal", "deutsch"},
        {"Villanders", 39040, 1900, 880, "Eisacktal", "deutsch"},
        {"Villnoess", 39040, 2600, 1150, "Eisacktal", "deutsch"},
        {"Vintl", 39030, 3400, 757, "Pustertal", "deutsch"},
        {"Voels am Schlern", 39050, 3600, 880, "Salten-Schlern", "deutsch"},
        {"Voeran", 39010, 950, 1204, "Burggrafenamt", "deutsch"},
        {"Waidbruck", 39040, 200, 471, "Eisacktal", "deutsch"},
        {"Welsberg-Taisten", 39035, 2900, 1087, "Pustertal", "deutsch"},
        {"Welschnofen", 39056, 2000, 1182, "Salten-Schlern", "deutsch"},
        {"Wengen", 39030, 1400, 1350, "Pustertal", "ladinisch"},
        {"Wolkenstein in Groeden", 39048, 2700, 1563, "Salten-Schlern", "ladinisch"}
    };
    int64_t anzahl = sizeof(gemeinden) / sizeof(gemeinden[0]);
    struct Hashmap hm;
    hm_init(&hm);
    for (int64_t i = 0; i < anzahl; i++) {
        hm_einfuegen(&hm, gemeinden[i]);
    }
    hm_ausgeben(&hm);
    struct Ort *o = hm_suchen(&hm, "meran");
    if (o != NULL) {
        ort_zeigen(o);
    } else {
        printf("nicht gefunden\n");
    }




    o = hm_suchen(&hm, "Rom");
    if (o != NULL) {
        ort_zeigen(o);
    } else {
        printf("nicht gefunden\n");
    }
    printf("Loeschen Bozen: %lld\n", (long long)hm_loeschen(&hm, "Bozen"));
    printf("Loeschen Rom: %lld\n", (long long)hm_loeschen(&hm, "Rom"));
    hm_statistik(&hm);
    hm_freigeben(&hm);
    return 0;
}
