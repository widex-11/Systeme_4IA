/* SCHICHT2.H - Schicht 2: Rahmen mit bis zu 100 Byte gesichert uebertragen
   Maximilian Widner, 30.11.2026 */
#ifndef SCHICHT2_H
#define SCHICHT2_H

#define S2_MAX_DATEN 100

#define S2_OK      0
#define S2_TIMEOUT 1
#define S2_FEHLER  2

int schicht2write(unsigned char *puffer, int laenge);
int schicht2read(unsigned char *puffer, int *laenge);

#endif
