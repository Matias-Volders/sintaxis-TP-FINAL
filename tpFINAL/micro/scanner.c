#include "scanner.h"
#include <string.h>
#include <ctype.h>

/* =======================
   SCANNER - IMPLEMENTACIÓN
   ======================= */

/* Funciones auxiliares */
static int leerChar(void);
static void devolverChar(int c);
static int esIdCharInicial(int c);
static int esIdChar(int c);
static int esEspacio(int c);
static TOKEN palabraReservada(const char *lex);
static void aMinusculas(char *s);

/* Mapeo de palabras reservadas a tokens */
static TOKEN palabraReservada(const char *lex) {
  if (!strcmp(lex, "inicio")) return INICIO;
  if (!strcmp(lex, "fin")) return FIN;
  if (!strcmp(lex, "leer")) return LEER;
  if (!strcmp(lex, "escribir")) return ESCRIBIR;
  
  if (!strcmp(lex, "si")) return SI;
  if (!strcmp(lex, "entonces")) return ENTONCES;
  if (!strcmp(lex, "sino")) return SINO;
  if (!strcmp(lex, "mientras")) return MIENTRAS;
  if (!strcmp(lex, "hacer")) return HACER;
  if (!strcmp(lex, "finmientras")) return FINMIENTRAS;
  if (!strcmp(lex, "repetir")) return REPETIR;
  if (!strcmp(lex, "hasta")) return HASTA;
  
  if (!strcmp(lex, "real")) return PAL_REAL;
  if (!strcmp(lex, "caracter")) return PAL_CARACTER;
  if (!strcmp(lex, "entero")) return PAL_ENTERO;
  
  return ID;
}

/* Funciones de caracteres */
static int leerChar(void) { 
  return fgetc(in); 
}

static void devolverChar(int c) { 
  if (c != EOF) ungetc(c, in); 
}

static int esEspacio(int c) { 
  return c == ' ' || c == '\t' || c == '\r' || c == '\n'; 
}

static int esIdCharInicial(int c) { 
  return (c == '_' || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')); 
}

static int esIdChar(int c) { 
  return esIdCharInicial(c) || (c >= '0' && c <= '9'); 
}

static void aMinusculas(char *s) {
  for (; *s; ++s) {
    if (*s >= 'A' && *s <= 'Z') {
      *s = (char)(*s - 'A' + 'a');
    }
  }
}

/* Scanner principal */
TOKEN scanner(void) {
  int c;
  int i = 0;
  
  /* 1) Saltar espacios */
  do { 
    c = leerChar(); 
  } while (esEspacio(c));
  
  if (c == EOF) return FDT;
  
  /* 2) Identificadores o palabras reservadas */
  if (esIdCharInicial(c)) {
    buffer[i++] = (char)c;
    while (1) {
      int d = leerChar(); 
      if (!esIdChar(d)) { 
        devolverChar(d); 
        break; 
      }
      if (i < TAMLEX - 1) buffer[i++] = (char)d; 
    }
    buffer[i] = '\0';
    aMinusculas(buffer);
    return palabraReservada(buffer);
  }
  
  /* 3) Números (enteros o reales) */
  if ((c >= '0' && c <= '9') || c == '.') {
    int seenDot = (c == '.'); 
    int seenDigit = (c >= '0' && c <= '9');
    buffer[i++] = (char)c;
    while (1) {
      int d = leerChar();
      if (d >= '0' && d <= '9') { 
        if (i < TAMLEX - 1) buffer[i++] = (char)d; 
        seenDigit = 1; 
      } else if (d == '.' && !seenDot) { 
        if (i < TAMLEX - 1) buffer[i++] = (char)d; 
        seenDot = 1; 
      } else { 
        devolverChar(d); 
        break; 
      }
    }
    if (seenDot && !seenDigit) return ERRORLEXICO; 
    buffer[i] = '\0';
    if (seenDot) return LITREAL; 
    return CONSTANTE;           
  }
  
  /* 4) Caracteres literales */
  if (c == '\'') {
    int d = leerChar();
    if (d == EOF) return ERRORLEXICO;
    
    if (d == '\\') {
      if (i < TAMLEX - 1) buffer[i++] = '\\';    
      int e = leerChar(); 
      if (e == EOF) return ERRORLEXICO;
      if (i < TAMLEX - 1) buffer[i++] = (char)e;  
      int q = leerChar(); 
      if (q != '\'') return ERRORLEXICO;
    } else {
      if (i < TAMLEX - 1) buffer[i++] = (char)d;
      int q = leerChar(); 
      if (q != '\'') return ERRORLEXICO;
    }
    buffer[i] = '\0';                       
    return LITCAR;
  }
  
  /* 5) Operadores y símbolos */
  switch (c) {
    case '+': return SUMA;
    case '-': return RESTA;
    case '(': return PARENIZQUIERDO;
    case ')': return PARENDERECHO;
    case ',': return COMA;
    case ';': return PUNTOYCOMA;
    
    case ':': {
      int d = leerChar(); 
      if (d == '=') return ASIGNACION; 
      devolverChar(d); 
      return ERRORLEXICO;
    }
    case '<': {
      int d = leerChar(); 
      if (d == '=') return MENORIGUAL; 
      devolverChar(d); 
      return MENOR;
    }
    case '>': {
      int d = leerChar(); 
      if (d == '=') return MAYORIGUAL; 
      devolverChar(d); 
      return MAYOR;
    }
    case '=': {
      int d = leerChar(); 
      if (d == '=') return IGUALIGUAL; 
      devolverChar(d); 
      return ERRORLEXICO;
    }
    case '!': {
      int d = leerChar(); 
      if (d == '=') return DISTINTO; 
      devolverChar(d); 
      return ERRORLEXICO;
    }
    default:
      return ERRORLEXICO;
  }
}