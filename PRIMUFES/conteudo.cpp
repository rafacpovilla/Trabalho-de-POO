#include <iostream>
#include <string>
#include "conteudo.hpp"

using namespace std;


Conteudo::Conteudo(string idUnico, string titulo, TipoAssinatura tipoAssinatura, int anoLancamento) 
        : idUnico(idUnico), titulo(titulo), tipoAssinatura(tipoAssinatura), anoLancamento(anoLancamento){

}

string Conteudo::getIdUnico() const{
    return this->idUnico;
}

string Conteudo::getTitulo() const{
    return this->titulo;
}

bool Conteudo::checaIdUnico(string idUnico) const{
    if(this->idUnico == idUnico){
        return true;
    }
    return false;
}

bool Conteudo::checaTituloPorPrefixo(string prefixo) const{
    //pra saber se começa na posicao 0 (no comeco)
    //ex: se o for "o senhor dos aneis" e o prefixo for "o senhor", a funcao vai retornar 0
    if(this->titulo.find(prefixo) == 0){
        return true;
    }
    return false;
}

TipoAssinatura Conteudo::getTipoAssinatura() const{
    return this->tipoAssinatura;
}

int Conteudo::getAnoLancamento() const{
    return this->anoLancamento;
}
