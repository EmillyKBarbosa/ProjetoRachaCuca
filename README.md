


Versão 1 — Orientação a Objetos (Raylib)
A primeira tentativa foi estruturar o projeto utilizando o paradigma de
Orientação a Objetos, com a biblioteca Raylib para a parte gráfica.
Dificuldade: a modelagem das classes e a organização do código acabaram 
se tornando um obstáculo, e não foi possível concluir essa versão.

 Versão 2 — C++ / C (Raylib)
Na segunda versão, o projeto foi reescrito utilizando C++/C, ainda com a Raylib.
Dificuldade:houve muita dificuldade com a linguagem e com a integração entre a lógica
do jogo e a biblioteca gráfica, o que impediu o avanço do projeto.
 Versão 3 — Embaralhamento e Desembaralhamento (Raylib)
A terceira versão foi a última a utilizar a Raylib e teve como foco a lógica de embaralhar
e desembaralhar o tabuleiro.
Problema:a versão funcionava parcialmente, mas não atendia a todos os critérios de embaralhamento 
e desembaralhamento exigidos.


Versão 4 — Algoritmos Avançados (Allegro)
Na quarta versão houve a migração da Raylib para a biblioteca Allegro.
Para resolver o quebra-cabeça, foram utilizados termos muito complexos e algoritmos 
mais sofisticados, como o A* (A-estrela).
Problema: embora o A* seja um algoritmo poderoso, ele não era necessário para o escopo do trabalho.
O uso de técnicas avançadas deixou o código mais complexo, mais difícil de entender e de manter, 
sem trazer um ganho real para o que era pedido.


Versão 5 — Estruturas Básicas (Allegro) 
A versão final, também desenvolvida com Allegro, adotou uma abordagem mais simples, utilizando
apenas as estruturas de dados básicas:
BFS (Busca em Largura): explora os estados do tabuleiro nível por nível, garantindo encontrar a 
solução com o menor número de movimentos.
Hash: armazena os estados já visitados, evitando repetições e permitindo consultas rápidas.
Árvore: representa os estados do jogo e as transições entre eles, permitindo reconstruir o caminho da solução.

Resultado: essa versão funcionou corretamente e atendeu aos requisitos do trabalho, com um código mais claro, organizado e fácil de entender.

