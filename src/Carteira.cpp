#include "Carteira.hpp"
#include <algorithm>
#include <ostream>
#include <stdexcept>
#include <string>

namespace {

void validarTextoSemSeparador(const std::string &texto) {
    if (texto.find(';') != std::string::npos) {
        throw std::invalid_argument("o texto nao pode conter ';'");
    }
}

}

Carteira::Carteira() {
    gastos.clear();
    categorias.clear();
    limiteTotal = 0.0;
    proximoIdGasto = 1;
    proximoIdCategoria = 1;

    // Cria a categoria "sem categoria" com id fixo 0 e sem limite (regra)
    Categoria semCategoria(0, "sem categoria", 0.0);
    categorias["sem categoria"] = semCategoria;
}

void Carteira::adicionarCategoria(const std::string &nome, double limite) {
    validarTextoSemSeparador(nome);
    if (limite < 0.0) {
        throw std::invalid_argument("limite nao pode ser negativo");
    }

    // Verifica se já existe categoria com esse nome
    std::map<std::string, Categoria>::iterator it = categorias.find(nome);
    if (it != categorias.end()) {
        throw std::runtime_error("categoria ja existe");
    }

    Categoria novaCategoria(proximoIdCategoria, nome, limite);
    categorias[nome] = novaCategoria;
    ++proximoIdCategoria;
}

void Carteira::listarCategorias(std::ostream &out) const {
    out << "Categorias:" << std::endl;
    for (std::map<std::string, Categoria>::const_iterator it = categorias.begin();
         it != categorias.end(); ++it) {
        const std::string &nomeCat = it->first;
        const Categoria &cat = it->second;
        if (nomeCat == "sem categoria") {
            out << nomeCat << " (id=" << cat.getId() << ") - sem limite" << std::endl;
        } else {
            out << nomeCat << " (id=" << cat.getId() << ") - limite R$ "
                << cat.getLimite() << std::endl;
        }
    }
}

int Carteira::diasDoMes(int mes, int ano) const {
    if (mes == 2) {
        if (ano % 4 == 0) {
            return 29;
        }
        return 28;
    }
    if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
        return 30;
    }
    return 31;
}

void Carteira::adicionarGasto(double valor, const std::string &descricao,
                              int dia, int mes, int ano,
                              const std::string &nomeCategoria) {
    validarTextoSemSeparador(descricao);
    validarTextoSemSeparador(nomeCategoria);
    if (valor <= 0.0) {
        throw std::invalid_argument("valor do gasto deve ser maior que zero");
    }
    if (descricao.empty()) {
        throw std::invalid_argument("descricao nao pode ser vazia");
    }
    if (mes < 1 || mes > 12) {
        throw std::invalid_argument("mes invalido");
    }
    if (dia < 1 || dia > diasDoMes(mes, ano)) {
        throw std::invalid_argument("dia invalido para o mes");
    }

    int idCategoria = 0;
    std::map<std::string, Categoria>::const_iterator it =
        categorias.find(nomeCategoria);
    if (it != categorias.end()) {
        idCategoria = it->second.getId();
    }

    Gasto novo(proximoIdGasto, valor, descricao, dia, mes, ano, idCategoria);
    gastos.push_back(novo);
    ++proximoIdGasto;
}

void Carteira::deletarGasto(int id, Gasto &copia) {
    Gasto chave;
    chave.setId(id);

    std::list<Gasto>::iterator it = std::find(gastos.begin(), gastos.end(), chave);
    if (it == gastos.end()) {
        throw std::runtime_error("gasto nao encontrado");
    }

    copia = *it;
    gastos.erase(it);
}

void Carteira::atualizarGasto(int id, double valor, const std::string &descricao,
                              int dia, int mes, int ano,
                              const std::string &nomeCategoria) {
    Gasto chave;
    chave.setId(id);

    std::list<Gasto>::iterator it = std::find(gastos.begin(), gastos.end(), chave);
    if (it == gastos.end()) {
        throw std::runtime_error("gasto nao encontrado");
    }

    validarTextoSemSeparador(descricao);
    validarTextoSemSeparador(nomeCategoria);
    if (valor <= 0.0) {
        throw std::invalid_argument("valor do gasto deve ser maior que zero");
    }
    if (descricao.empty()) {
        throw std::invalid_argument("descricao nao pode ser vazia");
    }
    if (mes < 1 || mes > 12) {
        throw std::invalid_argument("mes invalido");
    }
    if (dia < 1 || dia > diasDoMes(mes, ano)) {
        throw std::invalid_argument("dia invalido para o mes");
    }

    int idCategoria = 0;
    std::map<std::string, Categoria>::const_iterator itCat =
        categorias.find(nomeCategoria);
    if (itCat != categorias.end()) {
        idCategoria = itCat->second.getId();
    }

    it->setValor(valor);
    it->setDescricao(descricao);
    it->setDia(dia);
    it->setMes(mes);
    it->setAno(ano);
    it->setIdCategoria(idCategoria);
}

