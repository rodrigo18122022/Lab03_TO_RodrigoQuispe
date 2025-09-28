#ifndef ALUMNO_H
#define ALUMNO_H

#include <string>
using namespace std;

class Alumno {
private:
    int id;
    int grado;
    string nombres;
    string apellidos;

public:
    Alumno(int id_, int grado_, const string& nombres_, const string& apellidos_)
        : id(id_), grado(grado_), nombres(nombres_), apellidos(apellidos_) {}

    int getId() const { return id; }
    int getGrado() const { return grado; }
    const string& getNombres() const { return nombres; }
    const string& getApellidos() const { return apellidos; }
};

#endif
