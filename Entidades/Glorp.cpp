#include "Glorp.h"
#include "Jogador.h"
#include "Projetil.h"

#include <cmath>

using namespace Entidades::Personagens;

Glorp::Glorp() : Glorp(1) {}

Glorp::Glorp(const int nivelMaldade) :
	Inimigo(nivelMaldade, 6),
	forca(2),
	tempo(0.f),
	carregando(false),
	projeteis(),
	pJogadores(nullptr)
{
	corpo.setSize(sf::Vector2f(138.f, 120.f));
	setFrame("glorp_right");
	setVelocidadeMaxima(sf::Vector2f(0.f, 900.f));
}

Glorp::~Glorp() {
	for (std::size_t i = 0; i < projeteis.size(); i++) //
		projeteis[i]->setChefao(nullptr); //
	projeteis.clear();
	pJogadores = nullptr;
}



void Glorp::setJogadores(const std::vector<Jogador*>* pJ) {
	pJogadores = pJ;
}

void Glorp::incluirProjetil(Entidades::Projetil* pProj) {
	if (!pProj) return;
	projeteis.push_back(pProj);
	pProj->setChefao(this);
}

const short int Glorp::getForca() const { //
	return forca;
}

Jogador* Glorp::jogadorProximo() const {
	if (!pJogadores) return nullptr;

	Jogador* pProximo = nullptr;
	float menor = 0.f;
	for (Jogador* pJ : *pJogadores) { //
		if (!pJ->estaVivo()) continue; //
		const float distancia = std::fabs(pJ->getCentroX() - getCentroX()); //
		if (!pProximo || distancia < menor) {
			pProximo = pJ;
			menor = distancia;
		}
	}
	return pProximo;
}

Entidades::Projetil* Glorp::projetilLivre() const {
	for (std::size_t i = 0; i < projeteis.size(); i++) {
		if (!projeteis[i]->getAtivo()) return projeteis[i];
	}
	return nullptr;
}

void Glorp::disparar() {
	Jogador* pAlvo = jogadorProximo();
	Entidades::Projetil* pProj = projetilLivre();
	if (!pAlvo || !pProj) return;

	direcao = pAlvo->getCentroX() > getCentroX(); // vira para o alvo
	float vx = -400.f; //
	if (direcao) vx = 400.f; //
	pProj->lancar(sf::Vector2f(getCentroX(), posicao.y + 20.f), sf::Vector2f(vx, -300.f)); //
}

void Glorp::executar() {
	if (neutralizado) {
		integrar();
	}
	else {
		tempo += getDt();
		if (!carregando && tempo >= 4.f - 0.5f * nivel_maldade) { //
			carregando = true;
			tempo = 0.f;
		}
		else if (carregando && tempo >= 0.5f) {
			disparar();
			carregando = false;
			tempo = 0.f;
		}
		mover();
	}
	atualizarFrame();
}

void Glorp::mover() {
	velocidade.x = 60.f;
	if (!direcao) velocidade.x = -60.f;
	if (carregando) velocidade.x = 0.f;
	integrar();
}

void Glorp::danificar(Jogador* pJ) {
	if (!pJ) return;

	float empurrao = 450.f;
	if (pJ->getCentroX() < getCentroX()) empurrao = -450.f; //
	pJ->sofrerDano(forca, empurrao);
}

void Glorp::atualizarFrame() {
	if (neutralizado) setFrame("glorp_dead");
	else if (carregando) setFrame("glorp_idle"); //
	else if (direcao) setFrame("glorp_right");
	else setFrame("glorp_left");
}

void Glorp::salvar(std::ostream& buffer) { //
	buffer << "glorp " << getId() << " "; // id: relacionamento com os projeteis
	salvarDataBuffer(buffer); //
	buffer << tempo << " " << carregando << "\n"; //
} //

void Glorp::recuperar(std::istream& buffer) { //
	recuperarDataBuffer(buffer); //
	buffer >> tempo >> carregando; //
} //
