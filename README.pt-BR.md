> 🇺🇸 **English:** [Read this README in English](README.md)

# Travessia com Saltos Curtos e Longos via Programação Dinâmica (TP3 - Frog Jump)

Trabalho Prático 3 desenvolvido para a disciplina de **Algoritmos I** do Departamento de Ciência da Computação da **Universidade Federal de Minas Gerais (DCC/UFMG)**.

---

## 📌 Visão Geral do Projeto

Um sapo deseja atravessar um rio da margem inicial na posição $1$ até a margem oposta na posição $M$, utilizando $N$ pedras dispostas em ordem crescente nas posições $S_1, S_2, \dots, S_N$. Ele pode realizar dois tipos de salto para frente:

- **Salto curto:** distância máxima $X$.
- **Salto longo:** distância máxima $Y$ ($X < Y$).

Como restrição adicional, o sapo pode realizar no máximo **$K$ saltos longos consecutivos** antes de precisar executar um salto curto (ou alcançar a margem final). O programa determina o **menor número total de saltos** necessários para completar a travessia, ou imprime `-1` caso seja impossível.

---

## 🏗️ Estratégia e Decisões de Implementação

A solução modela o problema com **Programação Dinâmica (PD)** otimizada por **Filas Monotônicas (*Sliding Window Minimum*)**:

1. **Formulação dos Estados (`dp[i][j]`):**
   - O vetor de posições `p` agrupa a margem inicial (`p[0] = 1`), as $N$ pedras e a margem final (`p[n + 1] = M`).
   - `dp[i][j]` armazena o menor número de saltos para alcançar a posição `p[i]` tendo realizado exatamente `j` saltos longos consecutivos ($0 \le j \le K$).
   - `min_global[i]` guarda $\min_{0 \le j \le K} \text{dp}[i][j]$, o melhor custo para atingir a posição `i` independentemente do contador de saltos longos.

2. **Transições Otimizadas em $O(1)$ Amortizado com `std::deque`:**
   - **Salto curto (`dp[i][0]`):** zera a contagem de saltos longos consecutivos e pode partir de qualquer posição anterior `t` tal que $p[i] - p[t] \le X$. A fila monotônica `dq_short` mantém os índices candidatos ordenados por `min_global[t]`.
   - **Salto longo (`dp[i][j]`, $1 \le j \le K$):** incrementa o contador de saltos longos e pode partir de qualquer posição anterior `t` tal que $p[i] - p[t] \le Y$ no estado `j - 1`. Cada nível de exaustão mantém sua própria fila monotônica `dq_long[j - 1]`.

3. **Eliminação da Complexidade Quadrática:**
   - Uma PD direta exigiria $O(N^2 \cdot K)$, inviável para $N \le 10^5$. Com as filas monotônicas, cada índice entra e sai de cada deque no máximo uma vez, reduzindo o tempo para $O(N \cdot K)$.

---

## ⏱️ Análise de Complexidade

* **Tempo:** $O(N \cdot K)$, pois cada uma das $N + 2$ posições processa $K + 1$ estados com operações amortizadas $O(1)$ nas filas monotônicas.
* **Espaço:** $O(N \cdot K)$, para armazenar a tabela `dp` e os deques auxiliares (para $N \le 10^5$ e $K \le 100$, consome cerca de ~40 MB, bem abaixo do limite de 256 MB).

---

## 🚀 Compilação e Execução

```bash
# Compilar com g++ (C++17)
g++ -O2 -std=c++17 tp3.cpp -o tp3

# Ou via Makefile
make

# Executar redirecionando a entrada padrão
./tp3 < entrada.txt
```

### Exemplos

**Entrada 1:**
```text
3 15 1
4 8 11
4 7
```

**Saída 1:**
```text
3
```

**Entrada 2:**
```text
2 20 2
6 13
5 8
```

**Saída 2:**
```text
3
```

**Entrada 3:**
```text
1 10 1
3
2 4
```

**Saída 3:**
```text
-1
```
