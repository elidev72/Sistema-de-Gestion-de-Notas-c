// Implementación de las funciones del módulo Materia, incluyendo Quicksort recursivo.

#include "materia.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Funciones Auxiliares de Ordenamiento
// static: significa que su alcance (scope) está limitado al archivo en el que se define

static void swap(Alumno *a, Alumno *b) {
    Alumno temp = *a;
    *a = *b;
    *b = temp;
}

// Función de partición para Quicksort (orden ASCENDENTE por Legajo).
static int particion(Alumno arr[], int inicio, int fin) {
    int pivote_legajo = arr[inicio].legajo;
    int i = inicio + 1;
    int j = fin;

    while (i <= j) {

        while (i <= fin && arr[i].legajo <= pivote_legajo) {
            i++;
        }

        while (arr[j].legajo > pivote_legajo) {
            j--;
        }

        if (i < j) {
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[inicio], &arr[j]);

    return j;
}

// Función recursiva que implementa el algoritmo Quicksort.
static void quicksort_recursivo(Alumno arr[], int inicio, int fin) {
    if (inicio < fin) {
        int pi = particion(arr, inicio, fin);
        quicksort_recursivo(arr, inicio, pi - 1);
        quicksort_recursivo(arr, pi + 1, fin);
    }
}

// Funciones de Interfaz de Materia


Materia crearMateria(const char *nombre) {
    Materia m;

    strcpy(m.nombre_materia, nombre);
    m.cantidad_actual = 0;

    return m;
}

bool agregarAlumnoAprobado(Materia *m, const Alumno nuevo_alumno) {
    bool agregado = false;

    if (m->cantidad_actual < MAX_ALUMNOS) {

        m->alumnosAprobados[m->cantidad_actual] = nuevo_alumno;
        m->cantidad_actual++;
        agregado = true;

    } else
        printf("ERROR: Capacidad maxima de alumnos alcanzada en %s.\n", m->nombre_materia);

    return agregado;
}

void ordenarAlumnosPorLegajo(Materia *m) {
    if (m->cantidad_actual > 1) {
        quicksort_recursivo(m->alumnosAprobados, 0, m->cantidad_actual - 1);
    }
}

void mostrarMateria(const Materia *m) {
    printf("--- Materia: %s (Total: %d Alumnos) ---\n", m->nombre_materia, m->cantidad_actual);
    for (int i = 0; i < m->cantidad_actual; i++) {
        printf("  %d. ", i + 1);
        mostrarAlumno(&m->alumnosAprobados[i]);
        printf("\n");
    }
}

