#include "parser.h"
#include "scanner.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =======================
   PARSER - IMPLEMENTACIÓN
   ======================= */

/* Variable para control de lookahead */
static int flagToken = 0;

/* ===== CONTROL DEL PARSER ===== */

TOKEN ProximoToken(void) { 
  if (!flagToken) {              
    tokenActual = scanner();  
    flagToken = 1;
  }
  return tokenActual;
}

void Match(TOKEN t) {
  if (ProximoToken() != t) {
    fprintf(stderr, "Error sintactico: esperaba token %d, llego %d\n", t, tokenActual);
    exit(1);
  }
  flagToken = 0;
}

/* ===== PROGRAMA PRINCIPAL ===== */

static void Programa(void) {
  Match(INICIO);
  ListaSentencias();
  Match(FIN);
}

void Objetivo(void) {
  flagToken = 0; 
  Programa();
  Generar("Detiene", "", "", "");
}

/* ===== SENTENCIAS ===== */

void ListaSentencias(void) {
  while (1) {
    TOKEN t = ProximoToken();
    if (t == ID || t == LEER || t == ESCRIBIR || t == SI || t == MIENTRAS || t == REPETIR) {
      Sentencia();
    } else {
      break;
    }
  }
}

void Sentencia(void) {
  TOKEN t = ProximoToken();
  REG_EXPRESION_EX izq, der;
  
  switch (t) {
    case ID:
      Match(ID);
      izq = ProcesarId();
      Match(ASIGNACION);
      Expresion(&der);
      Asignar(izq, der);  
      Match(PUNTOYCOMA);
      break;
      
    case LEER:
      Match(LEER);
      Match(PARENIZQUIERDO);
      ListaIdentificadores();
      Match(PARENDERECHO);
      Match(PUNTOYCOMA);
      break;
      
    case ESCRIBIR:
      Match(ESCRIBIR);
      Match(PARENIZQUIERDO);
      ListaExpresiones();
      Match(PARENDERECHO);
      Match(PUNTOYCOMA);
      break;
      
    case SI:
      SentenciaSi();
      break;
      
    case MIENTRAS:
      SentenciaMientras();
      break;
      
    case REPETIR:
      SentenciaRepetirHasta();
      break;
      
    default:
      break;
  }
}

void SentenciaSi(void) {
  REG_EXPRESION_EX cond; 
  const char *Lfin = NULL;
  
  Match(SI);
  Match(PARENIZQUIERDO);
  Condicion(&cond);
  Match(PARENDERECHO);
  Match(ENTONCES);
  
  Lfin = NuevaEtiqueta();
  GenBF(cond, Lfin);
  ListaSentencias();
  
  if (ProximoToken() == SINO) {
    const char *Lelse = NuevaEtiqueta();
    Match(SINO);
    GenBI(Lelse);            
    GenEtiqueta(Lfin);   
    ListaSentencias();
    GenEtiqueta(Lelse);  
  } else {
    GenEtiqueta(Lfin);
  }
  
  Match(FIN);
  Match(PUNTOYCOMA);
}

void SentenciaMientras(void) {
  REG_EXPRESION_EX cond; 
  const char *Lini = NuevaEtiqueta();
  const char *Lfin = NuevaEtiqueta();
  
  Match(MIENTRAS);
  Match(PARENIZQUIERDO);
  GenEtiqueta(Lini);
  Condicion(&cond);
  Match(PARENDERECHO);
  Match(HACER);
  
  GenBF(cond, Lfin);
  ListaSentencias();
  Match(FINMIENTRAS);
  Match(PUNTOYCOMA);
  
  GenBI(Lini);
  GenEtiqueta(Lfin);
}

void SentenciaRepetirHasta(void) {
  REG_EXPRESION_EX cond; 
  const char *Lini = NuevaEtiqueta();
  
  Match(REPETIR);
  GenEtiqueta(Lini);
  ListaSentencias();
  Match(HASTA);
  Match(PARENIZQUIERDO);
  Condicion(&cond);
  Match(PARENDERECHO);
  Match(PUNTOYCOMA);
  
  GenBF(cond, Lini);
}

/* ===== CONDICIONES Y OPERADORES ===== */

