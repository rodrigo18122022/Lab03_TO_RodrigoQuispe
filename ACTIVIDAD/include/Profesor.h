#ifndef PROFESOR_H
#define PROFESOR_H

#include <string>
using namespace std;

class Profesor {
private:
    int id;
    string nombres;
    string apellidos;

public:
    Profesor(int id_, const string& nombres_, const string& apellidos_)
        : id(id_), nombres(nombres_), apellidos(apellidos_) {}

    int getId() const { return id; }
    const string& getNombres() const { return nombres; }
    const string& getApellidos() const { return apellidos; }
};

#endif
