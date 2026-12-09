#ifndef ARQUIVO_HPP
#define ARQUIVO_HPP

#include <string>
#include "Carteira.hpp"

class Arquivo {
public:
    bool salvar(const Carteira &carteira, const std::string &caminho) const;
    bool carregar(Carteira &carteira, const std::string &caminho) const;
};

#endif
