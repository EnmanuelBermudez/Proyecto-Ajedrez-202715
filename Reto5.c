#define CANT_LEMAS       17
// ODS: Usado por Reto 1, 4 y 5 por ahora. Llevar a Header y hacer cambios correspondientes
typedef struct {
    int numero;
    const char *titulo;
    const char *lema;
    const char *enfoque;
} OdsInfo;
extern const OdsInfo ODS_CATALOGO[CANT_LEMAS];

const OdsInfo ODS_CATALOGO[CANT_LEMAS] = {
    {1,  "ODS 1: Fin de la pobreza",                       "Erradicar la pobreza en todas sus formas",                      "Promueve oportunidades dignas y equidad para todas las personas."},
    {2,  "ODS 2: Hambre cero",                             "Poner fin al hambre y promover la agricultura sostenible",      "Impulsa seguridad alimentaria, nutricion y produccion responsable."},
    {3,  "ODS 3: Salud y bienestar",                       "Garantizar una vida sana y bienestar para todos",               "Fomenta habitos saludables, prevencion y bienestar integral."},
    {4,  "ODS 4: Educacion de calidad",                    "Educacion inclusiva, equitativa y de calidad",                  "Apoya el aprendizaje continuo y el desarrollo del pensamiento."},
    {5,  "ODS 5: Igualdad de genero",                      "Lograr la igualdad entre los generos y empoderar a todas",      "Defiende la participacion plena y en igualdad de condiciones."},
    {6,  "ODS 6: Agua limpia y saneamiento",               "Disponibilidad y gestion sostenible del agua",                  "Resalta el cuidado del agua potable y el saneamiento."},
    {7,  "ODS 7: Energia asequible y no contaminante",     "Acceso a energia fiable, sostenible y moderna",                 "Incentiva fuentes limpias y eficiencia energetica."},
    {8,  "ODS 8: Trabajo decente y crecimiento economico", "Crecimiento economico sostenido y empleo digno",                "Vincula el esfuerzo, la innovacion y el desarrollo laboral."},
    {9,  "ODS 9: Industria, innovacion e infraestructura", "Infraestructuras resilientes e innovacion sostenible",          "Conecta la tecnologia y la ingenieria con soluciones practicas."},
    {10, "ODS 10: Reduccion de las desigualdades",         "Reducir la desigualdad en y entre los paises",                  "Promueve reglas justas e inclusion para todos."},
    {11, "ODS 11: Ciudades y comunidades sostenibles",     "Ciudades inclusivas, seguras y resilientes",                    "Invita a pensar entornos urbanos mas humanos y ordenados."},
    {12, "ODS 12: Produccion y consumo responsables",      "Modalidades de consumo y produccion sostenibles",               "Anima a aprovechar recursos sin desperdicio."},
    {13, "ODS 13: Accion por el clima",                    "Adoptar medidas urgentes contra el cambio climatico",           "Recuerda la corresponsabilidad ambiental en cada decision."},
    {14, "ODS 14: Vida submarina",                         "Conservar y utilizar sosteniblemente los oceanos y mares",      "Destaca la proteccion de los ecosistemas acuaticos."},
    {15, "ODS 15: Vida de ecosistemas terrestres",         "Gestionar bosques y luchar contra la perdida de biodiversidad", "Promueve el respeto por la flora, la fauna y los suelos."},
    {16, "ODS 16: Paz, justicia e instituciones solidas",  "Sociedades pacificas, inclusivas e instituciones eficaces",     "Refleja el juego limpio, el respeto a las normas y la convivencia."},
    {17, "ODS 17: Alianzas para lograr los objetivos",     "Fortalecer los medios y revitalizar las alianzas globales",     "Resalta el trabajo en equipo y la cooperacion para avanzar."}
};
// Hasta acá llevar a Header
static void mostrarDetalleOds(const OdsInfo *ods) {
    printf("\n--------------------------------------------------------------------\n");
    printf("%s\n", ods->titulo);
    printf("Lema: %s\n", ods->lema);
    printf("Reflexion / Enfoque: %s\n", ods->enfoque);
    printf("--------------------------------------------------------------------\n");
}
static void mostrarResumenOds(void) {
    printf("\n==================== LISTADO GENERAL DE LOS 17 ODS ====================\n");
    for (int i = 0; i < CANT_LEMAS; i++) {
        printf("%s -> %s\n", ODS_CATALOGO[i].titulo, ODS_CATALOGO[i].lema);
    }
}
void Reto5_ConoceLosODS(void) {
    int opcion;

    do {
        printf("\n================ RINCON INTERACTIVO: CONOCE LOS ODS ================\n");
        for (int i = 0; i < CANT_LEMAS; i++) {
            printf("[%2d] %s\n", ODS_CATALOGO[i].numero, ODS_CATALOGO[i].titulo);
        }
        printf("[18] Ver todos los ODS en resumen\n");
        printf("[0] Volver al menu\n");

        opcion = leerEnteroRango("Seleccione una opcion (0 a 18): ", 0, 18,
                                 "[ERROR]: Opcion invalida");

        if (opcion >= 1 && opcion <= CANT_LEMAS) {
            mostrarDetalleOds(&ODS_CATALOGO[opcion - 1]);
        } else if (opcion == CANT_LEMAS + 1) {
            mostrarResumenOds();
        }
    } while (opcion != 0);
}
