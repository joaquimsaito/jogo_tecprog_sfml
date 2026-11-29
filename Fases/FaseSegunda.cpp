#include "FaseSegunda.h"
#include "../Entidades/Bog.h"
#include "../Entidades/Espinho.h"

#include <cstdlib>

using namespace Fases;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

FaseSegunda::FaseSegunda() :
	Fase("cenario2", "chao2"),
	maxBogs(5),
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

void FaseSegunda::criarEspinhos() {
	const int quantidade = sortear(maxEspinhos);
	for (int i = 0; i < quantidade; i++) {
		Espinho* pEsp = new Espinho();
		const float faixa = tamanhoMundo.x * 0.65f / quantidade;
		const float x = tamanhoMundo.x * 0.3f + (i + 0.5f) * faixa - pEsp->getTamanho().x / 2.f;
		incluirObstaculo(pEsp, sf::Vector2f(x, topoChao - pEsp->getTamanho().y));
	}
}

void FaseSegunda::criarInimigos() {
	criarBogs();
}

void FaseSegunda::criarObstaculos() {
	criarPlataformas();
	criarEspinhos();
}