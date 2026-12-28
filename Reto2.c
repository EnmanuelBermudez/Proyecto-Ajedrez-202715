#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "Header.h"

static void DemostracionPiezas(char tab[N][N][LONG_CAS]);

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

bool ColocarMarcas(char tab[][N][LONG_CAS], short int m, int n, char car_color) {
		bool limite;
		if (strcmp(tab[m][n], " __ ") == 0) {
				strcpy(tab[m][n], "  X ");
				limite = false;
		} else {
				if (strcmp(tab[m][n], " PB ") == 0 && car_color == 'N') {
						strcpy(tab[m][n], "(PB)");
				} else if (strcmp(tab[m][n], " PN ") == 0 && car_color == 'B') {
						strcpy(tab[m][n], "(PN)");
				}
				limite = true;
		}
		return limite;
}

void ColocarPieza(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo) {
	tab[i][j][0] = '\0';

	if (modo_demo == true) {
			snprintf(tab[i][j], sizeof(tab[i][j]), "  %c ", car_pieza);
	} else {
			snprintf(tab[i][j], sizeof(tab[i][j]), " %c%c ", car_pieza, car_color);
	}
}

void MovRectos(char tab[][N][LONG_CAS], short int i, short int j, char car_color) {
	bool limite;
	int avance;

	limite = false;
	avance = 1;

	while (limite == false && (i - avance >= 0)) {
		limite = ColocarMarcas(tab, i - avance, j, car_color);
		avance++;
	}

	limite = false;
	avance = 1;

	while (limite == false && (i + avance < N)) {
		limite = ColocarMarcas(tab, i + avance, j, car_color);
		avance++;
	}


	limite = false;
	avance = 1;

	while (limite == false && (j - avance >= 0)) {
		limite = ColocarMarcas(tab, i, j - avance, car_color);
		avance++;
	}

	limite = false;
	avance = 1;

	while (limite == false && (j + avance < N)) {
		limite = ColocarMarcas(tab, i, j + avance, car_color);
		avance++;
	}
}

void MovDiagonales(char tab[][N][LONG_CAS], short int i, short int j, char car_color) {
		bool limite;
		short int avance;

		limite = false;
		avance = 1;

		while (limite == false && (i - avance >= 0 && j - avance >= 0)) {
			limite = ColocarMarcas(tab, i - avance, j - avance, car_color);
			avance++;
		}


		limite = false;
		avance = 1;

		while (limite == false && (i - avance >= 0 && j + avance < N)) {
			limite = ColocarMarcas(tab, i - avance, j + avance, car_color);
			avance++;
		}


		limite = false;
		avance = 1;

		while (limite == false && (i + avance < N && j - avance >= 0)) {
			limite = ColocarMarcas(tab, i + avance, j - avance, car_color);
			avance++;
		}

		limite = false;
		avance = 1;

		while (limite == false && (i + avance < N && j + avance < N)) {
			limite = ColocarMarcas(tab, i + avance, j + avance, car_color);
			avance++;
		}
}

void Peon (char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo, bool *ini_arriba, bool *ini_abajo, bool primer_mov) {
	ColocarPieza(tab, i, j, car_pieza, car_color, modo_demo);

	const short int PM = N / 2;

	if (primer_mov == true ) {
		if(i < PM) {
			*ini_arriba = true;
			*ini_abajo = false;
		} else {
			*ini_arriba = false;
			*ini_abajo = true;
		}
	}

	if(*ini_arriba == true) {
		if (i < N) {
			ColocarMarcas(tab, i + 1, j, car_color);

			if (primer_mov == true) {
				ColocarMarcas(tab, i + 2, j, car_color);
			}

			if (j > 0) {
				if (strcmp(tab[i + 1][j - 1]," __ ") == 0) {
					strcpy(tab[i + 1][j - 1],"  C ");
				}
			}

			if (j < N - 1) {
				if (strcmp(tab[i + 1][j + 1]," __ ") == 0) {
					strcpy(tab[i + 1][j + 1],"  C ");
				}
			}
		}
	}

	if(*ini_abajo == true) {
		if (i > 0) {
			ColocarMarcas(tab, i - 1, j, car_color);

			if (primer_mov == true) {
				ColocarMarcas(tab, i - 2, j, car_color);
			}

			if (j > 0) {
				if(strcmp(tab[i - 1][j - 1], " __ ") == 0) {
					strcpy(tab[i - 1][j - 1],"  C ");
				}
			}

			if (j < N - 1) {
				if(strcmp(tab[i - 1][j + 1], " __ ") == 0) {
					strcpy(tab[i - 1][j + 1],"  C ");
				}
			}
		}
	}
}

