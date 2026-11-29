/* SCHICHT2.C - Schicht 2: Stop-and-Wait mit ACK/NAK, Folgenummer 0/1, CRC-16
   Rahmen:   STX | NR | LAENGE | DATEN | CRC-H | CRC-L | ETX
   Quittung: ACK oder NAK | NR
   Debugmode: die Zeile "#define DEBUGMODE" einschalten, dann werden Rahmen und Quittungen angezeigt
   Maximilian Widner, 30.11.2026 */
/* #define DEBUGMODE */

#include <stdio.h>
#include <time.h>
#include "schicht1.h"
#include "schicht2.h"

#define STX 0x02
#define ETX 0x03
#define ACK 0x06
#define NAK 0x15

#define BYTE_TIMEOUT  CLK_TCK
#define QUITT_TIMEOUT (2 * CLK_TCK)
#define LESE_TIMEOUT  (10 * CLK_TCK)
#define RUHE_ZEIT     (CLK_TCK / 4)
#define MAX_VERSUCHE  10

static unsigned char sende_nr = 0;
static unsigned char erwartete_nr = 0;

/* ein Byte in die CRC-16-CCITT (Polynom 1021h) einrechnen */
static unsigned int crc_byte(unsigned int crc, unsigned char daten)
{
  unsigned int ret = crc ^ ((unsigned int)daten << 8);
  int bit = 0;

  for (bit = 0; bit < 8; bit = bit + 1)
  {
    if ((ret & 0x8000) != 0)
      ret = (ret << 1) ^ 0x1021;
    else
      ret = ret << 1;
  }
  return ret & 0xFFFF;
}

/* CRC ueber NR, LAENGE und Daten, Startwert FFFFh */
static unsigned int crc_berechnen(unsigned char nr, int laenge, unsigned char *daten)
{
  unsigned int ret = 0xFFFF;
  int i = 0;

  ret = crc_byte(ret, nr);
  ret = crc_byte(ret, (unsigned char)laenge);
  for (i = 0; i < laenge; i = i + 1)
    ret = crc_byte(ret, daten[i]);
  return ret;
}

/* hoechstens wartezeit auf ein Byte warten */
static int byte_lesen(unsigned char *daten, double wartezeit)
{
  int ret = S1_KEINE_DATEN;
  clock_t start = clock();

  ret = schicht1read(daten);
  while (ret == S1_KEINE_DATEN && clock() - start < wartezeit)
    ret = schicht1read(daten);
  return ret;
}

/* Bytes verwerfen, bis die Leitung wartezeit lang ruhig ist */
static void eingang_leeren(double wartezeit)
{
  unsigned char muell = 0;
  int status = S1_OK;

  while (status != S1_KEINE_DATEN)
    status = byte_lesen(&muell, wartezeit);
}

static void quittung_senden(unsigned char art, unsigned char nr)
{
  schicht1write(art);
  schicht1write(nr);
#ifdef DEBUGMODE
  printf("[S2] sende %s %d\n", art == ACK ? "ACK" : "NAK", nr);
#endif
}

/* auf ACK/NAK warten; Rueckgabe 1, wenn eine Quittung kam */
static int quittung_empfangen(unsigned char *art, unsigned char *nr)
{
  int ret = 0;
  int status = S1_KEINE_DATEN;
  unsigned char zeichen = 0;
  clock_t start = clock();

  status = schicht1read(&zeichen);
  while ((status != S1_OK || (zeichen != ACK && zeichen != NAK))
         && clock() - start < QUITT_TIMEOUT)
    status = schicht1read(&zeichen);

  if (status == S1_OK && (zeichen == ACK || zeichen == NAK))
  {
    *art = zeichen;
    if (byte_lesen(nr, BYTE_TIMEOUT) == S1_OK)
      ret = 1;
  }
  return ret;
}

