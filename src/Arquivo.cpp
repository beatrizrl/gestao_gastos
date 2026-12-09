#include "Arquivo.hpp"
#include <fstream>
#include <iomanip>
#include <list>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void validarTextoSemSeparador(const std::string &texto) {
    if (texto.find(';') != std::string::npos
        || texto.find('\n') != std::string::npos
        || texto.find('\r') != std::string::npos) {
        throw std::invalid_argument("campo de texto invalido para o arquivo");
    }
}

std::vector<std::string> dividirLinha(const std::string &linha) {
    std::vector<std::string> campos;
    std::string campo;
    std::istringstream iss(linha);
    while (std::getline(iss, campo, ';')) {
        campos.push_back(campo);
    }
    return campos;
}

void conferirCamposVazios(const std::vector<std::string> &campos) {
    for (std::vector<std::string>::size_type i = 0; i < campos.size(); ++i) {
        if (campos[i].empty()) {
            throw std::runtime_error("campo vazio no arquivo");
        }
    }
}

int paraInt(const std::string &texto) {
    std::istringstream iss(texto);
    int valor = 0;
    char resto = 0;
    if (!(iss >> valor) || (iss >> resto)) {
        throw std::runtime_error("numero inteiro invalido no arquivo");
    }
    return valor;
}

double paraDouble(const std::string &texto) {
    std::istringstream iss(texto);
    double valor = 0.0;
    char resto = 0;
    if (!(iss >> valor) || (iss >> resto)) {
        throw std::runtime_error("numero real invalido no arquivo");
    }
    return valor;
}

bool existeCategoriaComId(const std::map<std::string, Categoria> &categorias,
                          int id) {
    for (std::map<std::string, Categoria>::const_iterator it = categorias.begin();
         it != categorias.end(); ++it) {
        if (it->second.getId() == id) {
            return true;
        }
    }
    return false;
}

}

void Arquivo::salvar(const Carteira &carteira,
                     const std::string &caminho) const {
    for (std::map<std::string, Categoria>::const_iterator it =
             carteira.categorias.begin();
         it != carteira.categorias.end(); ++it) {
        validarTextoSemSeparador(it->second.getNome());
    }
    for (std::list<Gasto>::const_iterator it = carteira.gastos.begin();
         it != carteira.gastos.end(); ++it) {
        validarTextoSemSeparador(it->getDescricao());
    }

    std::ofstream out(caminho.c_str());
    if (!out) {
        throw std::runtime_error("nao foi possivel abrir o arquivo para salvar");
    }

    out << std::setprecision(15);
    out << "CARTEIRA;1\n";
    out << "limite;" << carteira.limiteTotal << "\n";
    out << "proximoIdGasto;" << carteira.proximoIdGasto << "\n";
    out << "proximoIdCategoria;" << carteira.proximoIdCategoria << "\n";

    for (std::map<std::string, Categoria>::const_iterator it =
             carteira.categorias.begin();
         it != carteira.categorias.end(); ++it) {
        const Categoria &cat = it->second;
        out << "C;" << cat.getId() << ";" << cat.getLimite() << ";"
            << cat.getNome() << "\n";
    }

    for (std::list<Gasto>::const_iterator it = carteira.gastos.begin();
         it != carteira.gastos.end(); ++it) {
        const Gasto &gasto = *it;
        out << "G;" << gasto.getId() << ";" << gasto.getValor() << ";"
            << gasto.getDia() << ";" << gasto.getMes() << ";"
            << gasto.getAno() << ";" << gasto.getIdCategoria() << ";"
            << gasto.getDescricao() << "\n";
    }

    if (!out) {
        throw std::runtime_error("falha ao escrever o arquivo");
    }
}

