#include "utils.h"
#include "scanner.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* =======================
   UTILIDADES - IMPLEMENTACIÓN
   ======================= */

/* Variables globales para gestión de etiquetas */
static int __contador_etq = 0;

/* Tabla de tipos de identificadores */
typedef struct { 
  char id[33]; 
  TIPO tipo; 
  int declarado; 
} EntryTipo;

static EntryTipo __tipos[1024];
static int __ntipos = 0;

/* Variables externas del scanner */
extern TOKEN tokenActual;

/* ===== FUNCIONES DE GENERACIÓN DE CÓDIGO ===== */

const char *NuevaEtiqueta(void) {
  static char buf[32];
  snprintf(buf, sizeof(buf), "L%03d", ++__contador_etq);
  return buf; 
}

void GenEtiqueta(const char *etq) {
  Generar("Label", (char*)etq, "", "");
}

void GenBI(const char *etq) {
  Generar("BI", (char*)etq, "", "");
}

void GenBF(REG_EXPRESION_EX cond, const char *etq) {
  Generar("BF", Extraer(&cond), (char*)etq, "");
}

char *Extraer(REG_EXPRESION_EX *preg) {
  return preg->nombre;
}

/* ===== FUNCIONES DE TIPOS ===== */

static const char *TipoNombre(TIPO t) {
  switch (t) {
    case T_ENTERO:   return "Entera";
    case T_REAL:     return "Real";
    case T_CARACTER: return "Caracter";
    case T_BOOL:     return "Booleana";
    default:         return "Indef";
  }
}

static int idxTipo(const char *id) {
  for (int i = 0; i < __ntipos; i++) {
    if (!strcmp(__tipos[i].id, id)) return i;
  }
  return -1;
}

TIPO GetTipoId(const char *id) {
  int k = idxTipo(id); 
  if (k >= 0) return __tipos[k].tipo; 
  return T_INDEFINIDO;
}

void SetTipoId(const char *id, TIPO t) {
  int k = idxTipo(id);
  if (k < 0) { 
    k = __ntipos++; 
    strncpy(__tipos[k].id, id, 32); 
    __tipos[k].id[32] = '\0'; 
    __tipos[k].declarado = 0; 
  }
  __tipos[k].tipo = t;
}

static void DeclararSiNo(const char *id, TIPO t) {
  int k = idxTipo(id);
  if (k < 0) { 
    SetTipoId(id, t); 
    k = idxTipo(id); 
  }
  if (!__tipos[k].declarado) {
    Generar("Declara", (char*)id, (char*)TipoNombre(t), "");
    __tipos[k].declarado = 1;
  }
}

static void nuevoTemp(REG_EXPRESION_EX *out, TIPO tipo) {
  static int ntemp = 0; 
  char t[33];
  snprintf(t, sizeof(t), (tipo == T_BOOL ? "Temp&b%d" : "Temp&%d"), ++ntemp);
  strcpy(out->nombre, t);
  out->tipo = tipo;
  out->clase = ID;
  Generar("Declara", out->nombre, (char*)TipoNombre(tipo), "");
}

/* ===== PROCESAMIENTO DE OPERANDOS ===== */

REG_EXPRESION_EX ProcesarId(void) {
  REG_EXPRESION_EX r; 
  memset(&r, 0, sizeof(r));
  r.clase = ID; 
  strcpy(r.nombre, buffer);
  r.tipo = GetTipoId(buffer);
  return r;
}

REG_EXPRESION_EX ProcesarCte(void) {
  REG_EXPRESION_EX r; 
  memset(&r, 0, sizeof(r));
  
  if (tokenActual == CONSTANTE) {
    r.clase = CONSTANTE; 
    r.tipo = T_ENTERO; 
    strcpy(r.nombre, buffer);
    r.valor = atoi(buffer);
    return r;
  }
  
  if (tokenActual == LITREAL) {
    r.clase = LITREAL; 
    r.tipo = T_REAL; 
    strcpy(r.nombre, buffer);
    r.valReal = atof(buffer);
    return r;
  }
  
  if (tokenActual == LITCAR) {
    r.clase = LITCAR; 
    r.tipo = T_CARACTER;
    char quoted[33]; 
    snprintf(quoted, sizeof(quoted), "'%s'", buffer);
    strcpy(r.nombre, quoted);
    r.valChar = buffer[0];
    return r;
  }
  
  /* Por defecto, tratar como constante entera */
  r.clase = CONSTANTE; 
  r.tipo = T_ENTERO; 
  strcpy(r.nombre, buffer);
  r.valor = atoi(buffer);
  return r;
}

/* ===== ACCIONES SEMÁNTICAS ===== */

void Leer(REG_EXPRESION_EX in) {
  TIPO t = (in.tipo == T_INDEFINIDO ? T_ENTERO : in.tipo);
  DeclararSiNo(in.nombre, t); 
  Generar("Read", in.nombre, (char*)TipoNombre(t), "");
}

void Escribir(REG_EXPRESION_EX out) {
  TIPO t = (out.tipo == T_INDEFINIDO ? T_ENTERO : out.tipo);
  Generar("Write", Extraer(&out), (char*)TipoNombre(t), "");
}

void Asignar(REG_EXPRESION_EX izq, REG_EXPRESION_EX der) {
  TIPO ti = (izq.tipo == T_INDEFINIDO ? der.tipo : izq.tipo);
  if (ti == T_REAL && der.tipo == T_ENTERO) der.tipo = T_REAL;
  SetTipoId(izq.nombre, ti);
  DeclararSiNo(izq.nombre, ti); 
  Generar("Almacena", Extraer(&der), (char*)izq.nombre, "");
}

static TIPO tipoResultadoBinario(TIPO a, TIPO b) {
  if (a == T_REAL || b == T_REAL) return T_REAL;
  if (a == T_CARACTER) a = T_ENTERO;
  if (b == T_CARACTER) b = T_ENTERO;
  if (a == T_ENTERO && b == T_ENTERO) return T_ENTERO;
  return T_ENTERO; 
}

REG_EXPRESION_EX GenInfijo(REG_EXPRESION_EX e1, char *op, REG_EXPRESION_EX e2) {
  REG_EXPRESION_EX res; 
  memset(&res, 0, sizeof(res));
  TIPO t1 = (e1.tipo == T_CARACTER ? T_ENTERO : e1.tipo);
  TIPO t2 = (e2.tipo == T_CARACTER ? T_ENTERO : e2.tipo);
  res.tipo = tipoResultadoBinario(t1, t2);
  nuevoTemp(&res, res.tipo);
  
  if (!strcmp(op, "+")) {
    Generar("Suma",  Extraer(&e1), Extraer(&e2), res.nombre);
  } else if (!strcmp(op, "-")) {
    Generar("Resta", Extraer(&e1), Extraer(&e2), res.nombre);
  } else {
    Generar("Op?",  Extraer(&e1), Extraer(&e2), res.nombre);
  }
  
  return res;
}