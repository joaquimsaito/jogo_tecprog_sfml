#pragma once

#include "Lista.h"
#include <iostream> //

namespace Entidades { class Entidade; }

namespace Listas {
    class ListaEntidades {
    private:
        Listas::Lista<Entidades::Entidade> LEs;
    public:
        ListaEntidades();
        ~ListaEntidades();

        void incluir(Entidades::Entidade* pE);
        void remover(Entidades::Entidade* pE); //
        void executar();
        void desenhar();
        void salvar(std::ostream& buffer); //
        void limpar();
    };
}
