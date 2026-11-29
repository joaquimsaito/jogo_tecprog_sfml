#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Ente.h"
#

class Jogo;

class Menu : public Ente {
private:
    Jogo* pJogo;
    int opcao;
    float atraso;
    float tempoMensagem;
    sf::RectangleShape barra;
    std::vector<std::string> itens;
    const int indiceFase1; //
    const int indiceFase2; //
    const int indiceJogadores; //
    const int indiceSair; //

    const bool habilitado(const int indice) const;
    void confirmar();

public:
    Menu();
    Menu(Jogo* pJ);
    ~Menu();

    void reiniciar();

    void executar();
};
