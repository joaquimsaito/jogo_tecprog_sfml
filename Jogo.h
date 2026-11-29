#pragma once

#include <cstdlib>
#include <ctime>

#include "Gerenciadores/Gerenciador_Grafico.h"

namespace Entidades {
    namespace Personagens {
        class Jogador;
    }
}

namespace Fases {
    class Fase;
}

class Menu;

class Jogo {
private:
    Gerenciadores::Gerenciador_Grafico GG;
    Entidades::Personagens::Jogador* pJog1;
    Fases::Fase* pFase;
    Menu* pMenu;
    
public:
    Jogo();
    ~Jogo();

    void iniciarFase1();
    void iniciarFase2();
    void voltarAoMenu();
    void sair();

    void executar();
};
