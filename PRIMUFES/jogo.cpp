#include <iostream>
#include <string>
#include "jogo.hpp"

using namespace std;

Jogo::Jogo(string idUnico, string titulo, TipoAssinatura tipoAssinatura, int anoLancamento, int duracaoEst, string categoria, string desenvolvedora)
    : Conteudo(idUnico, titulo, tipoAssinatura, anoLancamento), duracaoEst(duracaoEst), categoria(categoria), desenvolvedora(desenvolvedora){

}

string Jogo::getCategoria() const{
    return this->categoria;
}

string Jogo::getDesenvolvedora() const{
    return this->desenvolvedora;
}

int Jogo::getDuracao() const{
    return this->duracaoEst;
}

void Jogo::imprimirConteudo() const{
    cout << "JOGO; " << getIdUnico() << "; " << getTitulo() << "; " << this->duracaoEst << "; "
        << "N/A; " << getAnoLancamento();
}

string Jogo::getTipoConteudo() const{
    return "J";
}