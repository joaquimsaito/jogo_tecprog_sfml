#include "FaseSegunda.h"
#include "../Entidades/Glorp.h"
#include "../Entidades/Projetil.h"
#include "../Entidades/Espinho.h"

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
	for (int i = 0; i < quantidade; i++)
		incluirNaFaixa(new Espinho(rand() % 5 + 1), i, quantidade); //
}

void FaseSegunda::criarInimigos() {
	criarBogs(maxBogs, 3); //
	criarGlorps();
}

void FaseSegunda::criarObstaculos() {
	criarPlataformas();
	criarEspinhos();
}