#include <iostream>
#include <string>
#include "ator.hpp"

using namespace std;
       
Ator::Ator(string nome, string idUnico, string nomeUsuario, string senha)
    : nome(nome), idUnico(idUnico), nomeUsuario(nomeUsuario), senha(senha){  //lista de inicializacao

}

string Ator::getNome(){
    return this->nome;
}

string Ator::getNomeUsuario(){
    return this->nomeUsuario;
}

bool Ator::checaSenha(string senha) const{
    if(this->senha == senha){
        return true;
    }
    return false;
}

bool Ator::checaIdentificadorUnico(string idUnico) const{
    if(this->idUnico == idUnico){
        return true;
    }
    return false;
}

bool Ator::checaNomeUsuario(string nomeUsuario) const{
    if(this->nomeUsuario == nomeUsuario){
        return true;
    }
    return false;
}