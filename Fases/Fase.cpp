#include "Fase.h"
#include "../Entidades/Jogador.h"
#include "../Entidades/Chao.h"
#include "../Entidades/Plataforma.h"
#include "../Entidades/Bog.h"
#include "../Entidades/Projetil.h"
#include "../Gerenciadores/Gerenciador_Grafico.h"

#include <cstdlib>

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
	topoChao(0.f),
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
	jogadores.clear();
}


void Fase::incluirJogador(Jogador* pJ) {
	if (pJ) jogadores.push_back(pJ);
	GC.incluirJogador(pJ);
	if (pJ) {
		posInicialJogador = sf::Vector2f(100.f, topoChao - pJ->getTamanho().y);
		pJ->setPosicao(posicaoInicial(jogadores.size() - 1));
	}
}

sf::Vector2f Fase::posicaoInicial(const std::size_t indice) const {
	return sf::Vector2f(posInicialJogador.x + 60.f * static_cast<float>(indice), posInicialJogador.y);
}

int Fase::sortear(const int maxEnts) {
	return minEnts + rand() % (maxEnts - minEnts + 1);
}

void Fase::criarChao() {
	Entidades::Chao* pChao = new Entidades::Chao();
	pChao->ajustarAoMundo(tamanhoMundo);
	pChao->setTextura(nomeChao);
	topoChao = pChao->getPosicao().y;
	lista_ents.incluir(pChao);
	GC.setChao(pChao);
}

void Fase::incluirInimigo(Inimigo* pInim) {
	if (!pInim) return;
	const int faixa = static_cast<int>(tamanhoMundo.x) - 400;
	float x = 300.f;
	if (faixa > 0) x += static_cast<float>(rand() % faixa);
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
		const float y = topoChao - 160.f - (i % 2) * 150.f;
		incluirObstaculo(pPlat, sf::Vector2f(x, y));
	}
}

void Fase::criarCenario() {
	criarChao();
	criarObstaculos();
	criarInimigos();
}

void Fase::executar() {
	lista_ents.executar();
	for (std::size_t i = 0; i < jogadores.size(); i++)
		jogadores[i]->executar();

	GC.executar();

	for (std::size_t i = 0; i < jogadores.size(); i++)
		if (!jogadores[i]->estaVivo())
			jogadores[i]->reiniciar(posicaoInicial(i));

	if (pGG) pGG->desenharCenario(nomeCenario);
	lista_ents.desenhar();

	for (std::size_t i = 0; i < jogadores.size(); i++)
		jogadores[i]->desenhar();
}
