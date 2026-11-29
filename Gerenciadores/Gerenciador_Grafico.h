#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include<string>
#include<map>

class Ente;

namespace Gerenciadores {
	class Gerenciador_Grafico {
	private:
		sf::RenderWindow* pJanela;
		sf::Clock relogio;
		float dt;

		sf::Font fonte;
		bool fonteCarregada;

		//folha unica
		sf::Texture folha;
		//indica se a folha abriu.
		bool folhaCarregada;
		//nome do frame(string)->recorte da folha; as entidades pedem o sprite pelo nome
		std::map<std::string, sf::IntRect> frames;
		// cadastra um frame no mapa (usado so por carregarFolha).
		void registrarFrame(const std::string& nome, const int x, const int y, const int w, const int h);
	public:
		Gerenciador_Grafico();
		~Gerenciador_Grafico();

		void desenharEnte(Ente* pE);
		void tratarEventos();
		void limpar();
		void mostrar();
		void atualizarTempo();

		const bool janelaAberta() const;
		const float getDeltaTime() const;
		const sf::Vector2u getTamanhoJanela() const;
		const bool carregarFonte(const std::string& caminho);
		const bool carregarFolha(const std::string& caminho); 

		const sf::Texture& getFolha() const;
		const bool getFolhaCarregada() const;
		const sf::IntRect getFrame(const std::string& nome) const;

		void desenharTexto(const std::string& texto, const sf::Vector2f& pos, const unsigned int tamanho, const sf::Color& cor);
		void fechar();



	};
}
