#include <iostream>
#include <string>
#include "filme.hpp"

using namespace std;


Filme::Filme(string idUnico, string titulo, TipoAssinatura tipoAssinatura, int anoLancamento, DisponibilidadeIdioma disponibilidadeIdioma, int duracao)
     : Conteudo(idUnico, titulo, tipoAssinatura, anoLancamento), disponibilidadeIdioma(disponibilidadeIdioma), duracao(duracao){

}

string Filme::getDisponibilidadeIdioma() const{
    if(this->disponibilidadeIdioma == D){
        return "DUBLADO";
    }
    else if(this->disponibilidadeIdioma == L){
        return "LEGENDADO";
    }
    return "DUBLADO/LEGENDADO";
}

int Filme::getDuracao() const{
    return this->duracao;
}

void Filme::imprimirConteudo() const{
    cout << "FILME; " << getIdUnico() << "; " << getTitulo() << "; " << this->duracao << "; "
        << getDisponibilidadeIdioma() << "; " << getAnoLancamento();
}

string Filme::getTipoConteudo() const{
    return "F";
}
