#include "FasePrimeira.h"
#include "../Entidades/Zlurp.h"
#include "../Entidades/Gelatina.h"

#include <cstdlib>

using namespace Fases;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

FasePrimeira::FasePrimeira() :
	Fase("cenario1", "chao1"),
	maxZlurps(4),
	maxGelatinas(4)
{
	criarCenario(); //uma unica vez, na criacao da fase
}

FasePrimeira::~FasePrimeira() {}


void FasePrimeira::criarInimMedios() {
	const int quantidade = sortear(maxZlurps);
	for (int i = 0; i < quantidade; i++) {
		Zlurp* pZlurp = new Zlurp(rand() % 5 + 1);
		//... posicao onde serao colocados e
		//inclusao na lista de entidades
		incluirInimigo(pZlurp);
	}
}

void FasePrimeira::criarObstMedios() {
	const int quantidade = sortear(maxGelatinas);
	for (int i = 0; i < quantidade; i++) {
		Gelatina* pGel = new Gelatina(100.f + static_cast<float>(rand() % 81));
		//... posicao onde serao colocados e
		//inclusao na lista de entidades
		const float faixa = tamanhoMundo.x * 0.65f / quantidade;
		const float x = tamanhoMundo.x * 0.3f + (i + 0.5f) * faixa - pGel->getTamanho().x / 2.f;
		incluirObstaculo(pGel, sf::Vector2f(x, topoChao - pGel->getTamanho().y));
	}
}

void FasePrimeira::criarInimigos() {
	criarInimFaceis();
	criarInimMedios();
}

void FasePrimeira::criarObstaculos() {
	criarPlataformas();
	criarObstMedios();
}
