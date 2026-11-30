#include "FaseSegunda.h"
#include "../Entidades/Glorp.h"
#include "../Entidades/Projetil.h"
#include "../Entidades/Espinho.h"

#include <cstdlib>

using namespace Fases;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

FaseSegunda::FaseSegunda() : FaseSegunda(false) {} //

FaseSegunda::FaseSegunda(const bool recuperar) : //
	Fase("cenario2", "chao2"),
	maxBogs(5),
	maxGlorps(4),
	maxProjeteis(2),
	maxEspinhos(4), //
	glorps() //
{
	criarCenario(recuperar); //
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

Entidades::Entidade* FaseSegunda::criarEntidade(const std::string& tag, std::istream& buffer) { //
	if (tag == "glorp") { //
		int id = 0; //
		buffer >> id; //
		Glorp* pGlorp = new Glorp(); //
		pGlorp->setJogadores(&jogadores); //
		incluirInimigo(pGlorp); //
		glorps[id] = pGlorp; //
		return pGlorp; //
	} //
	if (tag == "projetil") { //
		int idChefao = -1; //
		buffer >> idChefao; //
		Entidades::Projetil* pProj = new Entidades::Projetil(); //
		if (glorps.count(idChefao) > 0) glorps[idChefao]->incluirProjetil(pProj); // refaz o relacionamento
		incluirProjetil(pProj); //
		return pProj; //
	} //
	if (tag == "espinho") { //
		Espinho* pEsp = new Espinho(); //
		incluirObstaculo(pEsp, sf::Vector2f(0.f, 0.f)); // posicao vem do recuperar
		return pEsp; //
	} //
	return Fase::criarEntidade(tag, buffer); //
} //
