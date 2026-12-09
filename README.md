# Gerenciamento de gastos

Atividade da Unidade 2 de Linguagem de Programação I. Leia `ENUNCIADO.md`
antes de começar.

Uma frase dizendo o que o sistema faz. A descrição completa está em
`DESCRICAO.md`.

## Arquivos

```text
.
├── AGENTS.md       regras que a IA lê antes de cada pedido
├── DESCRICAO.md    a descrição do sistema, escrita por você
├── ENUNCIADO.md    a atividade
├── PLANO.md        o plano feito com a IA (criado na etapa 3)
├── README.md       este arquivo
├── exemplos/       arquivos de entrada para testar
├── include/        um .hpp por classe
└── src/            um .cpp por classe, mais a interface
```

## Compilar e executar

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema
./sistema
```

Se o comando mudar, atualize esta seção. Na correção eu vou usar o que
estiver escrito aqui.

## Onde uso a STL

Escreva esta seção sem IA. Para cada container ou algoritmo da STL que o
sistema usa: em que classe ele está, o que guarda, e por que você escolheu
ele e não outro.

| Onde | O quê | Por quê |
| --- | --- | --- |
| | | |

## Como usei a IA

Escreva com as suas palavras:

- Modelo usado: 
    - list em gastos na carteira, pois é melhor para apagar no meio se for necessario.  
    - map string categoria na carteira vai guardar as categorias pelo nome sendo uma busca mais rapida
- Um pedido que deu certo, e por que você acha que deu certo: a implemetaçao de todos os plano deram certo
- Um pedido que deu errado, o que veio errado e como você mudou o pedido: Eu pedi para ler o descricao e analisar so que a IA accabou lendo o material errado e me retornando uma resposta que nao teria haver com o que eu esperava mas perguntei se era o descricao certo e ele percebeu que era o errado e me retornou o que eu esperava
- Uma coisa que a IA sugeriu e você recusou, e por quê: fazer a primeira interaçao por meio de um menu de opçoes, eu nao aceitei pois ele me ofereceu poucas opçoes e de acordo com meu sistema eu necessitaria de muitas opçoes para ficar da forma certa porem iria encher muito, entao eu prefirir a pessoa mesmo coloca funçao

## Evolução
modelo usado - deepseek-v4.1-flash-free
### Arquivo
- O que pedi à IA: Eu pedi para ler o DESCRIÇAO.MD E PLANO.MD e criar uma classe própria para salvar e carregar os dados do sistema de gastos num arquivo de texto, com um registro por linha e campos separados por ; e pedi para implementar depois, com o arquivo de dados no .gitignore.
- O que encontrei ao ler o código (ela fez o que eu pedi? algo veio diferente?): Ele criou as classe que eu pedi separada das outras, com os métodos salvar e carregar. Mas não tinha alterado a regra do ; então pedi para revisar para ver se tinha onde eu nao queria e pedi para alterar

### Exceções
- O que pedi à IA: Eu pedi para onde invalid_argument ou runtime_error substituiriam bool ou erro ignorado e onde ficariam os try/catch. Ela já veio com a implementação feita, e eu conferi o resultado.
- O que encontrei ao ler o código (onde lança, onde trata, o que o usuário vê): Eu encontrei que o throw ficou nas classes Carteira e Arquivo: invalid_argument para dado inválido e runtime_error para nome repetido, id ou nome inexistente e falha ao abrir, ler ou escrever o arquivo. Os try/catch ficaram só no main.cpp todos no formato catch. Algo diferente do esperado: a IA criou conversores (converterInt, converterDouble, converterData) bem rígidos e por isso 120,50 passou a ser rejeitado. E eu deixei sem fazer alteração nisso

### Revisão
- O que a IA apontou, e os dois problemas que corrigi: Os problemas percebidos foram: 
    - Mover gasto para "sem categoria". Num cenário de teste, criei a categoria comida, um gasto nela e tentei mover para "sem categoria". Deu "Falha ao atualizar gasto: categoria ausente" e o gasto continuou em comida. Conferi na DESCRICAO.md (linha 67) que uma categoria inexistente deve levar o gasto para "sem categoria". Pedi a correção e ela e refiz o teste.
    - Aviso de estouro sem identificar o gasto. O aviso de limite da categoria não dizia qual gasto estourou. Pedi para a IA mostrar o plano antes. Ela propôs mudar só o cout em src/main.cpp para incluir o id do gasto (dm.idEstouro), sem mexer no resto e eu aceitei.

- Um problema que a IA apontou e eu não corrigi, e por quê (ou, se ela só acertou, uma coisa que ela errou): Na revisão, a IA escreveu que o main.cpp "ignorava" o idEstouro mas depois ela mesma percebeu que o id é usado na linha 591 para decidir se imprime o aviso, e que o problema real era não marcar qual gasto estourou. Ou seja, ela errou na formulação.



