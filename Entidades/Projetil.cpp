#include "Projetil.h"
#include "Glorp.h"

using namespace Entidades;

Projetil::Projetil() : Projetil(600.f) {}

Projetil::Projetil(const float grav) :
	Entidade(),
	pChefao(nullptr),
	velocidade(0.f, 0.f),
	gravidade(grav),
	ativo(false)
{
	corpo.setSize(sf::Vector2f(30.f, 24.f)); //
	setFrame("projetil"); //
	pFig = nullptr;
}

Projetil::~Projetil() {
	pChefao = nullptr;
}


void Projetil::setChefao(Personagens::Glorp* pC) {
	pChefao = pC;
}

const int Projetil::getDano() const {
	if (!pChefao) return 0;
	return pChefao->getForca();
}

const bool Projetil::getAtivo() const {
	return ativo;
}

void Projetil::lancar(const sf::Vector2f& pos, const sf::Vector2f& vel) {
	setPosicao(pos);
	velocidade = vel;
	ativo = true;
	pFig = &corpo;
}

void Projetil::desativar() {
	ativo = false;
	pFig = nullptr;
}

void Projetil::executar() {
	if (!ativo) return;

	velocidade.y += gravidade * getDt();
	setPosicao(posicao + velocidade * getDt());
}

void Projetil::salvar(std::ostream& buffer) { //
	int idChefao = -1; // -1: Glorp ja removido
	if (pChefao) idChefao = pChefao->getId(); //
	buffer << "projetil " << idChefao << " "; //
	salvarDataBuffer(buffer); //
	buffer << ativo << " " << velocidade.x << " " << velocidade.y << "\n"; //
} //

void Projetil::recuperar(std::istream& buffer) { //
	recuperarDataBuffer(buffer); //
	buffer >> ativo >> velocidade.x >> velocidade.y; //
	pFig = nullptr; // inativo: invisivel (como em desativar)
	if (ativo) pFig = &corpo; //
} //
