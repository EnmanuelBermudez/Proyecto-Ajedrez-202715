#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define N 8 // Tamaño del tablero N x N
#define LONG_CAS 5 // Longitud de las casillas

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

void InicializarTablero(char tab[][N][LONG_CAS]);
void MostrarTablero(char tab[][N][LONG_CAS]);
bool DelimitarMarcas(char tab[][N][LONG_CAS], int m, int n, char car_color);
void ColocarMarcas(char tab[][N][LONG_CAS], int m, int n, char car_color);
void MovRectos(char tab[][N][LONG_CAS], int i, int j, char car_color);
void MovDiagonales(char tab[][N][LONG_CAS], int i, int j, char car_color);
void Alfil(char tab[][N][LONG_CAS], int i, int j, char car_pieza, char car_color, bool modo_demo);
void Torre(char tab[][N][LONG_CAS], int i, int j, char car_pieza, char car_color, bool modo_demo);
void Caballo(char tab[][N][LONG_CAS], int i, int j, char car_pieza, char car_color, bool modo_demo);
void Dama(char tab[][N][LONG_CAS], int i, int j, char car_pieza, char car_color, bool modo_demo);

/*void LeerRango(char mensaje[], int minimo, int maximo, char error[], int *n);
void ComprobarCoordenadas(char tab[][N][LONG_CAS], int i, int j, bool primer_mov);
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
void GeneradorPosPeon(char tab[][N][LONG_CAS], char car_peon);
void PosRandomPeones(char tab[][N][LONG_CAS]);
void LimpiarMovimiento(char tab[][N][LONG_CAS]);
void Movimiento (char rutajugadas[]. int nropartida, char ced_jug[], char tab[][N][LONG_CAS], char nomb_jug[], int pieza, int *fila, int *col, bool modo_demo, char *nomb_pieza[], char *car_pieza, char car_color, int *puntos);
void Jugada(char rutajugadas[], int nropartida, char tab[][N][LONG_CAS], char ced_jug1[], char nomb_jug1[], char ced_jug2[], char nomb_jug2[], int pieza1, int pieza2, char nomb_color1[], char car_color1, char nomb_color2[], char car_color2);
void Reto3_AccesoJuego();
*/

void main() {
	char tab[N][N][LONG_CAS];
	while (1) {
		InicializarTablero(tab);
		MostrarTablero(tab);
		int i, j;
		printf("a: ");
		scanf("%i", &i);

		printf("b: ");
		scanf("%i", &j);
		Dama(tab, i, j, 'A', 'B', true);
		MostrarTablero(tab);
	}
// 	Reto3_AccesoJuego();
}

void InicializarTablero(char tab[][N][LONG_CAS]) {
	for (int m = 0; m < N; m++) {
		for (int n = 0; n < N; n++) {
			strcpy(tab[m][n], " __ ");
		}
	}
}

void MostrarTablero(char tab[][N][LONG_CAS]) {
	printf("\n     1   2   3   4   5   6   7   8\n");
	printf("{-{--------{ A J E D R E Z }--------}\n");
	for (int i = 0; i < N; i++) {
		printf("%i | ", i + 1);
		for (int j = 0; j < N; j++) {
			printf("%s", tab[i][j]);
		}
		printf("\n");
	}
	printf("{-{---------------------------------}\n\n");
}

bool DelimitarMarcas(char tab[][N][LONG_CAS], int m, int n, char car_color) {
	bool limite;
	if (strcmp(tab[m][n], " __ ") == 0) {
		strcpy(tab[m][n], "  X ");
		limite = true;
	} else {
		if (tab[m][n] == " PB " && car_color == 'N') {
			strcpy(tab[m][n], " CB ");
		} else if (tab[m][n] == " PN " && car_color == 'B') {
			strcpy(tab[m][n], " CN ");
		}
		limite = false;
	}
	return limite;
}

/*
	NOTAS DE COSAS PARA SIMPLIFICAR:
	+ Unificar DelimitarMarcas() con ColocarMarcas().
	+ Cambiar los falsos a verdaderos y viceversa en los comandos de limite.
	+ Convertir el colocamiento de piezas en un subprograma.
	+ Combinar saltofila y saltocol en una sola matriz.
	+ Declarar 'k', 'm' y 'n' dentro de los ciclos (En el subprograma "Caballo()").
*/

void ColocarMarcas(char tab[][N][LONG_CAS], int m, int n, char car_color) {
	if (strcmp(tab[m][n], " __ ") == 0) {
		strcpy(tab[m][n], "  X ");
	} else {
		if (tab[m][n] == " PB " && car_color == 'N') {
			strcpy(tab[m][n], " CB ");
		} else if (tab[m][n] == " PN " && car_color == 'B') {
			strcpy(tab[m][n], " CN ");
		}
	}
}

