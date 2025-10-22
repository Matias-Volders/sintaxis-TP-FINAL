#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* =======================
   N U E V O S   T I P O S
   ======================= */


typedef enum {
  
  INICIO, FIN, LEER, ESCRIBIR, ID, CONSTANTE, PARENIZQUIERDO, PARENDERECHO,
  PUNTOYCOMA, COMA, ASIGNACION, SUMA, RESTA,

  MENOR, MENORIGUAL, MAYOR, MAYORIGUAL, IGUALIGUAL, DISTINTO,

  SI, ENTONCES, SINO, MIENTRAS, HACER, FINMIENTRAS, REPETIR, HASTA,

  LITREAL, LITCAR,

  PAL_REAL, PAL_CARACTER, PAL_ENTERO,

  FDT, ERRORLEXICO
} TOKEN;


typedef enum { T_ENTERO, T_REAL, T_CARACTER, T_BOOL, T_INDEFINIDO } TIPO;

typedef struct {
  char identifi[33];
  TOKEN t;         
  TIPO tipo;       
} RegTS_Ext;

typedef struct {
  TOKEN clase;      
  TIPO tipo;        
  char nombre[33];  
  int valor;        
  double valReal;   
  char valChar;     
} REG_EXPRESION_EX;

/* ==========================
   P R O T O T I P O S   N U E V O S
   ========================== */


void SentenciaSi(void);
void SentenciaMientras(void);
void SentenciaRepetirHasta(void);
void Condicion(REG_EXPRESION_EX * presul);
void OperadorRelacional(char * opOut );

const char * NuevaEtiqueta(void);
void GenEtiqueta(const char * etq);
void GenBI(const char * etq);
void GenBF(REG_EXPRESION_EX cond, const char * etq);

void ListaSentencias(void);
void Expresion(/*out*/ REG_EXPRESION_EX * presul);
void Match(TOKEN t);
TOKEN ProximoToken(void);

void Generar(char * co, char * a, char * b, char * c);
char * Extraer(REG_EXPRESION_EX * preg);


REG_EXPRESION_EX ProcesarId(void);
REG_EXPRESION_EX ProcesarCte(void);
void Leer(REG_EXPRESION_EX in);
void Escribir(REG_EXPRESION_EX out);
REG_EXPRESION_EX GenInfijo(REG_EXPRESION_EX e1, char *op, REG_EXPRESION_EX e2);
void Asignar(REG_EXPRESION_EX izq, REG_EXPRESION_EX der);

/* ==========================
   U T I L I D A D E S   —  E T I Q U E T A S / S A L T O S
   ========================== */

static int __contador_etq = 0;

const char * NuevaEtiqueta(void){
  static char buf[32];
  snprintf(buf, sizeof(buf), "L%03d", ++__contador_etq);
  return buf; 
}

void GenEtiqueta(const char * etq){
  Generar("Label", (char*)etq, "", "");
}

void GenBI(const char * etq){
  Generar("BI", (char*)etq, "", "");
}

void GenBF(REG_EXPRESION_EX cond, const char * etq){
  Generar("BF", Extraer(&cond), (char*)etq, "");
}

/* ==========================
   P A R S E R   —   C O N T R O L   D E   F L U J O
   ========================== */


