# Trabalho Prático N.º 15: Tradutor Dedicado de C para C++ (`conversor_unidades`)

**Aluno:** João Madeira  
**Número de Aluno:** 1709679  
**Docente:** Paulo Vieira  
**Data:** Dezembro 2026  

---

## 1. Descrição do Trabalho

### 1.1. Enquadramento e Objetivos
O presente trabalho prático tem como objetivo o desenvolvimento, em linguagem C, de um tradutor dedicado (`tradconversor_unidades.c`) capaz de converter automaticamente o código-fonte de um programa específico escrito em C (`conversor_unidades.c`) para uma versão equivalente e funcional em linguagem C++ (`conversor_unidades.cpp`).

O programa atribuído (Trabalho N.º 15) consiste num **Conversor de Unidades**, uma aplicação de consola interativa que permite ao utilizador converter valores numéricos entre diferentes grandezas físicas:
* **Comprimento:** Quilómetros (km) para Milhas.
* **Massa:** Quilogramas (kg) para Libras.
* **Temperatura:** Graus Celsius (°C) para Graus Fahrenheit (°F).

### 1.2. Etapas Metodológicas
Para atingir o objetivo proposto, o trabalho foi dividido nas seguintes fases:
1. Implementação, compilação (`gcc`) e execução do programa original em C (`conversor_unidades.c`).
2. Tradução assistida por Modelo de Linguagem (LLM) para C++ (`conversor_unidades.cpp`) e validação com o compilador `g++`.
3. Estudo comparativo entre as construções sintáticas de C e C++, resultando numa tabela de correspondência.
4. Desenvolvimento do tradutor dedicado em C (`tradconversor_unidades.c`) aplicando as regras identificadas.
5. Geração automática do ficheiro `.cpp` através do tradutor e validação funcional do executável final (`conversor_unidades_cpp.exe`).

---

## 2. Implementação do Trabalho

### 2.1. Conceitos Envolvidos e Tabela de Correspondência Sintática
A migração do código de C para C++ idiomático exige a substituição das bibliotecas de entrada/saída padrão, das diretivas de pré-processador para constantes e das funções de leitura e escrita formatada.

| Conceito de Programação | Sintaxe em C (`conversor_unidades.c`) | Sintaxe em C++ (`conversor_unidades.cpp`) | Transformação Aplicada |
| :--- | :--- | :--- | :--- |
| **Bibliotecas de E/S** | `#include <stdio.h>` | `#include <iostream>` | Substituição da biblioteca `stdio.h` pela biblioteca de *streams* `iostream`. |
| **Formatação Numérica** | Especificador `%.2f` | `#include <iomanip>`<br>`fixed << setprecision(2)` | Inclusão de `iomanip` e uso de manipuladores de fluxo para fixar 2 casas decimais. |
| **Espaço de Nomes** | *(Inexistente em C)* | `using namespace std;` | Adição da diretiva para acesso direto a `cout`, `cin` e `endl`. |
| **Definição de Constantes** | `#define FATOR_KM_MILHAS 0.621371` | `const double FATOR_KM_MILHAS = 0.621371;` | Conversão de macros do pré-processador em constantes tipadas (`const double`). |
| **Saída de Dados (Output)** | `printf("Texto\n");` | `cout << "Texto" << endl;` | Substituição de `printf` pelo objeto `cout` e operador de inserção `<<`. |
| **Entrada de Dados (Input)** | `scanf("%lf", &variavel);` | `cin >> variavel;` | Substituição de `scanf` pelo objeto `cin` e operador de extração `>>`, removendo especificadores de formato e o operador de endereço `&`. |
| **Estruturas de Controlo** | `do { ... } while (...)` e `switch` | `do { ... } while (...)` e `switch` | Mantidas inalteradas, pois a sintaxe é compatível entre C e C++. |

### 2.2. Programa Original em C (`conversor_unidades.c`)
O programa original utiliza funções modulares para cada tipo de conversão e um ciclo `do-while` com estrutura `switch-case` para gerir o menu principal:

