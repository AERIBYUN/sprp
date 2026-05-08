/*
 * Proyecto: SPRP
 * Archivo: user.c
 * Descripción: Implementación de funcionalidades para registro y análisis de entrenamiento.
 * Autor: Equipo de Programación Estructurada
 * Fecha: 29/04/2026
 */

#include "user.h"
#include <stdio.h>
#include <string.h>

void limpiarBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        ;
    }
}

void printMenu(void)
{
    printf("==============================\n");
    printf("  Sistema de Entrenamiento SPRP\n");
    printf("==============================\n");
    printf("1. Registrar entrenamiento\n");
    printf("2. Ver historial de entrenamiento\n");
    printf("3. Analizar rendimiento\n");
    printf("4. Generar reporte de progreso\n");
    printf("5. Salir\n");
}

int readInt(const char *prompt, int min, int max)
{
    char buffer[64];
    int value;
    bool valid = false;

    do {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return min;
        }

        if (sscanf(buffer, "%d", &value) == 1) {
            if (value >= min && value <= max) {
                valid = true;
            } else {
                printf("Valor fuera de rango (%d - %d). Intente de nuevo.\n", min, max);
            }
        } else {
            printf("Entrada inválida. Ingrese un número entero.\n");
        }
    } while (!valid);

    return value;
}

float readFloat(const char *prompt, float min, float max)
{
    char buffer[64];
    float value;
    bool valid = false;

    do {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return min;
        }

        if (sscanf(buffer, "%f", &value) == 1) {
            if (value >= min && value <= max) {
                valid = true;
            } else {
                printf("Valor fuera de rango (%.2f - %.2f). Intente de nuevo.\n", min, max);
            }
        } else {
            printf("Entrada inválida. Ingrese un número válido.\n");
        }
    } while (!valid);

    return value;
}

void readString(const char *prompt, char *buffer, int max_length)
{
    printf("%s", prompt);
    if (fgets(buffer, max_length, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    size_t length = strcspn(buffer, "\n");
    buffer[length] = '\0';
}

bool guardarHistorial(const historial_t *historial, const char *filename)
{
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        return false;
    }

    if (fwrite(&historial->count, sizeof(historial->count), 1, file) != 1) {
        fclose(file);
        return false;
    }

    if (historial->count > 0) {
        if (fwrite(historial->entries, sizeof(ejercicio_t), historial->count, file) != (size_t)historial->count) {
            fclose(file);
            return false;
        }
    }

    fclose(file);
    return true;
}

bool cargarHistorial(historial_t *historial, const char *filename)
{
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        historial->count = 0;
        return false;
    }

    if (fread(&historial->count, sizeof(historial->count), 1, file) != 1) {
        fclose(file);
        historial->count = 0;
        return false;
    }

    if (historial->count < 0 || historial->count > MAX_ENTRIES) {
        fclose(file);
        historial->count = 0;
        return false;
    }

    if (historial->count > 0) {
        if (fread(historial->entries, sizeof(ejercicio_t), historial->count, file) != (size_t)historial->count) {
            fclose(file);
            historial->count = 0;
            return false;
        }
    }

    fclose(file);
    return true;
}

void registrarEntrenamiento(historial_t *historial)
{
    if (historial->count >= MAX_ENTRIES) {
        printf("El historial está lleno. No se pueden agregar más registros.\n");
        return;
    }

    ejercicio_t nuevo = {0};
    readString("Nombre del ejercicio: ", nuevo.name, MAX_NAME_LENGTH);
    readString("Fecha (DD/MM/AAAA): ", nuevo.date, sizeof(nuevo.date));
    nuevo.weight = readFloat("Peso utilizado (kg): ", 0.1f, 500.0f);
    nuevo.repetitions = readInt("Repeticiones por serie: ", 1, 100);
    nuevo.sets = readInt("Series realizadas: ", 1, 20);

    historial->entries[historial->count] = nuevo;
    historial->count += 1;

    if (guardarHistorial(historial, HISTORY_FILE)) {
        printf("Registro guardado correctamente.\n");
    } else {
        printf("Error al guardar el historial.\n");
    }
}

