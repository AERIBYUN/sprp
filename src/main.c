/*
 * Proyecto: SPRP
 * Archivo: main.c
 * Descripción: Menú principal y flujo de la aplicación de seguimiento de entrenamiento.
 * Autor: Equipo de Programación Estructurada
 * Fecha: 29/04/2026
 */

#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "user.h"

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    historial_t historial = {0};
    cargarHistorial(&historial, HISTORY_FILE);

    int opcion;
    do {
        printMenu();
        opcion = readInt("Seleccione una opción: ", 1, 5);

        switch (opcion) {
            case 1:
                registrarEntrenamiento(&historial);
                break;
            case 2:
                mostrarHistorial(&historial);
                break;
            case 3:
                analizarRendimiento(&historial);
                break;
            case 4:
                generarReporte(&historial);
                break;
            case 5:
                printf("Saliendo del sistema. Gracias por usar SPRP.\n");
                break;
            default:
                printf("Opción no válida. Intente de nuevo.\n");
                break;
        }

        printf("\n");
    } while (opcion != 5);

    return 0;
}
