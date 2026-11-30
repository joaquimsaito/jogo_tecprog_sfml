#pragma once //

#include <iostream> //

class Salvavel { //
public: //
    virtual ~Salvavel() {} //

    virtual void salvar(std::ostream& buffer) = 0; //
    virtual void recuperar(std::istream& buffer) = 0; //
}; //
