#ifndef HEADER_H
#define HEADER_H

#define RUTA_JUGADORES "Jugadores.bin"
#define RUTA_JUGADAS "Jugadas.bin"
#define RUTA_ESTADOS "Estados.bin"

#define N 8
#define LONG_CAS 5
#define MAX_JUGS 1000
#define CANT_LEMAS 17
#define CANT_ESTADOS 25

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct {
	char cedula[10];
	char nombre[51];
	char fecha[11];
	char clave[101];
	char correo[81];
	char siglas_est[4];
	char nomb_est[26];
	char lema_ods[48];
} Jugador;

typedef struct {
	int nropartida;
	char nombre[51];
	char cedula[10];
	char fecha[11];
	char hora[12];
	char pieza[8];
	char destino[101];
	short int alcanzopeon;
	short int acumuladopeones;
} RegistroJugada;

typedef struct {
	char siglas[4];
	char nombre[26];
} Estado;

typedef struct {
    short int numero;
    const char titulo[48];
    const char lema[63];
    const char enfoque[68];
} OdsInfo;
extern const OdsInfo ODS_CATALOGO[CANT_LEMAS];

// { -------- { SUBPROGRAMAS COMPARTIDOS ENTRE RETOS } ---------------------------- }
// Utilidades generales
void DrenarLinea(void);
short int LeerLinea(char *dest, size_t tam);
short int LeerRango(const char prompt[], short int minval, short int maxval, char errmsg[]);
int BuscarSubcadena(const char *cad, const char *subcad);
int EsBisiesto(int anio);
int ValidarFecha(const char *fecha);
void AMayusculas(char *cad);
void ObtenerFechaHora(char *fecha, size_t tamF, char *hora, size_t tamH);
// Juego y Tablero
void LlamarPieza(char tab[][N][LONG_CAS], short int pieza, int i, int j, char nomb_pieza[], char *car_pieza, char *car_color, bool modo_demo, bool *ini_arriba, bool *ini_abajo, bool primer_mov);
void InicializarTablero(char tab[][N][LONG_CAS]);
void MostrarTablero(char tab[][N][LONG_CAS]);
bool ColocarMarcas(char tab[][N][LONG_CAS], short int m, int n, char car_color);
void ColocarPieza(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void NombrarPieza(short int pieza, char nomb_pieza[], char *car_pieza, bool modo_demo);
void SeleccionarPieza(short int *pieza, bool modo_demo, bool *ciclo_mov);
void Alfil(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void Torre(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void Caballo(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void Dama(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void ComprobarCoordenadas(char tab[][N][LONG_CAS], short int *i, short int *j, bool primer_mov);

// { -------- { SUBPROGRAMAS PRINCIPALES DE LOS RETOS } ---------------------------- }

void Reto1_Registro(void);
void Reto2_MovimientosBasicos(void);
void Reto3_AccesoJuego(void);
void Reto4_ConsultasYReportes(void);
void Reto5_ConoceLosODS(void);

#endif