void Condicion(REG_EXPRESION_EX *presul) {
  REG_EXPRESION_EX izq, der;
  char op[8] = {0};
  
  Expresion(&izq);
  OperadorRelacional(op);
  Expresion(&der);
  
  static int nt = 0; 
  char temp[33];
  snprintf(temp, sizeof(temp), "Temp&b%d", ++nt);
  strcpy(presul->nombre, temp);
  presul->tipo = T_BOOL; 
  presul->clase = ID;
  
  if (!strcmp(op, "<"))       Generar("Menor",    Extraer(&izq), Extraer(&der), presul->nombre);
  else if (!strcmp(op, "<=")) Generar("MenorIg",  Extraer(&izq), Extraer(&der), presul->nombre);
  else if (!strcmp(op, ">"))  Generar("Mayor",    Extraer(&izq), Extraer(&der), presul->nombre);
  else if (!strcmp(op, ">=")) Generar("MayorIg",  Extraer(&izq), Extraer(&der), presul->nombre);
  else if (!strcmp(op, "==")) Generar("Igual",    Extraer(&izq), Extraer(&der), presul->nombre);
  else if (!strcmp(op, "!=")) Generar("Distinto", Extraer(&izq), Extraer(&der), presul->nombre);
}

void OperadorRelacional(char *opOut) {
  TOKEN t = ProximoToken();
  switch (t) {
    case MENOR:        Match(MENOR);        strcpy(opOut, "<");  break;
    case MENORIGUAL:   Match(MENORIGUAL);   strcpy(opOut, "<="); break;
    case MAYOR:        Match(MAYOR);        strcpy(opOut, ">");  break;
    case MAYORIGUAL:   Match(MAYORIGUAL);   strcpy(opOut, ">="); break;
    case IGUALIGUAL:   Match(IGUALIGUAL);   strcpy(opOut, "=="); break;
    case DISTINTO:     Match(DISTINTO);     strcpy(opOut, "!="); break;
    default:           strcpy(opOut, ""); break;
  }
}

/* ===== EXPRESIONES ===== */

void OperadorAditivo(char *presul) {
  TOKEN t = ProximoToken();
  switch (t) {
    case SUMA:  Match(SUMA);  strcpy(presul, "+"); break;
    case RESTA: Match(RESTA); strcpy(presul, "-"); break;
    default:    strcpy(presul, ""); break;
  }
}

void Primaria(REG_EXPRESION_EX *presul) {
  TOKEN t = ProximoToken();
  switch (t) {
    case ID:
      Match(ID);
      *presul = ProcesarId();
      return;
    case CONSTANTE:
      Match(CONSTANTE);
      *presul = ProcesarCte();
      return;
    case LITREAL:
      Match(LITREAL);
      *presul = ProcesarCte();
      return;
    case LITCAR:
      Match(LITCAR);
      *presul = ProcesarCte();
      return;
    case PARENIZQUIERDO:
      Match(PARENIZQUIERDO);
      Expresion(presul);
      Match(PARENDERECHO);
      return;
    default:
      return;
  }
}

void Expresion(REG_EXPRESION_EX *presul) {
  REG_EXPRESION_EX izq, der; 
  char op[4];
  Primaria(&izq);
  while (1) {
    TOKEN t = ProximoToken();
    if (t == SUMA || t == RESTA) {
      OperadorAditivo(op);
      Primaria(&der);
      izq = GenInfijo(izq, op, der);
    } else {
      *presul = izq;
      return;
    }
  }
}

/* ===== IDENTIFICADORES Y LISTAS ===== */

void Identificador(REG_EXPRESION_EX *out) {
  Match(ID);
  *out = ProcesarId();
}

void ListaIdentificadores(void) {
  TOKEN t; 
  REG_EXPRESION_EX reg;
  Identificador(&reg); 
  Leer(reg);
  for (t = ProximoToken(); t == COMA; t = ProximoToken()) {
    Match(COMA); 
    Identificador(&reg); 
    Leer(reg);
  }
}

void ListaExpresiones(void) {
  TOKEN t; 
  REG_EXPRESION_EX reg;
  Expresion(&reg); 
  Escribir(reg);
  for (t = ProximoToken(); t == COMA; t = ProximoToken()) {
    Match(COMA); 
    Expresion(&reg); 
    Escribir(reg);
  }
}