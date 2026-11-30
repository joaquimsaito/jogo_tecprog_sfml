#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Ente.h"

class Jogo;

class Menu : public Ente {
private:
    Jogo* pJogo;
    int opcao;
    float atraso;
    sf::RectangleShape barra;
    std::vector<std::string> itens;
    const int indiceFase1;
    const int indiceFase2;
    const int indiceJogadores;
    const int indiceNome1; //
    const int indiceNome2; //
    const int indiceRanking; //
    const int indiceSair;
    bool digitando; //
    std::string texto; //

    const bool habilitado(const int indice) const;
    void confirmar();
    void digitar(); //
    void atualizarNomes(); //

public:
    Menu();
    Menu(Jogo* pJ);
    ~Menu();

    void reiniciar();

    void executar();
};
