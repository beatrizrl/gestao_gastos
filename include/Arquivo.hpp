#ifndef ARQUIVO_HPP
#define ARQUIVO_HPP

#include <string>
#include "Carteira.hpp"

class Arquivo {
public:
    void salvar(const Carteira &carteira, const std::string &caminho) const;
    void carregar(Carteira &carteira, const std::string &caminho) const;
};

#endif
