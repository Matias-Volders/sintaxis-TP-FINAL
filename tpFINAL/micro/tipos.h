#ifndef TIPOS_H
#define TIPOS_H

/* =======================
   DEFINICIONES DE TIPOS
   ======================= */

#ifndef TAMLEX
#define TAMLEX 33
#endif

/* Tokens del lenguaje */
typedef enum {
  INICIO, FIN, LEER, ESCRIBIR, ID, CONSTANTE, PARENIZQUIERDO, PARENDERECHO,
  PUNTOYCOMA, COMA, ASIGNACION, SUMA, RESTA,
  
  MENOR, MENORIGUAL, MAYOR, MAYORIGUAL, IGUALIGUAL, DISTINTO,
  
  SI, ENTONCES, SINO, MIENTRAS, HACER, FINMIENTRAS, REPETIR, HASTA,
  
  LITREAL, LITCAR,
  
  PAL_REAL, PAL_CARACTER, PAL_ENTERO,
  
  FDT, ERRORLEXICO
} TOKEN;

/* Tipos de datos */
typedef enum { 
  T_ENTERO, 
  T_REAL, 
  T_CARACTER, 
  T_BOOL, 
  T_INDEFINIDO 
} TIPO;

/* Registro extendido de tabla de símbolos */
typedef struct {
  char identifi[33];
  TOKEN t;         
  TIPO tipo;       
} RegTS_Ext;

/* Registro de expresiones con información de tipo */
typedef struct {
  TOKEN clase;      
  TIPO tipo;        
  char nombre[33];  
  int valor;        
  double valReal;   
  char valChar;     
} REG_EXPRESION_EX;

#endif /* TIPOS_H */