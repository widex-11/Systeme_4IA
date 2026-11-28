/* SCHICHT1.H - Schicht 1: ein Byte ueber COM1 senden und lesen
   Maximilian Widner, 30.11.2026 */
#ifndef SCHICHT1_H
#define SCHICHT1_H

#define S1_OK          0
#define S1_KEINE_DATEN 1
#define S1_FEHLER      2

int schicht1write(unsigned char daten);
int schicht1read(unsigned char *daten);

#endif