void Arquivo::carregar(Carteira &carteira, const std::string &caminho) const {
    std::ifstream in(caminho.c_str());
    if (!in) {
        throw std::runtime_error("nao foi possivel abrir o arquivo para carregar");
    }

    double limiteTotal = 0.0;
    int proximoIdGasto = 1;
    int proximoIdCategoria = 1;
    std::map<std::string, Categoria> categorias;
    std::list<Gasto> gastos;

    bool viuCabecalho = false;
    bool viuLimite = false;
    bool viuProximoIdGasto = false;
    bool viuProximoIdCategoria = false;
    bool primeiraLinha = true;

    std::string linha;
    while (std::getline(in, linha)) {
        if (!linha.empty() && linha[linha.size() - 1] == '\r') {
            linha.erase(linha.size() - 1);
        }
        if (linha.empty()) {
            throw std::runtime_error("linha vazia no arquivo");
        }
        if (linha[0] == ';' || linha[linha.size() - 1] == ';') {
            throw std::runtime_error("separador ';' sobrando na linha");
        }

        std::vector<std::string> campos = dividirLinha(linha);
        conferirCamposVazios(campos);

        const std::string &tag = campos[0];

        if (primeiraLinha) {
            if (tag != "CARTEIRA" || campos.size() != 2 || campos[1] != "1") {
                throw std::runtime_error("cabecalho invalido no arquivo");
            }
            viuCabecalho = true;
            primeiraLinha = false;
            continue;
        }
        primeiraLinha = false;

        if (tag == "CARTEIRA") {
            throw std::runtime_error("cabecalho repetido no arquivo");
        } else if (tag == "limite") {
            if (campos.size() != 2 || viuLimite) {
                throw std::runtime_error("linha de limite invalida");
            }
            limiteTotal = paraDouble(campos[1]);
            if (limiteTotal < 0.0) {
                throw std::runtime_error("limite total negativo no arquivo");
            }
            viuLimite = true;
        } else if (tag == "proximoIdGasto") {
            if (campos.size() != 2 || viuProximoIdGasto) {
                throw std::runtime_error("linha de proximoIdGasto invalida");
            }
            proximoIdGasto = paraInt(campos[1]);
            if (proximoIdGasto < 1) {
                throw std::runtime_error("proximoIdGasto invalido no arquivo");
            }
            viuProximoIdGasto = true;
        } else if (tag == "proximoIdCategoria") {
            if (campos.size() != 2 || viuProximoIdCategoria) {
                throw std::runtime_error("linha de proximoIdCategoria invalida");
            }
            proximoIdCategoria = paraInt(campos[1]);
            if (proximoIdCategoria < 1) {
                throw std::runtime_error("proximoIdCategoria invalido no arquivo");
            }
            viuProximoIdCategoria = true;
        } else if (tag == "C") {
            if (campos.size() != 4) {
                throw std::runtime_error("linha de categoria invalida");
            }
            int id = paraInt(campos[1]);
            double limite = paraDouble(campos[2]);
            const std::string &nome = campos[3];
            if (limite < 0.0) {
                throw std::runtime_error("limite negativo no arquivo");
            }
            if (categorias.find(nome) != categorias.end()) {
                throw std::runtime_error("categoria repetida no arquivo");
            }
            if (existeCategoriaComId(categorias, id)) {
                throw std::runtime_error("id de categoria repetido no arquivo");
            }
            categorias[nome] = Categoria(id, nome, limite);
        } else if (tag == "G") {
            if (campos.size() != 8) {
                throw std::runtime_error("linha de gasto invalida");
            }
            int id = paraInt(campos[1]);
            double valor = paraDouble(campos[2]);
            int dia = paraInt(campos[3]);
            int mes = paraInt(campos[4]);
            int ano = paraInt(campos[5]);
            int idCategoria = paraInt(campos[6]);
            const std::string &descricao = campos[7];
            if (valor <= 0.0) {
                throw std::runtime_error("valor de gasto invalido no arquivo");
            }
            gastos.push_back(
                Gasto(id, valor, descricao, dia, mes, ano, idCategoria));
        } else {
            throw std::runtime_error("registro desconhecido no arquivo");
        }
    }

    if (in.bad()) {
        throw std::runtime_error("falha ao ler o arquivo");
    }

    if (!viuCabecalho || !viuLimite || !viuProximoIdGasto
        || !viuProximoIdCategoria) {
        throw std::runtime_error("arquivo incompleto");
    }

    std::map<std::string, Categoria>::const_iterator semCategoria =
        categorias.find("sem categoria");
    if (semCategoria == categorias.end()
        || semCategoria->second.getId() != 0) {
        throw std::runtime_error("categoria 'sem categoria' ausente ou invalida");
    }

    for (std::list<Gasto>::const_iterator it = gastos.begin();
         it != gastos.end(); ++it) {
        if (!existeCategoriaComId(categorias, it->getIdCategoria())) {
            throw std::runtime_error("gasto referencia categoria inexistente");
        }
        if (it->getId() >= proximoIdGasto) {
            throw std::runtime_error("proximoIdGasto invalido no arquivo");
        }
    }
    for (std::map<std::string, Categoria>::const_iterator it =
             categorias.begin();
         it != categorias.end(); ++it) {
        if (it->second.getId() >= proximoIdCategoria) {
            throw std::runtime_error("proximoIdCategoria invalido no arquivo");
        }
    }

    carteira.gastos = gastos;
    carteira.categorias = categorias;
    carteira.limiteTotal = limiteTotal;
    carteira.proximoIdGasto = proximoIdGasto;
    carteira.proximoIdCategoria = proximoIdCategoria;
}
