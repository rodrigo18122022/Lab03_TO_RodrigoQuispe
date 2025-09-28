#include "Sistema.h"
using namespace std;

int main() {
    Sistema sis;

    int idA1 = sis.addAlumno("Ana", "Quispe", 3);
    int idA2 = sis.addAlumno("Luis", "Paredes", 6);

    int idP1 = sis.addProfesor("Carlos", "Garcia");
    int idC1 = sis.addCurso("Matematica");
    int idC2 = sis.addCurso("Comunicacion");

    int idD1 = sis.addDictado(idC1, idP1);
    int idD2 = sis.addDictado(idC2, idP1);

    sis.matricular(idA1, idD1);
    sis.matricular(idA2, idD1);
    sis.matricular(idA1, idD2);

    sis.addTrabajo(idA1, idD1, "2025-09-01", true);
    sis.addTrabajo(idA1, idD1, "2025-09-15", false);
    sis.addTrabajo(idA2, idD1, "2025-09-01", true);
    sis.addTrabajo(idA1, idD2, "2025-09-20", true);

    cout << "Trabajos presentados por Ana: "
         << sis.contarTrabajosPresentadosPorAlumno(idA1) << "\n";
    cout << "Trabajos presentados por Luis: "
         << sis.contarTrabajosPresentadosPorAlumno(idA2) << "\n";
    cout << "Alumnos a cargo de Carlos Garcia: "
         << sis.contarAlumnosACargoDeProfesor(idP1) << "\n\n";

    sis.imprimirResumenSimple();
    return 0;
}
