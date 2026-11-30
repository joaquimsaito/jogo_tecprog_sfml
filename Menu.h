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
    bool digitando;
    bool temJogada; //
    std::string texto;

    const bool habilitado(const int indice) const;
    void navegar(); //
    void confirmar();
    void digitar();
    void atualizarItens(); //
    void desenharItens(); //

public:
    Menu();
    Menu(Jogo* pJ);
    ~Menu();

    void reiniciar();
    void executar();
};
