#pragma once
#include "ator.hpp"
#include "conteudo.hpp"
#include <vector>
#include <string>

class Distribuidor : public Ator{
    private:
        int numProdOfertados;
        vector<Conteudo*> listConteudosDisp;
    
    public:
        Distribuidor(string nome, string idUnico, string nomeUsuario, string senha);

        int getNumProdOfertados() const;
        const vector<Conteudo*>& getConteudosDisponiveis() const;
        void adicionaConteudo(Conteudo *conteudo);

        ~Distribuidor() = default;
};