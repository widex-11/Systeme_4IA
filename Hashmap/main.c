#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Hashmap.h"

void leeren(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void banner(void) {
    printf(" _   _    _    ____  _   _ __  __    _    ____\n");
    printf("| | | |  / \\  / ___|| | | |  \\/  |  / \\  |  _ \\\n");
    printf("| |_| | / _ \\ \\___ \\| |_| | |\\/| | / _ \\ | |_) |\n");
    printf("|  _  |/ ___ \\ ___) |  _  | |  | |/ ___ \\|  __/\n");
    printf("|_| |_/_/   \\_\\____/|_| |_|_|  |_/_/   \\_\\_|\n");
    printf("            S U E D T I R O L\n");
    printf("                      created by Maxi\n");
    printf("\n");
}

void zeile_lesen(char *text, int64_t groesse) {
    if (fgets(text, (int)groesse, stdin) == NULL) {
        text[0] = '\0';
        return;
    }
    text[strcspn(text, "\n")] = '\0';
}

int64_t zahl_lesen(const char *frage) {
    char text[64];
    long long zahl;
    char rest;
    while (1) {
        printf("%s", frage);
        zeile_lesen(text, sizeof(text));
        if (sscanf(text, "%lld %c", &zahl, &rest) == 1) {
            return (int64_t)zahl;
        }
        printf("Ungueltige Eingabe, bitte eine Zahl eingeben.\n");
    }
}

void warten(void) {
    char text[8];
    printf("\nEnter druecken ...");
    zeile_lesen(text, sizeof(text));
}

void ort_zeigen(const struct Ort *o) {
    int64_t summe = hm_summe(o->name);
    printf("Name:         %s\n", o->name);
    printf("Italienisch:  %s\n", o->name_it);
    printf("Postleitzahl: %lld\n", (long long)o->postleitzahl);
    printf("Einwohner:    %lld\n", (long long)o->einwohner);
    printf("Hoehe:        %lld m\n", (long long)o->hoehe);
    printf("Bezirk:       %s\n", o->bezirk);
    printf("Sprache:      %s\n", o->sprache);
    printf("Hash:         Summe %lld %% %lld = Bucket %lld\n", (long long)summe, (long long)GROESSE,
           (long long)(summe % GROESSE));
}

struct Knoten *naechster(const struct Hashmap *hm, int64_t *bucket, int64_t *position) {
    while (*bucket < GROESSE) {
        struct Knoten *k = hm->buckets[*bucket];
        for (int64_t i = 0; i < *position && k != NULL; i++) {
            k = k->next;
        }
        if (k != NULL) {
            return k;
        }
        (*bucket)++;
        *position = 0;
    }
    return NULL;
}

void kette_zeigen(const struct Hashmap *hm, int64_t bucket, const struct Knoten *aktuell) {
    printf("[%2lld] ", (long long)bucket);
    for (struct Knoten *p = hm->buckets[bucket]; p != NULL; p = p->next) {
        if (p == aktuell) {
            printf("[%s] -> ", p->key);
        } else {
            printf("%s -> ", p->key);
        }
    }
    printf("NULL\n");
}

void durchgehen(struct Hashmap *hm, int64_t bucket) {
    int64_t position = 0;
    int64_t kette = 0;
    while (1) {
        leeren();
        struct Knoten *k = naechster(hm, &bucket, &position);
        if (k == NULL) {
            printf("Ende der Hashmap erreicht.\n");
            warten();
            return;
        }
        printf("Bucket %lld, Stelle %lld in der Kette\n\n", (long long)bucket, (long long)(position + 1));
        ort_zeigen(&k->wert);
        if (kette) {
            printf("\n");
            kette_zeigen(hm, bucket, k);
        }
        printf("\n[1] Zurueck  [2] Weiter  [3] Loeschen  [4] Kette %s  [5] Naechster Bucket\n",
               kette ? "ausblenden" : "anzeigen");
        int64_t wahl = zahl_lesen("Auswahl: ");
        if (wahl == 1) {
            return;
        } else if (wahl == 2) {
            position++;
        } else if (wahl == 3) {
            hm_loeschen(hm, k->key);
        } else if (wahl == 4) {
            kette = !kette;
        } else if (wahl == 5) {
            bucket++;
            position = 0;
        }
    }
}

void suchen_name(struct Hashmap *hm) {
    char name[40];
    printf("Ort: ");
    zeile_lesen(name, sizeof(name));
    struct Ort *o = hm_suchen(hm, name);
    if (o == NULL) {
        printf("\n\"%s\" nicht gefunden (waere in Bucket %lld).\n", name, (long long)hm_hash(name));
        warten();
        return;
    }
    leeren();
    ort_zeigen(o);
    printf("\n[1] Zurueck  [2] Loeschen  [3] Kette anzeigen\n");
    int64_t wahl = zahl_lesen("Auswahl: ");
    if (wahl == 2) {
        hm_loeschen(hm, name);
        printf("\"%s\" geloescht.\n", name);
        warten();
    } else if (wahl == 3) {
        printf("\n");
        kette_zeigen(hm, hm_hash(name), NULL);
        warten();
    }
}

void suchen_hash(struct Hashmap *hm) {
    int64_t hash = zahl_lesen("Hash (Bucket 0-30 oder Zeichensumme): ");
    if (hash < 0) {
        printf("Der Hash kann nicht negativ sein.\n");
        warten();
        return;
    }
    hash = hash % GROESSE;
    if (hm->buckets[hash] == NULL) {
        printf("Bucket %lld ist leer.\n", (long long)hash);
        warten();
        return;
    }
    durchgehen(hm, hash);
}

void suchen(struct Hashmap *hm) {
    leeren();
    printf("[1] Zurueck  [2] Nach Name suchen  [3] Nach Hash suchen\n");
    int64_t wahl = zahl_lesen("Auswahl: ");
    if (wahl == 2) {
        suchen_name(hm);
    } else if (wahl == 3) {
        suchen_hash(hm);
    }
}

void loeschen(struct Hashmap *hm) {
    char name[40];
    leeren();
    printf("Ort loeschen: ");
    zeile_lesen(name, sizeof(name));
    if (hm_loeschen(hm, name)) {
        printf("\"%s\" geloescht.\n", name);
    } else {
        printf("\"%s\" nicht gefunden.\n", name);
    }
    warten();
}

void einfuegen(struct Hashmap *hm) {
    struct Ort o;
    leeren();
    printf("Name: ");
    zeile_lesen(o.name, sizeof(o.name));
    if (o.name[0] == '\0') {
        return;
    }
    printf("Italienischer Name: ");
    zeile_lesen(o.name_it, sizeof(o.name_it));
    o.postleitzahl = zahl_lesen("Postleitzahl: ");
    o.einwohner = zahl_lesen("Einwohner: ");
    o.hoehe = zahl_lesen("Hoehe in m: ");
    printf("Bezirk: ");
    zeile_lesen(o.bezirk, sizeof(o.bezirk));
    printf("Sprache: ");
    zeile_lesen(o.sprache, sizeof(o.sprache));
    if (hm_einfuegen(hm, o) == 0) {
        printf("\n\"%s\" gab es schon, Daten ueberschrieben.\n", o.name);
    } else {
        printf("\nHash: Summe %lld %% %lld = Bucket %lld\n", (long long)hm_summe(o.name), (long long)GROESSE,
               (long long)hm_hash(o.name));
        kette_zeigen(hm, hm_hash(o.name), NULL);
    }
    warten();
}

int main(void) {
    struct Ort gemeinden[] = {
        {"Abtei", "Badia", 39036, 3600, 1324, "Pustertal", "ladinisch"},
        {"Ahrntal", "Valle Aurina", 39030, 6000, 1050, "Pustertal", "deutsch"},
        {"Aldein", "Aldino", 39040, 1700, 1225, "Ueberetsch-Unterland", "deutsch"},
        {"Algund", "Lagundo", 39022, 5100, 376, "Burggrafenamt", "deutsch"},
        {"Altrei", "Anterivo", 39040, 400, 1219, "Ueberetsch-Unterland", "deutsch"},
        {"Andrian", "Andriano", 39010, 1100, 283, "Ueberetsch-Unterland", "deutsch"},
        {"Auer", "Ora", 39040, 4000, 242, "Ueberetsch-Unterland", "deutsch"},
        {"Barbian", "Barbiano", 39040, 1800, 830, "Eisacktal", "deutsch"},
        {"Bozen", "Bolzano", 39100, 107000, 262, "Bozen", "italienisch"},
        {"Branzoll", "Bronzolo", 39051, 2900, 241, "Ueberetsch-Unterland", "italienisch"},
        {"Brenner", "Brennero", 39041, 2300, 1098, "Wipptal", "deutsch"},
        {"Brixen", "Bressanone", 39042, 23000, 559, "Eisacktal", "deutsch"},
        {"Bruneck", "Brunico", 39031, 17000, 835, "Pustertal", "deutsch"},
        {"Burgstall", "Postal", 39014, 1900, 285, "Burggrafenamt", "deutsch"},
        {"Corvara", "Corvara in Badia", 39033, 1400, 1568, "Pustertal", "ladinisch"},
        {"Deutschnofen", "Nova Ponente", 39050, 4000, 1357, "Salten-Schlern", "deutsch"},
        {"Enneberg", "Marebbe", 39030, 3100, 1350, "Pustertal", "ladinisch"},
        {"Eppan", "Appiano sulla Strada del Vino", 39057, 15000, 411, "Ueberetsch-Unterland", "deutsch"},
        {"Feldthurns", "Velturno", 39040, 2900, 851, "Eisacktal", "deutsch"},
        {"Franzensfeste", "Fortezza", 39045, 1000, 749, "Wipptal", "deutsch"},
        {"Freienfeld", "Campo di Trens", 39040, 2700, 949, "Wipptal", "deutsch"},
        {"Gais", "Gais", 39030, 3300, 841, "Pustertal", "deutsch"},
        {"Gargazon", "Gargazzone", 39010, 1800, 267, "Burggrafenamt", "deutsch"},
        {"Glurns", "Glorenza", 39020, 900, 907, "Vinschgau", "deutsch"},
        {"Graun im Vinschgau", "Curon Venosta", 39027, 2400, 1520, "Vinschgau", "deutsch"},
        {"Gsies", "Valle di Casies", 39030, 2300, 1355, "Pustertal", "deutsch"},
        {"Hafling", "Avelengo", 39010, 800, 1290, "Burggrafenamt", "deutsch"},
        {"Innichen", "San Candido", 39038, 3300, 1175, "Pustertal", "deutsch"},
        {"Jenesien", "San Genesio Atesino", 39050, 3100, 1087, "Salten-Schlern", "deutsch"},
        {"Kaltern", "Caldaro sulla Strada del Vino", 39052, 8000, 426, "Ueberetsch-Unterland", "deutsch"},
        {"Karneid", "Cornedo all'Isarco", 39053, 3500, 498, "Salten-Schlern", "deutsch"},
        {"Kastelbell-Tschars", "Castelbello-Ciardes", 39020, 2400, 586, "Vinschgau", "deutsch"},
        {"Kastelruth", "Castelrotto", 39040, 7000, 1060, "Salten-Schlern", "deutsch"},
        {"Kiens", "Chienes", 39030, 2800, 784, "Pustertal", "deutsch"},
        {"Klausen", "Chiusa", 39043, 5300, 523, "Eisacktal", "deutsch"},
        {"Kuens", "Caines", 39010, 400, 591, "Burggrafenamt", "deutsch"},
        {"Kurtatsch", "Cortaccia sulla Strada del Vino", 39040, 2300, 333, "Ueberetsch-Unterland", "deutsch"},
        {"Kurtinig", "Cortina sulla Strada del Vino", 39040, 650, 212, "Ueberetsch-Unterland", "deutsch"},
        {"Laas", "Lasa", 39023, 4100, 868, "Vinschgau", "deutsch"},
        {"Lajen", "Laion", 39040, 2700, 1093, "Eisacktal", "deutsch"},
        {"Lana", "Lana", 39011, 12900, 310, "Burggrafenamt", "deutsch"},
        {"Latsch", "Laces", 39021, 5200, 639, "Vinschgau", "deutsch"},
        {"Laurein", "Lauregno", 39040, 330, 1148, "Burggrafenamt", "deutsch"},
        {"Leifers", "Laives", 39055, 18000, 255, "Ueberetsch-Unterland", "italienisch"},
        {"Luesen", "Luson", 39040, 1500, 981, "Eisacktal", "deutsch"},
        {"Mals", "Malles Venosta", 39024, 5300, 1051, "Vinschgau", "deutsch"},
        {"Margreid", "Magre sulla Strada del Vino", 39040, 1300, 241, "Ueberetsch-Unterland", "deutsch"},
        {"Marling", "Marlengo", 39020, 2800, 363, "Burggrafenamt", "deutsch"},
        {"Martell", "Martello", 39020, 850, 1312, "Vinschgau", "deutsch"},
        {"Meran", "Merano", 39012, 41000, 325, "Burggrafenamt", "deutsch"},
        {"Moelten", "Meltina", 39010, 1700, 1140, "Salten-Schlern", "deutsch"},
        {"Montan", "Montagna", 39040, 1700, 497, "Ueberetsch-Unterland", "deutsch"},
        {"Moos in Passeier", "Moso in Passiria", 39013, 2100, 1007, "Burggrafenamt", "deutsch"},
        {"Muehlbach", "Rio di Pusteria", 39037, 3200, 777, "Eisacktal", "deutsch"},
        {"Muehlwald", "Selva dei Molini", 39030, 1450, 1229, "Pustertal", "deutsch"},
        {"Nals", "Nalles", 39010, 1900, 331, "Burggrafenamt", "deutsch"},
        {"Naturns", "Naturno", 39025, 6000, 554, "Burggrafenamt", "deutsch"},
        {"Natz-Schabs", "Naz-Sciaves", 39040, 3400, 891, "Eisacktal", "deutsch"},
        {"Neumarkt", "Egna", 39044, 5400, 217, "Ueberetsch-Unterland", "deutsch"},
        {"Niederdorf", "Villabassa", 39039, 1600, 1154, "Pustertal", "deutsch"},
        {"Olang", "Valdaora", 39030, 3300, 1048, "Pustertal", "deutsch"},
        {"Partschins", "Parcines", 39020, 3900, 626, "Burggrafenamt", "deutsch"},
        {"Percha", "Perca", 39030, 1600, 973, "Pustertal", "deutsch"},
        {"Pfalzen", "Falzes", 39030, 2700, 1022, "Pustertal", "deutsch"},
        {"Pfatten", "Vadena", 39040, 1100, 216, "Ueberetsch-Unterland", "italienisch"},
        {"Pfitsch", "Val di Vizze", 39049, 3100, 1448, "Wipptal", "deutsch"},
        {"Plaus", "Plaus", 39025, 750, 519, "Burggrafenamt", "deutsch"},
        {"Prad am Stilfserjoch", "Prato allo Stelvio", 39026, 3700, 915, "Vinschgau", "deutsch"},
        {"Prags", "Braies", 39030, 680, 1206, "Pustertal", "deutsch"},
        {"Prettau", "Predoi", 39030, 530, 1475, "Pustertal", "deutsch"},
        {"Proveis", "Proves", 39040, 260, 1420, "Burggrafenamt", "deutsch"},
        {"Rasen-Antholz", "Rasun-Anterselva", 39030, 2900, 1030, "Pustertal", "deutsch"},
        {"Ratschings", "Racines", 39040, 4600, 1000, "Wipptal", "deutsch"},
        {"Riffian", "Rifiano", 39010, 1400, 504, "Burggrafenamt", "deutsch"},
        {"Ritten", "Renon", 39054, 8000, 1154, "Salten-Schlern", "deutsch"},
        {"Rodeneck", "Rodengo", 39037, 1300, 885, "Eisacktal", "deutsch"},
        {"Salurn", "Salorno", 39040, 3800, 224, "Ueberetsch-Unterland", "italienisch"},
        {"Sand in Taufers", "Campo Tures", 39032, 5500, 864, "Pustertal", "deutsch"},
        {"Sarntal", "Sarentino", 39058, 7200, 961, "Salten-Schlern", "deutsch"},
        {"Schenna", "Scena", 39017, 3000, 600, "Burggrafenamt", "deutsch"},
        {"Schlanders", "Silandro", 39028, 6200, 721, "Vinschgau", "deutsch"},
        {"Schluderns", "Sluderno", 39020, 1850, 921, "Vinschgau", "deutsch"},
        {"Schnals", "Senales", 39020, 1300, 1327, "Vinschgau", "deutsch"},
        {"Sexten", "Sesto", 39030, 1900, 1310, "Pustertal", "deutsch"},
        {"St. Christina in Groeden", "Santa Cristina Valgardena", 39047, 2000, 1428, "Salten-Schlern", "ladinisch"},
        {"St. Leonhard in Passeier", "San Leonardo in Passiria", 39015, 3600, 689, "Burggrafenamt", "deutsch"},
        {"St. Lorenzen", "San Lorenzo di Sebato", 39030, 3900, 810, "Pustertal", "deutsch"},
        {"St. Martin in Passeier", "San Martino in Passiria", 39010, 3300, 597, "Burggrafenamt", "deutsch"},
        {"St. Martin in Thurn", "San Martino in Badia", 39030, 1750, 1127, "Pustertal", "ladinisch"},
        {"St. Pankraz", "San Pancrazio", 39010, 1600, 736, "Burggrafenamt", "deutsch"},
        {"St. Ulrich in Groeden", "Ortisei", 39046, 4800, 1236, "Salten-Schlern", "ladinisch"},
        {"Sterzing", "Vipiteno", 39049, 7000, 948, "Wipptal", "deutsch"},
        {"Stilfs", "Stelvio", 39029, 1150, 1310, "Vinschgau", "deutsch"},
        {"Taufers im Muenstertal", "Tubre", 39020, 950, 1240, "Vinschgau", "deutsch"},
        {"Terenten", "Terento", 39030, 1800, 1210, "Pustertal", "deutsch"},
        {"Terlan", "Terlano", 39018, 4500, 248, "Ueberetsch-Unterland", "deutsch"},
        {"Tiers", "Tires", 39050, 1000, 1028, "Salten-Schlern", "deutsch"},
        {"Tirol", "Tirolo", 39019, 2500, 594, "Burggrafenamt", "deutsch"},
        {"Tisens", "Tesimo", 39010, 2000, 635, "Burggrafenamt", "deutsch"},
        {"Toblach", "Dobbiaco", 39034, 3400, 1256, "Pustertal", "deutsch"},
        {"Tramin", "Termeno sulla Strada del Vino", 39040, 3400, 276, "Ueberetsch-Unterland", "deutsch"},
        {"Truden", "Trodena nel parco naturale", 39040, 1000, 1127, "Ueberetsch-Unterland", "deutsch"},
        {"Tscherms", "Cermes", 39010, 1600, 315, "Burggrafenamt", "deutsch"},
        {"Ulten", "Ultimo", 39016, 2900, 1190, "Burggrafenamt", "deutsch"},
        {"Unsere Liebe Frau im Walde-St. Felix", "Senale-San Felice", 39010, 800, 1351, "Burggrafenamt", "deutsch"},
        {"Vahrn", "Varna", 39040, 4400, 671, "Eisacktal", "deutsch"},
        {"Villanders", "Villandro", 39040, 1900, 880, "Eisacktal", "deutsch"},
        {"Villnoess", "Funes", 39040, 2600, 1150, "Eisacktal", "deutsch"},
        {"Vintl", "Vandoies", 39030, 3400, 757, "Pustertal", "deutsch"},
        {"Voels am Schlern", "Fie allo Sciliar", 39050, 3600, 880, "Salten-Schlern", "deutsch"},
        {"Voeran", "Verano", 39010, 950, 1204, "Burggrafenamt", "deutsch"},
        {"Waidbruck", "Ponte Gardena", 39040, 200, 471, "Eisacktal", "deutsch"},
        {"Welsberg-Taisten", "Monguelfo-Tesido", 39035, 2900, 1087, "Pustertal", "deutsch"},
        {"Welschnofen", "Nova Levante", 39056, 2000, 1182, "Salten-Schlern", "deutsch"},
        {"Wengen", "La Valle", 39030, 1400, 1350, "Pustertal", "ladinisch"},
        {"Wolkenstein in Groeden", "Selva di Val Gardena", 39048, 2700, 1563, "Salten-Schlern", "ladinisch"}
    };
    int64_t anzahl = sizeof(gemeinden) / sizeof(gemeinden[0]);
    struct Hashmap hm;
    hm_init(&hm);
    for (int64_t i = 0; i < anzahl; i++) {
        hm_einfuegen(&hm, gemeinden[i]);
    }
    while (1) {
        leeren();
        banner();
        printf("[1] Exit  [2] Eintraege ansehen  [3] Suchen  [4] Loeschen\n");
        printf("[5] Einfuegen  [6] Alle ausgeben  [7] Statistik\n\n");
        int64_t wahl = zahl_lesen("Auswahl: ");
        if (wahl == 1) {
            break;
        } else if (wahl == 2) {
            durchgehen(&hm, 0);
        } else if (wahl == 3) {
            suchen(&hm);
        } else if (wahl == 4) {
            loeschen(&hm);
        } else if (wahl == 5) {
            einfuegen(&hm);
        } else if (wahl == 6) {
            leeren();
            hm_ausgeben(&hm);
            warten();
        } else if (wahl == 7) {
            leeren();
            hm_statistik(&hm);
            warten();
        }
    }
    hm_freigeben(&hm);
    return 0;
}
