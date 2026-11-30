#include "Fase.h"
#include "../Entidades/Jogador.h"
#include "../Entidades/Chao.h"
#include "../Entidades/Plataforma.h"
#include "../Entidades/Bog.h"
#include "../Entidades/Projetil.h"
#include "../Gerenciadores/Gerenciador_Grafico.h"

#include <SFML/Window/Keyboard.hpp>
#include <cstdlib>
#include <string>

using namespace Fases;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

Fase::Fase() : Fase("", "") {}

Fase::Fase(const std::string& cenario, const std::string& chao) :
	Ente(),
	lista_ents(),
	GC(),
	jogadores(),
	maxBogs(4),
	maxPlataformas(5),
	minEnts(3),
	tamanhoMundo(0.f, 0.f),
	posInicialJogador(100.f, 100.f),
	pChao(nullptr),
	concluida(false),
	derrota(false),
	confirmada(false),
	pausada(false), //
	sairParaMenu(false), //
	atraso(0.3f),
	nomeCenario(cenario),
	nomeChao(chao)
{
	if (pGG) {
		const sf::Vector2u janela = pGG->getTamanhoJanela();
		tamanhoMundo = sf::Vector2f(static_cast<float>(janela.x), static_cast<float>(janela.y));
	}
	GC.setLimitesMundo(&tamanhoMundo);
}

Fase::~Fase() {
	pChao = nullptr;
	jogadores.clear();
}


void Fase::incluirJogador(Jogador* pJ) {
	if (pJ) jogadores.push_back(pJ);
	GC.incluirJogador(pJ);
	if (pJ) {
		posInicialJogador = sf::Vector2f(100.f, pChao->getPosicao().y - pJ->getTamanho().y);
		pJ->setPosicao(posicaoInicial(jogadores.size() - 1));
	}
}

sf::Vector2f Fase::posicaoInicial(const std::size_t indice) const {
	return sf::Vector2f(posInicialJogador.x + 60.f * static_cast<float>(indice), posInicialJogador.y);
}

const bool Fase::getConfirmada() const {
	return confirmada;
}

const bool Fase::getSairParaMenu() const { //
	return sairParaMenu; //
} //

int Fase::sortear(const int maxEnts) {
	return minEnts + rand() % (maxEnts - minEnts + 1);
}

void Fase::criarChao() {
	pChao = new Entidades::Chao();
	pChao->ajustarAoMundo(tamanhoMundo);
	pChao->setTextura(nomeChao);
	lista_ents.incluir(pChao);
	GC.setChao(pChao);
}

void Fase::incluirInimigo(Inimigo* pInim) {
	if (!pInim) return;
	const int faixa = static_cast<int>(tamanhoMundo.x) - 400;
	float x = 300.f;
	if (faixa > 0) x += static_cast<float>(rand() % faixa);
	pInim->setPosicao(sf::Vector2f(x, pChao->getPosicao().y - pInim->getTamanho().y));
	lista_ents.incluir(pInim);
	GC.incluirInimigo(pInim);
}

void Fase::incluirObstaculo(Obstaculo* pObs, const sf::Vector2f& pos) {
	if (!pObs) return;
	pObs->setPosicao(pos);
	lista_ents.incluir(pObs);
	GC.incluirObstaculo(pObs);
}

void Fase::incluirProjetil(Entidades::Projetil* pProj) {
	if (!pProj) return;
	lista_ents.incluir(pProj);
	GC.incluirProjetil(pProj);
}

void Fase::criarBogs() {
	const int quantidade = sortear(maxBogs);
	for (int i = 0; i < quantidade; i++) {
		Bog* pBog = new Bog(rand() % 5 + 1);
		incluirInimigo(pBog);
	}
}

