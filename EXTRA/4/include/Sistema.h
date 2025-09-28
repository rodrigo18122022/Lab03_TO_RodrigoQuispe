#ifndef SISTEMA_H
#define SISTEMA_H

#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <iostream>

#include "Alumno.h"
#include "Profesor.h"
#include "Curso.h"
#include "Dictado.h"
#include "Matricula.h"
#include "Trabajo.h"

using namespace std;

class Sistema {
private:
    vector<Alumno*> alumnos;
    vector<Profesor*> profesores;
    vector<Curso*> cursos;
    vector<Dictado*> dictados;
    vector<Matricula*> matriculas;
    vector<Trabajo*> trabajos;

    unordered_map<int, size_t> idxAlumnoPorId;
    unordered_map<int, size_t> idxProfesorPorId;
    unordered_map<int, size_t> idxCursoPorId;
    unordered_map<int, size_t> idxDictadoPorId;
    unordered_map<int, size_t> idxMatriculaPorId;
    unordered_map<int, size_t> idxTrabajoPorId;

    int nextAlumnoId    = 1;
    int nextProfesorId  = 1;
    int nextCursoId     = 1;
    int nextDictadoId   = 1;
    int nextMatriculaId = 1;
    int nextTrabajoId   = 1;

    bool memoriaLiberada = false;

    bool existeAlumno(int alumnoId) const;
    bool existeProfesor(int profesorId) const;
    bool existeCurso(int cursoId) const;
    bool existeDictado(int dictadoId) const;

public:
    Sistema();
    ~Sistema();

    // Altas
    int addAlumno(const string& nombres, const string& apellidos, int grado);
    int addProfesor(const string& nombres, const string& apellidos);
    int addCurso(const string& nombre);
    int addDictado(int cursoId, int profesorId);
    int matricular(int alumnoId, int dictadoId);
    int addTrabajo(int alumnoId, int dictadoId, const string& fecha, bool evidencia);

    // Consultas
    int contarTrabajosPresentadosPorAlumno(int alumnoId) const;
    int contarAlumnosACargoDeProfesor(int profesorId) const;
    vector<int> obtenerGradosDeProfesor(int profesorId) const;

    // 5.3
    vector<const Trabajo*> obtenerTrabajosDeAlumno(int alumnoId) const;
    void mostrarTareasDeAlumno(int alumnoId) const;

    // 5.4: reportes estadisticos
    void generarReporteEstadistico() const;

    // Reporte simple
    void imprimirResumenSimple() const;

    // 5.2
    void liberarMemoria();

    // Gets basicos
    const Alumno* getAlumnoById(int alumnoId) const;
    const Profesor* getProfesorById(int profesorId) const;
    const Curso* getCursoById(int cursoId) const;
};

#endif