void Carteira::atualizarCategoria(const std::string &nome,
                                  const std::string &novoNome, double novoLimite) {
    validarTextoSemSeparador(nome);
    validarTextoSemSeparador(novoNome);
    if (nome == "sem categoria") {
        throw std::runtime_error("'sem categoria' nao pode ser alterada");
    }
    if (novoLimite < 0.0) {
        throw std::invalid_argument("limite nao pode ser negativo");
    }

    std::map<std::string, Categoria>::iterator it = categorias.find(nome);
    if (it == categorias.end()) {
        throw std::runtime_error("categoria nao encontrada");
    }

    if (novoNome == nome) {
        it->second.setLimite(novoLimite);
        return;
    }

    if (categorias.find(novoNome) != categorias.end()) {
        throw std::runtime_error("categoria ja existe");
    }

    Categoria atualizada = it->second;
    categorias.erase(it);
    categorias[novoNome] = atualizada;
    categorias[novoNome].setNome(novoNome);
    categorias[novoNome].setLimite(novoLimite);
}

void Carteira::deletarCategoria(const std::string &nome) {
    validarTextoSemSeparador(nome);
    if (nome == "sem categoria") {
        throw std::runtime_error("'sem categoria' nao pode ser deletada");
    }

    std::map<std::string, Categoria>::iterator it = categorias.find(nome);
    if (it == categorias.end()) {
        throw std::runtime_error("categoria nao encontrada");
    }

    int idApagada = it->second.getId();
    categorias.erase(it);

    for (std::list<Gasto>::iterator g = gastos.begin(); g != gastos.end(); ++g) {
        if (g->getIdCategoria() == idApagada) {
            g->setIdCategoria(0);
        }
    }
}

void Carteira::listarGastos(std::ostream &out) const {
    if (gastos.empty()) {
        out << "Nenhum gasto registrado" << std::endl;
        return;
    }
    out << "Gastos:" << std::endl;
    for (std::list<Gasto>::const_iterator it = gastos.begin();
         it != gastos.end(); ++it) {
        out << "id=" << it->getId()
            << " " << it->getDia() << "/" << it->getMes() << "/" << it->getAno()
            << " " << it->getDescricao()
            << " R$ " << it->getValor()
            << " categoria: " << nomeDaCategoria(it->getIdCategoria())
            << std::endl;
    }
}

std::string Carteira::nomeDaCategoria(int id) const {
    for (std::map<std::string, Categoria>::const_iterator it = categorias.begin();
         it != categorias.end(); ++it) {
        if (it->second.getId() == id) {
            return it->first;
        }
    }
    throw std::runtime_error("categoria do gasto nao encontrada");
}

bool Carteira::gastoPorId(int id, Gasto &copia) const {
    Gasto chave;
    chave.setId(id);

    std::list<Gasto>::const_iterator it =
        std::find(gastos.begin(), gastos.end(), chave);
    if (it == gastos.end()) {
        return false;
    }

    copia = *it;
    return true;
}

bool Carteira::categoriaPorNome(const std::string &nome, Categoria &copia) const {
    std::map<std::string, Categoria>::const_iterator it = categorias.find(nome);
    if (it == categorias.end()) {
        return false;
    }

    copia = it->second;
    return true;
}

std::vector<ResumoCategoria> Carteira::consultarMes(int mes, int ano) const {
    if (mes < 1 || mes > 12) {
        throw std::invalid_argument("mes invalido");
    }
    if (ano <= 0) {
        throw std::invalid_argument("ano invalido");
    }

    std::vector<ResumoCategoria> res;
    for (std::map<std::string, Categoria>::const_iterator it = categorias.begin(); it != categorias.end(); ++it) {
        const Categoria &cat = it->second;
        double total = 0.0;
        for (std::list<Gasto>::const_iterator g = gastos.begin(); g != gastos.end(); ++g) {
            if (g->getMes() == mes && g->getAno() == ano && g->getIdCategoria() == cat.getId()) {
                total += g->getValor();
            }
        }
        ResumoCategoria r;
        r.categoria = it->first;
        r.total = total;
        if (cat.getId() == 0) {
            r.limite = -1.0;
        } else {
            r.limite = cat.getLimite();
        }
        res.push_back(r);
    }
    return res;
}

DetalheMes Carteira::consultarCategoria(const std::string &nome, int mes, int ano) const {
    if (mes < 1 || mes > 12) {
        throw std::invalid_argument("mes invalido");
    }
    if (ano <= 0) {
        throw std::invalid_argument("ano invalido");
    }

    Categoria copiaCat;
    if (!categoriaPorNome(nome, copiaCat)) {
        throw std::invalid_argument("categoria nao encontrada");
    }
    int idCat = copiaCat.getId();

    DetalheMes dm;
    dm.total = 0.0;
    dm.idEstouro = -1;

    std::vector<Gasto> filtrados;
    for (std::list<Gasto>::const_iterator g = gastos.begin(); g != gastos.end(); ++g) {
        if (g->getMes() == mes && g->getAno() == ano && g->getIdCategoria() == idCat) {
            filtrados.push_back(*g);
        }
    }

    std::sort(filtrados.begin(), filtrados.end());

    bool temLimite = (idCat != 0);
    double limiteCat = 0.0;
    if (temLimite) {
        limiteCat = copiaCat.getLimite();
    }

    double acumulado = 0.0;
    for (std::vector<Gasto>::size_type i = 0; i < filtrados.size(); ++i) {
        acumulado += filtrados[i].getValor();
        if (!temLimite) {
            continue;
        }
        if (dm.idEstouro == -1 && acumulado > limiteCat) {
            dm.idEstouro = filtrados[i].getId();
        }
    }

    dm.gastos = filtrados;
    dm.total = acumulado;
    return dm;
}

void Carteira::definirLimiteTotal(double valor) {
    if (valor < 0.0) {
        throw std::invalid_argument("limite total nao pode ser negativo");
    }
    limiteTotal = valor;
}
