// Implementación de las funciones del módulo Alumno.

#include "alumno.h"

#include <stdio.h>

Alumno crearAlumno(int legajo, float nota) {
    Alumno a;

    a.legajo = legajo;
    a.nota = nota;

    return a;
}

void mostrarAlumno(const Alumno *a) {
    printf("Legajo: %d, Nota: %.2f", a->legajo, a->nota); // Se utiliza la flecha (->) porque 'a' es un puntero.
}
