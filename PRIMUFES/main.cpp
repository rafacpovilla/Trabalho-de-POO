#include <iostream>
#include <vector>
#include <string>
#include "sistema.hpp"

using namespace std;

int main(int argc, char* argv[]){
    if(argc < 2){
        cout << "Erro: informe a pasta contendo os arquivos de dados." << endl;
        cout << "Exemplo: ./trab Casos/01/" << endl;
        return 1;
    }

    string caminhoPasta = argv[1];
    if(caminhoPasta.back() != '/'){
        caminhoPasta += "/";
    }

    Sistema sistema;
    sistema.iniciaSistema(caminhoPasta);

    string comando;

    while(getline(cin, comando)){
        if(comando == "OUT"){
            break;
        }

        if(comando == "COF" || comando == "COS" || comando == "COJ"){
            string prefixo;
            getline(cin, prefixo);
            sistema.consultaConteudos(comando, prefixo);
        }

        else if(comando == "COD"){
            string cnpj;
            getline(cin, cnpj);
            sistema.consultaDistribuidor(cnpj);
        }

        else if(comando == "MLR"){
            string cpf;
            getline(cin, cpf);
            sistema.relatorioListaReprod(cpf);
        }

        else if(comando == "ACL"){
            string cpf, idConteudo;
            getline(cin, cpf);
            getline(cin, idConteudo);
            sistema.adicionaConteudoReprod(cpf, idConteudo);
        }

        else if(comando == "RCL"){
            string cpf, idConteudo;
            getline(cin, cpf);
            getline(cin, idConteudo);
            sistema.removeConteudoReprod(cpf, idConteudo);
        }

        else if(comando == "CPCLR"){
            string cpf;
            getline(cin, cpf);
            sistema.consomeConteudoReprod(cpf);
        }
    }

    return 0;
}