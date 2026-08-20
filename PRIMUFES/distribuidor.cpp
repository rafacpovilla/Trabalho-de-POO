#include <iostream>
#include "distribuidor.hpp"

using namespace std;

Distribuidor::Distribuidor(string nome, string idUnico, string nomeUsuario, string senha)
            : Ator(nome, idUnico, nomeUsuario, senha), numProdOfertados(0){
            
}

int Distribuidor::getNumProdOfertados() const{
    return this->numProdOfertados;
}
        
const vector<Conteudo*>& Distribuidor::getConteudosDisponiveis() const{
    return this->listConteudosDisp;
}
        
void Distribuidor::adicionaConteudo(Conteudo *conteudo){
    this->listConteudosDisp.push_back(conteudo);
    this->numProdOfertados++;
}