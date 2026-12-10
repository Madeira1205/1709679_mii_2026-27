# \# Trabalho Prático N.º 15: Tradutor Dedicado de C para C++ (`conversor\_unidades`)

# 

# \*\*Aluno:\*\* João Madeira  

# \*\*Número de Aluno:\*\* 1709679  

# \*\*Docente:\*\* Paulo Vieira 

# \*\*Data:\*\* Dezembro 2026

# \---

# 

# \## 1. Descrição do Trabalho

# 

# \### 1.1. Enquadramento e Objetivos

# O presente trabalho prático tem como objetivo o desenvolvimento, em linguagem C, de um tradutor dedicado (`tradconversor\_unidades.c`) capaz de converter automaticamente o código-fonte de um programa específico escrito em C (`conversor\_unidades.c`) para uma versão equivalente e funcional em linguagem C++ (`conversor\_unidades.cpp`).

# 

# O programa atribuído (Trabalho N.º 15) consiste num \*\*Conversor de Unidades\*\*, uma aplicação de consola interativa que permite ao utilizador converter valores numéricos entre diferentes grandezas físicas:

# \* \*\*Comprimento:\*\* Quilómetros (km) para Milhas.

# \* \*\*Massa:\*\* Quilogramas (kg) para Libras.

# \* \*\*Temperatura:\*\* Graus Celsius (°C) para Graus Fahrenheit (°F).

# 

# \### 1.2. Etapas Metodológicas

# Para atingir o objetivo proposto, o trabalho foi dividido nas seguintes fases:

# 1\. Implementação, compilação (`gcc`) e execução do programa original em C (`conversor\_unidades.c`).

# 2\. Tradução assistida por Modelo de Linguagem (LLM) para C++ (`conversor\_unidades.cpp`) e validação com o compilador `g++`.

# 3\. Estudo comparativo entre as construções sintáticas de C e C++, resultando numa tabela de correspondência.

# 4\. Desenvolvimento do tradutor dedicado em C (`tradconversor\_unidades.c`) aplicando as regras identificadas.

# 5\. Geração automática do ficheiro `.cpp` através do tradutor e validação funcional do executável final (`conversor\_unidades\_cpp.exe`).

# 

# \---

# 

# \## 2. Implementação do Trabalho

# 

# \### 2.1. Conceitos Envolvidos e Tabela de Correspondência Sintática

# A migração do código de C para C++ idiomático exige a substituição das bibliotecas de entrada/saída padrão, das diretivas de pré-processador para constantes e das funções de leitura e escrita formatada.

# 

# | Conceito de Programação | Sintaxe em C (`conversor\_unidades.c`) | Sintaxe em C++ (`conversor\_unidades.cpp`) | Transformação Aplicada |

# | :--- | :--- | :--- | :--- |

# | \*\*Bibliotecas de E/S\*\* | `#include <stdio.h>` | `#include <iostream>` | Substituição da biblioteca `stdio.h` pela biblioteca de \*streams\* `iostream`. |

# | \*\*Formatação Numérica\*\* | Especificador `%.2f` | `#include <iomanip>`<br>`fixed << setprecision(2)` | Inclusão de `iomanip` e uso de manipuladores de fluxo para fixar 2 casas decimais. |

# | \*\*Espaço de Nomes\*\* | \*(Inexistente em C)\* | `using namespace std;` | Adição da diretiva para acesso direto a `cout`, `cin` e `endl`. |

# | \*\*Definição de Constantes\*\* | `#define FATOR\_KM\_MILHAS 0.621371` | `const double FATOR\_KM\_MILHAS = 0.621371;` | Conversão de macros do pré-processador em constantes tipadas (`const double`). |

# | \*\*Saída de Dados (Output)\*\* | `printf("Texto\\n");` | `cout << "Texto" << endl;` | Substituição de `printf` pelo objeto `cout` e operador de inserção `<<`. |

# | \*\*Entrada de Dados (Input)\*\* | `scanf("%lf", \&variavel);` | `cin >> variavel;` | Substituição de `scanf` pelo objeto `cin` e operador de extração `>>`, removendo especificadores de formato e o operador de endereço `\&`. |

# | \*\*Estruturas de Controlo\*\* | `do { ... } while (...)` e `switch` | `do { ... } while (...)` e `switch` | Mantidas inalteradas, pois a sintaxe é compatível entre C e C++. |

# 

# \### 2.2. Programa Original em C (`conversor\_unidades.c`)

# O programa original utiliza funções modulares para cada tipo de conversão e um ciclo `do-while` com estrutura `switch-case` para gerir o menu principal:

# 

# ```c

# \#include <stdio.h>

# 

# \#define FATOR\_KM\_MILHAS 0.621371

# \#define FATOR\_KG\_LIBRAS 2.20462

# 

# void converterComprimento() {

# &#x20;   double km;

# &#x20;   printf("Introduza a distancia em quilometros: ");

# &#x20;   scanf("%lf", \&km);

# &#x20;   printf("%.2f km = %.2f milhas\\n", km, km \* FATOR\_KM\_MILHAS);

# }

# 

# void converterMassa() {

# &#x20;   double kg;

# &#x20;   printf("Introduza a massa em quilogramas: ");

# &#x20;   scanf("%lf", \&kg);

# &#x20;   printf("%.2f kg = %.2f libras\\n", kg, kg \* FATOR\_KG\_LIBRAS);

# }

# 

# void converterTemperatura() {

# &#x20;   double celsius, fahrenheit;

# &#x20;   printf("Introduza a temperatura em Celsius: ");

# &#x20;   scanf("%lf", \&celsius);

# &#x20;   fahrenheit = (celsius \* 9.0 / 5.0) + 32.0;

# &#x20;   printf("%.2f C = %.2f F\\n", celsius, fahrenheit);

# }

# 

# int main() {

# &#x20;   int opcao;

# 

# &#x20;   do {

# &#x20;       printf("\\n=== CONVERSOR DE UNIDADES ===\\n");

# &#x20;       printf("1. Quilometros para Milhas\\n");

# &#x20;       printf("2. Quilogramas para Libras\\n");

# &#x20;       printf("3. Celsius para Fahrenheit\\n");

# &#x20;       printf("0. Sair\\n");

# &#x20;       printf("Escolha uma opcao: ");

# &#x20;       scanf("%d", \&opcao);

# 

# &#x20;       switch (opcao) {

# &#x20;           case 1:

# &#x20;               converterComprimento();

# &#x20;               break;

# &#x20;           case 2:

# &#x20;               converterMassa();

# &#x20;               break;

# &#x20;           case 3:

# &#x20;               converterTemperatura();

# &#x20;               break;

# &#x20;           case 0:

# &#x20;               printf("A encerrar o programa...\\n");

# &#x20;               break;

# &#x20;           default:

# &#x20;               printf("Opcao invalida!\\n");

# &#x20;       }

# &#x20;   } while (opcao != 0);

# 

# &#x20;   return 0;

# }

