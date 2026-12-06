# TP3 - Índices invertidos no MercadoDCC

O trabalho desenvolve um sistema de comércio eletrônico simplificado. O programa deve cadastrar dados, controlar estoque e pesquisar informações por meio de índices associados aos atributos das entidades.

## Objetivo

O sistema trabalha com quatro tipos de informação:

- usuários;
- produtos;
- compras válidas;
- reposições de estoque.

Além de armazenar essas entidades, a implementação deve manter estruturas auxiliares que respondam consultas por um ou vários atributos sem percorrer toda a base indiscriminadamente.

## Índices invertidos

Cada índice associa um valor de atributo aos identificadores das entidades que possuem esse valor. Por exemplo, um índice de cidades relaciona “Belo Horizonte” aos usuários dessa cidade.

Para uma consulta com vários filtros, o sistema encontra os conjuntos associados a cada atributo e combina-os para obter os identificadores correspondentes. Na especificação principal, os filtros são satisfeitos simultaneamente.

A implementação desses índices é uma decisão do projeto. Estruturas como listas, vetores, árvores ou tabelas podem ser utilizadas, desde que o custo e a organização sejam explicados no relatório.

## Entidades

**Usuário:** nome, idade, cidade, estado e nacionalidade.

**Produto:** nome, preço, quantidade em estoque, categoria, marca e condição.

**Compra:** timestamp, usuário responsável e lista de produtos com quantidades.

**Reposição:** timestamp e lista de produtos adicionados ao estoque com quantidades.

Usuários e produtos recebem identificadores quando são cadastrados. Compras recebem identificador somente quando são válidas, e reposições recebem identificador em ordem de registro.

## Operações

O programa permite:

- cadastrar usuários;
- cadastrar produtos;
- registrar reposições;
- registrar compras;
- consultar usuários;
- consultar produtos;
- consultar compras;
- consultar reposições.

Uma compra só é válida quando há estoque suficiente para todos os produtos solicitados. Nesse caso, o estoque diminui e a compra passa a fazer parte dos registros. Caso contrário, o estoque não muda e a compra não é criada.

Uma reposição é sempre válida: ela cria o registro e aumenta a quantidade disponível dos produtos informados.

## Consultas

As consultas podem filtrar usuários por dados cadastrais, produtos por nome e características, compras por usuário, timestamp ou produto e reposições por timestamp ou produto.

Os resultados:

- são ordenados pelo identificador da entidade principal;
- mostram totais agregados de compras quando aplicável;
- exibem usuários ou produtos adicionais em ordem crescente de identificador;
- informam explicitamente quando nenhum resultado é encontrado.

As consultas devem ser resolvidas usando o estado atual do sistema, incluindo estoque e históricos atualizados pelas operações anteriores.

## Estrutura da solução

Os TADs obrigatórios representam usuários, produtos, compras e reposições.

Além deles, a solução precisa integrar:

- índices invertidos;
- estoque atualizado;
- histórico de compras por usuário;
- histórico de compras por produto;
- registros de reposições.

As estruturas auxiliares podem ser implementadas de maneiras diferentes, mas devem ser consistentes com os cadastros e operações realizadas.

## Experimento

A análise deve comparar pelo menos três tipos de carga:

- predominância de cadastros;
- predominância de compras e reposições;
- predominância de consultas.

O experimento deve observar tamanho das bases, quantidade de produtos por operação, número de atributos usados em consultas e frequência das operações.

O relatório pode medir tempo por operação, custo de atualização dos índices, tempo por tipo de consulta, uso de memória e quantidade de acessos ou comparações.

Também é necessário discutir localidade de referência: estruturas contíguas tendem a aproveitar melhor o cache, enquanto estruturas encadeadas podem gerar acessos menos previsíveis.

## Pontos extras

Um ponto extra permite consultas com expressões booleanas:

- `NOT` possui maior precedência;
- `AND` corresponde à interseção;
- `OR` corresponde à união.

O complemento é calculado em relação ao universo dos usuários, produtos, compras ou reposições consultados.

Outro ponto extra permite filtros numéricos por intervalos para idade, preço, quantidade e timestamp. Os extremos devem ser inclusivos e podem ser combinados com filtros exatos.

## Entrega

O projeto deve usar C ou C++, sem estruturas prontas da biblioteca padrão ou de terceiros. O diretório deve conter código-fonte, cabeçalhos, objetos e o executável `tp3.out`, gerado pelo Makefile em C++11.

O relatório deve apresentar contexto, método, complexidade, robustez, experimentos, conclusões e bibliografia em, no máximo, dez páginas incluindo a capa.
