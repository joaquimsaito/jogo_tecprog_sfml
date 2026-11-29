#include "FaseSegunda.h"
#include "../Entidades/Zlurp.h"

#include <cstdlib>

using namespace Fases;
using namespace Entidades::Personagens;

FaseSegunda::FaseSegunda() :
	Fase("cenario2", "chao2"),
	maxZlurps(6)
{
	criarCenario();
}

FaseSegunda::~FaseSegunda() {}


void FaseSegunda::criarInimMedios() {
	const int quantidade = sortear(maxZlurps);
	for (int i = 0; i < quantidade; i++) {
		Zlurp* pZlurp = new Zlurp(rand() % 3 + 3);
		incluirInimigo(pZlurp);
	}
}

void FaseSegunda::criarInimigos() {
	criarInimMedios();
}

void FaseSegunda::criarObstaculos() {
	criarPlataformas();
}