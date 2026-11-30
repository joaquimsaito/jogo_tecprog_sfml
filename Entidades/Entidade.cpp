#include "Entidade.h"
#include "../Gerenciadores/Gerenciador_Grafico.h"

using namespace Entidades;
using namespace Gerenciadores;

Entidade::Entidade() :
	Ente(),
	corpo(),
	posicao(0.f, 0.f)
{
	pFig = &corpo;
}

Entidade::~Entidade() {
	pFig = nullptr;
}

void Entidade::setPosicao(const sf::Vector2f& p) {
	posicao = p;
	corpo.setPosition(posicao);
}

void Entidade::setFrame(const std::string& nome) {
	if (!pGG) return;
	const sf::IntRect frame = pGG->getFrame(nome);
	if (frame.size.x == 0) return;
	corpo.setTexture(&pGG->getFolha());
	corpo.setTextureRect(frame);
}

const sf::Vector2f Entidade::getPosicao() const {
	return posicao;
}

const sf::Vector2f Entidade::getTamanho() const {
	return corpo.getSize();
}

float Entidade::getCentroX() const { //
	return posicao.x + getTamanho().x / 2.f; //
} //

void Entidade::salvarDataBuffer(std::ostream& buffer) const { //
	buffer << posicao.x << " " << posicao.y << " " << getTamanho().x << " " << getTamanho().y << " "; //
} //

void Entidade::recuperarDataBuffer(std::istream& buffer) { //
	sf::Vector2f pos; //
	sf::Vector2f tam; //
	buffer >> pos.x >> pos.y >> tam.x >> tam.y; //
	corpo.setSize(tam); //
	setPosicao(pos); //
} //
