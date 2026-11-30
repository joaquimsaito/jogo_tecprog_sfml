#include "FasePrimeira.h"
#include "../Entidades/Zlurp.h"
#include "../Entidades/Gelatina.h"

#include <cstdlib>

using namespace Fases;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

FasePrimeira::FasePrimeira() : FasePrimeira(false) {} //

FasePrimeira::FasePrimeira(const bool recuperar) : //
	Fase("cenario1", "chao1"),
	maxBogs(4), //
	maxZlurps(4),
	maxGelatinas(4)
{
	criarCenario(recuperar); //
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

Entidades::Entidade* FasePrimeira::criarEntidade(const std::string& tag, std::istream& buffer) { //
	if (tag == "zlurp") { //
		Zlurp* pZlurp = new Zlurp(); //
		incluirInimigo(pZlurp); //
		return pZlurp; //
	} //
	if (tag == "gelatina") { //
		Gelatina* pGel = new Gelatina(); //
		incluirObstaculo(pGel, sf::Vector2f(0.f, 0.f)); // posicao vem do recuperar
		return pGel; //
	} //
	return Fase::criarEntidade(tag, buffer); //
} //
