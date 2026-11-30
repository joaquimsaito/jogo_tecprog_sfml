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


void Ranking::incluir(const int pontos, const std::string& nome) {
	pontuacoes.insert(std::make_pair(pontos, nome));
	if (pontuacoes.size() > 10) pontuacoes.erase(--pontuacoes.end()); // remove o menor
	std::ofstream arquivo("ranking.txt");
	arquivo << *this;
}

void Ranking::gravar() { //
	std::ofstream arquivo("ranking.txt"); //
	if (arquivo) arquivo << *this; //
} //

void Ranking::executar() {
	if (!pGG) return;

	const sf::Vector2u janela = pGG->getTamanhoJanela();
	const float x = static_cast<float>(janela.x) / 2.f - 260.f;
	const float altura = static_cast<float>(janela.y);

	pGG->desenharTexto("RANKING", sf::Vector2f(x, altura * 0.06f), 60, sf::Color::Yellow);

	if (pontuacoes.empty())
		pGG->desenharTexto("Nenhuma pontuacao registrada.", sf::Vector2f(x, altura * 0.25f), 30, sf::Color::White);

	int i = 0;
	for (const auto& par : pontuacoes) { //
		const float y = altura * 0.22f + 44.f * static_cast<float>(i);
		pGG->desenharTexto(std::to_string(i + 1) + ". " + par.second, sf::Vector2f(x, y), 30, sf::Color::White); //
		pGG->desenharTexto(std::to_string(par.first), sf::Vector2f(x + 440.f, y), 30, sf::Color::White); //
		i++;
	}

	pGG->desenharTexto("Esc: voltar", sf::Vector2f(x, altura * 0.92f), 20, sf::Color(170, 170, 190));
}

std::ostream& operator<<(std::ostream& saida, const Ranking& r) {
	for (const auto& par : r.pontuacoes)
		saida << par.first << " " << par.second << "\n";
	return saida;
}

std::istream& operator>>(std::istream& entrada, Ranking& r) {
	int pontos = 0;
	std::string nome;
	while (r.pontuacoes.size() < 10 && entrada >> pontos >> nome)
		r.pontuacoes.insert(std::make_pair(pontos, nome));
	return entrada;
}