void SentenciaMientras(void){
  REG_EXPRESION_EX cond; 
  const char * Lini = NuevaEtiqueta();
  const char * Lfin = NuevaEtiqueta();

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

void SentenciaSi(void){
  REG_EXPRESION_EX cond; 
  const char * Lfin = NULL;
  Match(SI);
  Match(PARENIZQUIERDO);
  Condicion(&cond);
  Match(PARENDERECHO);
  Match(ENTONCES);

  Lfin = NuevaEtiqueta();

  GenBF(cond, Lfin);
  
  ListaSentencias();

  if (ProximoToken() == SINO){
    const char * Lelse = NuevaEtiqueta();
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

void SentenciaRepetirHasta(void){
  REG_EXPRESION_EX cond; 
  const char * Lini = NuevaEtiqueta();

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

/* ==========================
   C O N D I C I O N E S   Y   O P E R A D O R E S   R E L A C I O N A L E S
   ========================== */

void Condicion(REG_EXPRESION_EX * presul){
  REG_EXPRESION_EX izq, der; //cmp;
  char op[8] = {0};

  Expresion(&izq);
  OperadorRelacional(op);
  Expresion(&der);

  static int nt = 0; char temp[33];
  snprintf(temp, sizeof(temp), "Temp&b%d", ++nt);
  strcpy(presul->nombre, temp);
  presul->tipo = T_BOOL; presul->clase = ID;

  if      (!strcmp(op, "<"))  Generar("Menor",    Extraer(&izq), Extraer(&der), presul->nombre);
  else if (!strcmp(op, "<=")) Generar("MenorIg",  Extraer(&izq), Extraer(&der), presul->nombre);
  else if (!strcmp(op, ">"))  Generar("Mayor",    Extraer(&izq), Extraer(&der), presul->nombre);
  else if (!strcmp(op, ">=")) Generar("MayorIg",  Extraer(&izq), Extraer(&der), presul->nombre);
  else if (!strcmp(op, "==")) Generar("Igual",    Extraer(&izq), Extraer(&der), presul->nombre);
  else if (!strcmp(op, "!=")) Generar("Distinto", Extraer(&izq), Extraer(&der), presul->nombre);
}

void OperadorRelacional(char * opOut){
  TOKEN t = ProximoToken();
  switch ( t ){
    case MENOR:        Match(MENOR);        strcpy(opOut, "<");  break;
    case MENORIGUAL:   Match(MENORIGUAL);   strcpy(opOut, "<="); break;
    case MAYOR:        Match(MAYOR);        strcpy(opOut, ">");  break;
    case MAYORIGUAL:   Match(MAYORIGUAL);   strcpy(opOut, ">="); break;
    case IGUALIGUAL:   Match(IGUALIGUAL);   strcpy(opOut, "=="); break;
    case DISTINTO:     Match(DISTINTO);     strcpy(opOut, "!="); break;
    default: /* Error sintáctico esperado */ strcpy(opOut, ""); break;
  }
}

/* ======================================================
   S C A N N E R   —   I M P L E M E N T A C I Ó N   M Í N I M A
   (para integrar en el Micro base)
   ====================================================== */

#ifndef TAMLEX
#define TAMLEX 33
#endif

extern FILE * in;           
extern char buffer[TAMLEX]; 

static int leerChar(void);
static void devolverChar(int c);
static int esIdCharInicial(int c);
static int esIdChar(int c);
static TOKEN palabraReservada(const char *lex);

static TOKEN palabraReservada(const char *lex){
  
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

  // (Opcional) palabras de tipos si las usan explícitas
  if (!strcmp(lex, "real")) return PAL_REAL;
  if (!strcmp(lex, "caracter")) return PAL_CARACTER;
  if (!strcmp(lex, "entero")) return PAL_ENTERO;

  return ID;
}

static int leerChar(void){ return fgetc(in); }
static void devolverChar(int c){ if (c!=EOF) ungetc(c,in); }
static int esEspacio(int c){ return c==' '||c=='\t'||c=='\r'||c=='\n'; } // es espacio
static int esIdCharInicial(int c){ return (c=='_' || (c>='A'&&c<='Z') || (c>='a'&&c<='z')); } // es letra
static int esIdChar(int c){ return esIdCharInicial(c) || (c>='0'&&c<='9'); }


static void aMinusculas(char *s){
  for(; *s; ++s) if(*s>='A' && *s<='Z') *s = (char)(*s - 'A' + 'a');
}
// --- SCANNER EXTENDIDO ---
TOKEN scanner(){
  int c;
  int i = 0;

  do { c = leerChar(); } while (esEspacio(c));
  if (c==EOF) return FDT;

  if (esIdCharInicial(c)){
    buffer[i++] = (char)c;
    while (1){
      int d = leerChar(); if (!esIdChar(d)) { devolverChar(d); break; }
      if (i < TAMLEX-1) buffer[i++] = (char)d; }
    buffer[i] = '\0';
    aMinusculas(buffer);
    return palabraReservada(buffer);
  }

  if ((c>='0'&&c<='9') || c=='.'){
    int i=0; 
    int seenDot = (c=='.'); 
    int seenDigit = (c>='0'&&c<='9');
    buffer[i++] = (char)c;
    while (1){
      int d = leerChar();
      if (d>='0' && d<='9'){ if (i<TAMLEX-1) buffer[i++]=(char)d; seenDigit=1; }
      else if (d=='.' && !seenDot){ if (i<TAMLEX-1) buffer[i++]=(char)d; seenDot=1; }
      else { devolverChar(d); break; }
    }
    if (seenDot && !seenDigit) return ERRORLEXICO; 
    buffer[i]='\0';
    if (seenDot) return LITREAL; 
    return CONSTANTE;           
  }

  if (c=='\''){
    int i=0; int d = leerChar();
    if (d==EOF) return ERRORLEXICO;
    if (d=='\\'){
    if (i<TAMLEX-1) buffer[i++]='\\';    
    int e = leerChar(); if (e==EOF) return ERRORLEXICO;
    if (i<TAMLEX-1) buffer[i++]=(char)e;  
    int q = leerChar(); if (q!='\'') return ERRORLEXICO;
   } else {
        if (i<TAMLEX-1) buffer[i++]=(char)d;
      int q = leerChar(); if (q!='\'') return ERRORLEXICO;
    }
  buffer[i] = '\0';                       
  return LITCAR;
  }

  switch (c){
    case '+': return SUMA;
    case '-': return RESTA;
    case '(': return PARENIZQUIERDO;
    case ')': return PARENDERECHO;
    case ',': return COMA;
    case ';': return PUNTOYCOMA;

    case ':': {
      int d = leerChar(); if (d=='=') return ASIGNACION; devolverChar(d); return ERRORLEXICO;
    }
    case '<': {
      int d = leerChar(); if (d=='=') return MENORIGUAL; devolverChar(d); return MENOR;
    }
    case '>': {
      int d = leerChar(); if (d=='=') return MAYORIGUAL; devolverChar(d); return MAYOR;
    }
    case '=': {
      int d = leerChar(); if (d=='=') return IGUALIGUAL; devolverChar(d); return ERRORLEXICO; // '=' solo no vale
    }
    case '!': {
      int d = leerChar(); if (d=='=') return DISTINTO; devolverChar(d); return ERRORLEXICO;
    }
    default:
      return ERRORLEXICO;
  }
}

/* ======================================================
   S E M Á N T I C A   D E   T I P O S   Y   A C C I O N E S
   (ProcesarCte / ProcesarId / Leer / Escribir / GenInfijo / Asignar)
   ====================================================== */

extern TOKEN tokenActual; 

static const char * TipoNombre(TIPO t){
  switch (t){
    case T_ENTERO:   return "Entera";
    case T_REAL:     return "Real";
    case T_CARACTER: return "Caracter";
    case T_BOOL:     return "Booleana";
    default:         return "Indef";
  }
}


static void nuevoTemp(REG_EXPRESION_EX * out, TIPO tipo){
  static int ntemp = 0; char t[33];
  snprintf(t, sizeof(t), (tipo==T_BOOL?"Temp&b%d":"Temp&%d"), ++ntemp);
  strcpy(out->nombre, t);
  out->tipo = tipo;
  out->clase = ID;

  Generar("Declara", out->nombre, (char*)TipoNombre(tipo), "");
}

   REG_EXPRESION_EX ProcesarCte(void){
  REG_EXPRESION_EX r; memset(&r,0,sizeof(r));
 
  if (tokenActual == CONSTANTE){
    r.clase = CONSTANTE; r.tipo = T_ENTERO; strcpy(r.nombre, buffer);
    r.valor = atoi(buffer);
    return r;
  }
  if (tokenActual == LITREAL){
    r.clase = LITREAL; r.tipo = T_REAL; strcpy(r.nombre, buffer);
    r.valReal = atof(buffer);
    return r;
  }
  if (tokenActual == LITCAR){
    
    r.clase = LITCAR; r.tipo = T_CARACTER;
    
    char quoted[33]; snprintf(quoted, sizeof(quoted), "'%s'", buffer);
    strcpy(r.nombre, quoted);
    r.valChar = buffer[0];
    return r;
  }
  
  r.clase = CONSTANTE; r.tipo = T_ENTERO; strcpy(r.nombre, buffer);
  r.valor = atoi(buffer);
  return r;
}


void Escribir(REG_EXPRESION_EX out){
  TIPO t = (out.tipo==T_INDEFINIDO? T_ENTERO : out.tipo);
  Generar("Write", Extraer(&out), (char*)TipoNombre(t), "");
}

static TIPO tipoResultadoBinario(TIPO a, TIPO b){
  if (a==T_REAL || b==T_REAL) return T_REAL;
  if (a==T_CARACTER) a = T_ENTERO;
  if (b==T_CARACTER) b = T_ENTERO;
  if (a==T_ENTERO && b==T_ENTERO) return T_ENTERO;
  return T_ENTERO; 
}

REG_EXPRESION_EX GenInfijo(REG_EXPRESION_EX e1, char * op, REG_EXPRESION_EX e2){
  REG_EXPRESION_EX res; memset(&res,0,sizeof(res));
  TIPO t1 = (e1.tipo==T_CARACTER? T_ENTERO : e1.tipo);
  TIPO t2 = (e2.tipo==T_CARACTER? T_ENTERO : e2.tipo);
  res.tipo = tipoResultadoBinario(t1, t2);
  nuevoTemp(&res, res.tipo);

  if (!strcmp(op, "+"))      Generar("Suma",  Extraer(&e1), Extraer(&e2), res.nombre);
  else if (!strcmp(op, "-")) Generar("Resta", Extraer(&e1), Extraer(&e2), res.nombre);
  else                        Generar("Op?",  Extraer(&e1), Extraer(&e2), res.nombre);

  return res;
}

char * Extraer(REG_EXPRESION_EX * preg){
  return preg->nombre;
}


/* ======================================================
   I N T E G R A C I Ó N   E N   S E N T E N C I A ( )
   + listas tipadas de identificadores/expresiones
   ====================================================== */

// Prototipos (tipados) para mantener consistencia
void ListaIdentificadores(void); 
void ListaExpresiones(void);     
void Identificador(REG_EXPRESION_EX * presul);

void Sentencia(void){
  TOKEN t = ProximoToken();
  REG_EXPRESION_EX izq, der;
  
  switch (t){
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

void ListaIdentificadores(void){
  TOKEN t; REG_EXPRESION_EX reg;
  Identificador(&reg); Leer(reg);
  for ( t = ProximoToken(); t == COMA; t = ProximoToken() ){
    Match(COMA); Identificador(&reg); Leer(reg);
  }
}

void ListaExpresiones(void){
  TOKEN t; REG_EXPRESION_EX reg;
  Expresion(&reg); Escribir(reg);
  for ( t = ProximoToken(); t == COMA; t = ProximoToken() ){
    Match(COMA); Expresion(&reg); Escribir(reg);
  }
}

/* ======================================================
   E X P R E S I Ó N / P R I M A R I A   ( V E R S I Ó N   T I P A D A )
   + operador aditivo
   ====================================================== */

void OperadorAditivo(char * presul){
  TOKEN t = ProximoToken();
  switch (t){
    case SUMA:  Match(SUMA);  strcpy(presul, "+"); break;
    case RESTA: Match(RESTA); strcpy(presul, "-"); break;
    default: /* Error sintáctico */ strcpy(presul, ""); break;
  }
}

void Primaria(REG_EXPRESION_EX * presul){
  TOKEN t = ProximoToken();
  switch (t){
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
      /* Error sintáctico */
      return;
  }
}

void Expresion(REG_EXPRESION_EX * presul){
  REG_EXPRESION_EX izq, der; 
  char op[4];
  Primaria(&izq);
  while (1){
    TOKEN t = ProximoToken();
    if (t==SUMA || t==RESTA){
      OperadorAditivo(op);
      Primaria(&der);
      izq = GenInfijo(izq, op, der);
    } else {
      *presul = izq;
      return;
    }
  }
}

/* ======================================================
   P E R S I S T E N C I A   D E   T I P O S   D E   I D S
   ====================================================== */

typedef struct { char id[33]; TIPO tipo; int declarado; } EntryTipo;
static EntryTipo __tipos[1024];
static int __ntipos = 0;

static int idxTipo(const char *id){
  for (int i=0;i<__ntipos;i++) if (!strcmp(__tipos[i].id,id)) return i;
  return -1;
}

TIPO GetTipoId(const char *id){
  int k = idxTipo(id); if (k>=0) return __tipos[k].tipo; 
  return T_INDEFINIDO;
}

void SetTipoId(const char *id, TIPO t){
  int k = idxTipo(id);
  if (k<0){ k = __ntipos++; strncpy(__tipos[k].id,id,32); __tipos[k].id[32]='\0'; __tipos[k].declarado=0; }
  __tipos[k].tipo = t;
}

static void DeclararSiNo(const char *id, TIPO t){
  int k = idxTipo(id);
  if (k<0){ SetTipoId(id, t); k = idxTipo(id); }
  if (!__tipos[k].declarado){
    Generar("Declara", (char*)id, (char*)TipoNombre(t), "");
    __tipos[k].declarado = 1;
  }
}

// Ajustes a ProcesarId y Asignar para usar la TS de tipos
REG_EXPRESION_EX ProcesarId(void){
  REG_EXPRESION_EX r; memset(&r,0,sizeof(r));
  r.clase = ID; strcpy(r.nombre, buffer);
  r.tipo = GetTipoId(buffer); // puede ser indefinido si aún no se fijó
  return r;
}

void Leer(REG_EXPRESION_EX in){
  TIPO t = (in.tipo==T_INDEFINIDO? T_ENTERO : in.tipo);
  DeclararSiNo(in.nombre, t); 
  Generar("Read", in.nombre, (char*)TipoNombre(t), "");
}

void Asignar(REG_EXPRESION_EX izq, REG_EXPRESION_EX der){
  TIPO ti = (izq.tipo==T_INDEFINIDO? der.tipo : izq.tipo);
  if (ti==T_REAL && der.tipo==T_ENTERO) der.tipo=T_REAL;
  SetTipoId(izq.nombre, ti);
  DeclararSiNo(izq.nombre, ti); 
  Generar("Almacena", Extraer(&der), (char*)izq.nombre, "");
}


/////////////////////////////////////////////////////////////////////////////////////////
/* ======== MAIN DE PRUEBA (modo 1 archivo) ======== */
/////////////////////////////////////////////////////////////////////////////////////////

#ifdef STANDALONE

/* Globales que usa el scanner */
FILE * in;
char buffer[TAMLEX];
TOKEN tokenActual;

void Generar(char *co, char *a, char *b, char *c){
  if(!a){ a=""; }
  if(!b){ b=""; }
  if(!c){ c=""; }
  printf("%s %s,%s,%s\n", co, a, b, c);
}

static int flagToken = 0;

TOKEN ProximoToken(void){ 
   if (!flagToken) {              
        tokenActual = scanner();  
        flagToken = 1;
    }
    return tokenActual;
 }

void Match(TOKEN t){
  if (ProximoToken() != t){
    fprintf(stderr, "Error sintactico: esperaba token %d, llego %d\n", t, tokenActual);
    exit(1);
  }
  flagToken = 0;  // Marcar como consumido
}

void Identificador(REG_EXPRESION_EX *out){
  Match(ID);
  *out = ProcesarId();
}

/* Lista de sentencias: consume hasta un token de cierre de bloque */
void ListaSentencias(void){
  while (1){
    TOKEN t = ProximoToken();
    if (t==ID || t==LEER || t==ESCRIBIR || t==SI || t==MIENTRAS || t==REPETIR)
      Sentencia();
    else
      break;
  }
}

/* Programa/Objetivo mínimos */
static void Programa(void){
  Match(INICIO);
  ListaSentencias();
  Match(FIN);
}

void Objetivo(void){
  flagToken = 0; 
  Programa();
  Generar("Detiene", "", "", "");
}

/* main de prueba */
int main(int argc, char **argv){
   
  if (argc!=2){
    fprintf(stderr, "Uso: %s fuente.micro\n", argv[0]);
    return 1;
  }
  in = fopen(argv[1], "r");
  if(!in){ perror("fopen"); return 1; }
  Objetivo();
  fclose(in);
  return 0;
}

#endif /* STANDALONE */
