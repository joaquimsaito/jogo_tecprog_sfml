#include "Menu.h"
#include "Jogo.h"
#include "Gerenciadores/Gerenciador_Grafico.h"

#include <SFML/Window/Keyboard.hpp>

Menu::Menu() : Menu(nullptr) {}

Menu::Menu(Jogo* pJ) :
	Ente(),
	pJogo(pJ),
	opcao(0),
	atraso(0.3f),
	barra(),
	itens(),
	indiceFase1(0),
	indiceFase2(1),
	indiceJogadores(2),
	indiceNome1(3), //
	indiceNome2(4), //
	indiceRanking(5), //
	indiceSair(6), //
	digitando(false), //
	texto() //
{
	itens.push_back("Fase 1");
	itens.push_back("Fase 2");
	itens.push_back("Jogadores: 1");
	itens.push_back(""); //
	itens.push_back(""); //
	itens.push_back("Ranking"); //
	itens.push_back("Sair");
	atualizarNomes(); //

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
	if (indice == indiceNome2) return pJogo && pJogo->getDoisJogadores(); //
	return true; //
}

void Menu::confirmar() {
	if (!pJogo || !habilitado(opcao)) return; //

	if (opcao == indiceFase1) {
		pJogo->iniciarFase1();
	}
	else if (opcao == indiceFase2) {
		pJogo->iniciarFase2();
	}
	else if (opcao == indiceJogadores) {
		pJogo->alternarJogadores();
		if (pJogo->getDoisJogadores()) itens[indiceJogadores] = "Jogadores: 2";
		else itens[indiceJogadores] = "Jogadores: 1";
	}
	else if (opcao == indiceNome1 || opcao == indiceNome2) { //
		digitando = true; //
		texto = pJogo->getNome(opcao == indiceNome2); //
	} //
	else if (opcao == indiceRanking) { //
		pJogo->mostrarRanking(); //
	} //
	else if (opcao == indiceSair) {
		pJogo->sair();
	}
}

void Menu::digitar() { //
	if (!pGG || !pJogo) return; //

	if (pGG->getEscape()) { //
		digitando = false; //
		atraso = 0.3f; //
		atualizarNomes(); //
		return; //
	} //

	const std::string& entrada = pGG->getEntrada(); //
	for (std::size_t i = 0; i < entrada.size(); i++) { //
		const char c = entrada[i]; //
		if (c == 8) { //
			if (!texto.empty()) texto.erase(texto.size() - 1); //
		} //
		else if (c == 13) { //
			pJogo->setNome(opcao == indiceNome2, texto); //
			digitando = false; //
			atraso = 0.3f; //
			atualizarNomes(); //
			return; //
		} //
		else if (c >= 32 && c <= 126 && texto.size() < 12) { //
			texto += c; //
		} //
	} //

	std::string rotulo = "Nome J1: "; //
	if (opcao == indiceNome2) rotulo = "Nome J2: "; //
	itens[opcao] = rotulo + texto + "_"; //
} //

void Menu::atualizarNomes() { //
	if (!pJogo) return; //
	itens[indiceNome1] = "Nome J1: " + pJogo->getNome(false); //
	itens[indiceNome2] = "Nome J2: " + pJogo->getNome(true); //
} //

void Menu::reiniciar() {
	opcao = 0;
	atraso = 0.3f;
}

void Menu::executar() {
	const float dt = getDt();
	if (atraso > 0.f) atraso -= dt;

	const int total = static_cast<int>(itens.size());

	if (digitando) { //
		digitar(); //
	} //
	else if (atraso <= 0.f) { //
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

	pGG->desenharTexto("JOGO++", sf::Vector2f(largura / 2.f - 126.f, altura * 0.10f), 70, sf::Color::White);

	for (int i = 0; i < total; i++) {
		const float y = altura * 0.26f + i * 60.f; //

		if (i == opcao) {
			barra.setSize(sf::Vector2f(520.f, 50.f)); //
			barra.setPosition(sf::Vector2f(xItens - 20.f, y - 4.f));
			if (i == opcao) barra.setFillColor(sf::Color(110, 110, 170));
			else barra.setFillColor(sf::Color(45, 45, 70));
			desenhar();
		}

		sf::Color cor = sf::Color::White;
		if (!habilitado(i)) cor = sf::Color(120, 120, 120);
		else if (i == opcao) cor = sf::Color::Yellow;
		pGG->desenharTexto(itens[i], sf::Vector2f(xItens, y), 30, cor);
	}
	std::string ajuda = "Setas ou W/S: mover   Enter: escolher   Esc (na fase): pausar"; //
	if (digitando) ajuda = "Digite o nome (12 letras)   Enter: confirmar   Esc: cancelar"; //
	pGG->desenharTexto(ajuda, sf::Vector2f(xItens - 140.f, altura * 0.92f), 20, sf::Color(170, 170, 190)); //
}
