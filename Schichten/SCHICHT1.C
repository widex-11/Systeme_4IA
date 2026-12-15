/* SCHICHT1.C - Schicht 1 auf COM1 (UART 16550), 9600 Baud 8N1, Polling
   Debugmode: die Zeile "#define DEBUGMODE" einschalten, dann wird jedes Byte angezeigt
   Maximilian Widner, 30.11.2026 */
/* #define DEBUGMODE */

#include <stdio.h>
#include <dos.h>
#include <time.h>
#include "schicht1.h"

#define COM1 0x3F8
#define THR  (COM1 + 0)
#define DLL  (COM1 + 0)
#define DLM  (COM1 + 1)
#define IER  (COM1 + 1)
#define FCR  (COM1 + 2)
#define LCR  (COM1 + 3)
#define MCR  (COM1 + 4)
#define LSR  (COM1 + 5)

#define LSR_DATEN     0x01
#define LSR_FEHLER    0x1E
#define LSR_SENDEFREI 0x20

static int initialisiert = 0;
static unsigned char fehlerbits = 0;

/* COM1 auf 9600 Baud, 8N1, ohne Interrupts einstellen */
static void initialisieren(void)
{
  outportb(LCR, 0x80);
  outportb(DLL, 12);
  outportb(DLM, 0x00);
  outportb(LCR, 0x03);
  outportb(IER, 0x00);
  outportb(FCR, 0x07);
  outportb(MCR, 0x03);
  inportb(LSR);
  inportb(THR);
  fehlerbits = 0;
  initialisiert = 1;
}

/* LSR lesen; Fehlerbits merken, weil Lesen sie im UART loescht */
static unsigned char lsr_lesen(void)
{
  unsigned char ret = inportb(LSR);

  fehlerbits = fehlerbits | (ret & LSR_FEHLER);
  return ret;
}

/* 1 Byte senden, hoechstens 1 s auf freien Sender warten */
int schicht1write(unsigned char daten)
{
  int ret = S1_FEHLER;
  unsigned char status = 0;
  clock_t start = 0;

  if (initialisiert == 0)
    initialisieren();

  start = clock();
  status = lsr_lesen();
  while ((status & LSR_SENDEFREI) == 0 && clock() - start < CLK_TCK)
    status = lsr_lesen();

  if ((status & LSR_SENDEFREI) != 0)
  {
    outportb(THR, daten);
    ret = S1_OK;
#ifdef DEBUGMODE
    printf("[S1] gesendet  %02X\n", daten);
#endif
  }
#ifdef DEBUGMODE
  else
    printf("[S1] Fehler: Sender nicht frei\n");
#endif
  return ret;
}

/* 1 Byte lesen, wenn eines da ist (wartet nicht) */
int schicht1read(unsigned char *daten)
{
  int ret = S1_KEINE_DATEN;
  unsigned char status = 0;

  if (initialisiert == 0)
    initialisieren();

  status = lsr_lesen();
  if ((status & LSR_DATEN) != 0)
  {
    *daten = inportb(THR);
    ret = S1_OK;
#ifdef DEBUGMODE
    printf("[S1] empfangen %02X\n", *daten);
#endif
  }
  if (fehlerbits != 0)
  {
#ifdef DEBUGMODE
    printf("[S1] Fehler, LSR = %02X\n", fehlerbits);
#endif
    fehlerbits = 0;
    ret = S1_FEHLER;
  }
  return ret;
}