void Fase::criarPlataformas() {
	const int quantidade = sortear(maxPlataformas);
	for (int i = 0; i < quantidade; i++) {
		Plataforma* pPlat = new Plataforma(rand() % 100 < 30);
		const float x = (i + 1) * tamanhoMundo.x / (quantidade + 1) - pPlat->getTamanho().x / 2.f;
		const float y = pChao->getPosicao().y - 160.f - (i % 2) * 150.f;
		incluirObstaculo(pPlat, sf::Vector2f(x, y));
	}
}

void Fase::criarCenario() {
	criarChao();
	criarObstaculos();
	criarInimigos();
}

void Fase::desenharHUD() {
	if (!pGG) return;

	for (std::size_t i = 0; i < jogadores.size(); i++) {
		const std::string linha = "J" + std::to_string(i + 1) + "  Vidas: " + std::to_string(jogadores[i]->getNumVidas()) + "  Pontos: " + std::to_string(jogadores[i]->getPontos());
		pGG->desenharTexto(linha, sf::Vector2f(20.f, 10.f + 32.f * static_cast<float>(i)), 20, sf::Color::White);
	}
}

void Fase::desenharResultado() {
	if (!pGG) return;

	const sf::Vector2u janela = pGG->getTamanhoJanela();
	const float x = static_cast<float>(janela.x) / 2.f - 250.f;
	const float y = static_cast<float>(janela.y) * 0.25f;

	std::string titulo = "FASE CONCLUIDA";
	sf::Color cor = sf::Color::Yellow;
	if (derrota) {
		titulo = "FIM DE JOGO";
		cor = sf::Color(255, 90, 90);
	}
	pGG->desenharTexto(titulo, sf::Vector2f(x, y), 60, cor);

	for (std::size_t i = 0; i < jogadores.size(); i++) {
		const std::string linha = jogadores[i]->getNome() + ": " + std::to_string(jogadores[i]->getPontos()) + " pontos"; //
		pGG->desenharTexto(linha, sf::Vector2f(x, y + 110.f + 44.f * static_cast<float>(i)), 30, sf::Color::White);
	}

	if (atraso <= 0.f)
		pGG->desenharTexto("Enter: continuar", sf::Vector2f(x, y + 110.f + 44.f * static_cast<float>(jogadores.size()) + 30.f), 30, sf::Color(170, 170, 190));
}

void Fase::executar() {
	if (pGG && pGG->getEscape() && !concluida && !derrota) pausada = !pausada; //

	if (pausada) { //
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::M)) sairParaMenu = true; //
	} //
	else if (!concluida && !derrota) { //
		lista_ents.executar();
		for (std::size_t i = 0; i < jogadores.size(); i++)
			jogadores[i]->executar();

		GC.executar();

		Inimigo* pCaido = GC.retirarInimigoCaido();
		while (pCaido) {
			lista_ents.remover(pCaido);
			pCaido = GC.retirarInimigoCaido();
		}

		bool algumVivo = false;
		for (std::size_t i = 0; i < jogadores.size(); i++)
			if (jogadores[i]->estaVivo()) algumVivo = true;

		derrota = !algumVivo;
		concluida = !derrota && GC.todosNeutralizados();
	}
	else if (atraso > 0.f) {
		atraso -= getDt();
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
		confirmada = true;
	}

	if (pGG) pGG->desenharCenario(nomeCenario);
	lista_ents.desenhar();

	for (std::size_t i = 0; i < jogadores.size(); i++)
		jogadores[i]->desenhar();

	desenharHUD();
	if (concluida || derrota) desenharResultado();
	else if (pausada && pGG) { //
		const sf::Vector2u janela = pGG->getTamanhoJanela(); //
		const float x = static_cast<float>(janela.x) / 2.f - 250.f; //
		const float y = static_cast<float>(janela.y) * 0.25f; //
		pGG->desenharTexto("PAUSADO", sf::Vector2f(x, y), 60, sf::Color::Yellow); //
		pGG->desenharTexto("Esc: continuar   M: menu", sf::Vector2f(x, y + 110.f), 30, sf::Color::White); //
	} //
}