void Alfil(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo) {
	ColocarPieza(tab, i, j, car_pieza, car_color, modo_demo);
	MovDiagonales(tab, i, j, car_color);
}

void Torre(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo) {
	ColocarPieza(tab, i, j, car_pieza, car_color, modo_demo);
	MovRectos(tab, i, j, car_color);
}

void Caballo(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo) {
	short int m, n;

	ColocarPieza(tab, i, j, car_pieza, car_color, modo_demo);

	const short int saltofila[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
	const short int saltocol[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

	for (short int k = 0; k < 8; k++) {
		m = i + saltofila[k];
		n = j + saltocol[k];
		if (m >= 0 && m < 8 && n >= 0 && n < 8) {
			ColocarMarcas(tab, m, n, car_color);
		}
	}
}

void Dama(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo) {
	ColocarPieza(tab, i, j, car_pieza, car_color, modo_demo);
	MovRectos(tab, i, j, car_color);
	MovDiagonales(tab, i, j, car_color);
}

void Rey(char tab[][N][LONG_CAS], short int i, short int j, char car_pieza, char car_color, bool modo_demo) {
	ColocarPieza(tab, i, j, car_pieza, car_color, modo_demo);

	for (short int m = i - 1; m <= i + 1; m++) {
		for (short int n = j - 1; n <= j + 1; n++) {
			if ((m != i || n != j) && (m >= 0 && m < N) && (n >= 0 && n < N)) {
				ColocarMarcas(tab, m, n, car_color);
			}
		}
	}
}

void ComprobarCoordenadas(char tab[][N][LONG_CAS], short int *i, short int *j, bool primer_mov) {
	do {
		*i = LeerRango("\nIngrese la fila donde desee colocar su pieza: ", 1, 8, "[ERROR]: Fila Invalida");
		*j = LeerRango("Ingrese la columna donde desee colocar su pieza: ", 1, 8, "[ERROR]: Fila Invalida");
		(*i)--;
		(*j)--;

		if (primer_mov == false && strcmp(tab[*i][*j], "  X ") != 0 && strcmp(tab[*i][*j], "(PB)") != 0 && strcmp(tab[*i][*j], "(PN)") != 0) {
			printf("\n[ERROR]: Posición colocada no posible.\n");
		}
	} while (primer_mov == false && strcmp(tab[*i][*j], "  X ") != 0 && strcmp(tab[*i][*j], "(PB)") != 0 && strcmp(tab[*i][*j], "(PN)") != 0);
}

void NombrarPieza(short int pieza, char nomb_pieza[], char *car_pieza, bool modo_demo) {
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

	if(modo_demo == true) {
		switch (pieza) {
			case 5:
				strcpy(nomb_pieza, "Rey");
				*car_pieza = 'R';
				break;

			case 6:
				strcpy(nomb_pieza, "Peon");
				*car_pieza = 'P';
				break;
		}
	}
}

void LlamarPieza(char tab[][N][LONG_CAS], short int pieza, int i, int j, char nomb_pieza[], char *car_pieza, char *car_color, bool modo_demo, bool *ini_arriba, bool *ini_abajo, bool primer_mov) {
	NombrarPieza(pieza, nomb_pieza, car_pieza, modo_demo);

	switch (pieza) {
		case 1:
			Torre(tab, i, j, *car_pieza, *car_color, modo_demo);
			break;

		case 2:
			Alfil(tab, i, j, *car_pieza, *car_color, modo_demo);
			break;

		case 3:
			Caballo(tab, i, j, *car_pieza, *car_color, modo_demo);
			break;

		case 4:
			Dama(tab, i, j, *car_pieza, *car_color, modo_demo);
			break;
	}

	if (modo_demo == true) {
		switch (pieza) {
			case 5:
				Rey(tab, i, j, *car_pieza, *car_color, modo_demo);
				break;

			case 6:
				Peon(tab, i, j, *car_pieza, *car_color, modo_demo, ini_arriba, ini_abajo, primer_mov);
				break;
		}
	}
}

void SeleccionarPieza(short int *pieza, bool modo_demo, bool *ciclo_mov) {
	printf("\n[-----------] [ PIEZAS DE AJEDREZ ] [-----------]\n\n");
	printf("1) Torre.\n");
	printf("2) Alfil.\n");
	printf("3) Caballo.\n");
	printf("4) Dama.\n");

	if (modo_demo == true) {
		printf("5) Rey.\n");
		printf("6) Peón.\n");
		printf("0) Salir.\n\n");

		*pieza = LeerRango("Escoja la pieza que desee probar [Ingresando su numero correspondiente.]: ", 0, 6, "[ERROR]: Opción invalida");

		if (*pieza == 7) {
			*ciclo_mov = false;
			printf("\n");
		}
	} else {
		*pieza = LeerRango("Escoja la pieza que desee probar [Ingresando su numero correspondiente.]: ", 1, 4, "[ERROR]: Opción invalida");
	}
}

static void DemostracionPiezas(char tab[N][N][LONG_CAS]) {
	short int pieza, eleccion, i = 0, j = 0;
	char nomb_pieza[9], car_pieza, car_color = '\0';
	bool modo_demo = true, ciclo_mov = true, mostrar_opciones = true, ini_arriba = false, ini_abajo = false, primer_mov = true;

	while (ciclo_mov == true) {
		if (mostrar_opciones == true) {
			SeleccionarPieza(&pieza, 1, &ciclo_mov);
		}

		if (ciclo_mov == true) {
			ComprobarCoordenadas(tab, &i, &j, primer_mov);
			mostrar_opciones = 0;
			InicializarTablero(tab);
			LlamarPieza(tab, pieza, i, j, nomb_pieza, &car_pieza, &car_color, modo_demo, &ini_arriba, &ini_abajo, primer_mov);
			primer_mov = false;
			MostrarTablero(tab);

			printf("[-----------] [ ¿Qué desea hacer?] [-----------]\n\n");
			printf("[1]: Probar otra pieza.\n");
			printf("[2]: Mover la pieza actual a otra posición.\n");
			printf("[0]: Salir.\n\n");
			eleccion = LeerRango("Escoja la opción que va a realizar: ", 0, 2, "[ERROR]: Opción invalida");

			switch(eleccion) {
				case 1:
					mostrar_opciones = 1;
					primer_mov = 1;
					break;

				case 0:
					ciclo_mov = false;
					break;
			}
		}
	}
}

void Reto2_MovimientosBasicos(void) {
	FILE *f = fopen(RUTA_JUGADORES,"rb");

	if(f == NULL) {
		printf("[ERROR]: No se pudo abrir el archivo.\n");
		return;
	} else {
		Jugador reg_jugadores;
		char ced_jug[20], clave_jug[20];
		char tab[N][N][LONG_CAS];
		short int pieza=0;
		int verificacion;
		printf("[-----------] [ INICIO DE SESIÓN ] [-----------]\n");
		printf("\n");

		do {
			verificacion=0;
			printf("Ingrese su cedula: ");
			scanf("%s",ced_jug);

			printf("Ingrese su clave de seguridad: ");
			scanf("%s",clave_jug);

			DrenarLinea();
			rewind(f);

			while(fread(&reg_jugadores, sizeof(Jugador), 1, f) == 1) {
				if(strcmp(ced_jug, reg_jugadores.cedula) == 0 && strcmp(clave_jug, reg_jugadores.clave) == 0) {
					verificacion = 1;
				}
			}

			if (verificacion == false) {
				printf("[ERROR]: Cedula o clave invalida. Intente nuevamente.\n");
			}
		} while (verificacion == false);
		fclose(f);
		DemostracionPiezas(tab);
	}
}
