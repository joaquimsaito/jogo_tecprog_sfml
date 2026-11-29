#include "Menu.h"
#include "Jogo.h"
#include "Gerenciadores/Gerenciador_Grafico.h"
#include <iostream>
#include <filesystem>

#include <SFML/Window/Keyboard.hpp>

Menu::Menu() : Menu(nullptr) {}

Menu::Menu(Jogo* pJ) :
	Ente(),
	pJogo(pJ),
	opcao(0),
	atraso(0.3f),
	tempoMensagem(0.f),
	barra(),
	itens(), //
	indiceFase1(0), //
	indiceFase2(1), //
	indiceJogadores(2), //
	indiceSair(4) //
{
	itens.push_back("Fase 1");
	itens.push_back("Fase 2");
	itens.push_back("Jogadores: 1"); //
	itens.push_back("Ranking (em breve)");
	itens.push_back("Sair");

	barra.setFillColor(sf::Color(70, 70, 110));
	pFig = &barra;

	if (pGG) {
		if (!pGG->carregarFonte("assets/fonte.ttf")) {
			if (!pGG->carregarFonte("../assets/fonte.ttf")) {
				pGG->carregarFonte("C:/Windows/Fonts/arial.ttf");
			}
		}
	}
}

Menu::~Menu() {
	pJogo = nullptr;
}


const bool Menu::habilitado(const int indice) const {
	return indice == indiceFase1 || indice == indiceFase2 || indice == indiceJogadores || indice == indiceSair; //
}

void Menu::confirmar() {
	if (!pJogo) return;

	if (opcao == indiceFase1) { //
		pJogo->iniciarFase1();
	}
	else if (opcao == indiceFase2) { //
		pJogo->iniciarFase2();
	}
	else if (opcao == indiceJogadores) { //
		pJogo->alternarJogadores(); //
		if (pJogo->getDoisJogadores()) itens[indiceJogadores] = "Jogadores: 2"; //
		else itens[indiceJogadores] = "Jogadores: 1"; //
	} //
	else if (opcao == indiceSair) { //
		pJogo->sair();
	}
	else {
		tempoMensagem = 2.f;
	}
}

void Menu::reiniciar() {
	opcao = 0;
	atraso = 0.3f;
	tempoMensagem = 0.f;
}

void Menu::executar() {
	const float dt = getDt();
	if (atraso > 0.f) atraso -= dt;
	if (tempoMensagem > 0.f) tempoMensagem -= dt;

	const int total = static_cast<int>(itens.size());

	if (atraso <= 0.f) {
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
			sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
			opcao--;
			if (opcao < 0) opcao = total - 1;
			atraso = 0.18f;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) ||
			sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
			opcao++;
			if (opcao >= total) opcao = 0;
			atraso = 0.18f;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
			atraso = 0.18f;
			confirmar();
			return;
		}
	}

	if (!pGG) return;

	const sf::Vector2u janela = pGG->getTamanhoJanela();
	const float largura = static_cast<float>(janela.x);
	const float altura = static_cast<float>(janela.y);
	const float xItens = largura / 2.f - 260.f;

	pGG->desenharTexto("JOGO++", sf::Vector2f(largura / 2.f - 120.f, altura * 0.10f), 72, sf::Color::White);

	for (int i = 0; i < total; i++) {
		const float y = altura * 0.32f + i * 72.f;

		if (i == opcao) {
			barra.setSize(sf::Vector2f(520.f, 56.f));
			barra.setPosition(sf::Vector2f(xItens - 20.f, y - 4.f));
			if (i == opcao) barra.setFillColor(sf::Color(110, 110, 170));
			else barra.setFillColor(sf::Color(45, 45, 70));
			desenhar();
		}

		sf::Color cor = sf::Color::White;
		if (!habilitado(i)) cor = sf::Color(120, 120, 120);
		else if (i == opcao) cor = sf::Color::Yellow;
		pGG->desenharTexto(itens[i], sf::Vector2f(xItens, y), 32, cor);
	}

	if (tempoMensagem > 0.f)
		pGG->desenharTexto("Indisponivel por enquanto.", sf::Vector2f(xItens - 60.f, altura * 0.82f), 24, sf::Color(255, 150, 60)); //

	pGG->desenharTexto("Setas ou W/S: mover   Enter: escolher   Esc (na fase): voltar ao menu", sf::Vector2f(xItens - 140.f, altura * 0.92f), 20, sf::Color(170, 170, 190));
}
