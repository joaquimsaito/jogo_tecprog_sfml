#include "FasePrimeira.h"
#include "../Entidades/Zlurp.h"
#include "../Entidades/Gelatina.h"

#include <cstdlib>

using namespace Fases;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

FasePrimeira::FasePrimeira() :
	Fase("cenario1", "chao1"),
	maxBogs(4), //
	maxZlurps(4),
	maxGelatinas(4)
{
	criarCenario();
}

FasePrimeira::~FasePrimeira() {}


void FasePrimeira::criarZlurps() {
	const int quantidade = sortear(maxZlurps);
	for (int i = 0; i < quantidade; i++) {
		Zlurp* pZlurp = new Zlurp(rand() % 5 + 1);
		incluirInimigo(pZlurp);
	}
}

void FasePrimeira::criarGelatinas() {
	const int quantidade = sortear(maxGelatinas);
	for (int i = 0; i < quantidade; i++)
		incluirNaFaixa(new Gelatina(100.f + static_cast<float>(rand() % 81)), i, quantidade); //
}

void FasePrimeira::criarInimigos() {
	criarBogs(maxBogs, 1); //
	criarZlurps();
}

void FasePrimeira::criarObstaculos() {
	criarPlataformas();
	criarGelatinas();
}
