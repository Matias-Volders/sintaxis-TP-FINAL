#ifndef PARSER_H
#define PARSER_H

#include "tipos.h"

/* =======================
   PARSER - ANÁLISIS SINTÁCTICO
   ======================= */

/* Variables globales del parser */
extern TOKEN tokenActual;

/* Funciones de control del parser */
TOKEN ProximoToken(void);
void Match(TOKEN t);

/* Funciones del programa */
void Objetivo(void);

/* Sentencias */
void Sentencia(void);
void ListaSentencias(void);
void SentenciaSi(void);
void SentenciaMientras(void);
void SentenciaRepetirHasta(void);

/* Expresiones */
void Expresion(REG_EXPRESION_EX *presul);
void Primaria(REG_EXPRESION_EX *presul);
void OperadorAditivo(char *presul);

/* Condiciones */
void Condicion(REG_EXPRESION_EX *presul);
void OperadorRelacional(char *opOut);

/* Identificadores y listas */
void Identificador(REG_EXPRESION_EX *out);
void ListaIdentificadores(void);
void ListaExpresiones(void);

#endif /* PARSER_H */