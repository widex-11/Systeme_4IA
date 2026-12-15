/* WRITEFIL.C - writeFile: sendet eine Textdatei mit Schicht 2
   Aufruf: WRITEFIL <Datei.txt>
   Maximilian Widner, 30.11.2026 */
#include <stdio.h>
#include "schicht2.h"

int main(int argc, char *argv[])
{
  int ret = 0;
  FILE *datei = NULL;
  unsigned char puffer[S2_MAX_DATEN];
  int anzahl = 0;
  int status = S2_OK;
  int rahmen = 0;
  long gesamt = 0;

  if (argc != 2)
  {
    printf("Aufruf: WRITEFIL <Datei.txt>\n");
    ret = 1;
  }
  else
  {
    datei = fopen(argv[1], "rb");
    if (datei == NULL)
    {
      printf("Datei %s kann nicht geoeffnet werden\n", argv[1]);
      ret = 2;
    }
    else
    {
      anzahl = fread(puffer, 1, S2_MAX_DATEN, datei);
      while (anzahl > 0 && status == S2_OK)
      {
        status = schicht2write(puffer, anzahl);
        if (status == S2_OK)
        {
          rahmen = rahmen + 1;
          gesamt = gesamt + anzahl;
          printf("Rahmen %d gesendet, %ld Byte\n", rahmen, gesamt);
          anzahl = fread(puffer, 1, S2_MAX_DATEN, datei);
        }
      }
      if (status == S2_OK)
        status = schicht2write(puffer, 0);   /* leerer Rahmen = Dateiende */

      if (status == S2_OK)
        printf("fertig: %ld Byte in %d Rahmen gesendet\n", gesamt, rahmen);
      else
      {
        printf("Abbruch: keine Quittung vom Empfaenger\n");
        ret = 3;
      }
      fclose(datei);
    }
  }
  return ret;
}