```c
#include <stdio.h>

#define FATOR_KM_MILHAS 0.621371
#define FATOR_KG_LIBRAS 2.20462

void converterComprimento() {
    double km;
    printf("Introduza a distancia em quilometros: ");
    scanf("%lf", &km);
    printf("%.2f km = %.2f milhas\n", km, km * FATOR_KM_MILHAS);
}

void converterMassa() {
    double kg;
    printf("Introduza a massa em quilogramas: ");
    scanf("%lf", &kg);
    printf("%.2f kg = %.2f libras\n", kg, kg * FATOR_KG_LIBRAS);
}

void converterTemperatura() {
    double celsius, fahrenheit;
    printf("Introduza a temperatura em Celsius: ");
    scanf("%lf", &celsius);
    fahrenheit = (celsius * 9.0 / 5.0) + 32.0;
    printf("%.2f C = %.2f F\n", celsius, fahrenheit);
}

int main() {
    int opcao;

    do {
        printf("\n=== CONVERSOR DE UNIDADES ===\n");
        printf("1. Quilometros para Milhas\n");
        printf("2. Quilogramas para Libras\n");
        printf("3. Celsius para Fahrenheit\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                converterComprimento();
                break;
            case 2:
                converterMassa();
                break;
            case 3:
                converterTemperatura();
                break;
            case 0:
                printf("A encerrar o programa...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
```

### 2.3. Tradução de Referência em C++ (`conversor_unidades.cpp`)
Código equivalente em C++ gerado com recurso a LLM e validado como alvo para o tradutor dedicado:

```cpp
#include <iostream>
#include <iomanip>

using namespace std;

const double FATOR_KM_MILHAS = 0.621371;
const double FATOR_KG_LIBRAS = 2.20462;

void converterComprimento() {
    double km;
    cout << "Introduza a distancia em quilometros: ";
    cin >> km;
    cout << fixed << setprecision(2) << km << " km = " << km * FATOR_KM_MILHAS << " milhas" << endl;
}

void converterMassa() {
    double kg;
    cout << "Introduza a massa em quilogramas: ";
    cin >> kg;
    cout << fixed << setprecision(2) << kg << " kg = " << kg * FATOR_KG_LIBRAS << " libras" << endl;
}

void converterTemperatura() {
    double celsius, fahrenheit;
    cout << "Introduza a temperatura em Celsius: ";
    cin >> celsius;
    fahrenheit = (celsius * 9.0 / 5.0) + 32.0;
    cout << fixed << setprecision(2) << celsius << " C = " << fahrenheit << " F" << endl;
}

int main() {
    int opcao;

    do {
        cout << "\n=== CONVERSOR DE UNIDADES ===" << endl;
        cout << "1. Quilometros para Milhas" << endl;
        cout << "2. Quilogramas para Libras" << endl;
        cout << "3. Celsius para Fahrenheit" << endl;
        cout << "0. Sair" << endl;
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao) {
            case 1:
                converterComprimento();
                break;
            case 2:
                converterMassa();
                break;
            case 3:
                converterTemperatura();
                break;
            case 0:
                cout << "A encerrar o programa..." << endl;
                break;
            default:
                cout << "Opcao invalida!" << endl;
        }
    } while (opcao != 0);

    return 0;
}
```

### 2.4. Arquitetura e Implementação do Tradutor (`tradconversor_unidades.c`)
O tradutor dedicado foi implementado em C recorrendo à manipulação de ficheiros (`fopen`, `fgets`, `fprintf`, `fclose`) e processamento de cadeias de caracteres (`strstr`, `strncpy`, `strcat`, `strcpy`).