/* einen Rahmen lesen und pruefen: S2_OK, S2_TIMEOUT oder S2_FEHLER */
static int rahmen_empfangen(unsigned char *nr, unsigned char *puffer, int *laenge,
                            double wartezeit)
{
  int ret = S2_TIMEOUT;
  int status = S1_KEINE_DATEN;
  unsigned char zeichen = 0;
  unsigned char anzahl = 0;
  unsigned char crc_h = 0;
  unsigned char crc_l = 0;
  unsigned int crc = 0;
  int i = 0;
  clock_t start = clock();

  status = schicht1read(&zeichen);
  while ((status != S1_OK || zeichen != STX) && clock() - start < wartezeit)
    status = schicht1read(&zeichen);

  if (status == S1_OK && zeichen == STX)
  {
    ret = S2_FEHLER;
    status = byte_lesen(nr, BYTE_TIMEOUT);
    if (status == S1_OK && *nr > 1)
      status = S1_FEHLER;
    if (status == S1_OK)
      status = byte_lesen(&anzahl, BYTE_TIMEOUT);
    if (status == S1_OK && anzahl > S2_MAX_DATEN)
      status = S1_FEHLER;
    i = 0;
    while (status == S1_OK && i < anzahl)
    {
      status = byte_lesen(&puffer[i], BYTE_TIMEOUT);
      i = i + 1;
    }
    if (status == S1_OK)
      status = byte_lesen(&crc_h, BYTE_TIMEOUT);
    if (status == S1_OK)
      status = byte_lesen(&crc_l, BYTE_TIMEOUT);
    if (status == S1_OK)
      status = byte_lesen(&zeichen, BYTE_TIMEOUT);
    crc = ((unsigned int)crc_h << 8) | crc_l;

    if (status == S1_OK && zeichen == ETX && crc == crc_berechnen(*nr, anzahl, puffer))
    {
      *laenge = anzahl;
      ret = S2_OK;
    }
#ifdef DEBUGMODE
    if (ret == S2_OK)
      printf("[S2] Rahmen NR %d, %d Byte, CRC %04X ok\n", *nr, anzahl, crc);
    else
      printf("[S2] Rahmen fehlerhaft\n");
#endif
  }
  return ret;
}

/* Rahmen senden und auf ACK warten, hoechstens MAX_VERSUCHE mal */
int schicht2write(unsigned char *puffer, int laenge)
{
  int ret = S2_FEHLER;
  unsigned char rahmen[S2_MAX_DATEN + 6];
  int versuch = 0;
  int i = 0;
  int status = S1_OK;
  unsigned char art = 0;
  unsigned char nr = 0;
  unsigned int crc = 0;

  if (laenge >= 0 && laenge <= S2_MAX_DATEN)
  {
    rahmen[0] = STX;
    rahmen[1] = sende_nr;
    rahmen[2] = (unsigned char)laenge;
    for (i = 0; i < laenge; i = i + 1)
      rahmen[3 + i] = puffer[i];
    crc = crc_berechnen(sende_nr, laenge, puffer);
    rahmen[3 + laenge] = (unsigned char)(crc >> 8);
    rahmen[4 + laenge] = (unsigned char)(crc & 0xFF);
    rahmen[5 + laenge] = ETX;

    while (ret != S2_OK && versuch < MAX_VERSUCHE)
    {
      versuch = versuch + 1;
#ifdef DEBUGMODE
      printf("[S2] sende Rahmen NR %d, %d Byte, CRC %04X, Versuch %d\n",
             sende_nr, laenge, crc, versuch);
#endif
      eingang_leeren(0);
      status = S1_OK;
      i = 0;
      while (status == S1_OK && i < laenge + 6)
      {
        status = schicht1write(rahmen[i]);
        i = i + 1;
      }
      if (status == S1_OK && quittung_empfangen(&art, &nr) == 1
          && art == ACK && nr == sende_nr)
        ret = S2_OK;
#ifdef DEBUGMODE
      if (ret == S2_OK)
        printf("[S2] ACK %d empfangen\n", nr);
      else
        printf("[S2] keine gueltige Quittung, wiederholen\n");
#endif
    }
    if (ret == S2_OK)
      sende_nr = 1 - sende_nr;
  }
  return ret;
}

/* neuen gueltigen Rahmen empfangen und quittieren, Wiederholungen verwerfen */
int schicht2read(unsigned char *puffer, int *laenge)
{
  int ret = S2_TIMEOUT;
  int status = S2_TIMEOUT;
  int fertig = 0;
  int anzahl = 0;
  unsigned char nr = 0;
  clock_t start = clock();

  while (fertig == 0)
  {
    status = rahmen_empfangen(&nr, puffer, &anzahl, LESE_TIMEOUT - (clock() - start));
    if (status == S2_OK)
    {
      quittung_senden(ACK, nr);
      if (nr == erwartete_nr)
      {
        erwartete_nr = 1 - erwartete_nr;
        *laenge = anzahl;
        ret = S2_OK;
        fertig = 1;
      }
#ifdef DEBUGMODE
      else
        printf("[S2] Wiederholung von NR %d verworfen\n", nr);
#endif
    }
    else if (status == S2_FEHLER)
    {
      eingang_leeren(RUHE_ZEIT);
      quittung_senden(NAK, erwartete_nr);
    }
    if (fertig == 0 && clock() - start >= LESE_TIMEOUT)
      fertig = 1;
  }
  return ret;
}
