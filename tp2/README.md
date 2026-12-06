# TP2 - Rede ConectaDCC

O trabalho representa uma rede social acadêmica por meio de dois grafos que coexistem e compartilham os usuários cadastrados.

## Objetivo

O sistema deve responder operações de cadastro e consultas sobre:

- interesses dos usuários em temas;
- seguimentos entre usuários;
- amizades, isto é, seguimentos recíprocos;
- popularidade dos temas.

Os dados são alterados em uma sequência de operações. Uma consulta deve sempre refletir o estado produzido pelas operações anteriores.

## Grafos usados

O grafo de temas é bipartido e não direcionado: uma extremidade representa usuários e a outra representa temas. Uma aresta indica que o usuário informou interesse naquele tema.

O grafo social é direcionado: uma aresta do usuário `u` para o usuário `v` representa que `u` segue `v`. O sentido é relevante, mas ambas as direções podem existir simultaneamente.

## Operações

O programa cadastra temas e usuários, adiciona e remove relações de seguimento e realiza consultas como:

- temas associados a um usuário;
- seguidores de um usuário;
- usuários seguidos por um usuário;
- amigos de um usuário;
- relação entre dois usuários;
- interesse de um usuário em um tema;
- quantidade de usuários interessados em um tema.

Os resultados usam nomes, em vez de IDs internos, e seguem a ordenação exigida pelo enunciado.

## Representação dos grafos

O programa deve admitir duas formas de armazenamento:

- listas de adjacência;
- matriz de adjacência.

Durante a execução, o administrador pode solicitar a troca de representação. Essa conversão não pode alterar vértices nem arestas; apenas muda a maneira como o grafo é armazenado.

## Estrutura da solução

Os principais TADs são:

- **Usuário:** dados cadastrais e identificador;
- **Tema:** dados cadastrais, tipo e identificador;
- **Nó:** conecta um usuário ou tema à sua posição em um grafo;
- **Grafo:** implementa os grafos direcionados e não direcionados e realiza conversões de representação;
- **Dicionário:** relaciona os identificadores usados na entrada aos objetos e nós internos.

O Dicionário é necessário para evitar duplicação de dados e para localizar rapidamente usuários, temas e vértices. Como os identificadores são consecutivos, arrays indexados diretamente são uma possibilidade adequada.

## Experimento

O trabalho requer uma análise que compare pelo menos dois cenários:

- predomínio de cadastros e atualizações;
- predomínio de consultas.

Também devem ser considerados o número de usuários e temas, a quantidade média de temas por usuário, a densidade do grafo social e a frequência relativa entre consultas e alterações.

O relatório deve comparar tempo e memória das representações por listas e matriz. A implementação deve permitir instrumentação dos custos das operações.

## Pontos extras

O sistema pode ser estendido com uma terceira representação interna voltada a grafos esparsos.

Também pode existir uma consulta de recomendação que combina:

- proximidade no grafo social;
- afinidade entre conjuntos de temas.

Os usuários recomendados são ordenados por uma pontuação ponderada, com desempate pelo identificador.

## Entrega

O projeto deve usar C ou C++, sem estruturas prontas da biblioteca padrão ou de terceiros. O diretório deve conter código-fonte, cabeçalhos, objetos e o executável gerado pelo Makefile em C++11.

O relatório deve reunir método, complexidade, robustez, experimentos, conclusões e bibliografia em, no máximo, dez páginas incluindo a capa.
