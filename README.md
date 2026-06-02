# Grafos-Aeroporto

Neste projeto, usamos grafos e matriz esparsa para simular um sistema que cadastra aeroportos e seus voos.

## Como Funciona?

A partir de recursão, são formadas árvores binárias para os aeroportos existentes e dentro deles, árvores binárias com seus voos,
que apontam para o seu destino e guardam a distância do voo. Formando assim uma matriz que guarda apenas os caminhos existentes,
não necessariamente um 'valor-padrão' como em matrizes esparsas normais.
