#ifndef DICTADO_H
#define DICTADO_H

class Dictado {
private:
    int id;
    int cursoId;
    int profesorId;

public:
    Dictado(int id_, int cursoId_, int profesorId_)
        : id(id_), cursoId(cursoId_), profesorId(profesorId_) {}

    int getId() const { return id; }
    int getCursoId() const { return cursoId; }
    int getProfesorId() const { return profesorId; }
};

#endif
