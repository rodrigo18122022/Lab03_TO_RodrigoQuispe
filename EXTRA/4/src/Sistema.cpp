#include "Sistema.h"
#include <algorithm>
#include <iomanip>
using namespace std;

Sistema::Sistema() = default;

Sistema::~Sistema() {
    liberarMemoria();
}

bool Sistema::existeAlumno(int alumnoId) const {
    return idxAlumnoPorId.find(alumnoId) != idxAlumnoPorId.end();
}
bool Sistema::existeProfesor(int profesorId) const {
    return idxProfesorPorId.find(profesorId) != idxProfesorPorId.end();
}
bool Sistema::existeCurso(int cursoId) const {
    return idxCursoPorId.find(cursoId) != idxCursoPorId.end();
}
bool Sistema::existeDictado(int dictadoId) const {
    return idxDictadoPorId.find(dictadoId) != idxDictadoPorId.end();
}

int Sistema::addAlumno(const string& nombres, const string& apellidos, int grado) {
    if (grado < 1 || grado > 6) {
        cerr << "Error: grado fuera de rango [1..6]\n";
        return -1;
    }
    int id = nextAlumnoId++;
    Alumno* a = new Alumno(id, grado, nombres, apellidos);
    alumnos.push_back(a);
    idxAlumnoPorId[id] = alumnos.size() - 1;
    return id;
}

int Sistema::addProfesor(const string& nombres, const string& apellidos) {
    int id = nextProfesorId++;
    Profesor* p = new Profesor(id, nombres, apellidos);
    profesores.push_back(p);
    idxProfesorPorId[id] = profesores.size() - 1;
    return id;
}

int Sistema::addCurso(const string& nombre) {
    int id = nextCursoId++;
    Curso* c = new Curso(id, nombre);
    cursos.push_back(c);
    idxCursoPorId[id] = cursos.size() - 1;
    return id;
}

int Sistema::addDictado(int cursoId, int profesorId) {
    if (!existeCurso(cursoId)) {
        cerr << "Error: cursoId inexistente\n";
        return -1;
    }
    if (!existeProfesor(profesorId)) {
        cerr << "Error: profesorId inexistente\n";
        return -1;
    }
    int id = nextDictadoId++;
    Dictado* d = new Dictado(id, cursoId, profesorId);
    dictados.push_back(d);
    idxDictadoPorId[id] = dictados.size() - 1;
    return id;
}

int Sistema::matricular(int alumnoId, int dictadoId) {
    if (!existeAlumno(alumnoId)) {
        cerr << "Error: alumnoId inexistente\n";
        return -1;
    }
    if (!existeDictado(dictadoId)) {
        cerr << "Error: dictadoId inexistente\n";
        return -1;
    }
    for (auto* m : matriculas) {
        if (m->getAlumnoId() == alumnoId && m->getDictadoId() == dictadoId) {
            return m->getId();
        }
    }
    int id = nextMatriculaId++;
    Matricula* m = new Matricula(id, alumnoId, dictadoId);
    matriculas.push_back(m);
    idxMatriculaPorId[id] = matriculas.size() - 1;

    // 5.1: sincroniza profesor -> alumnos
    auto itD = idxDictadoPorId.find(dictadoId);
    if (itD != idxDictadoPorId.end()) {
        int profesorId = dictados[itD->second]->getProfesorId();
        auto itP = idxProfesorPorId.find(profesorId);
        auto itA = idxAlumnoPorId.find(alumnoId);
        if (itP != idxProfesorPorId.end() && itA != idxAlumnoPorId.end()) {
            Profesor* p = profesores[itP->second];
            Alumno*   a = alumnos[itA->second];
            if (p && a) p->agregarAlumnoACargo(a);
        }
    }
    return id;
}

int Sistema::addTrabajo(int alumnoId, int dictadoId, const string& fecha, bool evidencia) {
    bool inscrito = false;
    for (auto* m : matriculas) {
        if (m->getAlumnoId() == alumnoId && m->getDictadoId() == dictadoId) {
            inscrito = true;
            break;
        }
    }
    if (!inscrito) {
        cerr << "Error: el alumno no esta matriculado en ese dictado\n";
        return -1;
    }
    int id = nextTrabajoId++;
    Trabajo* t = new Trabajo(id, alumnoId, dictadoId, fecha, evidencia);
    trabajos.push_back(t);
    idxTrabajoPorId[id] = trabajos.size() - 1;
    return id;
}

int Sistema::contarTrabajosPresentadosPorAlumno(int alumnoId) const {
    if (!existeAlumno(alumnoId)) {
        cerr << "Aviso: alumnoId inexistente\n";
        return 0;
    }
    int cuenta = 0;
    for (auto* t : trabajos) {
        if (t->getAlumnoId() == alumnoId && t->getEvidencia()) {
            ++cuenta;
        }
    }
    return cuenta;
}

int Sistema::contarAlumnosACargoDeProfesor(int profesorId) const {
    if (!existeProfesor(profesorId)) {
        cerr << "Aviso: profesorId inexistente\n";
        return 0;
    }
    const Profesor* p = profesores.at(idxProfesorPorId.at(profesorId));
    return static_cast<int>(p->contarAlumnosACargo());
}

