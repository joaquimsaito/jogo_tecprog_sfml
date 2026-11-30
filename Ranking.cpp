#include "Ranking.h" //
#include "Gerenciadores/Gerenciador_Grafico.h" //

#include <fstream> //

Ranking::Ranking() : //
	Ente(), //
	pontuacoes() //
{ //
	std::ifstream arquivo("ranking.txt"); //
	if (arquivo) arquivo >> *this; //
} //

Ranking::~Ranking() { //
	pontuacoes.clear(); //
} //


void Ranking::incluir(const int pontos, const std::string& nome) { //
	pontuacoes.insert(std::make_pair(pontos, nome)); //
	while (pontuacoes.size() > 10) { //
		std::multimap<int, std::string, std::greater<int> >::iterator it = pontuacoes.end(); //
		--it; //
		pontuacoes.erase(it); //
	} //
	gravar(); //
} //

void Ranking::gravar() { //
	std::ofstream arquivo("ranking.txt"); //
	if (arquivo) arquivo << *this; //
} //

void Ranking::executar() { //
	if (!pGG) return; //

	const sf::Vector2u janela = pGG->getTamanhoJanela(); //
	const float x = static_cast<float>(janela.x) / 2.f - 260.f; //
	const float altura = static_cast<float>(janela.y); //

	pGG->desenharTexto("RANKING", sf::Vector2f(x, altura * 0.06f), 60, sf::Color::Yellow); //

	if (pontuacoes.empty()) //
		pGG->desenharTexto("Nenhuma pontuacao registrada.", sf::Vector2f(x, altura * 0.25f), 30, sf::Color::White); //

	int i = 0; //
	for (std::multimap<int, std::string, std::greater<int> >::const_iterator it = pontuacoes.begin(); it != pontuacoes.end(); ++it) { //
		const float y = altura * 0.22f + 44.f * static_cast<float>(i); //
		pGG->desenharTexto(std::to_string(i + 1) + ". " + it->second, sf::Vector2f(x, y), 30, sf::Color::White); //
		pGG->desenharTexto(std::to_string(it->first), sf::Vector2f(x + 440.f, y), 30, sf::Color::White); //
		i++; //
	} //

	pGG->desenharTexto("Esc: voltar", sf::Vector2f(x, altura * 0.92f), 20, sf::Color(170, 170, 190)); //
} //

std::ostream& operator<<(std::ostream& saida, const Ranking& r) { //
	for (std::multimap<int, std::string, std::greater<int> >::const_iterator it = r.pontuacoes.begin(); it != r.pontuacoes.end(); ++it) //
		saida << it->first << " " << it->second << "\n"; //
	return saida; //
} //

std::istream& operator>>(std::istream& entrada, Ranking& r) { //
	int pontos = 0; //
	while (entrada >> pontos) { //
		std::string nome; //
		std::getline(entrada >> std::ws, nome); //
		if (!nome.empty()) r.pontuacoes.insert(std::make_pair(pontos, nome)); //
	} //
	while (r.pontuacoes.size() > 10) { //
		std::multimap<int, std::string, std::greater<int> >::iterator it = r.pontuacoes.end(); //
		--it; //
		r.pontuacoes.erase(it); //
	} //
	return entrada; //
} //
