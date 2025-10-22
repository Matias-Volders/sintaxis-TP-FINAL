#ifndef SCANNER_H
#define SCANNER_H

#include "tipos.h"
#include <stdio.h>

/* =======================
   SCANNER - ANÁLISIS LÉXICO
   ======================= */

/* Variables globales del scanner */
extern FILE *in;
extern char buffer[TAMLEX];

/* Función principal del scanner */
TOKEN scanner(void);

#endif /* SCANNER_H */