// Interfaz para trabajar con la estructura Materia.

#ifndef MATERIA_H_INCLUDED
#define MATERIA_H_INCLUDED

#include "consts.h"
#include "alumno.h"

// Estructura de la Materia (Contenedor)
typedef struct {
    char nombre_materia[CADENAS];
    Alumno alumnosAprobados[MAX_ALUMNOS]; // Array estático: el espacio para los alumnos se reserva dentro de la struct Materia
    int cantidad_actual; // Contador de cuántos alumnos REALES hay cargados (<= MAX_ALUMNOS)
} Materia;

// Crea y devuelve una struct materia
Materia crearMateria(const char *nombre);

// Agrega un alumno. Retorna true (éxito) o false (fracaso por array lleno).
bool agregarAlumnoAprobado(Materia *m, const Alumno nuevo_alumno);

// Ordena a los alumnos por el Legajo (de menor a mayor - Ascendente) usando Quicksort.
void ordenarAlumnosPorLegajo(Materia *m);

// Recibe un puntero CONST para no modificar los datos
void mostrarMateria(const Materia *m);


#endif // MATERIA_H_INCLUDED
