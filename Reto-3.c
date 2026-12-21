#include <stdio.h>
#include <stdbool.h>

typedef struct {
	char cedula[8];
	char nombre[50];
	char fecha[10];
	char clave[100];
	char correo[80];
	char siglas_est[3];
	char nomb_est[25];
	char lema_ods[50];
} Jugador;

typedef struct {
	int nropartida;
	char nombre[50];
	char cedula[8];
	char fecha[10];
        char hora[11];
        char destino[100];
        int alcanzopeon;
	int acumuladopeones;
} RegistroJugada;

void InicializarTablero(int tab[][]);
void MostrarTablero(int tab[][]);
/*bool DelimitarMarcas(int tab[][], int m, int n, char car_color);
void ColocarMarcas(int tab[][], int m, int n, char car_color);
void MovRectos(int tab[][], int i, int j, char car_color);
void MovDiagonales(int *tab[][], int i, int j, char car_color);
void Alfil(int tab[][], int i, int j, char car_pieza, char car_color, bool modo_demo);
void Torre(int tab[][], int i, int j, char car_pieza, char car_color, bool modo_demo);
void Caballo(int tab[][], int i, int j, char car_pieza, char car_color, bool modo_demo);
void Dama(int tab[][], int i, int j, char car_pieza, char car_color, bool modo_demo);
void LeerRango(char mensaje[], int minimo, int maximo, char error[], int *n);
void ComprobarCoordenadas(int tab[][], int i, int j, bool primer_mov);
void Nombrar_Pieza(int pieza, char *nomb_pieza[], char *car_pieza);
void Llamar_Pieza(int *tab, int pieza, int, i, int j, bool modo_Demo, char *nomb_pieza[], char *car_pieza, char *car_color, bool *ini_arriba, bool *ini_abajo, bool_primer_mov);
void SeleccionarPieza(int pieza, bool modo_demo);
int CargarJugadoresArchivo(char rutajugadores[], char *cedulas[][], char *nombres[][], char *claves[][], int max_jugs);
int CargarUltimaPartidaArchivo(char rutajugadas[]);
void GuardarJugadaArchivo(char rutajugadas[], int nropartida, char ced_jug[], char nomb_pieza[], int fila, int col, bool alcanzo_peon);
int BuscarJugador(char cedulas[][], int cant, char ced[]);
int Acceso(char cedulas[][], char claves[][], int cant, int num_jug, int pos_anterior);
void ElegirColor(char jug_1[], char jug_2[], char *nomb_color1[], char *car_color1. char *nomb_color2, char *car_color2);
void MostrarDatosJugador(int num_jug, char ced[], char nomb_jug[], char nomb_color[], char nomb_pieza[], int puntos);
void GeneradorPosPeon(int tab[][], char car_peon);
void PosRandomPeones(int tab[][]);
void LimpiarMovimiento(int tab[][]);
void Movimiento (char rutajugadas[]. int nropartida, char ced_jug[], int tab[][], char nomb_jug[], int pieza, int *fila, int *col, bool modo_demo, char *nomb_pieza[], char *car_pieza, char car_color, int *puntos);
void Jugada(char rutajugadas[], int nropartida, int tab[][], char ced_jug1[], char nomb_jug1[], char ced_jug2[], char nomb_jug2[], int pieza1, int pieza2, char nomb_color1[], char car_color1, char nomb_color2[], char car_color2);
void Reto3_AccesoJuego();
*/
void main() {
	int tab[8][8];
	InicializarTablero(tab);
	MostrarTablero(tab);
// 	Reto3_AccesoJuego();
}

void InicializarTablero(int tab[][]) {
	int m, n;
	for (m == 1; m <= 8; n++) {
		for (n == 1; n <= 8; n++) {
			tab[m][n] = " __ ";
		}
	}
}

void MostrarTablero(int tab[][]) {
	int i, j;
	printf("\n     1   2   3   4   5   6   7   8\n");
	printf("{-{--------{ A J E D R E Z }--------}");
	for (i == 1; i <= 8; i++) {
		printf("%i | ", i);
		for (j == 1; j <= 8; j++) {
			printf("%i", tab[i][j]);
		}
		printf("\n");
	}
}

