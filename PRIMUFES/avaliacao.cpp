#include <iostream>
#include <string>
#include "avaliacao.hpp"

using namespace std;


Avaliacao::Avaliacao(string idUnicoConteudo, int nota, string cpfAvaliador)
         : idUnicoConteudo(idUnicoConteudo), nota(nota), cpfAvaliador(cpfAvaliador){

}

int Avaliacao::getNota() const{
    return this->nota;
}

string Avaliacao::getCpfAvaliador() const{
    return this->cpfAvaliador;
}

string Avaliacao::getIdUnicoConteudo() const{
    return this->idUnicoConteudo;
}