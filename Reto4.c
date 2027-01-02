#include "Header.h"

#define RUTA_TOP_GENERAL "Top10_General.txt"
#define RUTA_TOP_ESTADO  "Top10_Estado.txt"

typedef struct {
    char cedula[10];
    char nombre[51];
    char fecha[11];
    char correo[81];
    char siglas_est[4];
    char lema_ods[51];
    int puntaje;
} JugadorConsulta;

// Carga jugadores desde Jugadores.bin
static int CargarJugadores(JugadorConsulta arr[], int maxjug) {
    FILE *f = fopen(RUTA_JUGADORES, "rb");
    if (!f) return 0;

    Jugador reg;
    int n = 0;
    while (n < maxjug && fread(&reg, sizeof(Jugador), 1, f) == 1) {
        snprintf(arr[n].cedula, sizeof(arr[n].cedula), "%s", reg.cedula);
        snprintf(arr[n].nombre, sizeof(arr[n].nombre), "%s", reg.nombre);
        snprintf(arr[n].fecha, sizeof(arr[n].fecha), "%s", reg.fecha);
        snprintf(arr[n].correo, sizeof(arr[n].correo), "%s", reg.correo);
        snprintf(arr[n].siglas_est, sizeof(arr[n].siglas_est), "%s", reg.siglas_est);
        snprintf(arr[n].lema_ods, sizeof(arr[n].lema_ods), "%s", reg.lema_ods);
        arr[n].puntaje = 0;
        n++;
    }
    fclose(f);
    return n;
}

// Ordena por cédula (selección) para habilitar búsqueda binaria
static void OrdenarPorCedula(JugadorConsulta arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (strcmp(arr[j].cedula, arr[min].cedula) < 0) {
                min = j;
            }
        }
        if (min != i) {
            JugadorConsulta tmp = arr[i];
            arr[i] = arr[min];
            arr[min] = tmp;
        }
    }
}

// Devuelve índice >= 0 si existe, o -1 si no está
static int BusquedaBinaria(const JugadorConsulta arr[], int n, const char *ced) {
    int izq = 0, der = n - 1;
    while (izq <= der) {
        int medio = izq + (der - izq) / 2;
        int cmp = strcmp(arr[medio].cedula, ced);
        if (cmp == 0) return medio;
        if (cmp < 0) izq = medio + 1;
        else der = medio - 1;
    }
    return -1;
}

// Acumula peones alcanzados (alcanzopeon) desde Jugadas.bin en una sola pasada
static void AcumularPuntajes(JugadorConsulta arr[], int n) {
    FILE *f = fopen(RUTA_JUGADAS, "rb");
    if (!f) return;
    RegistroJugada rja;
    while (fread(&rja, sizeof(RegistroJugada), 1, f) == 1) {
        int pos = BusquedaBinaria(arr, n, rja.cedula);
        if (pos >= 0) {
            arr[pos].puntaje += rja.alcanzopeon;
        }
    }
    fclose(f);
}

// Inserción directa descendente por puntaje
static void OrdenarTopDesc(JugadorConsulta arr[], int n) {
    for (int i = 1; i < n; i++) {
        JugadorConsulta clave = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].puntaje < clave.puntaje) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = clave;
    }
}

static void BuscarEstado(FILE *f, const char siglas_est[], char nomb_est[]) {
    Estado estados;
    nomb_est[0] = '\0';

    rewind(f);

    while (fread(&estados, sizeof(Estado), 1, f) == 1 && nomb_est[0] == '\0') {
        if (strcmp(estados.siglas, siglas_est) == 0) {
            strcpy(nomb_est, estados.nombre);
        }
    }
}

static void ConsultarJugador(const JugadorConsulta arr[], int n, FILE *f) {
    if (n == 0) {
        printf("[AVISO]: No hay jugadores cargados en %s.\n", RUTA_JUGADORES);
        return;
    }
    char ced[32];
    for (;;) {
        printf("\nCedula a buscar (0 para volver): ");
        if (!LeerLinea(ced, sizeof(ced))) continue;
        if (strcmp(ced, "0") == 0) break;

        int pos = BusquedaBinaria(arr, n, ced);
        if (pos < 0) {
            printf("No existe jugador con cedula %s.\n", ced);
        } else {
            char nomb_est[26];
            BuscarEstado(f, arr[pos].siglas_est, nomb_est);

            printf("\n---- DATOS DEL JUGADOR ----\n");
            printf("Cedula: %s\nNombre: %s\nFecha: %s\nCorreo: %s\nEstado: %s (%s)\nLema: %s\nPuntaje total: %d\n",
                   arr[pos].cedula, arr[pos].nombre, arr[pos].fecha,
                   arr[pos].correo, nomb_est, arr[pos].siglas_est,
                   arr[pos].lema_ods, arr[pos].puntaje);
        }
    }
}

