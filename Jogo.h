#pragma once

#include "Gerenciadores/Gerenciador_Grafico.h"
#include "Ranking.h" //
#include <string>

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
    Entidades::Personagens::Jogador* pJog2;
    Ranking ranking;
    bool doisJogadores;
    Fases::Fase* pFase;
    Menu* pMenu;
    bool mostrandoRanking; //
    void incluirJogadores();

public:
    Jogo();
    ~Jogo();

    void iniciarFase1();
    void iniciarFase2();
    void carregarJogada(); //
    void voltarAoMenu();
    void sair();
    void alternarJogadores();
    const bool getDoisJogadores() const;
    void mostrarRanking(); //
    void setNome(const bool seg, const std::string& n); //
    const std::string getNome(const bool seg) const; //

    void executar();
};