A lógica de funcionamento divide-se em três componentes:
1. **`main()`**: Abre o ficheiro `conversor_unidades.c` em modo de leitura (`"r"`) e cria/abre `conversor_unidades.cpp` em modo de escrita (`"w"`). Lê o ficheiro linha a linha até atingir o fim do ficheiro (`EOF`).
2. **`traduzirLinha()`**: Analisa o conteúdo de cada linha através de correspondência de padrões (`strstr`) e aplica a regra de tradução correspondente (cabeçalhos, constantes, entradas `scanf`, saídas formatadas `printf` e saídas simples). As linhas estruturais compatíveis são copiadas diretamente.
3. **`substituirTexto()`**: Função auxiliar que substitui substrings específicas dentro de uma linha (usada para converter `printf("` em `cout << "` e `\n");` em `" << endl;`).

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINHA 1024

void substituirTexto(char *str, const char *antigo, const char *novo) {
    char buffer[MAX_LINHA];
    char *pos;
    int lenAntigo = strlen(antigo);

    while ((pos = strstr(str, antigo)) != NULL) {
        int prefixoLen = pos - str;
        strncpy(buffer, str, prefixoLen);
        buffer[prefixoLen] = '\0';
        strcat(buffer, novo);
        strcat(buffer, pos + lenAntigo);
        strcpy(str, buffer);
    }
}

void traduzirLinha(char *linha, FILE *saida) {
    if (strstr(linha, "#include <stdio.h>")) {
        fprintf(saida, "#include <iostream>\n#include <iomanip>\n\nusing namespace std;\n");
        return;
    }

    if (strstr(linha, "#define FATOR_KM_MILHAS")) {
        fprintf(saida, "const double FATOR_KM_MILHAS = 0.621371;\n");
        return;
    }
    if (strstr(linha, "#define FATOR_KG_LIBRAS")) {
        fprintf(saida, "const double FATOR_KG_LIBRAS = 2.20462;\n");
        return;
    }

    if (strstr(linha, "scanf(\"%lf\", &km);")) {
        fprintf(saida, "    cin >> km;\n");
        return;
    }
    if (strstr(linha, "scanf(\"%lf\", &kg);")) {
        fprintf(saida, "    cin >> kg;\n");
        return;
    }
    if (strstr(linha, "scanf(\"%lf\", &celsius);")) {
        fprintf(saida, "    cin >> celsius;\n");
        return;
    }
    if (strstr(linha, "scanf(\"%d\", &opcao);")) {
        fprintf(saida, "        cin >> opcao;\n");
        return;
    }

    if (strstr(linha, "printf(\"%.2f km = %.2f milhas\\n\"")) {
        fprintf(saida, "    cout << fixed << setprecision(2) << km << \" km = \" << km * FATOR_KM_MILHAS << \" milhas\" << endl;\n");
        return;
    }
    if (strstr(linha, "printf(\"%.2f kg = %.2f libras\\n\"")) {
        fprintf(saida, "    cout << fixed << setprecision(2) << kg << \" kg = \" << kg * FATOR_KG_LIBRAS << \" libras\" << endl;\n");
        return;
    }
    if (strstr(linha, "printf(\"%.2f C = %.2f F\\n\"")) {
        fprintf(saida, "    cout << fixed << setprecision(2) << celsius << \" C = \" << fahrenheit << \" F\" << endl;\n");
        return;
    }

    if (strstr(linha, "printf(")) {
        substituirTexto(linha, "printf(\"", "cout << \"");
        substituirTexto(linha, "\\n\");", "\" << endl;");
        substituirTexto(linha, "\");", "\";");
        fprintf(saida, "%s", linha);
        return;
    }

    fprintf(saida, "%s", linha);
}

