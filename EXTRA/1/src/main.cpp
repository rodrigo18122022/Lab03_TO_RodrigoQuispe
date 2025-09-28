#include "Sistema.h"
using namespace std;

static void imprimirVector(const vector<int>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        cout << v[i];
        if (i + 1 < v.size()) cout << ", ";
    }
    cout << "]";
}

int main() {
    Sistema sis;

    int idA1 = sis.addAlumno("Ana", "Quispe", 3);
    int idA2 = sis.addAlumno("Luis", "Paredes", 6);
    int idA3 = sis.addAlumno("Maria", "Zevallos", 1); // otro grado

    int idP1 = sis.addProfesor("Carlos", "Garcia");
    int idC1 = sis.addCurso("Matematica");
    int idC2 = sis.addCurso("Comunicacion");

    int idD1 = sis.addDictado(idC1, idP1);
    int idD2 = sis.addDictado(idC2, idP1);

    sis.matricular(idA1, idD1); // grado 3
    sis.matricular(idA2, idD1); // grado 6
    sis.matricular(idA1, idD2); // mismo profe, otro curso (evita duplicar alumno)
    sis.matricular(idA3, idD2); // grado 1

    sis.addTrabajo(idA1, idD1, "2025-09-01", true);
    sis.addTrabajo(idA1, idD1, "2025-09-15", false);
    sis.addTrabajo(idA2, idD1, "2025-09-01", true);
    sis.addTrabajo(idA1, idD2, "2025-09-20", true);

    cout << "Alumnos a cargo de Carlos Garcia: "
         << sis.contarAlumnosACargoDeProfesor(idP1) << "\n";

    auto grados = sis.obtenerGradosDeProfesor(idP1);
    cout << "Grados que ensena el profesor Carlos Garcia: ";
    imprimirVector(grados);
    cout << "\n";

    cout << "Trabajos presentados por Ana: "
         << sis.contarTrabajosPresentadosPorAlumno(idA1) << "\n";

    sis.imprimirResumenSimple();
    return 0;
}