void mostrarHistorial(const historial_t *historial)
{
    if (historial->count == 0) {
        printf("No hay registros de entrenamiento para mostrar.\n");
        return;
    }

    printf("Historial de entrenamientos:\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < historial->count; ++i) {
        const ejercicio_t *registro = &historial->entries[i];
        printf("%d) %s | Fecha: %s | Peso: %.1f kg | Series: %d | Reps: %d\n",
               i + 1,
               registro->name,
               registro->date,
               registro->weight,
               registro->sets,
               registro->repetitions);
    }
}

static float calcular1RM(const ejercicio_t *registro)
{
    return registro->weight * (1.0f + registro->repetitions / 30.0f);
}

void analizarRendimiento(const historial_t *historial)
{
    if (historial->count == 0) {
        printf("No hay historial disponible para realizar el análisis.\n");
        return;
    }

    if (historial->count == 1) {
        float one_rm = calcular1RM(&historial->entries[0]);
        printf("Solo hay un registro. 1RM estimado: %.1f kg.\n", one_rm);
        printf("Registre más sesiones para obtener recomendaciones de progreso.\n");
        return;
    }

    float total_tonnage = 0.0f;
    float mejor_1rm = 0.0f;
    float ultimo_1rm = calcular1RM(&historial->entries[historial->count - 1]);
    float peso_ultimo = historial->entries[historial->count - 1].weight;
    float promedio_pesos = 0.0f;

    for (int i = 0; i < historial->count; ++i) {
        const ejercicio_t *registro = &historial->entries[i];
        total_tonnage += registro->weight * registro->repetitions * registro->sets;
        float rm_actual = calcular1RM(registro);
        if (rm_actual > mejor_1rm) {
            mejor_1rm = rm_actual;
        }
        promedio_pesos += registro->weight;
    }

    promedio_pesos /= historial->count;

    printf("Resumen de rendimiento:\n");
    printf("Total de registros: %d\n", historial->count);
    printf("Tonelaje total estimado: %.1f kg\n", total_tonnage);
    printf("Mejor 1RM estimado: %.1f kg\n", mejor_1rm);
    printf("Último 1RM estimado: %.1f kg\n", ultimo_1rm);

    if (ultimo_1rm >= mejor_1rm - 0.5f) {
        printf("Resultado: Mejora o mantenimiento observado.\n");
        printf("Recomendación: Aumenta el peso un 5%% en tu próximo entrenamiento si te sentiste cómodo.\n");
        printf("Peso sugerido: %.1f kg\n", peso_ultimo * 1.05f);
    } else if (peso_ultimo < promedio_pesos) {
        printf("Resultado: Estancamiento ligero detectado.\n");
        printf("Recomendación: Mantén el peso y enfócate en técnica y volumen.\n");
        printf("Peso sugerido: %.1f kg\n", peso_ultimo * 1.02f);
    } else {
        printf("Resultado: Se detecta posible descarga o recuperación.\n");
        printf("Recomendación: Repite el mismo peso o ajusta con prudencia.\n");
        printf("Peso sugerido: %.1f kg\n", peso_ultimo);
    }
}

void generarReporte(const historial_t *historial)
{
    if (historial->count == 0) {
        printf("No hay datos para generar un reporte.\n");
        return;
    }

    FILE *file = fopen(REPORT_FILE, "w");
    if (file == NULL) {
        printf("No se pudo crear el archivo de reporte. Verifique permisos.\n");
        return;
    }

    fprintf(file, "REPORTE DE PROGRESO SPRP\n");
    fprintf(file, "========================\n");
    fprintf(file, "Registros totales: %d\n", historial->count);
    fprintf(file, "\n");
    fprintf(file, "Detalles de entrenamiento:\n");

    for (int i = 0; i < historial->count; ++i) {
        const ejercicio_t *registro = &historial->entries[i];
        fprintf(file,
                "%d) %s | Fecha: %s | Peso: %.1f kg | Series: %d | Reps: %d | 1RM estimado: %.1f kg\n",
                i + 1,
                registro->name,
                registro->date,
                registro->weight,
                registro->sets,
                registro->repetitions,
                calcular1RM(registro));
    }

    fclose(file);
    printf("Reporte generado correctamente en '%s'.\n", REPORT_FILE);
}
