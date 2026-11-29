#include "Jogo.h"
#include "Ente.h"
#include "Entidades/Jogador.h"
#include "Fases/FasePrimeira.h"
#include "Fases/FaseSegunda.h"
#include "Menu.h"
#include <SFML/Window/Keyboard.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>

Jogo::Jogo() :
    GG(),
    pJog1(nullptr),
    pJog2(nullptr), //
    doisJogadores(false), //
    pFase(nullptr),
    pMenu(nullptr)
{
    srand(time(0));
    Ente::setGG(&GG);

    if (!GG.carregarFolha("assets/sprites.png")) {
        if (!GG.carregarFolha("../assets/sprites.png")) {
            std::cerr << "Folha de sprites nao encontrada (assets/sprites.png); usando retangulos." << std::endl;
        }
    }

    GG.carregarTextura("cenario1", "cenario.png");
    GG.carregarTextura("cenario2", "cenario2.png");
    GG.carregarTextura("chao1", "chao.png");
    GG.carregarTextura("chao2", "chao2.png");

    pJog1 = new Entidades::Personagens::Jogador();
    pMenu = new Menu(this);
}

Jogo::~Jogo() {
    delete pMenu;
    pMenu = nullptr;

    delete pFase;
    pFase = nullptr;

    delete pJog1;
    pJog1 = nullptr;

    delete pJog2; //
    pJog2 = nullptr; //

    Ente::setGG(nullptr);
}

void Jogo::iniciarFase1() {
    delete pFase;
    pFase = new Fases::FasePrimeira();
    incluirJogadores(); //
}

void Jogo::iniciarFase2() {
    delete pFase;
    pFase = new Fases::FaseSegunda();
    incluirJogadores(); //
}

void Jogo::incluirJogadores() { //
    pFase->incluirJogador(pJog1); //
    pJog1->reiniciar(pJog1->getPosicao()); //
    if (doisJogadores) { //
        if (!pJog2) pJog2 = new Entidades::Personagens::Jogador(true); //
        pFase->incluirJogador(pJog2); //
        pJog2->reiniciar(pJog2->getPosicao()); //
    } //
} //

void Jogo::alternarJogadores() { //
    doisJogadores = !doisJogadores; //
} //

const bool Jogo::getDoisJogadores() const { //
    return doisJogadores; //
} //

void Jogo::voltarAoMenu() {
    delete pFase;
    pFase = nullptr;
    pMenu->reiniciar();
}

void Jogo::sair() {
    GG.fechar();
}

void Jogo::executar() {
    while (GG.janelaAberta()) {
        GG.tratarEventos();
        GG.atualizarTempo();

        GG.limpar();
        if (pFase != nullptr) {
            pFase->executar();
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
                voltarAoMenu();
        }
        else {
            pMenu->executar();
        }
        GG.mostrar();
    }
}