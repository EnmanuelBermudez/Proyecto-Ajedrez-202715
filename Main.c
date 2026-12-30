#include "Header.h"

int main(void) {
	short int op;

	do {
		printf("| - - - - - AJEDRODS - - - - - |\n");
		printf("[1] Registro de Jugador.\n");
		printf("[2] Movimientos Basicos.\n");
		printf("[3] Juego de Tres Piezas.\n");
		printf("[4] Consultas y TOP 10.\n");
		printf("[5] Conoce los ODS.\n");
		printf("[0] Salir.");
		printf("\n| - - - - - - - - - - - - - - |\n\n");
		op = LeerRango("+ Seleccione una opcion: ", 0, 5, "ERROR: Opcion invalida.");
		printf("\n");
		if (op >= 2 && op <= 4) {
    		FILE *fJug = fopen(RUTA_JUGADORES, "rb");
    		long bytes = 0;
    		if (fJug) {
        		fseek(fJug, 0, SEEK_END);
        		bytes = ftell(fJug);
        		fclose(fJug);
    		}
    		if (!fJug || bytes == 0) {
        		printf("[AVISO]: Primero registre jugadores en [1].\n");
        	continue;
    		}
		}
		switch (op) {
			case 1:
				Reto1_Registro();
				break;

			case 2:
				Reto2_MovimientosBasicos();
				break;

			case 3:
				Reto3_AccesoJuego();
				break;

			case 4:
				Reto4_ConsultasYReportes();
				break;

			case 5:
				Reto5_ConoceLosODS();
				break;


			case 0:
				printf(" -> Saliendo del programa...\n");
				break;
		}
	} while (op != 0);
	return 0;
}
