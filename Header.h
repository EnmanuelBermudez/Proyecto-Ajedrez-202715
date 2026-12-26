#ifndef HEADER_H
#define HEADER_H

#define RUTA_JUGADORES "Jugadores.bin"
#define RUTA_JUGADAS "Jugadas.bin"

#include <stdio.h>

typedef struct {
	char cedula[10];
	char nombre[51];
	char fecha[11];
	char clave[101];
	char correo[81];
	char siglas_est[4];
	char nomb_est[26];
	char lema_ods[51];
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

void DrenarLinea(void);
short int LeerLinea(char *dest, size_t tam);
short int LeerRango(const char prompt[], short int minval, short int maxval, char errmsg[]);
void InicializarTablero(char tab[][N][LONG_CAS]);
void MostrarTablero(char tab[][N][LONG_CAS]);
bool ColocarMarcas(char tab[][N][LONG_CAS], short int m, int n, char car_color);
void ColocarPieza(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void Alfil(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void Torre(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void Caballo(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void Dama(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void ComprobarCoordenadas(char tab[][N][LONG_CAS], short int *i, short int *j, bool primer_mov);
void SeleccionarPieza(short int *pieza);

#endif