void MovRectos(char tab[][N][LONG_CAS], int i, int j, char car_color) {
	bool limite;
	int avance;

	limite = true;
	avance = 1;

	while (limite == true && (i - avance >= 0)) {
		limite = DelimitarMarcas(tab, i - avance, j, car_color);
		avance++;
	}

	limite = true;
	avance = 1;

	while (limite == true && (i + avance < N)) {
		limite = DelimitarMarcas(tab, i + avance, j, car_color);
		avance++;
	}


	limite = true;
	avance = 1;

	while (limite == true && (j - avance >= 0)) {
		limite = DelimitarMarcas(tab, i, j - avance, car_color);
		avance++;
	}

	limite = true;
	avance = 1;

	while (limite == true && (j + avance < N)) {
		limite = DelimitarMarcas(tab, i, j + avance, car_color);
		avance++;
	}
}

void MovDiagonales(char tab[][N][LONG_CAS], int i, int j, char car_color) {
	bool limite;
	int avance;

	limite = true;
	avance = 1;

	while (limite == true && (i - avance >= 0 && j - avance >= 0)) {
		limite = DelimitarMarcas(tab, i - avance, j - avance, car_color);
		avance++;
	}


	limite = true;
	avance = 1;

	while (limite == true && (i - avance >= 0 && j + avance < N)) {
		limite = DelimitarMarcas(tab, i - avance, j + avance, car_color);
		avance++;
	}


	limite = true;
	avance = 1;

	while (limite == true && (i + avance < N && j - avance >= 0)) {
		limite = DelimitarMarcas(tab, i + avance, j - avance, car_color);
		avance++;
	}

	limite = true;
	avance = 1;

	while (limite == true && (i + avance < N && j + avance < N)) {
		limite = DelimitarMarcas(tab, i + avance, j + avance, car_color);
		avance++;
	}
}

void Alfil(char tab[][N][LONG_CAS], int i, int j, char car_pieza, char car_color, bool modo_demo) {
	tab[i][j][0] = '\0';
	if (modo_demo == true) {
		strcat(tab[i][j], "  ");
		strncat(tab[i][j], &car_pieza, 1);
		strcat(tab[i][j], " ");
	} else {
		strcat(tab[i][j], " ");
		strncat(tab[i][j], &car_pieza, 1);
		strncat(tab[i][j], &car_color, 1);
		strcat(tab[i][j], " ");
	}
	MovDiagonales(tab, i, j, car_color);
}

void Torre(char tab[][N][LONG_CAS], int i, int j, char car_pieza, char car_color, bool modo_demo) {
	tab[i][j][0] = '\0';
	if (modo_demo == true) {
		strcat(tab[i][j], "  ");
		strncat(tab[i][j], &car_pieza, 1);
		strcat(tab[i][j], " ");
	} else {
		strcat(tab[i][j], " ");
		strncat(tab[i][j], &car_pieza, 1);
		strncat(tab[i][j], &car_color, 1);
		strcat(tab[i][j], " ");
	}
	MovRectos(tab, i, j, car_color);
}

void Caballo(char tab[][N][LONG_CAS], int i, int j, char car_pieza, char car_color, bool modo_demo) {
	int k, m, n;

	tab[i][j][0] = '\0';
	if (modo_demo == true) {
		strcat(tab[i][j], "  ");
		strncat(tab[i][j], &car_pieza, 1);
		strcat(tab[i][j], " ");
	} else {
		strcat(tab[i][j], " ");
		strncat(tab[i][j], &car_pieza, 1);
		strncat(tab[i][j], &car_color, 1);
		strcat(tab[i][j], " ");
	}

	int saltofila[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
	int saltocol[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

	for (k = 0; k < 8; k++) {
		m = i + saltofila[k];
		n = j + saltocol[k];
		if (m >= 0 && m < 8 && n >= 0 && n < 8) {
			ColocarMarcas(tab, m, n, car_color);
		}
	}
}

void Dama(char tab[][N][LONG_CAS], int i, int j, char car_pieza, char car_color, bool modo_demo) {
	tab[i][j][0] = '\0';
	if (modo_demo == true) {
		strcat(tab[i][j], "  ");
		strncat(tab[i][j], &car_pieza, 1);
		strcat(tab[i][j], " ");
	} else {
		strcat(tab[i][j], " ");
		strncat(tab[i][j], &car_pieza, 1);
		strncat(tab[i][j], &car_color, 1);
		strcat(tab[i][j], " ");
	}
	MovRectos(tab, i, j, car_color);
	MovDiagonales(tab, i, j, car_color);
}
