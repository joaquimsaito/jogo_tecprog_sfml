#include "Gerenciador_Colisoes.h"
#include "../Entidades/Chao.h"
#include "../Entidades/Jogador.h"
#include "../Entidades/Inimigo.h"
#include "../Entidades/Obstaculo.h"
#include "../Entidades/Projetil.h"

using namespace Gerenciadores;
using namespace Entidades; //
using namespace Entidades::Personagens; //
using namespace Entidades::Obstaculos; //

Gerenciador_Colisoes::Gerenciador_Colisoes() :
	LIs(),
	LOs(),
	LPs(),
	pJogadores(nullptr), //
	pChao(nullptr),
	limitesMundo(nullptr)
{
}

Gerenciador_Colisoes::~Gerenciador_Colisoes() {} //


void Gerenciador_Colisoes::setJogadores(const std::vector<Jogador*>* pJ) { //
	pJogadores = pJ; //
} //

void Gerenciador_Colisoes::setChao(Chao* pC) { //
	pChao = pC; //
}

void Gerenciador_Colisoes::setLimitesMundo(const sf::Vector2f* limites) {
	limitesMundo = limites;
}

void Gerenciador_Colisoes::incluirInimigo(Inimigo* pi) { //
	if (pi) LIs.push_back(pi);
}

void Gerenciador_Colisoes::incluirObstaculo(Obstaculo* po) { //
	if (po) LOs.push_back(po);
}

void Gerenciador_Colisoes::incluirProjetil(Projetil* pp) { //
	if (pp) LPs.insert(pp);
}

const bool Gerenciador_Colisoes::verificarColisao(const Entidade* pE1, const Entidade* pE2) const { //
	const sf::Vector2f p1 = pE1->getPosicao();
	const sf::Vector2f t1 = pE1->getTamanho();
	const sf::Vector2f p2 = pE2->getPosicao();
	const sf::Vector2f t2 = pE2->getTamanho();

	return p1.x < p2.x + t2.x && p1.x + t1.x > p2.x &&
		p1.y < p2.y + t2.y && p1.y + t1.y > p2.y;
}

void Gerenciador_Colisoes::pousarNoChao(Personagem* pPer) { //
	if (!verificarColisao(pPer, pChao)) return; //

	sf::Vector2f pos = pPer->getPosicao();
	pos.y = pChao->getPosicao().y - pPer->getTamanho().y;
	pPer->setPosicao(pos);

	sf::Vector2f vel = pPer->getVelocidade();
	if (vel.y > 0.f) vel.y = 0.f;
	pPer->setVelocidade(vel);
	pPer->setNoChao(true);
}

const bool Gerenciador_Colisoes::limitarAoMundo(Personagem* pPer) { //
	sf::Vector2f pos = pPer->getPosicao(); //
	const float maxX = limitesMundo->x - pPer->getTamanho().x; //
	if (pos.x < 0.f) pos.x = 0.f; //
	else if (pos.x > maxX) pos.x = maxX; //
	else return false; //
	pPer->setPosicao(pos); //
	return true; //
} //

void Gerenciador_Colisoes::tratarColisoesJogsObstacs(Jogador* pJog) { //
	for (Obstaculo* pObs : LOs) //
		if (pObs->getAtivo() && verificarColisao(pJog, pObs)) //
			pObs->obstaculizar(pJog);
}

void Gerenciador_Colisoes::tratarColisoesJogsInimgs(Jogador* pJog) { //
	for (Inimigo* pInim : LIs) //
		if (pInim->estaVivo() && verificarColisao(pJog, pInim)) //
			pJog->colidir(pInim);
}

void Gerenciador_Colisoes::tratarColisoesJogsProjeteis(Jogador* pJog) { //
	for (Projetil* pProj : LPs) //
		if (pProj->getAtivo() && verificarColisao(pJog, pProj)) //
			pJog->colidir(pProj);
}

void Gerenciador_Colisoes::tratarColisoesInimgsObstacs(Inimigo* pInim) { //
	if (pInim->getVelocidade().y < 0.f) return; // subindo: atravessa por baixo
	for (Obstaculo* pObs : LOs) { //
		if (pObs->getAtivo() && !pObs->getDanoso() && verificarColisao(pInim, pObs)) //
			if (pObs->bloquear(pInim)) pInim->inverterDirecao();
	} //
}

void Gerenciador_Colisoes::tratarProjeteis() {
	for (Projetil* pProj : LPs) { //
		if (!pProj->getAtivo()) continue; //
		const sf::Vector2f pos = pProj->getPosicao();
		const bool fora = pos.x + pProj->getTamanho().x < 0.f || pos.x > limitesMundo->x || pos.y > limitesMundo->y; //
		if (fora || verificarColisao(pProj, pChao)) pProj->desativar(); //
	}
}

Inimigo* Gerenciador_Colisoes::retirarInimigoCaido() { //
	if (!limitesMundo) return nullptr;
	for (std::vector<Inimigo*>::iterator it = LIs.begin(); it != LIs.end(); ++it) { // iterador: erase
		if (!(*it)->estaVivo() && (*it)->getPosicao().y > limitesMundo->y) { //
			Inimigo* pInim = *it; //
			LIs.erase(it);
			return pInim;
		}
	}
	return nullptr;
}

const bool Gerenciador_Colisoes::todosNeutralizados() const {
	for (Inimigo* pInim : LIs) //
		if (pInim->estaVivo()) return false; //
	return true;
}

void Gerenciador_Colisoes::executar() {
	if (!pJogadores || !pChao || !limitesMundo) return; //

	for (Inimigo* pInim : LIs) { //
		if (!pInim->estaVivo()) continue; //
		pousarNoChao(pInim); //
		tratarColisoesInimgsObstacs(pInim); //
		if (limitarAoMundo(pInim)) pInim->inverterDirecao(); //
	} //

	for (Jogador* pJog : *pJogadores) { //
		if (!pJog->estaVivo()) continue; //
		pousarNoChao(pJog); //
		tratarColisoesJogsObstacs(pJog); //
		tratarColisoesJogsInimgs(pJog); //
		tratarColisoesJogsProjeteis(pJog); //
		limitarAoMundo(pJog); //
	} //

	tratarProjeteis(); //
}