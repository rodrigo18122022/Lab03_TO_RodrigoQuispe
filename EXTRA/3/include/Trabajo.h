#ifndef TRABAJO_H
#define TRABAJO_H

#include <string>
using namespace std;

class Trabajo {
private:
    int id;
    int alumnoId;
    int dictadoId;
    string fecha;
    bool evidencia;

public:
    Trabajo(int id_, int alumnoId_, int dictadoId_, const string& fecha_, bool evidencia_)
        : id(id_), alumnoId(alumnoId_), dictadoId(dictadoId_), fecha(fecha_), evidencia(evidencia_) {}

    int getId() const { return id; }
    int getAlumnoId() const { return alumnoId; }
    int getDictadoId() const { return dictadoId; }
    const string& getFecha() const { return fecha; }
    bool getEvidencia() const { return evidencia; }
};

#endif