int main() {
    FILE *entrada = fopen("conversor_unidades.c", "r");
    if (entrada == NULL) {
        printf("Erro ao abrir conversor_unidades.c\n");
        return 1;
    }

    FILE *saida = fopen("conversor_unidades.cpp", "w");
    if (saida == NULL) {
        printf("Erro ao criar conversor_unidades.cpp\n");
        fclose(entrada);
        return 1;
    }

    char linha[MAX_LINHA];
    while (fgets(linha, sizeof(linha), entrada) != NULL) {
        traduzirLinha(linha, saida);
    }

    fclose(entrada);
    fclose(saida);

    printf("Traducao concluida com sucesso: conversor_unidades.cpp gerado.\n");
    return 0;
}
```

---

## 3. Funcionamento do Trabalho

### 3.1. Comandos de Compilação e Execução
Para testar todo o fluxo de trabalho na linha de comandos (CMD), executaram-se os seguintes passos:

1. **Compilar e testar o programa original em C:**
   ```cmd
   gcc conversor_unidades.c -o conversor_unidades.exe
   conversor_unidades.exe
   ```
2. **Compilar e executar o tradutor dedicado:**
   ```cmd
   gcc tradconversor_unidades.c -o tradconversor_unidades.exe
   tradconversor_unidades.exe
   ```
3. **Compilar e testar o programa C++ gerado automaticamente:**
   ```cmd
   g++ conversor_unidades.cpp -o conversor_unidades_cpp.exe
   conversor_unidades_cpp.exe
   ```

### 3.2. Resultados dos Testes e Validação
Foram realizados testes funcionais comparando as saídas de `conversor_unidades.exe` (C) e `conversor_unidades_cpp.exe` (C++ gerado pelo tradutor) para os mesmos valores de entrada:

| Caso de Teste | Opção Selecionada | Valor Introduzido | Saída Esperada / Obtida em C | Saída Obtida em C++ (Gerado) | Estado |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Teste 1 (Comprimento)** | `1` | `10` (km) | `10.00 km = 6.21 milhas` | `10.00 km = 6.21 milhas` | Válido |
| **Teste 2 (Massa)** | `2` | `50` (kg) | `50.00 kg = 110.23 libras` | `50.00 kg = 110.23 libras` | Válido |
| **Teste 3 (Temperatura)** | `3` | `25` (°C) | `25.00 C = 77.00 F` | `25.00 C = 77.00 F` | Válido |
| **Teste 4 (Erro de Menu)** | `9` | *(N/A)* | `Opcao invalida!` | `Opcao invalida!` | Válido |
| **Teste 5 (Encerramento)** | `0` | *(N/A)* | `A encerrar o programa...` | `A encerrar o programa...` | Válido |

### 3.3. Evidências de Compilação e Execução

**1. Compilação e execução do programa original em C (`conversor_unidades.c`):**
![Compilação e execução em C](prints/print1_c.png)

**2. Compilação e execução do tradutor dedicado (`tradconversor_unidades.c`):**
![Execução do tradutor](prints/print2_tradutor.png)

**3. Compilação do código C++ gerado (`conversor_unidades.cpp`):**
![Compilação em C++](prints/print3_compilacao_cpp.png)

**4. Execução e validação do programa em C++ (`conversor_unidades_cpp.exe`):**
![Execução em C++](prints/print4_execucao_cpp.png)

---

## 4. Conclusão

O desenvolvimento deste trabalho permitiu consolidar os conhecimentos sobre as diferenças sintáticas e estruturais entre a linguagem C e a linguagem C++, bem como explorar técnicas básicas de processamento de texto e análise léxica em C para construção de tradutores fonte-para-fonte (*source-to-source*).

O tradutor dedicado `tradconversor_unidades.c` cumpriu integralmente os objetivos definidos: lê o código-fonte original, transforma as diretivas, constantes e instruções de entrada/saída para sintaxe C++ válida e gera um ficheiro que compila sem erros ou avisos no compilador `g++`, mantendo 100% da funcionalidade original.

Como **trabalho futuro**, o tradutor poderá ser generalizado através da implementação de um analisador léxico baseado em expressões regulares ou árvores sintáticas abstratas (AST), permitindo traduzir qualquer expressão `printf` ou `scanf` arbitrária, independentemente do número ou tipo de argumentos.

---

## Bibliografia
* W3Schools. *C++ Tutorial*. Disponível em: https://www.w3schools.com/cpp/
* Kernighan, B. W., & Ritchie, D. M. *The C Programming Language* (2nd Edition). Prentice Hall.
* Stroustrup, B. *The C++ Programming Language* (4th Edition). Addison-Wesley.