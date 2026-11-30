#pragma once

namespace Listas {
	template <class TL>

	class Lista {
	public:
		template <class TE>
		class Elemento {
		private:
			Elemento<TE>* pProx;
			TE* pInfo;
		public:
			Elemento() :
				pProx(nullptr),
				pInfo(nullptr)
			{
			};
			~Elemento() {
				pProx = nullptr;
				pInfo = nullptr;
			};

			void incluir(TE* pEl) {
				pInfo = pEl;
			};
			void setProx(Elemento<TE>* pEl) {
				pProx = pEl; //
			}
			Elemento<TE>* getProximo() const {
				return pProx;
			}
			TE* getInfo() const {
				return pInfo;
			}
		};
	private:
		Elemento<TL>* pPrimeiro;
		Elemento<TL>* pUltimo;
	public:
		Lista() :
			pPrimeiro(nullptr),
			pUltimo(nullptr)
		{
		}
		~Lista() {
			limpar();
		}
		void incluir(TL* pLis) {
			Elemento<TL>* pNovo = new Elemento<TL>();
			pNovo->incluir(pLis);
			if (!pPrimeiro) {
				pPrimeiro = pNovo;
				pUltimo = pNovo;
			}
			else {
				pUltimo->setProx(pNovo);
				pUltimo = pNovo;
			}
		};
		void remover(TL* pLis) { //
			Elemento<TL>* pAnt = nullptr; //
			Elemento<TL>* pAux = pPrimeiro; //
			while (pAux && pAux->getInfo() != pLis) { //
				pAnt = pAux; //
				pAux = pAux->getProximo(); //
			} //
			if (!pAux) return; //

			if (pAnt) pAnt->setProx(pAux->getProximo()); //
			else pPrimeiro = pAux->getProximo(); //
			if (pAux == pUltimo) pUltimo = pAnt; //
			delete pAux; //
		} //
		void limpar() {
			Elemento<TL>* pAux = pPrimeiro;
			while (pAux) {
				Elemento<TL>* pProx = pAux->getProximo();
				delete pAux;
				pAux = pProx;
			}
			pPrimeiro = nullptr;
			pUltimo = nullptr;
		}
		Elemento<TL>* getPrimeiro() const {
			return pPrimeiro;
		}
	};
}
