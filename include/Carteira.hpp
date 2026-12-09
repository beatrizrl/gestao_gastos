#ifndef CARTEIRA_HPP
#define CARTEIRA_HPP

#include <list>
#include <map>
#include <string>
#include <vector>
#include "Gasto.hpp"
#include "Categoria.hpp"

class Arquivo;

struct ResumoCategoria {
    std::string categoria;
    double total;
    double limite;
};

struct DetalheMes {
    std::vector<Gasto> gastos;
    double total;
    int idEstouro;
};

class Carteira {
private:
    friend class Arquivo;

    std::list<Gasto> gastos;
    std::map<std::string, Categoria> categorias;
    double limiteTotal;
    int proximoIdGasto;
    int proximoIdCategoria;

    int diasDoMes(int mes, int ano) const;

public:
    Carteira();

    void adicionarCategoria(const std::string &nome, double limite);
    void listarCategorias(std::ostream &out) const;

    void adicionarGasto(double valor, const std::string &descricao,
                        int dia, int mes, int ano,
                        const std::string &nomeCategoria);
    void deletarGasto(int id, Gasto &copia);
    void atualizarGasto(int id, double valor, const std::string &descricao,
                        int dia, int mes, int ano,
                        const std::string &nomeCategoria);
    void atualizarCategoria(const std::string &nome,
                            const std::string &novoNome, double novoLimite);
    void deletarCategoria(const std::string &nome);
    void listarGastos(std::ostream &out) const;
    std::string nomeDaCategoria(int id) const;
    bool gastoPorId(int id, Gasto &copia) const;
    bool categoriaPorNome(const std::string &nome, Categoria &copia) const;

    std::vector<ResumoCategoria> consultarMes(int mes, int ano) const;
    DetalheMes consultarCategoria(const std::string& nome, int mes, int ano) const;
    void definirLimiteTotal(double valor);
};

#endif