vector<int> Sistema::obtenerGradosDeProfesor(int profesorId) const {
    vector<int> resultado;
    if (!existeProfesor(profesorId)) return resultado;

    const Profesor* p = profesores.at(idxProfesorPorId.at(profesorId));
    unordered_set<int> grados;
    for (auto* a : p->getAlumnosACargo()) {
        if (a) grados.insert(a->getGrado());
    }
    resultado.assign(grados.begin(), grados.end());
    sort(resultado.begin(), resultado.end());
    return resultado;
}

void Sistema::imprimirResumenSimple() const {
    cout << "Resumen simple:\n";
    cout << "Alumnos: " << alumnos.size() << "\n";
    cout << "Profesores: " << profesores.size() << "\n";
    cout << "Cursos: " << cursos.size() << "\n";
    cout << "Dictados: " << dictados.size() << "\n";
    cout << "Matriculas: " << matriculas.size() << "\n";
    cout << "Trabajos: " << trabajos.size() << "\n";
}

// 5.3
vector<const Trabajo*> Sistema::obtenerTrabajosDeAlumno(int alumnoId) const {
    vector<const Trabajo*> lista;
    if (!existeAlumno(alumnoId)) return lista;
    for (auto* t : trabajos) {
        if (t->getAlumnoId() == alumnoId) lista.push_back(t);
    }
    return lista;
}

void Sistema::mostrarTareasDeAlumno(int alumnoId) const {
    if (!existeAlumno(alumnoId)) {
        cout << "Alumno con id " << alumnoId << " no existe.\n";
        return;
    }
    vector<const Trabajo*> entregadas;
    vector<const Trabajo*> pendientes;

    for (auto* t : trabajos) {
        if (t->getAlumnoId() == alumnoId) {
            if (t->getEvidencia()) entregadas.push_back(t);
            else pendientes.push_back(t);
        }
    }

    cout << "Tareas ENTREGADAS (alumnoId=" << alumnoId << "):\n";
    if (entregadas.empty()) cout << "  (ninguna)\n";
    else {
        for (auto* t : entregadas) {
            cout << "  trabajoId=" << t->getId()
                 << " | dictadoId=" << t->getDictadoId()
                 << " | fecha=" << t->getFecha()
                 << " | evidencia=true\n";
        }
    }

    cout << "Tareas PENDIENTES (alumnoId=" << alumnoId << "):\n";
    if (pendientes.empty()) cout << "  (ninguna)\n";
    else {
        for (auto* t : pendientes) {
            cout << "  trabajoId=" << t->getId()
                 << " | dictadoId=" << t->getDictadoId()
                 << " | fecha=" << t->getFecha()
                 << " | evidencia=false\n";
        }
    }
}

// 5.4: reporte estadistico completo
void Sistema::generarReporteEstadistico() const {
    cout << "==== Reporte estadistico ====\n";

    // 1) numero de tareas entregadas por cada alumno
    cout << "\n-- Entregas por alumno --\n";
    for (auto* a : alumnos) {
        if (!a) continue;
        int idAl = a->getId();
        int entregadas = 0;
        int total = 0;
        for (auto* t : trabajos) {
            if (t->getAlumnoId() == idAl) {
                ++total;
                if (t->getEvidencia()) ++entregadas;
            }
        }
        double porcentaje = (total > 0) ? (100.0 * entregadas / total) : 0.0;
        cout << "AlumnoId=" << idAl
             << " | Nombre=" << a->getNombres() << " " << a->getApellidos()
             << " | Entregadas=" << entregadas
             << " | Total=" << total
             << " | Porcentaje=" << fixed << setprecision(2) << porcentaje << "%\n";
    }

    // 3) cantidad total de alumnos bajo responsabilidad de cada profesor
    cout << "\n-- Alumnos a cargo por profesor --\n";
    for (auto* p : profesores) {
        if (!p) continue;
        int idProf = p->getId();
        int cant = contarAlumnosACargoDeProfesor(idProf);
        cout << "ProfesorId=" << idProf
             << " | Nombre=" << p->getNombres() << " " << p->getApellidos()
             << " | AlumnosACargo=" << cant << "\n";
    }
    cout << "==== Fin de reporte ====\n";
}

// 5.2
void Sistema::liberarMemoria() {
    if (memoriaLiberada) return;

    for (auto* t : trabajos)   delete t;
    for (auto* m : matriculas) delete m;
    for (auto* d : dictados)   delete d;
    for (auto* c : cursos)     delete c;
    for (auto* p : profesores) delete p;
    for (auto* a : alumnos)    delete a;

    trabajos.clear();   matriculas.clear(); dictados.clear();
    cursos.clear();     profesores.clear(); alumnos.clear();

    idxTrabajoPorId.clear(); idxMatriculaPorId.clear(); idxDictadoPorId.clear();
    idxCursoPorId.clear();   idxProfesorPorId.clear();  idxAlumnoPorId.clear();

    memoriaLiberada = true;
}

const Alumno* Sistema::getAlumnoById(int alumnoId) const {
    auto it = idxAlumnoPorId.find(alumnoId);
    if (it == idxAlumnoPorId.end()) return nullptr;
    return alumnos[it->second];
}
const Profesor* Sistema::getProfesorById(int profesorId) const {
    auto it = idxProfesorPorId.find(profesorId);
    if (it == idxProfesorPorId.end()) return nullptr;
    return profesores[it->second];
}
const Curso* Sistema::getCursoById(int cursoId) const {
    auto it = idxCursoPorId.find(cursoId);
    if (it == idxCursoPorId.end()) return nullptr;
    return cursos[it->second];
}
