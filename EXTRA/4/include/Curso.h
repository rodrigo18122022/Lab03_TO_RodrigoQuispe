#ifndef CURSO_H
#define CURSO_H

#include <string>
using namespace std;

class Curso {
private:
    int id;
    string nombre;

public:
    Curso(int id_, const string& nombre_) : id(id_), nombre(nombre_) {}

    int getId() const { return id; }
    const string& getNombre() const { return nombre; }
};

#endif
