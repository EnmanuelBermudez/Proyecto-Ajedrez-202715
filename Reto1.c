#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define RUTA_JUGADORES "Jugadores.bin"
#define RUTA_ESTADOS   "Estados.bin"
#define CANT_ESTADOS   25
#define CANT_LEMAS     17

typedef struct {
    char cedula[9];
    char nombre[51];
    char fecha[11];
    char clave[101];
    char correo[81];
    char siglas_est[4];
    char nomb_est[26];
    char lema_ods[51];
} Jugador;

typedef struct {
    char siglas[4];
    char nombre[26];
} Estado;

// Drena el resto de la línea si excedió el tamaño del buffer
static void drenarLinea(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// Lee una línea sin '\n'; devuelve 1 si cupo completa, 0 si hubo truncamiento o EOF
static int leerLinea(char *dest, size_t tam) {
    if (tam == 0 || !fgets(dest, (int)tam, stdin)) return 0;
    size_t len = strlen(dest);
    if (len > 0 && dest[len - 1] == '\n') {
        dest[len - 1] = '\0';
        return 1;
    }
    drenarLinea();
    return 0;
}

static int leerEnteroRango(const char *prompt, int minVal, int maxVal, const char *errMsg) {
    char buf[32], extra;
    int val;
    while (1) { // Bucle hasta que se ingrese un valor válido
        printf("%s", prompt);
        if (leerLinea(buf, sizeof(buf)) && sscanf(buf, " %d %c", &val, &extra) == 1 &&
            val >= minVal && val <= maxVal) {
            return val;
        }
        printf("\n%s, debe estar entre %d y %d.\n\n", errMsg, minVal, maxVal);
    }
}

int buscarSubcadena(const char *cad, const char *subcad) {
    return (strstr(cad, subcad) != NULL) ? 1 : 0;
}

int clasificarCaracter(char c) {
    if (c >= 'A' && c <= 'Z') return 1;
    if (c >= 'a' && c <= 'z') return 2;
    if (c >= '0' && c <= '9') return 3;
    if (c == '*' || c == '.' || c == '-' || c == '_') return 4;
    return 0;
}

// Evaluacion recursiva de composicion y repeticion de clave
int validarClave(const char *clave, int i, int *terr, int *tmay, int *tmin,
                 int *tnum, int *tesp, int *trep) {
    if (clave[i] == '\0') return 1;

    switch (clasificarCaracter(clave[i])) {
        case 0: *terr = 1; break;
        case 1: *tmay = 1; break;
        case 2: *tmin = 1; break;
        case 3: *tnum = 1; break;
        case 4: *tesp = 1; break;
    }
    if (i >= 2 && clave[i] == clave[i - 1] && clave[i] == clave[i - 2]) {
        *trep = 1;
    }
    return validarClave(clave, i + 1, terr, tmay, tmin, tnum, tesp, trep);
}

void registrarClave(char *claveOut, size_t tamOut) {
    char clave[128];
    int len, ferr, fmay, fmin, fnum, fesp, frep, ok;

    do {
        printf("\n---- REQUISITOS DE LA CLAVE ----\n");
        printf("6-10 caracteres | Max 2 iguales seguidos | Mayus, minus, digito y * . - _\n");
        printf("Ingrese su clave de seguridad: ");

        if (!leerLinea(clave, sizeof(clave))) {
            printf("\n[ERROR]: Entrada demasiado larga.\n");
            ok = 0;
            continue;
        }

        len = (int)strlen(clave);
        ferr = fmay = fmin = fnum = fesp = frep = 0;
        if (len < 6 || len > 10) printf("[x] Longitud actual: %d (debe ser 6-10).\n", len);

        validarClave(clave, 0, &ferr, &fmay, &fmin, &fnum, &fesp, &frep);
        if (ferr)  printf("[x] Caracter no permitido.\n");
        if (!fmay) printf("[x] Falta mayuscula.\n");
        if (!fmin) printf("[x] Falta minuscula.\n");
        if (!fnum) printf("[x] Falta numero.\n");
        if (!fesp) printf("[x] Falta caracter especial (* . - _).\n");
        if (frep)  printf("[x] 3 o mas caracteres iguales seguidos.\n");

        ok = (len >= 6 && len <= 10 && !ferr && fmay && fmin && fnum && fesp && !frep);
        if (ok) {
            snprintf(claveOut, tamOut, "%s", clave);
            printf("\nClave validada con exito.\n");
        } else {
            printf("\n[ERROR]: Clave rechazada.\n");
        }
    } while (!ok);
}

void cargarLemas(const char *lemas[CANT_LEMAS]) {
    lemas[0]  = "1) Fin de la Pobreza.";
    lemas[1]  = "2) Hambre cero.";
    lemas[2]  = "3) Salud y bienestar.";
    lemas[3]  = "4) Educacion de calidad.";
    lemas[4]  = "5) Igualdad de genero.";
    lemas[5]  = "6) Agua limpia y saneamiento.";
    lemas[6]  = "7) Energia asequible y no contaminante.";
    lemas[7]  = "8) Trabajo decente y crecimiento economico.";
    lemas[8]  = "9) Industria, innovacion e infraestructura.";
    lemas[9]  = "10) Reduccion de las desigualdades.";
    lemas[10] = "11) Ciudades y comunidades sostenibles.";
    lemas[11] = "12) Produccion y consumo responsables.";
    lemas[12] = "13) Accion por el clima.";
    lemas[13] = "14) Vida submarina.";
    lemas[14] = "15) Vida de ecosistemas terrestres.";
    lemas[15] = "16) Paz, justicia e instituciones solidas.";
    lemas[16] = "17) Alianzas para lograr los objetivos.";
}

void registrarLemas(char *lemaOut, size_t tamOut) {
    const char *lemas[CANT_LEMAS];
    cargarLemas(lemas);

    printf("\n---- LEMAS ODS ----\n");
    for (int i = 0; i < CANT_LEMAS; i++) printf("%s\n", lemas[i]);
    int op = leerEnteroRango("Escoja un lema ODS [1-17]: ", 1, CANT_LEMAS, "[ERROR]: Opcion invalida");
    snprintf(lemaOut, tamOut, "%s", lemas[op - 1]);
}

void cargarEstados(int *cant_est) {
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

    // Reutiliza Estados.bin si ya tiene los 25 registros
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

void registrarEstados(char *siglas_est, size_t tamSiglas, char *nomb_est, size_t tamNomb) {
    int cant = 0;
    cargarEstados(&cant);
    if (cant <= 0) {
        siglas_est[0] = nomb_est[0] = '\0';
        return;
    }

    FILE *f = fopen(RUTA_ESTADOS, "rb");
    if (!f) return;

    Estado estados[CANT_ESTADOS];
    int n = (int)fread(estados, sizeof(Estado), CANT_ESTADOS, f);
    fclose(f);

    printf("\n---- ESTADOS DE VENEZUELA ----\n");
    for (int i = 0; i < n; i++) printf("%2d) %-3s - %s\n", i + 1, estados[i].siglas, estados[i].nombre);

    int op = leerEnteroRango("Seleccione su estado: ", 1, n, "[ERROR]: Opcion invalida");
    snprintf(siglas_est, tamSiglas, "%s", estados[op - 1].siglas);
    snprintf(nomb_est, tamNomb, "%s", estados[op - 1].nombre);
    printf("\n---- Estado seleccionado: %s - %s ----\n", siglas_est, nomb_est);
}

static int esBisiesto(int anio) {
    return (anio % 4 == 0 && (anio % 100 != 0 || anio % 400 == 0));
}

int validarFecha(const char *fecha) {
    if (strlen(fecha) != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if ((i == 2 || i == 5) ? (fecha[i] != '-') : !isdigit((unsigned char)fecha[i])) return 0;
    }
    int dia = (fecha[0] - '0') * 10 + (fecha[1] - '0');
    int mes = (fecha[3] - '0') * 10 + (fecha[4] - '0');
    int anio = atoi(fecha + 6);
    if (anio < 1910 || anio > 2027 || mes < 1 || mes > 12) return 0; // Rango posible de años y meses

    int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && esBisiesto(anio)) dias[1] = 29;
    return dia >= 1 && dia <= dias[mes - 1];
}

static int cedulaExiste(const char *cedula) {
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
        // Cedula (1 a 8 digitos, unica)
        do {
            printf("\n---- REGISTRO DE JUGADOR ----\n");
            printf("\nIngrese su cedula: ");
            ok = leerLinea(buf, sizeof(buf)) && strlen(buf) >= 1 && strlen(buf) <= 8;
            for (i = 0; ok && buf[i]; i++) {
                if (!isdigit((unsigned char)buf[i])) ok = 0;
            }
            if (ok && cedulaExiste(buf)) ok = 0;
            if (!ok) printf("[ERROR]: Cedula invalida o ya registrada.\n");
        } while (!ok);
        snprintf(reg.cedula, sizeof(reg.cedula), "%s", buf);

        // Nombre (letras y espacios)
        do {
            printf("Ingrese su nombre completo: ");
            ok = leerLinea(buf, sizeof(buf)) && strlen(buf) >= 1 && strlen(buf) <= 50;
            for (i = 0; ok && buf[i]; i++) {
                unsigned char c = (unsigned char)buf[i];
                if (!isalpha(c) && c != ' ') ok = 0;
            }
            if (!ok) printf("[ERROR]: Nombre invalido.\n");
        } while (!ok);
        snprintf(reg.nombre, sizeof(reg.nombre), "%s", buf);

        // Fecha DD-MM-AAAA
        do {
            printf("Ingrese su fecha de nacimiento [DD-MM-AAAA]: ");
            ok = leerLinea(buf, sizeof(buf)) && validarFecha(buf);
            if (!ok) printf("[ERROR]: Fecha invalida.\n");
        } while (!ok);
        snprintf(reg.fecha, sizeof(reg.fecha), "%s", buf);

        // Clave, correo, estado y lema ODS
        registrarClave(reg.clave, sizeof(reg.clave));

        do {
            printf("Ingrese su correo electronico: ");
            ok = leerLinea(buf, sizeof(buf)) && strlen(buf) <= 80 && buscarSubcadena(buf, "@");
            if (!ok) printf("[ERROR]: Correo invalido.\n");
        } while (!ok);
        snprintf(reg.correo, sizeof(reg.correo), "%s", buf);

        registrarEstados(reg.siglas_est, sizeof(reg.siglas_est), reg.nomb_est, sizeof(reg.nomb_est));
        registrarLemas(reg.lema_ods, sizeof(reg.lema_ods));

        // Guardar en Jugadores.bin
        f = fopen(RUTA_JUGADORES, "ab");
        if (f) {
            fwrite(&reg, sizeof(Jugador), 1, f);
            fclose(f);
            printf("\n---- Jugador registrado en %s ----\n", RUTA_JUGADORES);
        } else {
            printf("\n[ERROR]: No se pudo guardar en %s.\n", RUTA_JUGADORES);
        }

        // Continuar o salir
        do {
            printf("\n¿Desea ingresar otro jugador? [S/N]: ");
            resp = '\0';
            char extra;
            if (leerLinea(buf, sizeof(buf)) && sscanf(buf, " %c %c", &resp, &extra) == 1) {
                resp = (char)toupper((unsigned char)resp);
            }
            if (resp != 'S' && resp != 'N') printf("[ERROR]: Respuesta invalida.\n");
        } while (resp != 'S' && resp != 'N');

    } while (resp == 'S');
}

int main(void) {
    Reto1_Registro();
    return 0;
}