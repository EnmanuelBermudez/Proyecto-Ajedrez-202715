#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define N 8 // Tamaño del tablero N x N
#define LONG_CAS 5 // Longitud de las casillas
#define RUTA_JUGADORES "Jugadores.bin"
#define RUTA_JUGADAS "Jugadas.bin"
#define MAX_JUGS 1000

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

void DrenarLinea();
void InicializarTablero(char tab[][N][LONG_CAS]);
void MostrarTablero(char tab[][N][LONG_CAS]);
bool DelimitarMarcas(char tab[][N][LONG_CAS], short int m, int n, char car_color);
void ColocarMarcas(char tab[][N][LONG_CAS], short int m, int n, char car_color);
void MovRectos(char tab[][N][LONG_CAS], short int i, short int j, char car_color);
void MovDiagonales(char tab[][N][LONG_CAS], short int i, short int j, char car_color);
void Alfil(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void Torre(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void Caballo(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
void Dama(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo);
short int LeerLinea(char *dest, size_t tam);
short int LeerRango(const char prompt[], short int minval, short int maxval, char errmsg);
void ComprobarCoordenadas(char tab[][N][LONG_CAS], short int *i, short int *j, bool primer_mov);
void Nombrar_Pieza(short int pieza, char nomb_pieza[], char *car_pieza);
void Llamar_Pieza(char tab[][N][LONG_CAS], short int pieza, short int i, short int j, bool modo_demo, char nomb_pieza[], char *car_pieza, char car_color);
void SeleccionarPieza(short int *pieza);
short int CargarJugadoresArchivo(char cedulas[][10], char nombres[][51], char claves[][101]);
int CargarUltimaPartidaArchivo();
void GuardarJugadaArchivo(int nropartida, char ced_jug[], char nomb_pieza[], short int fila, short int col, short int alcanzo_peon, short int acumulado_peones);
int BuscarJugador(char cedulas[][10], int cant, char ced[]);
int Acceso(char cedulas[][10], char claves[][101], int cant, int num_jug, int pos_anterior);
void ElegirColor(char jug_1[], char jug_2[], char nomb_color1[], char *car_color1, char nomb_color2[], char *car_color2);
void MostrarDatosJugador(short int num_jug, char ced[], char nomb_jug[], char nomb_color[], char nomb_pieza[], short int puntos);
void GeneradorPosPeon(char tab[][N][LONG_CAS], char car_peon[]);
void PosRandomPeones(char tab[][N][LONG_CAS]);
void LimpiarMovimiento(char tab[][N][LONG_CAS]);
void Movimiento (int nropartida, char ced_jug[], char tab[][N][LONG_CAS], char nomb_jug[], int pieza, short int *fila, short int *col, bool modo_demo, char nomb_pieza[], char *car_pieza, char car_color, short int *puntos);
void Jugada(int nropartida, char tab[][N][LONG_CAS], char ced_jug1[], char nomb_jug1[], char ced_jug2[], char nomb_jug2[], int pieza1, int pieza2, char nomb_color1[], char car_color1, char nomb_color2[], char car_color2);
void Reto3_AccesoJuego();

void main() {
	short int n;
	LeerRango("Ingrese: ", 1, 3, "ERROR", &n);
// 	Reto3_AccesoJuego();
}

void DrenarLinea() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF) {}
}

void InicializarTablero(char tab[][N][LONG_CAS]) {
	for (short int m = 0; m < N; m++) {
		for (short int n = 0; n < N; n++) {
			strcpy(tab[m][n], " __ ");
		}
	}
}

void MostrarTablero(char tab[][N][LONG_CAS]) {
	printf("\n     1   2   3   4   5   6   7   8\n");
	printf("{-{--------{ A J E D R E Z }--------}\n");
	for (short int i = 0; i < N; i++) {
		printf("%i | ", i + 1);
		for (short int j = 0; j < N; j++) {
			printf("%s", tab[i][j]);
		}
		printf("\n");
	}
	printf("{-{---------------------------------}\n\n");
}

bool DelimitarMarcas(char tab[][N][LONG_CAS], short int m, int n, char car_color) {
	bool limite;
	if (strcmp(tab[m][n], " __ ") == 0) {
		strcpy(tab[m][n], "  X ");
		limite = true;
	} else {
		if (strcmp(tab[m][n], " PB ") == 0 && car_color == 'N') {
			strcpy(tab[m][n], " CB ");
		} else if (strcmp(tab[m][n], " PN ") == 0 && car_color == 'B') {
			strcpy(tab[m][n], " CN ");
		}
		limite = false;
	}
	return limite;
}

/*					NOTAS:

	COSAS PARA SIMPLIFICAR Y HACER MAS LEGIBLE:
	+ Unificar DelimitarMarcas() con ColocarMarcas().
	+ Cambiar los falsos a verdaderos y viceversa en los comandos de limite.
	+ Convertir el colocamiento de piezas en un subprograma.
	+ Combinar saltofila y saltocol en una sola matriz.
	+ Declarar 'k', 'm' y 'n' dentro de los ciclos (En el subprograma "Caballo()").
	+ Retornar 1 en vez de 0 al fallar el archivo en CargarJugadoresArchivo().
	+ Cubrir todo con el "if (f != NULL)" en GuardarJugadaArchivo().
	+ Cambiar ced a un nombre mas diferenciador en BuscarJugador().
	+ Cambiar de "for" a "while" la busqueda en BuscarJugador().
	+ Si es posible, convertir int a short int en Acceso().
	+ Si es posible, diferenciar mejor ced y clave en Acceso().
	+ Si es posible, cambiar num_jug de short int a char en MostrarDatosJugador().
	+ Cambiar "car_peon" por "cad_peon" en GeneradorPosPeon().
	+ Inicializar i y j dentro de sus respectivos ciclos en LimpiarMovimiento().
	+ Convertir la inicialización de los jugadores de Jugadas() en un subprograma aparte.
	+ Convertir en un subprograma la parte de MostrarDatos de los dos jugadores seguido del movimiento del jugador en Jugadas().
	+ Unificar las dos partes que aparecen los if (puntos1 == 5) e if (puntos2 == 5) en Jugadas().

	ERRORES:
	+ En LeerRango(), al colocar un numero permitido seguido de varios caracteres, aun si los caracteres no van el numero permitido si entra.
*/

void ColocarMarcas(char tab[][N][LONG_CAS], short int m, int n, char car_color) {
	if (strcmp(tab[m][n], " __ ") == 0) {
		strcpy(tab[m][n], "  X ");
	} else {
		if (strcmp(tab[m][n], " PB ") == 0 && car_color == 'N') {
			strcpy(tab[m][n], " CB ");
		} else if (strcmp(tab[m][n], " PN ") == 0 && car_color == 'B') {
			strcpy(tab[m][n], " CN ");
		}
	}
}

void MovRectos(char tab[][N][LONG_CAS], short int i, short int j, char car_color) {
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

void MovDiagonales(char tab[][N][LONG_CAS], short int i, short int j, char car_color) {
	bool limite;
	short int avance;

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

void Alfil(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo) {
	tab[i][j][0] = '\0';

	if (modo_demo == true) {
		snprintf(tab[i][j], sizeof(tab[i][j]), "  %c ", car_pieza);
	} else {
		snprintf(tab[i][j], sizeof(tab[i][j]), " %c%c ", car_pieza, car_color);
	}

	MovDiagonales(tab, i, j, car_color);
}

void Torre(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo) {
	tab[i][j][0] = '\0';

	if (modo_demo == true) {
		snprintf(tab[i][j], sizeof(tab[i][j]), "  %c ", car_pieza);
	} else {
		snprintf(tab[i][j], sizeof(tab[i][j]), " %c%c ", car_pieza, car_color);
	}

	MovRectos(tab, i, j, car_color);
}

void Caballo(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo) {
	short int k, m, n;
	tab[i][j][0] = '\0';

	if (modo_demo == true) {
		snprintf(tab[i][j], sizeof(tab[i][j]), "  %c ", car_pieza);
	} else {
		snprintf(tab[i][j], sizeof(tab[i][j]), " %c%c ", car_pieza, car_color);
	}

	const short int saltofila[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
	const short int saltocol[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

	for (k = 0; k < 8; k++) {
		m = i + saltofila[k];
		n = j + saltocol[k];
		if (m >= 0 && m < 8 && n >= 0 && n < 8) {
			ColocarMarcas(tab, m, n, car_color);
		}
	}
}

void Dama(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo) {
	tab[i][j][0] = '\0';

	if (modo_demo == true) {
		snprintf(tab[i][j], sizeof(tab[i][j]), "  %c ", car_pieza);
	} else {
		snprintf(tab[i][j], sizeof(tab[i][j]), " %c%c ", car_pieza, car_color);
	}

	MovRectos(tab, i, j, car_color);
	MovDiagonales(tab, i, j, car_color);
}

short int LeerLinea(char *dest, size_t tam) {
	if (tam == 0 || !fgets(dest, (int)tam, stdin)) return 0;

	size_t len = strlen(dest)

	if (len > 0 && dest[len - 1] == '\n') {
		dest[len - 1] = '\0';
		return 1;
	}

	DrenarLinea;
	return 0;
}

short int LeerRango(const char prompt[], short int minval, short int maxval, char errmsg[]) {
	char buf[32], extra;
	short int val;

	do {
		printf("%s", mensaje);
		LeerLinea(buf, sizeof(buf)
		sscanf(buf, " %d %c"), &val, &extra);
		printf("\n%s, debe estar entre %i y %i. Intente nuevamente.\n\n", errmsg, minval, maxval);
	} while (val < minval || val > maxval);

	return val;
}

void ComprobarCoordenadas(char tab[][N][LONG_CAS], short int *i, short int *j, bool primer_mov) {
	do {
		LeerRango("Ingrese la fila donde desee colocar su pieza: ", 1, 8, "[ERROR]: Fila Invalida", i);
		LeerRango("Ingrese la columna donde desee colocar su pieza: ", 1, 8, "[ERROR]: Fila Invalida", j);
		(*i)--;
		(*j)--;

		if (primer_mov == false && strcmp(tab[*i][*j], "  X ") != 0 && strcmp(tab[*i][*j], " CB ") != 0 && strcmp(tab[*i][*j], " CN ") != 0) {
			printf("\n[ERROR]: Posición colocada no posible.\n\n");
		}
	} while (primer_mov == false && strcmp(tab[*i][*j], "  X ") != 0 && strcmp(tab[*i][*j], " CB ") != 0 && strcmp(tab[*i][*j], " CN ") != 0);
}

void Nombrar_Pieza(short int pieza, char nomb_pieza[], char *car_pieza) {
	switch (pieza) {
		case 1:
			strcpy(nomb_pieza, "Torre");
			*car_pieza = 'T';
			break;

		case 2:
			strcpy(nomb_pieza, "Alfil");
			*car_pieza = 'A';
			break;

		case 3:
			strcpy(nomb_pieza, "Caballo");
			*car_pieza = 'C';
			break;

		case 4:
			strcpy(nomb_pieza, "Dama");
			*car_pieza = 'D';
			break;
	}
}

void Llamar_Pieza(char tab[][N][LONG_CAS], short int pieza, short int i, short int j, bool modo_demo, char nomb_pieza[], char *car_pieza, char car_color) {
	Nombrar_Pieza(pieza, nomb_pieza, car_pieza);

	switch (pieza) {
		case 1:
			Torre(tab, i, j, *car_pieza, car_color, modo_demo);
			break;

		case 2:
			Alfil(tab, i, j, *car_pieza, car_color, modo_demo);
			break;

		case 3:
			Caballo(tab, i, j, *car_pieza, car_color, modo_demo);
			break;

		case 4:
			Dama(tab, i, j, *car_pieza, car_color, modo_demo);
			break;
	}
}

void SeleccionarPieza(short int *pieza) {
	printf("[-----------] [ PIEZAS DE AJEDREZ ] [-----------]\n");
	printf("1) Torre.\n");
	printf("2) Alfil.\n");
	printf("3) Caballo.\n");
	printf("4) Dama.\n");
	*pieza = LeerRango("Escoja la pieza que desea utilizar [Ingresando su numero correspondiente.]: ", 1, 4, "[ERROR]: Opción invalida", pieza);
}

short int CargarJugadoresArchivo(char cedulas[][10], char nombres[][51], char claves[][101]) {
	int cant;
	Jugador reg_jug;

	FILE *f = fopen(RUTA_JUGADORES, "rb");

	if (f == NULL) {
		printf("[ERROR]: No se pudo abrir %s.\n\n", RUTA_JUGADORES);
		return 0;
	} else {
		while (fread(&reg_jug, sizeof(Jugador), 1, f) == 1 && cant < MAX_JUGS) {
			cant++;
			strcpy(cedulas[cant], reg_jug.cedula);
			strcpy(nombres[cant], reg_jug.nombre);
			strcpy(claves[cant], reg_jug.clave);

			if (cant < MAX_JUGS) {
				printf("[AVISO]: Se alcanzo la capacidad máxima de jugadores cargados.");
			}
		}

		fclose(f);
		return cant;
	}
}

int CargarUltimaPartidaArchivo() {
	int ultima;
	RegistroJugada reg_jugada;

	FILE *f = fopen(RUTA_JUGADAS, "rb");

	if (f == NULL) {
		printf("[ERROR]: No se pudo abrir %s.\n\n", RUTA_JUGADAS);
		return 0;
	} else {
		while (fread(&reg_jugada, sizeof(RegistroJugada), 1, f) == 1) {
			if (reg_jugada.nropartida > ultima) {
				ultima = reg_jugada.nropartida;
			}
		}
		fclose(f);
		return ultima;
	}
}

void GuardarJugadaArchivo(int nropartida, char ced_jug[], char nomb_pieza[], short int fila, short int col, short int alcanzo_peon, short int acumulado_peones) {
	char fecha[11], hora[6];
	RegistroJugada reg_jugada;

	time_t tiempo = time(NULL);
	struct tm *t = localtime(&tiempo);

	reg_jugada.nropartida = nropartida;
	strcpy(reg_jugada.cedula, ced_jug);
	strftime(reg_jugada.fecha, sizeof(reg_jugada.fecha), "%d-%m-%Y", t);
	strftime(reg_jugada.hora, sizeof(reg_jugada.hora), "%H:%M", t);
	strcpy(reg_jugada.pieza, nomb_pieza);
	snprintf(reg_jugada.destino, sizeof(reg_jugada.destino), "(%i,%i)", fila, col);
	reg_jugada.alcanzopeon = alcanzo_peon;
	reg_jugada.acumuladopeones = acumulado_peones;

	FILE *f = fopen(RUTA_JUGADAS, "ab");

	if (f == NULL) {
		printf("[ERROR]: No se pudo abrir %s.\n\n", RUTA_JUGADAS);
		return;
	} else {
		fwrite(&reg_jugada, sizeof(reg_jugada), 1, f);
		fclose(f);
	}
}

int BuscarJugador(char cedulas[][10], int cant, char ced[]) {
	int pos = 0, i;

	for (i = 0; i < cant; i++) {
		if (strcmp(cedulas[i], ced) == 0) {
			pos = i;
		}
	}

	return pos;
}

int Acceso(char cedulas[][10], char claves[][101], int cant, int num_jug, int pos_anterior) {
	int pos = 0, intentos = 3, pos_reg;
	char ced[10], clave[101];

	printf("[-----] + [Jugador %i] + [-----]\n\n", num_jug);

	while (pos == 0 && intentos > 0) {
		printf("Ingrese su cedula: ");
		fgets(ced, sizeof(ced), stdin);
		ced[strcspn(ced, "\n")] = '\0';

		printf("Ingrese su clave de seguridad: ");
		fgets(clave, sizeof(clave), stdin);
		clave[strcspn(clave, "\n")] = '\0';
		pos_reg = BuscarJugador(cedulas, cant, ced);

		if (pos_reg == 0 || strcmp(claves[pos_reg], clave) != 0) {
			printf("\n[ERROR]: Cedula o clave inexistente.\n\n");
		} else {
			if (pos_reg == pos_anterior) {
				printf("Esa cedula ya inicio sesión como Jugador 1.\n\n");
			} else {
				pos = pos_reg;
			}
		}

		intentos--;

		if (pos == 0 && intentos > 0) {
			printf("[Le quedan %i intento(s).]\n\n", intentos);
		}
	}
	return pos;
}

void ElegirColor(char jug_1[], char jug_2[], char nomb_color1[], char *car_color1, char nomb_color2[], char *car_color2) {
	short int eleccion;

	printf("[ ¿Qué jugador sera el blanco? ]\n");
	printf("[1] %s\n", jug_1);
	printf("[2] %s\n", jug_2);
	*eleccion = LeerRango("Opción: ", 1, 2, "[ERROR]: Valor invalido");

	switch (eleccion) {
		case 1:
			strcpy(nomb_color1, "Blanco");
			*car_color1 = 'B';
			strcpy(nomb_color2, "Negro");
			*car_color2 = 'N';
			break;

		case 2:
			strcpy(nomb_color1, "Negro");
			*car_color1 = 'N';
			strcpy(nomb_color2, "Blanco");
			*car_color2 = 'B';
			break;
	}
}

void MostrarDatosJugador(short int num_jug, char ced[], char nomb_jug[], char nomb_color[], char nomb_pieza[], short int puntos) {
	printf("[Jugador %i]: %s | %s | %s %s\n", num_jug, nomb_jug, ced, nomb_pieza, nomb_color);
	printf("{ PUNTUACIÓN: %i }\n", puntos);
}

void GeneradorPosPeon(char tab[][N][LONG_CAS], char car_peon[]) {
	short int cont = 0, fila, col;
	srand(time(NULL));

	do {
		do {
			fila = rand() % 8;
			col = rand() % 8;
		} while (strcmp(tab[fila][col], " __ ") != 0);

		strcpy(tab[fila][col], car_peon);
		cont++;
	} while (cont != 5);
}

void PosRandomPeones(char tab[][N][LONG_CAS]) {
	GeneradorPosPeon(tab, " PN ");
	GeneradorPosPeon(tab, " PB ");
}

void LimpiarMovimiento(char tab[][N][LONG_CAS]) {
	short int i, j;

	for (i = 0; i < N; i++) {
		for (j = 0; j < N; j++) {
			if (strcmp(tab[i][j], "  X ") == 0) {
				strcpy(tab[i][j], " __ ");
			} else if (strcmp(tab[i][j], " CB ") == 0) {
				strcpy(tab[i][j], " PB ");
			} else if (strcmp(tab[i][j], " CN ") == 0) {
				strcpy(tab[i][j], " PN ");
			}
		}
	}
}

void Movimiento (int nropartida, char ced_jug[], char tab[][N][LONG_CAS], char nomb_jug[], int pieza, short int *fila, short int *col, bool modo_demo, char nomb_pieza[], char *car_pieza, char car_color, short int *puntos) {
	short int fila_aux = *fila, col_aux = *col, alcanzo_peon = 0;

	LimpiarMovimiento(tab);
	Llamar_Pieza(tab, pieza, *fila, *col, modo_demo, nomb_pieza, car_pieza, car_color);
	printf("\n\n[=====] [ Turno de %s. ] [=====]\n", nomb_jug);
	MostrarTablero(tab);
	ComprobarCoordenadas(tab, fila, col, false);

	if (strcmp(tab[*fila][*col], " CB ") == 0 || strcmp(tab[*fila][*col], " CN ") == 0) {
		alcanzo_peon = 1;
		(*puntos)++;
		printf("\n-> [%s ha capturado un peon.]", nomb_jug);
	}

	LimpiarMovimiento(tab);
	strcpy(tab[fila_aux][col_aux], " __ ");
	Llamar_Pieza(tab, pieza, *fila, *col, modo_demo, nomb_pieza, car_pieza, car_color);
	LimpiarMovimiento(tab);
	MostrarTablero(tab);

	GuardarJugadaArchivo(nropartida, ced_jug, nomb_pieza, *fila, *col, alcanzo_peon, *puntos);
}

void Jugada(int nropartida, char tab[][N][LONG_CAS], char ced_jug1[], char nomb_jug1[], char ced_jug2[], char nomb_jug2[], int pieza1, int pieza2, char nomb_color1[], char car_color1, char nomb_color2[], char car_color2) {
	char nomb_pieza1[8], car_pieza1, nomb_pieza2[8], car_pieza2;
	short int fila1, col1, fila2, col2, puntos1 = 0, puntos2 = 0;
	bool modo_demo = false, primer_mov = true, ciclo_juego = true;

	InicializarTablero(tab);

	printf("\n[ %s, donde desea iniciar? ]\n", nomb_jug1);
	MostrarTablero(tab);
	ComprobarCoordenadas(tab, &fila1, &col1, primer_mov);
	Nombrar_Pieza(pieza1, nomb_pieza1, &car_pieza1);
	snprintf(tab[fila1][col1], sizeof(tab[fila1][col1]), " %c%c ", car_pieza1, car_color1);

	printf("\n[ %s, donde desea iniciar? ]\n", nomb_jug2);
	MostrarTablero(tab);
	ComprobarCoordenadas(tab, &fila2, &col2, primer_mov);
	Nombrar_Pieza(pieza2, nomb_pieza2, &car_pieza2);
	snprintf(tab[fila2][col2], sizeof(tab[fila2][col2]), " %c%c ", car_pieza2, car_color2);

	PosRandomPeones(tab);
	MostrarTablero(tab);
	printf("[-[------[ E M P E Z A M O S ]------]\n\n");
	primer_mov = false;

	while (ciclo_juego == true) {
		MostrarDatosJugador(1, ced_jug1, nomb_jug1, nomb_color1, nomb_pieza1, puntos1);
		MostrarDatosJugador(2, ced_jug2, nomb_jug2, nomb_color2, nomb_pieza2, puntos2);
		Movimiento(nropartida, ced_jug1, tab, nomb_jug1, pieza1, &fila1, &col1, modo_demo, nomb_pieza1, &car_pieza1, car_color1, &puntos1);

		if (puntos1 == 5) {
			ciclo_juego = false;
		} else {
			MostrarDatosJugador(1, ced_jug1, nomb_jug1, nomb_color1, nomb_pieza1, puntos1);
			MostrarDatosJugador(2, ced_jug2, nomb_jug2, nomb_color2, nomb_pieza2, puntos2);
			Movimiento(nropartida, ced_jug2, tab, nomb_jug2, pieza2, &fila2, &col2, modo_demo, nomb_pieza2, &car_pieza2, car_color2, &puntos2);

			if (puntos2 == 5) {
				ciclo_juego = false;
			}
		}
	}

	if (puntos1 == 5) {
		printf("+ [ ¡ GANADOR: %s ! ] +\n", nomb_jug1);
	}

	if (puntos2 == 5) {
		printf("+ [ ¡ GANADOR: %s ! ] +\n", nomb_jug2);
	}
}

void Reto3_AccesoJuego() {
	char tab[N][N][LONG_CAS], nomb_color1[7], car_color1, nomb_color2[7], car_color2, cedulas[MAX_JUGS][10], nombres[MAX_JUGS][51], claves[MAX_JUGS][101];
	int cant, ultimo_mov, nropartida;
	short int pos_jug_1, pos_jug_2, pieza1, pieza2;

	FILE *f = fopen(RUTA_JUGADAS, "ab");

	if (f == NULL) {
		printf("[ERROR]: No se pudo abrir %s.\n\n", RUTA_JUGADORES);
		return;
	} else {
		cant = CargarJugadoresArchivo(cedulas, nombres, claves);
		ultimo_mov = CargarUltimaPartidaArchivo();

		if (cant < 2) {
			printf("[ERROR]: Se requieren al menos 2 jugadores registrados en Jugadores.bin para jugar.\n\n");
		} else {
			printf("[===] [ ACCESO AL JUEGO ] [===]\n");
			pos_jug_1 = Acceso(cedulas, claves, cant, 1, 0);

			if (pos_jug_1 == 0) {
				printf("\n[ ACCESO DENEGADO ]: Se agotaron los intetos del Jugador 1.\n\n");
			} else {
				printf("[ - Bienvenido %s. - ]\n\n", nombres[pos_jug_1]);
				pos_jug_2 = Acceso(cedulas, claves, cant, 2, pos_jug_1);

				if (pos_jug_2 == 0) {
					printf("\n[ ACCESO DENEGADO ]: Se agotaron los intentos del jugador 2.\n\n");
				} else {
					printf("[ - Bienvenido %s. - ]\n\n", nombres[pos_jug_2]);
					nropartida = ultimo_mov++;
					printf("\nNumero de partida generado: %i\n\n", nropartida);

					ElegirColor(nombres[pos_jug_1], nombres[pos_jug_2], nomb_color1, &car_color1, nomb_color2, &car_color2);

					printf("\n[=====] [ %s ] [=====]\n\n", nombres[pos_jug_1]);
					SeleccionarPieza(&pieza1);

					printf("\n[=====] [ %s ] [=====]\n\n", nombres[pos_jug_2]);
					SeleccionarPieza(&pieza2);

					Jugada(nropartida, tab, cedulas[pos_jug_1], nombres[pos_jug_1], cedulas[pos_jug_2], nombres[pos_jug_2], pieza1, pieza2, nomb_color1, car_color1, nomb_color2, car_color2);
				}
			}
		}

		fclose(f);
	}
}
