#include <iostream>
#include "usuario.hpp"

using namespace std;

Usuario :: Usuario(string nome, string idUnico, string nomeUsuario, string senha, string dataNasc, TipoAssinatura tipoAssinatura)
        : Ator(nome, idUnico, nomeUsuario, senha), dataNasc(dataNasc), numProdCons(0), numAvaReal(0), totalMinCons(0), tipoAssinatura(tipoAssinatura){

}

string Usuario::getDataNascimento() const{
    return this->dataNasc;
}

int Usuario::getNumProdutosConsumidos() const{
    return this->numProdCons;
}
        
int Usuario::getNumAvaliacoesRealizadas() const{
    return this->numAvaReal;
}
        
int Usuario::getTotalMinutosConsumidos() const{
    return this->totalMinCons;
}

const vector<Conteudo*>& Usuario::getListaReproducao() const{
    return this->listReprod;
}
        
const vector<string>& Usuario::getListaIdsConsumidos() const{
    return this->listIds;
}
        
TipoAssinatura Usuario::getTipoAssinatura() const{
    return this->tipoAssinatura;
}

void Usuario::adicionarConteudo(Conteudo* conteudo){
    this->listReprod.push_back(conteudo);
}

Conteudo* Usuario::consumirConteudo(){
    if(this->listReprod.empty()){
        return nullptr;
    }

    //pega o primeiro
    Conteudo* prim = this->listReprod.front();
    //remove o primeiro elemento do vetor; o begin aponta pra primeira posicao da memoria do vetor
    this->listReprod.erase(this->listReprod.begin());

    //atualiza as estatisticas
    this->numProdCons++;
    this->totalMinCons += prim->getDuracao();
    //pega o id unico do conteudo e joga no final da lista de historicos dele
    this->listIds.push_back(prim->getIdUnico());

    return prim;
}

bool Usuario::removerConteudo(string idConteudo){
    for(size_t i = 0; i < listReprod.size(); i++){
        if(listReprod[i]->getIdUnico() == idConteudo){
            //remove usando a posicao encontrada
            listReprod.erase(listReprod.begin() + i);
            return true;
        }
    }
    return false;
}

void Usuario::registraAvaliacao(){
    this->numAvaReal++;
}