#include "Jogador.h"
#include "Inimigo.h"
#include "Projetil.h"

#include <SFML/Window/Keyboard.hpp>
#include <cmath>

using namespace Entidades::Personagens;

Jogador::Jogador() : Jogador(false) {}

Jogador::Jogador(const bool seg) :
	Personagem(4),
	invulneravel(0.f),
	pontos(0),
	impulsoX(0.f),
	segundo(seg),
	prefixo("jogador1_"), //
	nome() //
{
	corpo.setSize(sf::Vector2f(58.f, 78.f));
	if (segundo) prefixo = "jogador2_";
	setNome(""); //
	setFrame(prefixo + "right");
	setVelocidadeMaxima(sf::Vector2f(300.f, 900.f));
}

Jogador::~Jogador() {}


const int Jogador::getPontos() const {
	return pontos;
}

const std::string Jogador::getNome() const { //
	return nome; //
} //

void Jogador::setNome(const std::string& n) { //
	nome = n; //
	if (nome.empty()) { //
		nome = "Jogador1"; // sem espaco (ranking e jogada.sav)
		if (segundo) nome = "Jogador2"; //
	} //
} //

void Jogador::processarEntrada() {
	velocidade.x = 0.f;

	bool esquerda = false;
	bool direita = false;
	bool pulo = false;
	if (segundo) {
		esquerda = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
		direita = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);
		pulo = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W);
	}
	else {
		esquerda = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
		direita = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
		pulo = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);
	}

	if (esquerda) {
		velocidade.x = -250.f;
	}
	if (direita) {
		velocidade.x = 250.f;
	}

	if (pulo && noChao) {
		velocidade.y = -600.f;
		noChao = false;
	}

	velocidade.x += impulsoX;
}

void Jogador::executar() {
	if (!estaVivo()) {
		velocidade.x = 0.f;
		corpo.setFillColor(sf::Color::White);
		integrar();
		atualizarFrame();
		return;
	}
	mover();
	if (invulneravel > 0.f) {
		invulneravel -= getDt();
		if (invulneravel < 0.f)
			invulneravel = 0.f;

		const bool claro = (invulneravel > 0.f) && (static_cast<int>(invulneravel * 10.f) % 2 == 0);
		if (claro) corpo.setFillColor(sf::Color(255, 255, 255, 110));
		else corpo.setFillColor(sf::Color::White);
	}
	atualizarFrame();
}

void Jogador::mover() {
	processarEntrada();
	integrar();

	impulsoX -= impulsoX * 4.f * getDt();
	if (std::fabs(impulsoX) < 5.f) impulsoX = 0.f;
}

void Jogador::colidir(Inimigo* pIn) {
	if (!pIn || pIn->getNeutralizado()) return;

	const float pes = posicao.y + getTamanho().y;
	const float penetracao = pes - pIn->getPosicao().y;

	if (velocidade.y > 0.f && penetracao <= pIn->getTamanho().y / 2.f) {
		sf::Vector2f pos = posicao;
		pos.y = pIn->getPosicao().y - getTamanho().y;
		setPosicao(pos);
		velocidade.y = -350.f;
		noChao = true;

		if (pIn->neutralizar())
			++(*this);
	}
	else {
		pIn->danificar(this);
	}
}

void Jogador::colidir(Projetil* pProj) {
	if (!pProj || !pProj->getAtivo()) return;

	float empurrao = 250.f;
	if (posicao.x + getTamanho().x / 2.f < pProj->getPosicao().x) empurrao = -250.f;
	sofrerDano(pProj->getDano(), empurrao);
	pProj->desativar();
}

void Jogador::sofrerDano(const int dano, const float empurrao) {
	if (invulneravel > 0.f) return;

	num_vidas -= dano;
	if (num_vidas < 0) num_vidas = 0;
	if (pontos > 0) --(*this);
	invulneravel = 1.5f;
	velocidade.y = -300.f;
	impulsoX = empurrao;
}

void Jogador::reiniciar(const sf::Vector2f& pos) {
	setPosicao(pos);
	num_vidas = 4;
	pontos = 0;
	velocidade = sf::Vector2f(0.f, 0.f);
	invulneravel = 1.5f;
	impulsoX = 0.f;
	corpo.setFillColor(sf::Color::White);
}

void Jogador::atualizarFrame() {
	if (!estaVivo()) setFrame(prefixo + "dead");
	else if (velocidade.x > 0.f) setFrame(prefixo + "right");
	else if (velocidade.x < 0.f) setFrame(prefixo + "left");
	else setFrame(prefixo + "idle");
}

void Jogador::salvar(std::ostream& buffer) { // sem tag: a fase ja conhece os jogadores
	salvarDataBuffer(buffer); //
	buffer << pontos << " " << invulneravel << " " << impulsoX << " " << nome << "\n"; //
} //

void Jogador::recuperar(std::istream& buffer) { //
	std::string n; //
	recuperarDataBuffer(buffer); //
	buffer >> pontos >> invulneravel >> impulsoX >> n; //
	setNome(n); //
} //
