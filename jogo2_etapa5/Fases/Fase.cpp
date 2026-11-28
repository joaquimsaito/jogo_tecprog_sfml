#include "Fase.h"
#include "../Entidades/Jogador.h"
#include "../Entidades/Chao.h"
#include "../Entidades/Plataforma.h"
#include "../Entidades/Bog.h"
#include "../Gerenciadores/Gerenciador_Grafico.h"

#include <cstdlib>

using namespace Fases;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

Fase::Fase() :
	Ente(),
	lista_ents(),
	GC(),
	pJog1(nullptr),
	maxBogs(4),
	maxPlataformas(5),
	minEnts(3),
	tamanhoMundo(1280.f, 720.f),
	posInicialJogador(100.f, 100.f),
	topoChao(0.f)
{
	if (pGG) {
		const sf::Vector2u janela = pGG->getTamanhoJanela();
		tamanhoMundo = sf::Vector2f(static_cast<float>(janela.x), static_cast<float>(janela.y));
	}
	GC.setLimitesMundo(tamanhoMundo);
}

Fase::~Fase() {
	//a Fase eh dona das entidades da lista (o Jogador continua sendo do Jogo)
	pJog1 = nullptr;
}


void Fase::setJogador(Jogador* pJ) {
	pJog1 = pJ;
	GC.setJogador(pJ);
	if (pJ) {
		posInicialJogador = sf::Vector2f(100.f, topoChao - pJ->getTamanho().y);
		pJ->setPosicao(posInicialJogador);
	}
}

int Fase::sortear(const int maxEnts) {
	return minEnts + rand() % (maxEnts - minEnts + 1);
}

void Fase::criarChao() {
	Entidades::Chao* pChao = new Entidades::Chao();
	pChao->ajustarAoMundo(tamanhoMundo);
	topoChao = pChao->getPosicao().y;
	lista_ents.incluir(pChao);
	GC.setChao(pChao);
}

void Fase::incluirInimigo(Inimigo* pInim) {
	if (!pInim) return;
	const int faixa = static_cast<int>(tamanhoMundo.x) - 400;
	const float x = faixa > 0 ? 300.f + static_cast<float>(rand() % faixa) : 300.f; //longe do ponto de partida do jogador
	pInim->setPosicao(sf::Vector2f(x, topoChao - pInim->getTamanho().y));
	lista_ents.incluir(pInim);
	GC.incluirInimigo(pInim);
}

void Fase::incluirObstaculo(Obstaculo* pObs, const sf::Vector2f& pos) {
	if (!pObs) return;
	pObs->setPosicao(pos);
	lista_ents.incluir(pObs);
	GC.incluirObstaculo(pObs);
}

void Fase::criarInimFaceis() {
	const int quantidade = sortear(maxBogs);
	for (int i = 0; i < quantidade; i++) {
		Bog* pBog = new Bog(rand() % 5 + 1);
		//... posicao onde serao colocados e
		//inclusao na lista de entidades
		incluirInimigo(pBog);
	}
}

void Fase::criarPlataformas() {
	const int quantidade = sortear(maxPlataformas);
	for (int i = 0; i < quantidade; i++) {
		Plataforma* pPlat = new Plataforma(rand() % 100 < 30); //30% de chance de nascer com metade do tamanho
		//... posicao onde serao colocados e
		//inclusao na lista de entidades
		const float x = (i + 1) * tamanhoMundo.x / (quantidade + 1) - pPlat->getTamanho().x / 2.f;
		const float y = topoChao - 140.f - (i % 2) * 130.f; //dois andares, alcancaveis pelo pulo (~183 px)
		incluirObstaculo(pPlat, sf::Vector2f(x, y));
	}
}

void Fase::criarCenario() {
	criarChao();
	criarObstaculos();
	criarInimigos();
}

void Fase::executar() {
	//executa primeiro; depois o GC corrige as posicoes; so entao desenha (nada eh desenhado "atravessando" o chao)
	lista_ents.executar();
	if (pJog1)
		pJog1->executar();

	GC.executar();

	// provisorio: ao morrer o jogador renasce no ponto inicial.
	if (pJog1 && !pJog1->estaVivo())
		pJog1->reiniciar(posInicialJogador);

	lista_ents.desenhar();
	if (pJog1)
		pJog1->desenhar(); // por ultimo: fica por cima
}
