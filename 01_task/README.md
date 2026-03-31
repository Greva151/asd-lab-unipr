````markdown
# Bitonic-like Adaptive Sorting with Read Minimization

## 📌 Descrizione

Questo progetto implementa un algoritmo di ordinamento ibrido ispirato al **bitonic sort**, ottimizzato per **minimizzare il numero di letture in memoria** (`ct_read`).

L'algoritmo è progettato specificamente per dataset con struttura non uniforme (ad esempio:
- prima metà quasi ordinata,
- seconda metà più rumorosa).

L'obiettivo principale non è la complessità asintotica classica, ma la **riduzione concreta delle operazioni di lettura RAM**.

---

## ⚙️ Funzionamento generale

Il programma:

1. Legge un array di interi da un file `data.csv`
2. Applica un algoritmo di ordinamento custom (`bitonic_sort`)
3. Conta il numero di letture effettuate (`ct_read`)
4. Ripete il processo per più test
5. Calcola statistiche (min, media, max letture)

---

## 🧠 Idea dell'algoritmo

L'algoritmo segue tre fasi principali:

### 1. Divisione dell'array
L’array viene diviso in due metà:

- **Sinistra** → ordinata in modo crescente
- **Destra** → ordinata in modo decrescente

```cpp
int mid = n / 2;
````

---

### 2. Ordinamento locale (Shell Sort adattivo)

#### 🔹 Metà sinistra (quasi ordinata)

Usa gap piccoli:

```cpp
int gaps_micro_left[] = {5, 1};
```

Ottimizzato per:

* pochi disallineamenti
* minimo numero di letture

#### 🔹 Metà destra (rumorosa)

Usa gap più grandi:

```cpp
int gaps_micro_right[] = {9, 4, 1};
```

Serve a:

* ridurre il disordine globale
* limitare gli shift costosi

---

### 3. Merge bidirezionale

Le due metà vengono fuse in un array `out`:

* si confronta:

  * inizio della metà sinistra (`i`)
  * fine della metà destra (`j`)
* si prende sempre il minimo

```cpp
int i = 0;
int j = n - 1;
```

👉 Questo funziona perché:

* la metà sinistra è crescente
* la metà destra è decrescente

---

## 🚀 Ottimizzazione chiave

### Eliminazione della copia finale

Invece di copiare `out` in `a`:

```cpp
for (...) {
    a[x] = out[x];
}
```

si usa:

```cpp
int *old = a;
a = out;
delete[] old;
```

### ✅ Vantaggi:

* elimina una scansione completa dell’array
* risparmia ~1000 letture
* migliora significativamente `ct_read`

---

## 📊 Contatori

Il programma misura:

* `ct_read` → numero di letture da memoria (metrica principale)
* `ct_swap` → (non utilizzato)
* `ct_cmp` → (non utilizzato)

---

## 📁 Input

Il file `data.csv` deve contenere:

```
val1,val2,val3,...,val1000
```

---

## 🔁 Ciclo di test

Il programma esegue:

```cpp
ntests = 100
```

Per ogni test:

* legge i dati
* ordina
* misura le letture

---

## 📈 Output

Per ogni test:

```
Test X Y
```

Dove:

* `X` = numero test
* `Y` = numero letture (`ct_read`)

Alla fine:

```
N test: 100, Min: ..., Med: ..., Max: ...
```

---

## 🧪 Verifica correttezza

Dopo ogni ordinamento:

```cpp
is_ordered(A, n);
```

Controlla che l’array sia effettivamente ordinato.

---

## ⚠️ Note importanti

* L’algoritmo non è un vero bitonic sort classico
* È una versione **ibrida e adattiva**
* Ottimizzato per **dataset specifici**, non generici
* Le performance dipendono fortemente dalla distribuzione dei dati

---

## 💡 Possibili miglioramenti

* Skip della prima metà se già ordinata
* Scelta dinamica dei gap
* Riduzione ulteriore delle letture nel merge
* Uso di buffer riutilizzabili per evitare allocazioni ripetute

---

## 🧠 Insight principale

> Il modo migliore per ridurre le letture non è ottimizzare i cicli, ma **evitare lavoro inutile**.

---

## 📚 Compilazione

```bash
g++ -Wall -Wextra  task.cpp -o sort
./sort
```

---

## 👨‍💻 Autore

Algoritmo progettato con focus su:

* ottimizzazione hardware-aware
* minimizzazione accessi memoria
* adattamento ai dati reali

```
