#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
class Ente;

namespace Gerenciadores {
	class Gerenciador_Grafico {
	private:
		sf::RenderWindow* pJanela;
		sf::Clock relogio;
		float dt;
		sf::Font fonte;
		bool fonteCarregada;

	public:
		Gerenciador_Grafico();
		~Gerenciador_Grafico();

		void desenharEnte(Ente* pE);

		const bool janelaAberta() const;
		void tratarEventos();
		void limpar();
		void mostrar();
		void atualizarTempo();
		const float getDeltaTime() const { return dt; }
		const sf::Vector2u getTamanhoJanela() const;
		const bool carregarFonte(const std::string& caminho);
		void desenharTexto(const std::string& texto, const sf::Vector2f& pos, const unsigned int tamanho, const sf::Color& cor);
		void fechar();
	};
}
