#ifndef MATRICULA_H
#define MATRICULA_H

class Matricula {
private:
    int id;
    int alumnoId;
    int dictadoId;

public:
    Matricula(int id_, int alumnoId_, int dictadoId_)
        : id(id_), alumnoId(alumnoId_), dictadoId(dictadoId_) {}

    int getId() const { return id; }
    int getAlumnoId() const { return alumnoId; }
    int getDictadoId() const { return dictadoId; }
};

#endif
