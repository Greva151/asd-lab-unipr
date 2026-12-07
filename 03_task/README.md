# 03 · Ricerca di cammini con sequenza di valori

Ogni nodo di un grafo orientato (rappresentato con liste di adiacenza) contiene un valore intero. Data una sequenza di interi, il programma verifica se esiste un **cammino** i cui nodi contengono, nell'ordine, esattamente quella sequenza.

## Approccio

- **Partenza**: si prova da ogni nodo il cui valore è uguale al primo elemento della sequenza.
- **DFS con backtracking**: da un nodo si scende solo nei vicini che hanno il valore successivo della sequenza. Un ramo viene abbandonato appena un valore non corrisponde.
- **Cammini semplici**: i nodi del cammino in costruzione sono marcati (GRAY), così lo stesso nodo non viene usato due volte. Tornando indietro la marcatura viene tolta, perché il nodo potrebbe servire in un altro cammino.

Il programma include anche la DFS di partenza con rilevamento dei cicli, visualizzata passo per passo in Graphviz (nodi grigi = in visita, neri = completati, arco evidenziato = arco attraversato).

## Esecuzione

```bash
g++ -std=c++17 task.cpp -o task
./task
```

Il programma esegue la DFS (scrivendo `graph.dot`), alcuni test predefiniti e poi chiede una sequenza da tastiera:

```
Lunghezza sequenza: 3
Inserisci la sequenza: 12 0 2
Cammino presente: true
```

Per vedere la visita: `dot graph.dot -Tpdf -o graph.pdf`.

Il progetto estende il codice della visita DFS fornito a lezione.
