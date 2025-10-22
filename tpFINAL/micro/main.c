#include <stdio.h>
#include <stdlib.h>
#include "compilador.h"
#include "parser.h"

/* =======================
   MAIN - PROGRAMA PRINCIPAL
   ======================= */

   extern FILE *in;

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Uso: %s fuente.micro\n", argv[0]);
    return 1;
  }
  
  /* Abrir archivo fuente */
  in = fopen(argv[1], "r");
  if (!in) { 
    perror("fopen"); 
    return 1; 
  }
  
  /* Compilar el programa */
  Objetivo();
  
  /* Cerrar archivo */
  fclose(in);
  
  return 0;
}