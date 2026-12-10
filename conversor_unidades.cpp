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