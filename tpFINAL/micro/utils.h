#ifndef UTILS_H
#define UTILS_H

#include "tipos.h"

/* =======================
   UTILIDADES - FUNCIONES DE APOYO
   ======================= */

/* Generación de código intermedio */
void Generar(char *co, char *a, char *b, char *c);

/* Extracción de operandos */
char *Extraer(REG_EXPRESION_EX *preg);

/* Gestión de etiquetas */
const char *NuevaEtiqueta(void);
void GenEtiqueta(const char *etq);
void GenBI(const char *etq);
void GenBF(REG_EXPRESION_EX cond, const char *etq);

/* Gestión de tipos */
TIPO GetTipoId(const char *id);
void SetTipoId(const char *id, TIPO t);

/* Procesamiento de operandos */
REG_EXPRESION_EX ProcesarId(void);
REG_EXPRESION_EX ProcesarCte(void);

/* Acciones semánticas */
void Leer(REG_EXPRESION_EX in);
void Escribir(REG_EXPRESION_EX out);
void Asignar(REG_EXPRESION_EX izq, REG_EXPRESION_EX der);
REG_EXPRESION_EX GenInfijo(REG_EXPRESION_EX e1, char *op, REG_EXPRESION_EX e2);

#endif /* UTILS_H */