static void EmitirReporte(const char *ruta, const char *tituloEstado, JugadorConsulta candidatos[], int totalCand) {
    OrdenarTopDesc(candidatos, totalCand);
    int limite = (totalCand < 10) ? totalCand : 10;

    char fecha[16], hora[16];
    ObtenerFechaHora(fecha, sizeof(fecha), hora, sizeof(hora));

    FILE *out = fopen(ruta, "w");
    for (int destino = 0; destino < 2; destino++) {
        FILE *fp = (destino == 0) ? stdout : out;
        if (!fp) continue;

        fprintf(fp, "\nFECHA: %s\nHORA: %s\n", fecha, hora);
        fprintf(fp, "TOP 10 CON MAYOR PUNTAJES EN AJEDREZ\nESTADOS: %s\n\n", tituloEstado);
        fprintf(fp, "%-5s %-11s %-35s %-8s %-6s\n", "Nro", "Cedula", "Nombre", "Puntos", "Estado");
        fprintf(fp, "---------------------------------------------------------------------\n");
        for (int i = 0; i < limite; i++) {
            fprintf(fp, "%-5d %-11s %-35s %-8d %-6s\n",
                    i + 1, candidatos[i].cedula, candidatos[i].nombre,
                    candidatos[i].puntaje, candidatos[i].siglas_est);
        }
        fprintf(fp, "ODS: Juego limpio, equidad y cooperacion en cada partida.\n");
    }

    if (out) {
        fclose(out);
        printf("\n[ \"%s\" generado correctamente. ]\n", ruta);
    } else {
        printf("\n[ERROR]: No se pudo crear %s.\n", ruta);
    }
}

static void GenerarReportes(const JugadorConsulta base[], int n) {
    if (n == 0) {
        printf("[AVISO]: No hay jugadores cargados.\n");
        return;
    }
    printf("\n[1] TOP 10 general\n[2] TOP 10 por estado\n");
    int tipo = LeerRango("Tipo de reporte: ", 1, 2, "[ERROR]: Opcion invalida.");
    JugadorConsulta *copia = malloc((size_t)n * sizeof(JugadorConsulta));
    if (!copia) {
        printf("[ERROR]: Sin memoria suficiente.\n");
        return;
    }
    memcpy(copia, base, (size_t)n * sizeof(JugadorConsulta));
    if (tipo == 1) {
        EmitirReporte(RUTA_TOP_GENERAL, "TODOS", copia, n);
    } else {
        char estado[8];
        printf("Siglas del estado (ej. ZUL, CAR, FAL): ");
        if (!LeerLinea(estado, sizeof(estado))) {
            free(copia);
            return;
        }
        AMayusculas(estado);
        int cant = 0;
        for (int i = 0; i < n; i++) {
            if (strcmp(copia[i].siglas_est, estado) == 0) {
                copia[cant++] = copia[i];
            }
        }
        if (cant == 0) {
            printf("[ERROR]: No hay jugadores del estado %s.\n", estado);
        } else {
            EmitirReporte(RUTA_TOP_ESTADO, estado, copia, cant);
        }
    }
    free(copia);
}

void Reto4_ConsultasYReportes(void) {
    FILE *f = fopen(RUTA_ESTADOS, "rb");

    if (f != NULL) {
        JugadorConsulta *jugadores = malloc(MAX_JUGS * sizeof(JugadorConsulta));
        if (!jugadores) {
            printf("[ERROR]: Sin memoria suficiente.\n");
            return;
        }
        int total = CargarJugadores(jugadores, MAX_JUGS);
        OrdenarPorCedula(jugadores, total);
        AcumularPuntajes(jugadores, total);
        printf("Jugadores cargados: %d\n", total);
        int op;
        do {
            printf("\n[---------------] [ Consultas y TOP 10 ] [---------------]\n\n");
            printf("[1] Consultar un jugador\n[2] Generar reporte TOP 10\n[0] Salir\n\n");
            op = LeerRango("+ Elija una opcion (0-2): ", 0, 2, "[ERROR]: Opcion invalida");

            if (op == 1) ConsultarJugador(jugadores, total, f);
            else if (op == 2) GenerarReportes(jugadores, total);
        } while (op != 0);
        free(jugadores);
        printf("\n");
    } else {
        printf("[ERROR]: No se pudo abrir \"%s\"", RUTA_ESTADOS);
    }
}
