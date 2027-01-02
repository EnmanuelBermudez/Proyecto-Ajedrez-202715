#include "Header.h"

static int CargarJugadoresArchivo(char cedulas[][10], char nombres[][51], char claves[][101]);
static int CargarUltimaPartidaArchivo(void);
static void GuardarJugadaArchivo(int nropartida, char ced_jug[], char nomb_jug[], char nomb_pieza[], short int fila, short int col, short int alcanzo_peon, short int acumulado_peones);
static void MostrarMensajeODS(void);
static int BuscarJugador(char cedulas[][10], int cant, char ced[]);
static int Acceso(char cedulas[][10], char claves[][101], int cant, int num_jug, int pos_anterior);
static void ElegirColor(char jug_1[], char jug_2[], char nomb_color1[], char *car_color1, char nomb_color2[], char *car_color2);
static void MostrarDatosJugador(short int num_jug, char ced[], char nomb_jug[], char nomb_color[], char nomb_pieza[], short int puntos);
static void GeneradorPosPeon(char tab[][N][LONG_CAS], char cad_peon[]);
static void PosRandomPeones(char tab[][N][LONG_CAS]);
static void LimpiarMovimiento(char tab[][N][LONG_CAS]);
static void Movimiento(char tab[][N][LONG_CAS], int nropartida, char ced_jug[], char nomb_jug[], int pieza, short int *fila, short int *col, bool modo_demo, char nomb_pieza[], char *car_pieza, char car_color, short int *puntos, bool primer_mov);
static void IniciarJugs(char tab[][N][LONG_CAS], char nomb_jug[], short int pieza, short int *fila, short int *col, char nomb_pieza[], char *car_pieza, char *car_color, bool modo_demo, bool primer_mov);
static void Jugada(int nropartida, char tab[][N][LONG_CAS], char ced_jug1[], char nomb_jug1[], char ced_jug2[], char nomb_jug2[], int pieza1, int pieza2, char nomb_color1[], char car_color1, char nomb_color2[], char car_color2, bool modo_demo);
void Reto3_AccesoJuego(void);

static int CargarJugadoresArchivo(char cedulas[][10], char nombres[][51], char claves[][101]) {
	int cant = 0;
	Jugador reg_jug;

	FILE *f = fopen(RUTA_JUGADORES, "rb");

	if (f == NULL) {
		printf("[ERROR]: No se pudo abrir \"%s\".\n\n", RUTA_JUGADORES);
		return 0;
	} else {
		while (fread(&reg_jug, sizeof(Jugador), 1, f) == 1 && cant < MAX_JUGS) {
			strcpy(cedulas[cant], reg_jug.cedula);
			strcpy(nombres[cant], reg_jug.nombre);
			strcpy(claves[cant], reg_jug.clave);
			cant++;

			if (cant == MAX_JUGS) {
				printf("[AVISO]: Se alcanzo la capacidad maxima de jugadores cargados.\n");
			}
		}

		fclose(f);
		return cant;
	}
}

static void MostrarMensajeODS(void) {
	printf("+ {====={  A P O Y A  A  L O S  O D S  }=====} +\n");
	printf("{ %s }\n", ODS_CATALOGO[rand() % CANT_LEMAS].enfoque);
}

