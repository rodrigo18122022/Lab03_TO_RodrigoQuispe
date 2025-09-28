#ifndef PROFESOR_H
#define PROFESOR_H

#include <string>
#include <vector>
using namespace std;

class Alumno;

class Profesor {
private:
    int id;
    string nombres;
    string apellidos;
    vector<Alumno*> alumnosACargo; // relacion dinamica

public:
    Profesor(int id_, const string& nombres_, const string& apellidos_)
        : id(id_), nombres(nombres_), apellidos(apellidos_) {}

    int getId() const { return id; }
    const string& getNombres() const { return nombres; }
    const string& getApellidos() const { return apellidos; }

    void agregarAlumnoACargo(Alumno* a) {
        if (!a) return;
        for (auto* p : alumnosACargo) {
            if (p == a) return; // evitar duplicados
        }
        alumnosACargo.push_back(a);
    }

    const vector<Alumno*>& getAlumnosACargo() const { return alumnosACargo; }
    size_t contarAlumnosACargo() const { return alumnosACargo.size(); }
};

#endif
