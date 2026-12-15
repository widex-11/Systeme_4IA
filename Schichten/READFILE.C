/* READFILE.C - readFile: empfaengt eine Datei mit Schicht 2
   Aufruf: READFILE <Datei.txt>, ESC bricht das Warten ab
   Maximilian Widner, 30.11.2026 */
#include <stdio.h>
#include <conio.h>
#include "schicht2.h"

int main(int argc, char *argv[])
{
  int ret = 0;
  FILE *datei = NULL;
  unsigned char puffer[S2_MAX_DATEN];
  int anzahl = 0;
  int status = S2_OK;
  int ende = 0;
  int rahmen = 0;
  long gesamt = 0;

  if (argc != 2)
  {
    printf("Aufruf: READFILE <Datei.txt>\n");
    ret = 1;
  }
  else
  {
    datei = fopen(argv[1], "wb");
    if (datei == NULL)
    {
      printf("Datei %s kann nicht angelegt werden\n", argv[1]);
      ret = 2;
    }
    else
    {
      printf("warte auf Daten (ESC bricht ab) ...\n");
      while (ende == 0)
      {
        status = schicht2read(puffer, &anzahl);
        if (status == S2_OK && anzahl == 0)
          ende = 1;                            /* leerer Rahmen = Dateiende */
        else if (status == S2_OK)
        {
          fwrite(puffer, 1, anzahl, datei);
          rahmen = rahmen + 1;
          gesamt = gesamt + anzahl;
          printf("Rahmen %d empfangen, %ld Byte\n", rahmen, gesamt);
        }
        else if (rahmen > 0)
        {
          printf("Abbruch: Sender antwortet nicht mehr\n");
          ret = 3;
          ende = 1;
        }
        else if (kbhit() && getch() == 27)
        {
          printf("abgebrochen\n");
          ret = 3;
          ende = 1;
        }
      }
      fclose(datei);
      if (ret == 0)
        printf("fertig: %ld Byte in %d Rahmen empfangen\n", gesamt, rahmen);
    }
  }
  return ret;
}
