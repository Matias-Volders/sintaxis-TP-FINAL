#ifndef COMPILADOR_H
#define COMPILADOR_H

#include "tipos.h"

/* =======================
   COMPILADOR - INTERFAZ PRINCIPAL
   ======================= */

/* Variables globales del compilador */

extern char buffer[TAMLEX];
extern TOKEN tokenActual;

/* Función principal de generación de código */
void Generar(char *co, char *a, char *b, char *c);

#endif /* COMPILADOR_H */