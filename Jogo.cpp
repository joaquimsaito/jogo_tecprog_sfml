#include "Jogo.h"
#include "Ente.h"
#include "Entidades/Jogador.h"
#include "Fases/FasePrimeira.h"
#include "Fases/FaseSegunda.h"
#include "Menu.h"
#include <SFML/Window/Keyboard.hpp>
#include <iostream>

Jogo::Jogo() :
    GG(),
    pJog1(nullptr),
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

    Ente::setGG(nullptr);
}

void Jogo::iniciarFase1() {
    delete pFase;
    pFase = new Fases::FasePrimeira();
    pFase->setJogador(pJog1); // o Jogador eh do Jogo; a Fase so o conhece
    pJog1->reiniciar(pJog1->getPosicao()); // vidas cheias e velocidade zerada ao (re)entrar na fase
}

void Jogo::iniciarFase2() {
    delete pFase;
    pFase = new Fases::FaseSegunda();
    pFase->setJogador(pJog1); // mesmo procedimento da Fase Primeira
    pJog1->reiniciar(pJog1->getPosicao());
}

void Jogo::voltarAoMenu() {
    delete pFase;
    pFase = nullptr; // nullptr = menu aberto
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
        // NOVO: sem fase ativa o menu eh executado; com fase, ela roda e Esc volta ao menu.
        if (pFase != nullptr) {
            pFase->executar(); // executa, resolve colisoes e desenha
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
                voltarAoMenu();
        }
        else {
            pMenu->executar();
        }
        GG.mostrar();
    }
}