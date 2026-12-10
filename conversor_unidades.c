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