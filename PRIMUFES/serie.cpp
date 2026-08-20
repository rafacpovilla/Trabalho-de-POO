#include <iostream>
#include <string>
#include "serie.hpp"

using namespace std;

Serie::Serie(string idUnico, string titulo, TipoAssinatura tipoAssinatura, int anoLancamento, int duracaoEp, int numEp, DisponibilidadeIdioma disponibilidadeIdioma)
     : Conteudo(idUnico, titulo, tipoAssinatura, anoLancamento), duracaoEp(duracaoEp), numEp(numEp), disponibilidadeIdioma(disponibilidadeIdioma){

}

string Serie::getDisponibilidadeIdioma() const{
    if(this->disponibilidadeIdioma == D){
        return "DUBLADO";
    }
    else if(this->disponibilidadeIdioma == L){
        return "LEGENDADO";
    }
    return "DUBLADO/LEGENDADO";
}

int Serie::getDuracao() const{
    return this->duracaoEp * this->numEp;
}

void Serie::imprimirConteudo() const{
    cout << "SERIE; " << getIdUnico() << "; " << getTitulo() << "; " << getDuracao() << "; "
        << getDisponibilidadeIdioma() << "; " << getAnoLancamento();
}

string Serie::getTipoConteudo() const{
    return "S";
}
