#include "compilador.h"
#include <stdio.h>

/* =======================
   COMPILADOR - VARIABLES GLOBALES
   ======================= */

/* Variables globales del scanner */
FILE *in = NULL;
char buffer[TAMLEX];

/* Variable global del parser */
TOKEN tokenActual;

/* =======================
   GENERACIÓN DE CÓDIGO
   ======================= */

void Generar(char *co, char *a, char *b, char *c) {
  if (!a) a = "";
  if (!b) b = "";
  if (!c) c = "";
  printf("%s %s,%s,%s\n", co, a, b, c);
}