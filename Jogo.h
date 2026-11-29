#pragma once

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
    Fases::Fase* pFase; // provisorio: so a Fase Primeira por enquanto
    Menu* pMenu;

public:
    Jogo();
    ~Jogo();

    void iniciarFase1();
    void voltarAoMenu();
    void sair();

    void executar();
};
