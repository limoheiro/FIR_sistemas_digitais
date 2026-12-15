# FIR_sistemas_digitais
Projeto de um filtro Finite Impulse Response (FIR) através da comparação entre 4 implementações em hardware digital.

## 1. Objetivo

O objetivo deste trabalho é projetar, implementar e comparar diferentes arquiteturas digitais para um filtro FIR (Finite Impulse Response) de 8 coeficientes configuráveis, utilizando duas metodologias de projeto:

- **VHDL:** projeto baseado na separação entre Percurso de Controle (PC) e Percurso Operativo (PO), utilizando uma máquina de estados finitos (FSM).
- **HLS:** descrição comportamental em linguagem C e síntese de hardware utilizando o Vitis HLS.

É explorado diferentes graus de paralelismo, avaliando os compromissos entre utilização de recursos de hardware, latência e throughput.

## 2. Especificação do filtro FIR

O filtro FIR deverá implementar a seguinte equação:

$$
y[n] = \sum_{k=0}^{7} h[k] \cdot x[n - k]
$$

Onde:
- $x[n]$: amostra de entrada, representada por 8 bits com sinal.
- $h[k]$: coeficiente do filtro, representado por 8 bits com sinal.
- $y[n]$: resultado da filtragem, representado por 19 bits com sinal.
- $n$: índice da amostra de saída.
- $k$: índice do coeficiente, variando de 0 a 7.

## 3. Interface do circuito

A interface deverá conter, no mínimo, os seguintes sinais:

| Sinal | Direção | Largura | Descrição |
| :--- | :---: | :---: | :--- |
| `clk` | Entrada | 1 | Clock |
| `reset` | Entrada | 1 | Reset |
| `coef_in` | Entrada | 8 | Valor do coeficiente com sinal |
| `coef_addr` | Entrada | 3 | Endereço do coeficiente (0 a 7) |
| `coef_we` | Entrada | 1 | Habilita escrita do coeficiente |
| `data_in` | Entrada | 8 | Amostra de entrada com sinal |
| `data_valid` | Entrada | 1 | Indica amostra válida |
| `data_ready` | Saída | 1 | Indica capacidade de aceitar amostra |
| `data_out` | Saída | 19 | Resultado com sinal |
| `out_valid` | Saída | 1 | Indica resultado válido |

> Os coeficientes deverão ser carregados individualmente por meio de `coef_addr`, `coef_in` e `coef_we`.

O processamento deverá começar somente após o carregamento dos oito coeficientes. O protocolo `data_valid`/`data_ready` deverá garantir que nenhuma amostra seja perdida, mesmo na arquitetura sequencial.

## 4. Arquiteturas em VHDL

### 4.1 Arquitetura FIR-S — Sequencial

A arquitetura sequencial PC-PO deverá utilizar:
- Um multiplicador de 8×8 bits com sinal.
- Um somador/acumulador de 19 bits.
- Oito registradores de 8 bits para as amostras.
- Oito registradores de 8 bits para os coeficientes.
- Multiplexadores para selecionar amostras e coeficientes.
- Um contador de 3 bits.
- Uma FSM para controlar as operações.

Para cada amostra recebida, o circuito deverá realizar oito operações de multiplicação e acumulação, reutilizando o mesmo multiplicador.

A FSM deverá controlar o recebimento da amostra, a inicialização do acumulador, a execução das oito operações e a sinalização de saída válida.

### 4.2 Arquitetura FIR-P8 — Paralela

A arquitetura paralela PC-PO deverá utilizar:
- Oito multiplicadores de 8×8 bits com sinal.
- Uma árvore de sete somadores.
- Oito registradores de amostras.
- Oito registradores de coeficientes.
- Registrador de saída de 19 bits.
- Circuito de controle para gerenciamento das entradas e saídas.

Os oito produtos deverão ser calculados em paralelo e somados por meio de uma árvore de somadores.

A arquitetura deverá permitir aceitar uma nova amostra a cada ciclo de clock, após o carregamento dos coeficientes, desde que o caminho combinacional atenda à restrição de temporização estabelecida.

## 5. Implementação em HLS

O mesmo filtro deverá ser implementado em linguagem C utilizando o Vitis HLS.

Os coeficientes deverão ser entradas da função HLS, não podendo ser definidos como constantes no código.

Serão desenvolvidas duas versões:

- **HLS-1 — Implementação básica:** utilizar loops para realizar as oito operações de multiplicação e acumulação, sem diretivas explícitas de otimização. Os alunos deverão verificar a arquitetura efetivamente inferida pela ferramenta.
- **HLS-2 — Implementação otimizada:** utilizar diretivas como `UNROLL`, `PIPELINE` e `ARRAY PARTITION` para explorar paralelismo e aumentar o throughput.

As duas versões deverão utilizar os mesmos coeficientes e amostras da implementação VHDL.

A interface HLS poderá ser adaptada às convenções da ferramenta, desde que preserve o comportamento funcional e permita comparar as arquiteturas de forma equivalente.

## 6. Testes e validação

É utilizado um conjunto padronizado de 64 amostras e diferentes configurações de coeficientes. Os testes obrigatórios incluem:

| Teste | Entrada | Coeficientes |
| :---: | :--- | :--- |
| 1 | Impulso unitário | `[1, 2, 3, 4, 4, 3, 2, 1]` |
| 2 | Todas as amostras iguais a 1 | `[1, 1, 1, 1, 1, 1, 1]` |
| 3 | Sequência crescente | `[1, 0, 0, 0, 0, 0, 0]` |
| 4 | Alternância de valores positivos e negativos | `[1, -1, 1, -1, 1, -1, 1, -1]` |
| 5 | Sequência fornecida pelo professor | Coeficientes fornecidos pelo professor |
| 6 | Valores extremos de 8 bits | Coeficientes com valores extremos de 8 bits |

