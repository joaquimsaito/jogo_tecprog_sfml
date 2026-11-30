#include "ListaEntidades.h"

#include "../Entidades/Entidade.h"

using namespace Listas;

typedef Lista<Entidades::Entidade>::Elemento<Entidades::Entidade> ElementoEntidade;

ListaEntidades::ListaEntidades() :
	LEs()
{
}

ListaEntidades::~ListaEntidades() {
	limpar();
}

void ListaEntidades::incluir(Entidades::Entidade* pE) {
	if (pE) LEs.incluir(pE);
} //

void ListaEntidades::remover(Entidades::Entidade* pE) { //
	if (!pE) return; //
	LEs.remover(pE); //
	delete pE; //
}

void ListaEntidades::executar() {
	ElementoEntidade* pEl = LEs.getPrimeiro();
	while (pEl) {
		Entidades::Entidade* pE = pEl->getInfo();
		if (pE) pE->executar();
		pEl = pEl->getProximo();
	}
}

void ListaEntidades::desenhar() {
	ElementoEntidade* pEl = LEs.getPrimeiro();
	while (pEl) {
		Entidades::Entidade* pE = pEl->getInfo();
		if (pE) pE->desenhar();
		pEl = pEl->getProximo();
	}
}

void ListaEntidades::salvar(std::ostream& buffer) { //
	ElementoEntidade* pEl = LEs.getPrimeiro(); //
	while (pEl) { //
		Entidades::Entidade* pE = pEl->getInfo(); //
		if (pE) pE->salvar(buffer); //
		pEl = pEl->getProximo(); //
	} //
} //

void ListaEntidades::limpar() {
	ElementoEntidade* pEl = LEs.getPrimeiro();
	while (pEl) {
		delete pEl->getInfo();
		pEl = pEl->getProximo();
	}
	LEs.limpar();
}
