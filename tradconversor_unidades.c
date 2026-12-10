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
    // 1. Cabeçalhos
    if (strstr(linha, "#include <stdio.h>")) {
        fprintf(saida, "#include <iostream>\n#include <iomanip>\n\nusing namespace std;\n");
        return;
    }

    // 2. Macros #define para const double
    if (strstr(linha, "#define FATOR_KM_MILHAS")) {
        fprintf(saida, "const double FATOR_KM_MILHAS = 0.621371;\n");
        return;
    }
    if (strstr(linha, "#define FATOR_KG_LIBRAS")) {
        fprintf(saida, "const double FATOR_KG_LIBRAS = 2.20462;\n");
        return;
    }

    // 3. Tradução de scanf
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

    // 4. Tradução de printf com formatação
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

    // 5. Tradução de printf simples
    if (strstr(linha, "printf(")) {
        substituirTexto(linha, "printf(\"", "cout << \"");
        substituirTexto(linha, "\\n\");", "\" << endl;");
        substituirTexto(linha, "\");", "\";");
        fprintf(saida, "%s", linha);
        return;
    }

    // 6. Restantes linhas (estruturas de controlo, tipos, assinaturas) mantêm-se iguais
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