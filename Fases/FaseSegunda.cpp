#include "FaseSegunda.h"
#include "../Entidades/Bog.h"
#include "../Entidades/Glorp.h"
#include "../Entidades/Projetil.h"
#include "../Entidades/Espinho.h"
#include "../Entidades/Chao.h" //

#include <cstdlib>

using namespace Fases;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

FaseSegunda::FaseSegunda() :
	Fase("cenario2", "chao2"),
	maxBogs(5),
	maxGlorps(4),
	maxProjeteis(2),
	maxEspinhos(4)
{
	criarCenario();
}

FaseSegunda::~FaseSegunda() {}


void FaseSegunda::criarBogs() {
	const int quantidade = sortear(maxBogs);
	for (int i = 0; i < quantidade; i++) {
		Bog* pBog = new Bog(rand() % 3 + 3);
		incluirInimigo(pBog);
	}
}

void FaseSegunda::criarGlorps() {
	const int quantidade = sortear(maxGlorps);
	for (int i = 0; i < quantidade; i++) {
		Glorp* pGlorp = new Glorp(rand() % 3 + 1);
		pGlorp->setJogadores(&jogadores);
		incluirInimigo(pGlorp);
		criarProjeteis(pGlorp);
	}
}

void FaseSegunda::criarProjeteis(Glorp* pGlorp) {
	for (int i = 0; i < maxProjeteis; i++) {
		Entidades::Projetil* pProj = new Entidades::Projetil();
		pGlorp->incluirProjetil(pProj);
		incluirProjetil(pProj);
	}
}

void FaseSegunda::criarEspinhos() {
	const int quantidade = sortear(maxEspinhos);
	for (int i = 0; i < quantidade; i++) {
		Espinho* pEsp = new Espinho(rand() % 5 + 1);
		const float faixa = tamanhoMundo.x * 0.65f / quantidade;
		const float x = tamanhoMundo.x * 0.3f + (i + 0.5f) * faixa - pEsp->getTamanho().x / 2.f;
		incluirObstaculo(pEsp, sf::Vector2f(x, pChao->getPosicao().y - pEsp->getTamanho().y)); //
	}
}

void FaseSegunda::criarInimigos() {
	criarBogs();
	criarGlorps();
}

void FaseSegunda::criarObstaculos() {
	criarPlataformas();
	criarEspinhos();
}