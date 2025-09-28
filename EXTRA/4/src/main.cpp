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
    int idA3 = sis.addAlumno("Maria", "Zevallos", 1);

    int idP1 = sis.addProfesor("Carlos", "Garcia");
    int idP2 = sis.addProfesor("Julia", "Mendoza");

    int idC1 = sis.addCurso("Matematica");
    int idC2 = sis.addCurso("Comunicacion");

    int idD1 = sis.addDictado(idC1, idP1);
    int idD2 = sis.addDictado(idC2, idP1);
    int idD3 = sis.addDictado(idC1, idP2);

    sis.matricular(idA1, idD1);
    sis.matricular(idA2, idD1);
    sis.matricular(idA1, idD2);
    sis.matricular(idA3, idD2);
    sis.matricular(idA3, idD3); // alumnos a cargo tambien para la profe Julia

    sis.addTrabajo(idA1, idD1, "2025-09-01", true);
    sis.addTrabajo(idA1, idD1, "2025-09-15", false);
    sis.addTrabajo(idA2, idD1, "2025-09-01", true);
    sis.addTrabajo(idA1, idD2, "2025-09-20", true);
    sis.addTrabajo(idA3, idD2, "2025-09-25", false);
    sis.addTrabajo(idA3, idD3, "2025-09-28", true);

    cout << "=== 5.3: Mostrar tareas de Ana (id=" << idA1 << ") ===\n";
    sis.mostrarTareasDeAlumno(idA1);

    cout << "\n=== 5.4: Reporte estadistico ===\n";
    sis.generarReporteEstadistico();

    sis.liberarMemoria();
    return 0;
}
