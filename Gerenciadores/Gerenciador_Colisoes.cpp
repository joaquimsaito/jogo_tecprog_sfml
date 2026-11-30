#include "Gerenciador_Colisoes.h"
#include "../Entidades/Chao.h"
#include "../Entidades/Jogador.h"
#include "../Entidades/Inimigo.h"
#include "../Entidades/Obstaculo.h"
#include "../Entidades/Projetil.h"

#include <algorithm>

using namespace Gerenciadores;

Gerenciador_Colisoes::Gerenciador_Colisoes() :
	LIs(),
	LOs(),
	LJs(),
	LPs(),
	pChao(nullptr),
	limitesMundo(nullptr)
{
}

Gerenciador_Colisoes::~Gerenciador_Colisoes() {
	LIs.clear();
	LOs.clear();
	LJs.clear();
	LPs.clear();
	pChao = nullptr;
	limitesMundo = nullptr;
}


void Gerenciador_Colisoes::incluirJogador(Entidades::Personagens::Jogador* pJ) {
	if (pJ) LJs.push_back(pJ);
}

void Gerenciador_Colisoes::setChao(Entidades::Chao* pC) {
	if (pC) pChao = pC;
}

void Gerenciador_Colisoes::setLimitesMundo(const sf::Vector2f* limites) {
	limitesMundo = limites;
}

DadosColisao Gerenciador_Colisoes::calcularColisaoAABB(
	const Entidades::Entidade* pE1,
	const Entidades::Entidade* pE2
) const {
	DadosColisao resultado;
	if (!pE1 || !pE2) return resultado;

	const sf::Vector2f p1 = pE1->getPosicao();
	const sf::Vector2f t1 = pE1->getTamanho();
	const sf::Vector2f p2 = pE2->getPosicao();
	const sf::Vector2f t2 = pE2->getTamanho();

	const bool colisao =
		p1.x < p2.x + t2.x && p1.x + t1.x > p2.x &&
		p1.y < p2.y + t2.y && p1.y + t1.y > p2.y;

	if (!colisao) return resultado;

	resultado.houveColisao = true;
	resultado.sobreposicaoX = std::min(p1.x + t1.x, p2.x + t2.x) - std::max(p1.x, p2.x);
	resultado.sobreposicaoY = std::min(p1.y + t1.y, p2.y + t2.y) - std::max(p1.y, p2.y);
	return resultado;
}

void Gerenciador_Colisoes::pousarNoChao(Entidades::Personagens::Personagem* pPer) {
	if (!pChao || !pPer) return;
	if (!calcularColisaoAABB(pPer, pChao).houveColisao) return;

	sf::Vector2f pos = pPer->getPosicao();
	pos.y = pChao->getPosicao().y - pPer->getTamanho().y;
	pPer->setPosicao(pos);

	sf::Vector2f vel = pPer->getVelocidade();
	if (vel.y > 0.f) vel.y = 0.f;
	pPer->setVelocidade(vel);
	pPer->setNoChao(true);
}

void Gerenciador_Colisoes::tratarColisoesJogsObstacs(Entidades::Personagens::Jogador* pJog) {
	if (!pJog || !pJog->estaVivo()) return;

	for (std::list<Entidades::Obstaculos::Obstaculo*>::iterator it = LOs.begin(); it != LOs.end(); ++it) {
		Entidades::Obstaculos::Obstaculo* pObs = *it;
		if (pObs && pObs->getAtivo() && calcularColisaoAABB(pJog, pObs).houveColisao)
			pObs->obstaculizar(pJog);
	}
}

void Gerenciador_Colisoes::tratarColisoesJogsInimgs(Entidades::Personagens::Jogador* pJog) {
	if (!pJog || !pJog->estaVivo()) return;

	for (std::vector<Entidades::Personagens::Inimigo*>::iterator it = LIs.begin(); it != LIs.end(); ++it) {
		Entidades::Personagens::Inimigo* pInim = *it;
		if (!pInim || pInim->getNeutralizado()) continue;
		if (calcularColisaoAABB(pJog, pInim).houveColisao)
			pJog->colidir(pInim);
	}
}

void Gerenciador_Colisoes::tratarColisoesJogsProjeteis(Entidades::Personagens::Jogador* pJog) {
	if (!pJog || !pJog->estaVivo()) return;

	for (std::set<Entidades::Projetil*>::iterator it = LPs.begin(); it != LPs.end(); ++it) {
		Entidades::Projetil* pProj = *it;
		if (pProj && pProj->getAtivo() && calcularColisaoAABB(pJog, pProj).houveColisao)
			pJog->colidir(pProj);
	}
}

void Gerenciador_Colisoes::tratarColisoesInimgsObstacs() {
	for (std::vector<Entidades::Personagens::Inimigo*>::iterator it = LIs.begin(); it != LIs.end(); ++it) {
		Entidades::Personagens::Inimigo* pInim = *it;
		if (!pInim || pInim->getNeutralizado()) continue;

		for (std::list<Entidades::Obstaculos::Obstaculo*>::iterator ito = LOs.begin(); ito != LOs.end(); ++ito) {
			Entidades::Obstaculos::Obstaculo* pObs = *ito;
			if (pObs && pObs->getAtivo() && !pObs->getDanoso() && pInim->getVelocidade().y >= 0.f && calcularColisaoAABB(pInim, pObs).houveColisao) { //
				if (pObs->bloquear(pInim)) pInim->inverterDirecao();
			}
		}
	}
}