static int CargarUltimaPartidaArchivo(void) {
	int ultima = 0;
	RegistroJugada reg_jugada;

	FILE *f = fopen(RUTA_JUGADAS, "rb");

	if (f == NULL) {
		printf("[ERROR]: No se pudo abrir \"%s\".\n\n", RUTA_JUGADAS);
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

static void GuardarJugadaArchivo(int nropartida, char ced_jug[], char nomb_jug[], char nomb_pieza[], short int fila, short int col, short int alcanzo_peon, short int acumulado_peones) {
	RegistroJugada reg_jugada;

	FILE *f = fopen(RUTA_JUGADAS, "ab");

	if (f == NULL) {
		printf("[ERROR]: No se pudo abrir \"%s\".\n\n", RUTA_JUGADAS);
		return;
	} else {
		reg_jugada.nropartida = nropartida;
		strcpy(reg_jugada.nombre, nomb_jug);
		strcpy(reg_jugada.cedula, ced_jug);
		ObtenerFechaHora(reg_jugada.fecha, sizeof(reg_jugada.fecha), reg_jugada.hora, sizeof(reg_jugada.hora));
		strcpy(reg_jugada.pieza, nomb_pieza);
		snprintf(reg_jugada.destino, sizeof(reg_jugada.destino), "(%i,%i)", fila, col);
		reg_jugada.alcanzopeon = alcanzo_peon;
		reg_jugada.acumuladopeones = acumulado_peones;
		
		fwrite(&reg_jugada, sizeof(reg_jugada), 1, f);
		fclose(f);
	}
}

static int BuscarJugador(char cedulas[][10], int cant, char ced_busc[]) {
	int pos = -1, i = 0;

	while (i < cant && pos == -1) {
		if (strcmp(cedulas[i], ced_busc) == 0) {
			pos = i;
		}
		i++;
	}

	return pos;
}

static int Acceso(char cedulas[][10], char claves[][101], int cant, int num_jug, int pos_anterior) {
	int pos = -1, pos_reg;
	short int intentos = 3;
	char ced_usr[10], clave_usr[101];

	printf("[-----] + [Jugador %i] + [-----]\n\n", num_jug);

	while (pos == -1 && intentos > 0) {
		printf("Ingrese su cedula: ");
		fgets(ced_usr, sizeof(ced_usr), stdin);
		ced_usr[strcspn(ced_usr, "\n")] = '\0';

		printf("Ingrese su clave de seguridad: ");
		fgets(clave_usr, sizeof(clave_usr), stdin);
		clave_usr[strcspn(clave_usr, "\n")] = '\0';

		pos_reg = BuscarJugador(cedulas, cant, ced_usr);

		if (pos_reg == -1 || strcmp(claves[pos_reg], clave_usr) != 0) {
			printf("\n[ERROR]: Cedula o clave inexistente.\n\n");
		} else {
			if (pos_reg == pos_anterior) {
				printf("\n[X]: Esa cedula ya inicio sesion como Jugador 1.\n\n");
			} else {
				pos = pos_reg;
			}
		}

		intentos--;

		if (pos == -1 && intentos > 0) {
			printf("[Le quedan %i intento(s).]\n\n", intentos);
		}
	}
	return pos;
}

static void ElegirColor(char jug_1[], char jug_2[], char nomb_color1[], char *car_color1, char nomb_color2[], char *car_color2) {
	short int eleccion;

	printf("[ ¿Que jugador sera el blanco? ]\n");
	printf("[1] %s\n", jug_1);
	printf("[2] %s\n", jug_2);
	eleccion = LeerRango("Opcion: ", 1, 2, "[ERROR]: Valor invalido");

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

static void MostrarDatosJugador(short int num_jug, char ced[], char nomb_jug[], char nomb_color[], char nomb_pieza[], short int puntos) {
	printf("[Jugador %i]: %s | %s | %s %s\n", num_jug, nomb_jug, ced, nomb_pieza, nomb_color);
	printf("{ PUNTUACION: %i }\n", puntos);
}

static void GeneradorPosPeon(char tab[][N][LONG_CAS], char cad_peon[]) {
	short int cont = 0, fila, col;

	do {
		do {
			fila = rand() % 8;
			col = rand() % 8;
		} while (strcmp(tab[fila][col], " __ ") != 0);

		strcpy(tab[fila][col], cad_peon);
		cont++;
	} while (cont != 5);
}

static void PosRandomPeones(char tab[][N][LONG_CAS]) {
	GeneradorPosPeon(tab, " PN ");
	GeneradorPosPeon(tab, " PB ");
}

static void LimpiarMovimiento(char tab[][N][LONG_CAS]) {
	for (short int i = 0; i < N; i++) {
		for (short int j = 0; j < N; j++) {
			if (strcmp(tab[i][j], "  X ") == 0) {
				strcpy(tab[i][j], " __ ");
			} else if (strcmp(tab[i][j], "(PB)") == 0) {
				strcpy(tab[i][j], " PB ");
			} else if (strcmp(tab[i][j], "(PN)") == 0) {
				strcpy(tab[i][j], " PN ");
			}
		}
	}
}

static void Movimiento (char tab[][N][LONG_CAS], int nropartida, char ced_jug[], char nomb_jug[], int pieza, short int *fila, short int *col, bool modo_demo, char nomb_pieza[], char *car_pieza, char car_color, short int *puntos, bool primer_mov) {
	short int fila_aux = *fila, col_aux = *col, alcanzo_peon = 0;
	bool ini_arriba = false, ini_abajo = false;

	LimpiarMovimiento(tab);
	LlamarPieza(tab, pieza, *fila, *col, nomb_pieza, car_pieza, &car_color, modo_demo, &ini_arriba, &ini_abajo, primer_mov);
	printf("\n[=====] [ Turno de %s. ] [=====]\n", nomb_jug);
	MostrarTablero(tab);
	MostrarMensajeODS();

	ComprobarCoordenadas(tab, fila, col, false);

	if (strcmp(tab[*fila][*col], "(PB)") == 0 || strcmp(tab[*fila][*col], "(PN)") == 0) {
		alcanzo_peon = 1;
		(*puntos)++;
		printf("\n-> [ %s ha capturado un peon. ]\n", nomb_jug);
	}

	LimpiarMovimiento(tab);
	strcpy(tab[fila_aux][col_aux], " __ ");
	LlamarPieza(tab, pieza, *fila, *col, nomb_pieza, car_pieza, &car_color, modo_demo, &ini_arriba, &ini_abajo, primer_mov);
	LimpiarMovimiento(tab);
	MostrarTablero(tab);

	GuardarJugadaArchivo(nropartida, ced_jug, nomb_jug, nomb_pieza, *fila, *col, alcanzo_peon, *puntos);
}

static void IniciarJugs(char tab[][N][LONG_CAS], char nomb_jug[], short int pieza, short int *fila, short int *col, char nomb_pieza[], char *car_pieza, char *car_color, bool modo_demo, bool primer_mov) {
	printf("\n[ %s, donde desea iniciar? ]\n", nomb_jug);
	MostrarTablero(tab);
	ComprobarCoordenadas(tab, fila, col, primer_mov);
	NombrarPieza(pieza, nomb_pieza, car_pieza, modo_demo);
	snprintf(tab[*fila][*col], sizeof(tab[*fila][*col]), " %c%c ", *car_pieza, *car_color);
}

static void Jugada(int nropartida, char tab[][N][LONG_CAS], char ced_jug1[], char nomb_jug1[], char ced_jug2[], char nomb_jug2[], int pieza1, int pieza2, char nomb_color1[], char car_color1, char nomb_color2[], char car_color2, bool modo_demo) {
	char nomb_pieza1[8], car_pieza1, nomb_pieza2[8], car_pieza2;
	short int fila1, col1, fila2, col2, puntos1 = 0, puntos2 = 0;
	bool primer_mov = true, ciclo_juego = true;

	InicializarTablero(tab);
	IniciarJugs(tab, nomb_jug1, pieza1, &fila1, &col1, nomb_pieza1, &car_pieza1, &car_color1, modo_demo, primer_mov);
	IniciarJugs(tab, nomb_jug2, pieza2, &fila2, &col2, nomb_pieza2, &car_pieza2, &car_color2, modo_demo, primer_mov);
	PosRandomPeones(tab);
	MostrarTablero(tab);
	printf("[-[------[ E M P E Z A M O S ]------]\n\n");
	primer_mov = false;

	while (ciclo_juego == true) {
		printf("\n");
		MostrarDatosJugador(1, ced_jug1, nomb_jug1, nomb_color1, nomb_pieza1, puntos1);
		printf("\n");
		MostrarDatosJugador(2, ced_jug2, nomb_jug2, nomb_color2, nomb_pieza2, puntos2);
		Movimiento(tab, nropartida, ced_jug1, nomb_jug1, pieza1, &fila1, &col1, modo_demo, nomb_pieza1, &car_pieza1, car_color1, &puntos1, primer_mov);

		if (puntos1 == 5) {
			ciclo_juego = false;
			printf("+ [ ¡ GANADOR: %s ! ] +\n\n", nomb_jug1);
		} else {
			MostrarDatosJugador(1, ced_jug1, nomb_jug1, nomb_color1, nomb_pieza1, puntos1);
			printf("\n");
			MostrarDatosJugador(2, ced_jug2, nomb_jug2, nomb_color2, nomb_pieza2, puntos2);
			Movimiento(tab, nropartida, ced_jug2, nomb_jug2, pieza2, &fila2, &col2, modo_demo, nomb_pieza2, &car_pieza2, car_color2, &puntos2, primer_mov);

			if (puntos2 == 5) {
				ciclo_juego = false;
				printf("+ [ ¡ GANADOR: %s ! ] +\n\n", nomb_jug2);
			}
		}
	}
}

void Reto3_AccesoJuego(void) {
	char tab[N][N][LONG_CAS], nomb_color1[7], car_color1, nomb_color2[7], car_color2, cedulas[MAX_JUGS][10], nombres[MAX_JUGS][51], claves[MAX_JUGS][101];
	int cant, ultimo_mov, nropartida;
	short int pos_jug_1, pos_jug_2, pieza1, pieza2;
	bool ciclo_mov = true;

	FILE *f = fopen(RUTA_JUGADAS, "ab");

	if (f == NULL) {
		printf("[ERROR]: No se pudo abrir \"%s\".\n\n", RUTA_JUGADAS);
		return;
	} else {
		fclose(f);

		cant = CargarJugadoresArchivo(cedulas, nombres, claves);
		ultimo_mov = CargarUltimaPartidaArchivo();

		if (cant < 2) {
			printf("[ERROR]: Se requieren al menos 2 jugadores registrados en \"%s\" para jugar.\n\n", RUTA_JUGADORES);
		} else {
			printf("[===] [ ACCESO AL JUEGO ] [===]\n");
			pos_jug_1 = Acceso(cedulas, claves, cant, 1, -1);

			if (pos_jug_1 == -1) {
				printf("\n[ ACCESO DENEGADO ]: Se agotaron los intentos del Jugador 1.\n\n");
			} else {
				printf("\n[ - Bienvenido %s. - ]\n\n", nombres[pos_jug_1]);
				pos_jug_2 = Acceso(cedulas, claves, cant, 2, pos_jug_1);

				if (pos_jug_2 == -1) {
					printf("\n[ ACCESO DENEGADO ]: Se agotaron los intentos del jugador 2.\n\n");
				} else {
					printf("\n[ - Bienvenido %s. - ]\n\n", nombres[pos_jug_2]);
					nropartida = ++ultimo_mov;
					printf("\nNumero de partida generado: %i\n\n", nropartida);

					ElegirColor(nombres[pos_jug_1], nombres[pos_jug_2], nomb_color1, &car_color1, nomb_color2, &car_color2);

					printf("\n[======] [ %s ] [======]\n", nombres[pos_jug_1]);
					SeleccionarPieza(&pieza1, false, &ciclo_mov);

					printf("\n[======] [ %s ] [======]\n", nombres[pos_jug_2]);
					SeleccionarPieza(&pieza2, false, &ciclo_mov);

					srand(time(NULL));

					Jugada(nropartida, tab, cedulas[pos_jug_1], nombres[pos_jug_1], cedulas[pos_jug_2], nombres[pos_jug_2], pieza1, pieza2, nomb_color1, car_color1, nomb_color2, car_color2, false);
				}
			}
		}
	}
}
