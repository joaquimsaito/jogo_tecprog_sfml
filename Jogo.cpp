#include "Jogo.h"
#include "Ente.h"
#include "Entidades/Jogador.h"
#include "Fases/FasePrimeira.h"
#include "Fases/FaseSegunda.h"
#include "Menu.h"
#include "Ranking.h" //
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream> //
#include <string> //

Jogo::Jogo() :
    GG(),
    pJog1(nullptr),
    pJog2(nullptr),
    ranking(), //
    doisJogadores(false),
    pFase(nullptr),
    pMenu(nullptr), //
    mostrandoRanking(false) //
{
    srand(time(0));
    Ente::setGG(&GG);

    if (!GG.carregarFolha("assets/sprites.png")) {
        if (!GG.carregarFolha("../assets/sprites.png")) {
            std::cerr << "Folha de sprites nao encontrada (assets/sprites.png); usando retangulos." << std::endl;
        }
    }

    if (!GG.carregarFonte("assets/fonte.ttf") && //
        !GG.carregarFonte("../assets/fonte.ttf") && //
        !GG.carregarFonte("C:/Windows/Fonts/arial.ttf")) //
        std::cerr << "Fonte nao encontrada (assets/fonte.ttf); textos nao serao exibidos." << std::endl; //

    GG.carregarTextura("cenario1", "cenario.png");
    GG.carregarTextura("cenario2", "cenario2.png");
    GG.carregarTextura("chao1", "chao.png");
    GG.carregarTextura("chao2", "chao2.png");

    pJog1 = new Entidades::Personagens::Jogador();
    pJog2 = new Entidades::Personagens::Jogador(true); //
    pMenu = new Menu(this);
}

Jogo::~Jogo() {
    delete pMenu;
    pMenu = nullptr;

    delete pFase;
    pFase = nullptr;

    delete pJog1;
    pJog1 = nullptr;

    delete pJog2;
    pJog2 = nullptr;

    Ente::setGG(nullptr);
}

void Jogo::iniciarFase1() {
    delete pFase;
    pFase = new Fases::FasePrimeira();
    incluirJogadores();
}

void Jogo::iniciarFase2() {
    delete pFase;
    pFase = new Fases::FaseSegunda();
    incluirJogadores();
}

void Jogo::carregarJogada() { //
    std::ifstream arquivo("jogada.sav"); //
    std::string cenario; //
    int quantidade = 0; //
    if (!(arquivo >> cenario >> quantidade)) return; //

    delete pFase; //
    if (cenario == "cenario2") pFase = new Fases::FaseSegunda(true); //
    else pFase = new Fases::FasePrimeira(true); //
    doisJogadores = quantidade == 2; //
    incluirJogadores(); // reinicia; o recuperar sobrescreve em seguida
    pFase->recuperar(arquivo); //
} //

void Jogo::incluirJogadores() {
    pFase->incluirJogador(pJog1);
    pJog1->reiniciar(pJog1->getPosicao());
    if (doisJogadores) {
        pFase->incluirJogador(pJog2);
        pJog2->reiniciar(pJog2->getPosicao());
    }
}

void Jogo::alternarJogadores() {
    doisJogadores = !doisJogadores;
}

const bool Jogo::getDoisJogadores() const {
    return doisJogadores;
}

void Jogo::mostrarRanking() { //
    mostrandoRanking = true; //
} //

void Jogo::setNome(const bool seg, const std::string& n) { //
    if (seg) pJog2->setNome(n); //
    else pJog1->setNome(n); //
} //

const std::string Jogo::getNome(const bool seg) const { //
    if (seg) return pJog2->getNome(); //
    return pJog1->getNome(); //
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
            if (pFase->getConfirmada()) {
                ranking.incluir(pJog1->getPontos(), pJog1->getNome()); //
                if (doisJogadores) ranking.incluir(pJog2->getPontos(), pJog2->getNome()); //
                voltarAoMenu();
            }
            else if (pFase->getSairParaMenu()) { //
                voltarAoMenu(); //
            } //
        }
        else if (mostrandoRanking) {
            ranking.executar(); //
            if (GG.getEscape()) mostrandoRanking = false;
        }
        else {
            pMenu->executar();
        }
        GG.mostrar();
    }
}