void Gerenciador_Colisoes::tratarProjeteis() {
	for (std::set<Entidades::Projetil*>::iterator it = LPs.begin(); it != LPs.end(); ++it) {
		Entidades::Projetil* pProj = *it;
		if (!pProj || !pProj->getAtivo()) continue;

		const sf::Vector2f pos = pProj->getPosicao();
		if (pChao && calcularColisaoAABB(pProj, pChao).houveColisao)
			pProj->desativar();
		else if (limitesMundo && (pos.x + pProj->getTamanho().x < 0.f || pos.x > limitesMundo->x || pos.y > limitesMundo->y))
			pProj->desativar();
	}
}

void Gerenciador_Colisoes::tratarLimitesDoMundo() {
	if (!limitesMundo || limitesMundo->x <= 0.f) return;

	for (std::vector<Entidades::Personagens::Jogador*>::iterator itj = LJs.begin(); itj != LJs.end(); ++itj) {
		Entidades::Personagens::Jogador* pJog = *itj;
		if (!pJog->estaVivo()) continue;
		sf::Vector2f pos = pJog->getPosicao();
		const float larg = pJog->getTamanho().x;
		if (pos.x < 0.f) pos.x = 0.f;
		else if (pos.x + larg > limitesMundo->x) pos.x = limitesMundo->x - larg;
		pJog->setPosicao(pos);
	}

	for (std::vector<Entidades::Personagens::Inimigo*>::iterator it = LIs.begin(); it != LIs.end(); ++it) {
		Entidades::Personagens::Inimigo* pInim = *it;
		if (!pInim || pInim->getNeutralizado()) continue;

		sf::Vector2f pos = pInim->getPosicao();
		const float larg = pInim->getTamanho().x;
		if (pos.x < 0.f) {
			pos.x = 0.f;
			if (pInim->getVelocidade().x < 0.f) pInim->inverterDirecao();
		}
		else if (pos.x + larg > limitesMundo->x) {
			pos.x = limitesMundo->x - larg;
			if (pInim->getVelocidade().x > 0.f) pInim->inverterDirecao();
		}
		pInim->setPosicao(pos);
	}
}

Entidades::Personagens::Inimigo* Gerenciador_Colisoes::retirarInimigoCaido() { //
	if (!limitesMundo) return nullptr; //
	for (std::vector<Entidades::Personagens::Inimigo*>::iterator it = LIs.begin(); it != LIs.end(); ++it) { //
		if ((*it)->getNeutralizado() && (*it)->getPosicao().y > limitesMundo->y) { //
			Entidades::Personagens::Inimigo* pInim = *it; //
			LIs.erase(it); //
			return pInim; //
		} //
	}
	return nullptr; //
}

const bool Gerenciador_Colisoes::todosNeutralizados() const {
	for (std::vector<Entidades::Personagens::Inimigo*>::const_iterator it = LIs.begin(); it != LIs.end(); ++it) {
		if (*it && !(*it)->getNeutralizado()) return false;
	}
	return true;
}

void Gerenciador_Colisoes::incluirInimigo(Entidades::Personagens::Inimigo* pi) {
	if (pi) LIs.push_back(pi);
}

void Gerenciador_Colisoes::incluirObstaculo(Entidades::Obstaculos::Obstaculo* po) {
	if (po) LOs.push_back(po);
}

void Gerenciador_Colisoes::incluirProjetil(Entidades::Projetil* pp) {
	if (pp) LPs.insert(pp);
}

void Gerenciador_Colisoes::executar() {
	for (std::vector<Entidades::Personagens::Jogador*>::iterator itj = LJs.begin(); itj != LJs.end(); ++itj) {
		if ((*itj)->estaVivo()) pousarNoChao(*itj);
	}
	for (std::vector<Entidades::Personagens::Inimigo*>::iterator it = LIs.begin(); it != LIs.end(); ++it) {
		if (*it && !(*it)->getNeutralizado()) pousarNoChao(*it);
	}

	for (std::vector<Entidades::Personagens::Jogador*>::iterator itj = LJs.begin(); itj != LJs.end(); ++itj)
		tratarColisoesJogsObstacs(*itj);
	tratarColisoesInimgsObstacs();
	for (std::vector<Entidades::Personagens::Jogador*>::iterator itj = LJs.begin(); itj != LJs.end(); ++itj)
		tratarColisoesJogsInimgs(*itj);
	for (std::vector<Entidades::Personagens::Jogador*>::iterator itj = LJs.begin(); itj != LJs.end(); ++itj)
		tratarColisoesJogsProjeteis(*itj);
	tratarProjeteis();
	tratarLimitesDoMundo();
}
