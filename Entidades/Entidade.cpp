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


void Entidade::setCorpo(const sf::RectangleShape& c) {
	corpo = c;
	setPosicao(c.getPosition());
}

void Entidade::setPosicao(const sf::Vector2f& p) {
	posicao = p;
	corpo.setPosition(posicao); //o corpo precisa acompanhar a posicao, senao a entidade eh desenhada sempre em (0,0)
}

void Entidade::setFrame(const std::string& nome) {
	if (!pGG || !pGG->getFolhaCarregada()) return;
	const sf::IntRect frame = pGG->getFrame(nome);
	if (frame.size.x == 0) return; //nome nao registrado
	corpo.setTexture(&pGG->getFolha());
	corpo.setTextureRect(frame);
}

const sf::RectangleShape& Entidade::getCorpo() const {
	return corpo;
}

const sf::Vector2f Entidade::getPosicao() const {
	return posicao;
}

const sf::Vector2f Entidade::getTamanho() const {
	return corpo.getSize();
}