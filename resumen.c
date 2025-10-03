#include "resumen.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "consts.h"

typedef struct {
    int legajo;
    float notas_materia[MAX_MATERIAS_TOTAL];
} ResumenFila;

// funcion de comparacion para qsort: ordena por Legajo (ascendente)
static int compararResumenFilas(const void *a, const void *b) {
    const ResumenFila *fila_a = (const ResumenFila *)a;
    const ResumenFila *fila_b = (const ResumenFila *)b;

    return fila_a->legajo - fila_b->legajo;
}

static int buscarAlumnoEnResumen(ResumenFila resumen[], int cantidad_resumen, int legajo) {
    int retorno = -1;

    for (int i = 0; i < cantidad_resumen; i++) {

        if (resumen[i].legajo == legajo)
            retorno = i;

    }

    return retorno;
}

void mostrarMatrizResumen(const Materia materias[], int num_materias_totales) {
    ResumenFila resumen[MAX_ALUMNOS * MAX_MATERIAS_TOTAL];
    int cantidad_resumen = 0;

    for (int i = 0; i < num_materias_totales; i++) {
        for (int j = 0; j < materias[i].cantidad_actual; j++) {
            Alumno alumno_actual = materias[i].alumnosAprobados[j];
            int indice_resumen = buscarAlumnoEnResumen(resumen, cantidad_resumen, alumno_actual.legajo);

            if (indice_resumen == -1) {
                if (cantidad_resumen < MAX_ALUMNOS * MAX_MATERIAS_TOTAL) {
                    indice_resumen = cantidad_resumen;
                    resumen[indice_resumen].legajo = alumno_actual.legajo;

                    for (int k = 0; k < MAX_MATERIAS_TOTAL; k++) {
                        resumen[indice_resumen].notas_materia[k] = NO_CURSADA;
                    }
                    cantidad_resumen++;
                } else
                    continue;

            }

            if (i < MAX_MATERIAS_TOTAL)
                resumen[indice_resumen].notas_materia[i] = alumno_actual.nota;

        }
    }

    // ordenamiento propio de C, solo para que sepan que existe. Pero no lo pueden usar en el parcial ni final.
    qsort(resumen, cantidad_resumen, sizeof(ResumenFila), compararResumenFilas);

    printf("\n========================================================\n");
    printf("MATRIZ DE RESUMEN DE NOTAS\n");
    printf("========================================================\n");

    printf("%-8s |", "Legajo");
    for (int i = 0; i < num_materias_totales; i++) {
        printf(" M%d ", i + 1);
    }
    printf("| Promedio\n");
    printf("--------------------------------------------------------\n");

    for (int i = 0; i < cantidad_resumen; i++) {
        float suma_notas = 0.0f;
        int materias_contadas = 0;

        printf("%-8d |", resumen[i].legajo);

        for (int j = 0; j < num_materias_totales; j++) {
            float nota = resumen[i].notas_materia[j];

            if (nota != NO_CURSADA) {
                printf("%-8.1f", nota);
                suma_notas += nota;
                materias_contadas++;
            } else {
                printf("%-8d", (int)NO_CURSADA);
            }
        }

        float promedio = (materias_contadas > 0) ? (suma_notas / materias_contadas) : 0.0f;
        printf("| %-8.2f\n", promedio);
    }

}
