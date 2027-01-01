#include "Header.h"

static int ClasificarCaracter(char c);
static int ValidarClave(const char *clave, int i, int *terr, int *tmay, int *tmin, int *tnum, int *tesp, int *trep);
static void RegistrarClave(char *claveOut, size_t tamout);
static void RegistrarLemas(char *lemaout, size_t tamout);
static void CargarEstados(int *cant_est);
static void RegistrarEstados(char *siglas_est, size_t tamsiglas, char *nomb_est, size_t tamnomb);
static int CedulaExiste(const char *cedula);

static int ClasificarCaracter(char c) {
	if (c >= 'A' && c <= 'Z') return 1;
	if (c >= 'a' && c <= 'z') return 2;
	if (c >= '0' && c <= '9') return 3;
	if (c == '*' || c == '.' || c == '-' || c == '_') return 4;
	return 0;
}

static int ValidarClave(const char *clave, int i, int *terr, int *tmay, int *tmin, int *tnum, int *tesp, int *trep) {
	if (clave[i] == '\0') return 1;

	switch (ClasificarCaracter(clave[i])) {
		case 0: *terr = 1; break;
		case 1: *tmay = 1; break;
		case 2: *tmin = 1; break;
		case 3: *tnum = 1; break;
		case 4: *tesp = 1; break;
	}

	if (i >= 2 && clave[i] == clave[i - 1] && clave[i] == clave[i - 2]) {
		*trep = 1;
	}
	return ValidarClave(clave, i + 1, terr, tmay, tmin, tnum, tesp, trep);
}

static void RegistrarClave(char *claveOut, size_t tamout) {
	char clave[128];
	int len, ferr, fmay, fmin, fnum, fesp, frep, ok;

	do {
		printf("\n[---------] [ REQUISITOS DE LA CLAVE] [---------]\n");
		printf("-> 6-10 caracteres | Max 2 iguales seguidos | Mayus, minus, digito y * . - _\n\n");
		printf("Ingrese su clave de seguridad: ");

		if (!LeerLinea(clave, sizeof(clave))) {
			printf("\n[ERROR]: Entrada demasiado larga.\n");
			ok = 0;
			continue;
		}

		len = (int)strlen(clave);
		ferr = fmay = fmin = fnum = fesp = frep = 0;
		if (len < 6 || len > 10) printf("[x] Longitud actual: %d (debe ser 6-10).\n", len);

		ValidarClave(clave, 0, &ferr, &fmay, &fmin, &fnum, &fesp, &frep);
		if (ferr)  printf("[x] Caracter no permitido.\n");
		if (!fmay) printf("[x] Falta mayuscula.\n");
		if (!fmin) printf("[x] Falta minuscula.\n");
		if (!fnum) printf("[x] Falta numero.\n");
		if (!fesp) printf("[x] Falta caracter especial (* . - _).\n");
		if (frep)  printf("[x] 3 o mas caracteres iguales seguidos.\n");

		ok = (len >= 6 && len <= 10 && !ferr && fmay && fmin && fnum && fesp && !frep);

		if (ok) {
			snprintf(claveOut, tamout, "%s", clave);
			printf("\n[-------] [ Clave validada con exito. ] [-------]\n\n");
		} else {
			printf("\n[ERROR]: Clave rechazada.\n");
		}
	} while (!ok);
}

static void RegistrarLemas(char tituloout[], size_t tamout) {
	printf("\n[---------------] [ LEMAS ODS ] [---------------]\n\n");
	for (short int i = 0; i < CANT_LEMAS; i++) printf("%s\n", ODS_CATALOGO[i].titulo);
	printf("\n");
	short int op = LeerRango("Escoja un titulo O.D.S. [1-17]: ", 1, CANT_LEMAS, "[ERROR]: Opcion invalida");
	snprintf(tituloout, tamout, "%s", ODS_CATALOGO[op - 1].titulo);
}

static void CargarEstados(int *cant_est) {
	const char *siglas[CANT_ESTADOS] = {
		"AMA","ANZ","APU","ARA","BAR","BOL","CAR","COJ","DAM","DC",
		"DF","FAL","GUA","LAG","LAR","MER","MIR","MON","NE","POR",
		"SUC","TAC","TRU","YAR","ZUL"
	};

	const char *nombres[CANT_ESTADOS] = {
		"Amazonas","Anzoategui","Apure","Aragua","Barinas","Bolivar",
		"Carabobo","Cojedes","Delta Amacuro","Distrito Capital",
		"Dependencias Federales","Falcon","Guarico","La Guaira","Lara",
		"Merida","Miranda","Monagas","Nueva Esparta","Portuguesa",
		"Sucre","Tachira","Trujillo","Yaracuy","Zulia"
	};

	FILE *f = fopen(RUTA_ESTADOS, "rb");
	if (f) {
		Estado tmp;
		int n = 0;
		while (fread(&tmp, sizeof(Estado), 1, f) == 1) n++;
		fclose(f);
		if (n == CANT_ESTADOS) {
			*cant_est = CANT_ESTADOS;
			return;
		}
	}

	f = fopen(RUTA_ESTADOS, "wb");
	if (!f) {
		*cant_est = 0;
		printf("\n[ERROR]: No se pudo crear %s.\n", RUTA_ESTADOS);
		return;
	}

	for (int i = 0; i < CANT_ESTADOS; i++) {
		Estado reg;
		snprintf(reg.siglas, sizeof(reg.siglas), "%s", siglas[i]);
		snprintf(reg.nombre, sizeof(reg.nombre), "%s", nombres[i]);
		fwrite(&reg, sizeof(Estado), 1, f);
	}
	fclose(f);
	*cant_est = CANT_ESTADOS;
}

