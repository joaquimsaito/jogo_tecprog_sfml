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
    Entidades::Personagens::Jogador* pJog2; //
    bool doisJogadores; //
    Fases::Fase* pFase;
    Menu* pMenu;
    void incluirJogadores(); //

public:
    Jogo();
    ~Jogo();

    void iniciarFase1();
    void iniciarFase2();
    void voltarAoMenu();
    void sair();
    void alternarJogadores(); //
    const bool getDoisJogadores() const; //

    void executar();
};
