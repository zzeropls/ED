# TP1 - Carteiras dinâmicas de ações

Este trabalho implementa um sistema para acompanhar ações, cotações e carteiras de clientes. A partir da entrada processada em ordem, o programa deve atualizar o estado financeiro e responder rankings solicitados por um cliente.

## Objetivo

O sistema representa três elementos principais:

- ações, cada uma com seu histórico de preços;
- clientes, cada um associado às ações que possui no momento;
- operações de compra e venda, que modificam essas associações.

O usuário informa uma ação por meio de novas cotações. Uma consulta escolhe métricas e pesos, obtém a pontuação global das ações e apresenta apenas as que estão na carteira do cliente consultado.

## Métricas

A janela `w` determina quantas cotações recentes participam dos cálculos. O sistema pode oferecer:

- **RET:** retorno entre a cotação mais antiga e a mais recente da janela;
- **AVGRET:** retorno médio entre cotações consecutivas;
- **STAB:** estabilidade baseada na variação dos retornos;
- **CONS:** frequência de retornos positivos.

Cada métrica produz uma ordenação global das ações. Em uma consulta, a posição de cada ação recebe pontos proporcionais à sua colocação. Esses pontos são multiplicados pelos pesos escolhidos e somados. Assim, uma ação pode ficar bem colocada em uma métrica, mal colocada em outra e receber uma pontuação combinada.

O resultado considera somente a carteira do cliente. São exibidas as ações melhores e piores em cada extremidade do ranking. Empates são resolvidos pelo identificador da ação.

## Operações esperadas

A entrada começa pela configuração da janela e das métricas, seguida pelo cadastro das ações e dos clientes. Depois, o programa processa em sequência:

- o registro de cotação;
- a inclusão de uma ação na carteira;
- a retirada de uma ação da carteira;
- a consulta de ranking.

Cada operação deve produzir efeito apenas sobre o estado criado pelas operações anteriores.

## Estrutura da solução

A implementação deve definir pelo menos os TADs de Ação e Cliente.

O TAD Ação deve guardar o histórico necessário e calcular cada métrica. O TAD Cliente deve guardar sua carteira e permitir adicionar, remover e percorrer ações.

A solução também precisa lidar com o compromisso entre atualizar rankings imediatamente após cada cotação e reconstruí-los apenas quando houver uma consulta.

## Experimento obrigatório

O trabalho exige comparação entre:

- uma estratégia que atualiza os rankings a cada cotação;
- uma estratégia que calcula os rankings apenas na consulta.

O relatório deve variar fatores como número de ações, número de clientes, tamanho das carteiras, frequência de cotações, operações e consultas, tamanho da janela e variação dos preços. O objetivo é identificar em quais situações cada estratégia é mais eficiente.

Pontos extras podem incluir uma terceira estratégia de atualização ou o uso de uma estrutura dinâmica ordenada para manter rankings em tempo médio proporcional ao logaritmo do número de ações.

## Entrega e validação

O projeto deve ser entregue em C ou C++, sem utilizar estruturas prontas da biblioteca padrão ou de terceiros. O diretório deve conter código-fonte, cabeçalhos, objetos e um executável chamado `tp1.out`, gerado pelo Makefile com C++11.

O relatório deve apresentar:

1. contexto e objetivo;
2. métodos e estruturas usadas;
3. análise assintótica;
4. mecanismos de robustez;
5. experimentos e resultados;
6. conclusões;
7. bibliografia.

O PDF pode ter no máximo dez páginas, incluindo a capa.
