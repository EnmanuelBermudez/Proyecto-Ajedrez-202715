#include "Header.h"

void DrenarLinea(void) {
	int c;
	while ((c = getchar()) != '\n' && c != EOF) {}
}

short int LeerLinea(char *dest, size_t tam) {
	if (tam == 0 || !fgets(dest, (int)tam, stdin)) return 0;

	size_t len = strlen(dest);

	if (len > 0 && dest[len - 1] == '\n') {
		dest[len - 1] = '\0';
		return 1;
	}

	DrenarLinea();
	return 0;
}

short int LeerRango(const char prompt[], short int minval, short int maxval, char errmsg[]) {
	char buf[32], extra;
	int val;
	bool verif;
	verif = False;
	do {
		printf("%s", prompt);
		if (LeerLinea(buf, sizeof(buf)) && sscanf(buf, " %d %c", &val, &extra) == 1 && val >= minval && val <= maxval) {
			verif = true;
		} else {
			printf("\n%s, debe estar entre %d y %d.\n\n", errmsg, minval, maxval);
		}
	} while (verif == false);

	return val;
}

int BuscarSubcadena(const char *cad, const char *subcad) {
	return (strstr(cad, subcad) != NULL) ? 1 : 0;
}

static int EsBisiesto(int anio) {
	return (anio % 4 == 0 && (anio % 100 != 0 || anio % 400 == 0));
}

static int ValidarFecha(const char *fecha) {
	if (strlen(fecha) != 10) return 0;
	for (int i = 0; i < 10; i++) {
		if ((i == 2 || i == 5) ? (fecha[i] != '-') : !isdigit((unsigned char)fecha[i])) return 0;
	}
	int dia = (fecha[0] - '0') * 10 + (fecha[1] - '0');
	int mes = (fecha[3] - '0') * 10 + (fecha[4] - '0');
	int anio = atoi(fecha + 6);
	if (anio < 1910 || anio > 2027 || mes < 1 || mes > 12) return 0;

	int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if (mes == 2 && EsBisiesto(anio)) dias[1] = 29;
	return dia >= 1 && dia <= dias[mes - 1];
}

void AMayusculas(char *cad) {
    for (int i = 0; cad[i] != '\0'; i++) {
        cad[i] = (char)toupper((unsigned char)cad[i]);
    }
}

void ObtenerFechaHora(char *fecha, size_t tamF, char *hora, size_t tamH) {
    time_t ahora = time(NULL);
    struct tm *tmInfo = localtime(&ahora);
    if (tmInfo) {
        strftime(fecha, tamF, "%d-%m-%Y", tmInfo);
        strftime(hora, tamH, "%H:%M:%S", tmInfo);
    } else {
        snprintf(fecha, tamF, "00-00-0000");
        snprintf(hora, tamH, "00:00:00");
    }
}
