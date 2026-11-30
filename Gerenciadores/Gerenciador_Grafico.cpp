#include "Gerenciador_Grafico.h"
#include "../Ente.h"
#include<optional>

using namespace Gerenciadores;

Gerenciador_Grafico::Gerenciador_Grafico() :
	pJanela(new sf::RenderWindow(
		sf::VideoMode(sf::Vector2u(1280u, 720u)),
		"Jogo++",
		sf::State::Windowed)),
	relogio(),
	dt(0.f),
	fonte(),
	fonteCarregada(false),
	folha(),
	frames(),
	texturas(),
	fundo(), //
	entrada(), //
	escape(false) //
{
	pJanela->setFramerateLimit(60);
}

Gerenciador_Grafico::~Gerenciador_Grafico() {
	if (pJanela) {
		if (pJanela->isOpen())
			pJanela->close();
		delete pJanela;
		pJanela = nullptr;
	}
}


void Gerenciador_Grafico::desenharEnte(Ente* pE) {
	if (pE && pJanela) {
		sf::Drawable* pFig = pE->getFigura();
		if (pFig)
			pJanela->draw(*pFig);
	}
}

void Gerenciador_Grafico::tratarEventos() {
	entrada.clear(); //
	escape = false; //
	while (const std::optional<sf::Event> evento = pJanela->pollEvent()) {
		if (evento->is<sf::Event::Closed>())
			pJanela->close();
		else if (const sf::Event::TextEntered* pTexto = evento->getIf<sf::Event::TextEntered>()) { //
			if (pTexto->unicode < 128) entrada += static_cast<char>(pTexto->unicode); //
		} //
		else if (const sf::Event::KeyPressed* pTecla = evento->getIf<sf::Event::KeyPressed>()) { //
			if (pTecla->code == sf::Keyboard::Key::Escape) escape = true; //
		} //
	}
}

void Gerenciador_Grafico::limpar() {
	pJanela->clear(sf::Color(30, 30, 45));
}

void Gerenciador_Grafico::mostrar() {
	pJanela->display();
}

void Gerenciador_Grafico::atualizarTempo() {
	dt = relogio.restart().asSeconds();
	if (dt > 0.05f)
		dt = 0.05f;
}

const bool Gerenciador_Grafico::janelaAberta() const {
	return pJanela && pJanela->isOpen();
}

const sf::Vector2u Gerenciador_Grafico::getTamanhoJanela() const {
	return pJanela->getSize();
}

const float Gerenciador_Grafico::getDeltaTime() const {
	return dt;
}

const sf::Texture& Gerenciador_Grafico::getFolha() const {
	return folha;
}

const bool Gerenciador_Grafico::carregarFonte(const std::string& caminho) {
	fonteCarregada = fonte.openFromFile(caminho);
	if (fonteCarregada) fonte.setSmooth(false);
	return fonteCarregada;
}

const bool Gerenciador_Grafico::carregarFolha(const std::string& caminho) {
	if (!folha.loadFromFile(caminho)) return false;

	registrarFrame("bog_right", 140, 16, 88, 68);
	registrarFrame("bog_idle", 528, 16, 88, 68);
	registrarFrame("bog_left", 924, 16, 88, 68);
	registrarFrame("bog_dead", 1296, 20, 88, 68);
	registrarFrame("zlurp_right", 128, 124, 140, 136);
	registrarFrame("zlurp_idle", 512, 124, 140, 136);
	registrarFrame("zlurp_left", 884, 124, 140, 136);
	registrarFrame("zlurp_dead", 1280, 124, 140, 136);
	registrarFrame("glorp_right", 32, 292, 296, 256);
	registrarFrame("glorp_idle", 428, 292, 296, 256);
	registrarFrame("glorp_left", 824, 292, 296, 256);
	registrarFrame("glorp_dead", 1196, 292, 296, 256);
	registrarFrame("jogador1_right", 132, 576, 116, 156);
	registrarFrame("jogador1_idle", 524, 576, 116, 156);
	registrarFrame("jogador1_left", 904, 576, 116, 156);
	registrarFrame("jogador1_dead", 1292, 576, 116, 156);
	registrarFrame("jogador2_right", 136, 756, 120, 156);
	registrarFrame("jogador2_idle", 524, 756, 120, 156);
	registrarFrame("jogador2_left", 896, 756, 120, 156);
	registrarFrame("jogador2_dead", 1292, 756, 120, 156);
	registrarFrame("plataforma", 12, 950, 352, 54);
	registrarFrame("plataforma_piscando", 388, 950, 352, 54);
	registrarFrame("plataforma_metade", 764, 950, 176, 54);
	registrarFrame("plataforma_metade_piscando", 964, 950, 176, 54);
	registrarFrame("gelatina", 1164, 988, 264, 44);
	registrarFrame("espinhos", 1452, 960, 136, 72);
	registrarFrame("projetil", 1616, 976, 60, 48);

	return true;
}

const bool Gerenciador_Grafico::carregarTextura(const std::string& nome, const std::string& arquivo) {
	sf::Texture& textura = texturas[nome];
	if (!textura.loadFromFile("assets/" + arquivo) && !textura.loadFromFile("../assets/" + arquivo)) {
		texturas.erase(nome);
		return false;
	}
	return true;
}

const std::string& Gerenciador_Grafico::getEntrada() const { //
	return entrada; //
} //

const bool Gerenciador_Grafico::getEscape() const { //
	return escape; //
} //

const sf::Texture* Gerenciador_Grafico::getTextura(const std::string& nome) const {
	const std::map<std::string, sf::Texture>::const_iterator it = texturas.find(nome);
	if (it == texturas.end()) return nullptr;
	return &it->second;
}


const sf::IntRect Gerenciador_Grafico::getFrame(const std::string& nome) const {
	const std::map<std::string, sf::IntRect>::const_iterator it = frames.find(nome);
	if (it == frames.end()) return sf::IntRect();
	return it->second;
}

void Gerenciador_Grafico::desenharCenario(const std::string& nome) {
	const sf::Texture* pTex = getTextura(nome);
	if (!pJanela || !pTex) return;

	fundo.setTexture(pTex, true);
	const sf::Vector2u janela = pJanela->getSize();
	fundo.setSize(sf::Vector2f(static_cast<float>(janela.x), static_cast<float>(janela.y)));
	pJanela->draw(fundo);
}

void Gerenciador_Grafico::registrarFrame(const std::string& nome, const int x, const int y, const int w, const int h) {
	frames[nome] = sf::IntRect(sf::Vector2i(x, y), sf::Vector2i(w, h));
}

void Gerenciador_Grafico::desenharTexto(const std::string& texto, const sf::Vector2f& pos, const unsigned int tamanho, const sf::Color& cor) {
	if (!pJanela || !fonteCarregada) return;
	sf::Text t(fonte, texto, tamanho);
	t.setFillColor(cor);
	t.setPosition(pos);
	pJanela->draw(t);
}

void Gerenciador_Grafico::fechar() {
	if (pJanela && pJanela->isOpen())
		pJanela->close();
}