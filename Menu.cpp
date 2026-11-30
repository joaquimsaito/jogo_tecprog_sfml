#include "Menu.h"
#include "Jogo.h"
#include "Gerenciadores/Gerenciador_Grafico.h"

#include <SFML/Window/Keyboard.hpp>
#include <fstream> //

Menu::Menu() : Menu(nullptr) {}

Menu::Menu(Jogo* pJ) :
	Ente(),
	pJogo(pJ),
	opcao(0),
	atraso(0.3f),
	barra(sf::Vector2f(520.f, 50.f)), //
	itens(),
	digitando(false),
	temJogada(false), //
	texto()
{
	itens.push_back("Fase 1");       // 0
	itens.push_back("Fase 2");       // 1
	itens.push_back("Jogadores: 1"); // 2
	itens.push_back("Nome J1");      // 3
	itens.push_back("Nome J2");      // 4
	itens.push_back("Ranking");      // 5
	itens.push_back("Carregar jogada"); // 6
	itens.push_back("Sair");         // 7

	barra.setFillColor(sf::Color(110, 110, 170)); //
	pFig = &barra;
	reiniciar(); // verifica o jogada.sav
}
Menu::~Menu() {
	pJogo = nullptr;
}


const bool Menu::habilitado(const int indice) const {
	if (indice == 4) return pJogo && pJogo->getDoisJogadores(); // Nome J2
	if (indice == 6) return temJogada; // Carregar jogada
	return true;
}

void Menu::confirmar() {
	if (!pJogo || !habilitado(opcao)) return;

	switch (opcao) { //
	case 0: pJogo->iniciarFase1(); break; //
	case 1: pJogo->iniciarFase2(); break; //
	case 2: pJogo->alternarJogadores(); break; //
	case 3: digitando = true; texto = pJogo->getNome(false); break; //
	case 4: digitando = true; texto = pJogo->getNome(true); break; //
	case 5: pJogo->mostrarRanking(); break; //
	case 6: pJogo->carregarJogada(); break; //
	case 7: pJogo->sair(); break; //
	} //
}

void Menu::navegar() { //
	const int total = static_cast<int>(itens.size());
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
	}
}

void Menu::digitar() {
	if (!pGG || !pJogo) return;

	if (pGG->getEscape()) {
		digitando = false;
		atraso = 0.3f;
		return;
	}

	const std::string& entrada = pGG->getEntrada();
	for (std::size_t i = 0; i < entrada.size(); i++) {
		const char c = entrada[i];
		if (c == 8) { // Backspace
			if (!texto.empty()) texto.pop_back(); //
		}
		else if (c == 13) { // Enter
			pJogo->setNome(opcao == 4, texto);
			digitando = false;
			atraso = 0.3f;
			return;
		}
		else if (c > 32 && c <= 126 && texto.size() < 12) { // sem espaco
			texto += c;
		}
	}
}

void Menu::atualizarItens() { //
	if (!pJogo) return;

	itens[2] = "Jogadores: 1";
	if (pJogo->getDoisJogadores()) itens[2] = "Jogadores: 2";

	std::string nome1 = pJogo->getNome(false);
	std::string nome2 = pJogo->getNome(true);
	if (digitando && opcao == 3) nome1 = texto + "_";
	if (digitando && opcao == 4) nome2 = texto + "_";
	itens[3] = "Nome J1: " + nome1;
	itens[4] = "Nome J2: " + nome2;
}

void Menu::desenharItens() { //
	if (!pGG) return;

	const sf::Vector2u janela = pGG->getTamanhoJanela();
	const float largura = static_cast<float>(janela.x);
	const float altura = static_cast<float>(janela.y);
	const float xItens = largura / 2.f - 260.f;

	pGG->desenharTexto("JOGO++", sf::Vector2f(largura / 2.f - 126.f, altura * 0.10f), 70, sf::Color::White);

	for (int i = 0; i < static_cast<int>(itens.size()); i++) {
		const float y = altura * 0.26f + i * 60.f;
		sf::Color cor = sf::Color::White;
		if (i == opcao) {
			barra.setPosition(sf::Vector2f(xItens - 20.f, y - 4.f));
			desenhar();
			cor = sf::Color::Yellow;
		}
		if (!habilitado(i)) cor = sf::Color(120, 120, 120);
		pGG->desenharTexto(itens[i], sf::Vector2f(xItens, y), 30, cor);
	}

	std::string ajuda = "Setas ou W/S: mover   Enter: escolher   Esc (na fase): pausar";
	if (digitando) ajuda = "Digite o nome (12 letras, sem espaco)   Enter: confirmar   Esc: cancelar";
	pGG->desenharTexto(ajuda, sf::Vector2f(xItens - 140.f, altura * 0.92f), 20, sf::Color(170, 170, 190));
}

void Menu::reiniciar() {
	opcao = 0;
	atraso = 0.3f;
	std::ifstream arquivo("jogada.sav"); //
	temJogada = arquivo.good(); //
}

void Menu::executar() {
	if (atraso > 0.f) atraso -= getDt();
	atualizarItens(); //
	desenharItens(); //
	if (digitando) digitar(); //
	else if (atraso <= 0.f) navegar(); //
}