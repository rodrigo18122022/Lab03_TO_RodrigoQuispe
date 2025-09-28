#include "Sistema.h"
using namespace std;

Sistema::Sistema() = default;

Sistema::~Sistema() {
    for (auto* t : trabajos) delete t;
    for (auto* m : matriculas) delete m;
    for (auto* d : dictados) delete d;
    for (auto* c : cursos) delete c;
    for (auto* p : profesores) delete p;
    for (auto* a : alumnos) delete a;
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
    unordered_set<int> dictadosDelProfesor;
    for (auto* d : dictados) {
        if (d->getProfesorId() == profesorId) {
            dictadosDelProfesor.insert(d->getId());
        }
    }
    unordered_set<int> alumnosUnicos;
    for (auto* m : matriculas) {
        if (dictadosDelProfesor.count(m->getDictadoId())) {
            alumnosUnicos.insert(m->getAlumnoId());
        }
    }
    return static_cast<int>(alumnosUnicos.size());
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
