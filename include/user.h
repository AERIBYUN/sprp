#ifndef USER_H
#define USER_H

#include <stdbool.h>

#define MAX_NAME_LENGTH 32
#define MAX_ENTRIES 100
#define HISTORY_FILE "historial.dat"
#define REPORT_FILE "reporte_progreso.txt"

typedef struct {
    char name[MAX_NAME_LENGTH];
    char date[11];
    float weight;
    int repetitions;
    int sets;
} ejercicio_t;

typedef struct {
    ejercicio_t entries[MAX_ENTRIES];
    int count;
} historial_t;

void printMenu(void);
int readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, float min, float max);
void readString(const char *prompt, char *buffer, int max_length);
void registrarEntrenamiento(historial_t *historial);
void mostrarHistorial(const historial_t *historial);
void analizarRendimiento(const historial_t *historial);
void generarReporte(const historial_t *historial);
bool guardarHistorial(const historial_t *historial, const char *filename);
bool cargarHistorial(historial_t *historial, const char *filename);
void limpiarBuffer(void);

#endif // USER_H