static void RegistrarEstados(char *siglas_est, size_t tamsiglas, char *nomb_est, size_t tamnomb) {
	int cant = 0;
	CargarEstados(&cant);

	if (cant <= 0) {
		siglas_est[0] = nomb_est[0] = '\0';
		return;
	}

	FILE *f = fopen(RUTA_ESTADOS, "rb");

	if (!f) return;

	Estado estados[CANT_ESTADOS];
	int n = (int)fread(estados, sizeof(Estado), CANT_ESTADOS, f);
	fclose(f);

	printf("\n[----------] [ ESTADOS DE VENEZUELA ] [----------]\n\n");

	for (int i = 0; i < n; i++) {
		printf("%2d) %-3s - %s\n", i + 1, estados[i].siglas, estados[i].nombre);
	}

	printf("\n");
	int op = LeerRango("Seleccione su estado: ", 1, n, "[ERROR]: Opcion invalida");
	snprintf(siglas_est, tamsiglas, "%s", estados[op - 1].siglas);
	snprintf(nomb_est, tamnomb, "%s", estados[op - 1].nombre);
	printf("\n[----] [Estado seleccionado: %s - %s] [----]\n", siglas_est, nomb_est);
}

static int CedulaExiste(const char *cedula) {
	FILE *f = fopen(RUTA_JUGADORES, "rb");
	if (!f) return 0;
	Jugador aux;
	int existe = 0;
	while (fread(&aux, sizeof(Jugador), 1, f) == 1) {
		if (strcmp(cedula, aux.cedula) == 0) {
			existe = 1;
			break;
		}
	}
	fclose(f);
	return existe;
}

void Reto1_Registro(void) {
	Jugador reg;
	char buf[160], resp;
	int ok, i;

	FILE *f = fopen(RUTA_JUGADORES, "ab");
	if (f) fclose(f);

	do {
		printf("\n[------] [ REGISTRO DE JUGADOR ] [------]\n");
		do {
			printf("\nIngrese su cedula: ");
			ok = LeerLinea(buf, sizeof(buf)) && strlen(buf) >= 7 && strlen(buf) <= 8;
			for (i = 0; ok && buf[i]; i++) {
				if (!isdigit((unsigned char)buf[i])) ok = 0;
			}
			if (ok && CedulaExiste(buf)) ok = 0;
			if (!ok) printf("\n[ERROR]: Cedula invalida o ya registrada.\n");
		} while (!ok);
		snprintf(reg.cedula, sizeof(reg.cedula), "%s", buf);

		do {
			printf("Ingrese su nombre completo: ");
			ok = LeerLinea(buf, sizeof(buf)) && strlen(buf) >= 1 && strlen(buf) <= 50;
			for (i = 0; ok && buf[i]; i++) {
				unsigned char c = (unsigned char)buf[i];
				if (!isalpha(c) && c != ' ') ok = 0;
			}
			if (!ok) printf("\n[ERROR]: Nombre invalido.\n\n");
		} while (!ok);
		snprintf(reg.nombre, sizeof(reg.nombre), "%s", buf);

		do {
			printf("Ingrese su fecha de nacimiento [DD-MM-AAAA]: ");
			ok = LeerLinea(buf, sizeof(buf)) && ValidarFecha(buf);
			if (!ok) printf("\n[ERROR]: Fecha invalida.\n\n");
		} while (!ok);
		snprintf(reg.fecha, sizeof(reg.fecha), "%s", buf);

		RegistrarClave(reg.clave, sizeof(reg.clave));

		do {
			printf("Ingrese su correo electronico: ");
			ok = LeerLinea(buf, sizeof(buf)) && strlen(buf) >= 3 && strlen(buf) <= 80 && BuscarSubcadena(buf, "@");
			if (!ok) printf("\n[ERROR]: Correo invalido.\n\n");
		} while (!ok);
		snprintf(reg.correo, sizeof(reg.correo), "%s", buf);

		RegistrarEstados(reg.siglas_est, sizeof(reg.siglas_est), reg.nomb_est, sizeof(reg.nomb_est));
		RegistrarLemas(reg.lema_ods, sizeof(reg.lema_ods));

		f = fopen(RUTA_JUGADORES, "ab");
		if (f) {
			fwrite(&reg, sizeof(Jugador), 1, f);
			fclose(f);
			printf("\n{----{ Jugador registrado en \"%s\" }----}\n", RUTA_JUGADORES);
		} else {
			printf("\n[ERROR]: No se pudo guardar en \"%s\".\n", RUTA_JUGADORES);
		}

		do {
			printf("\n¿Desea ingresar otro jugador? [S/N]: ");
			resp = '\0';
			char extra;

			if (LeerLinea(buf, sizeof(buf)) && sscanf(buf, " %c %c", &resp, &extra) == 1) {
				resp = (char)toupper((unsigned char)resp);
			}

			if (resp != 'S' && resp != 'N') {
				printf("\n[ERROR]: Respuesta invalida.\n");
			}
		} while (resp != 'S' && resp != 'N');
		printf("\n");
	} while (resp == 'S');
}
