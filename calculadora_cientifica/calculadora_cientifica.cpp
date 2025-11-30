#include <iostream>
#include <cmath>    // Necesario para pow y sqrt
#include <string>
#include <limits>   // Para limpiar el buffer

using namespace std;

// --- PROTOTIPOS DE FUNCIONES ---

// 1. Sobrecarga de funciones (Mismo nombre, diferentes parámetros)
double sumar(double a, double b);
double sumar(double a, double b, double c);

// Funciones aritméticas básicas
double restar(double a, double b);
double multiplicar(double a, double b);
double dividir(double a, double b);

// 2. Recursividad
unsigned long long factorial(int n);

// Funciones avanzadas
double potencia(double base, double exponente);
double raizCuadrada(double numero);

// 3. Parámetros por omisión (Si no se envía el segundo argumento, usa el valor por defecto)
void mostrarResultado(double resultado, string mensaje = "El resultado de la operacion es: ");

void limpiarBuffer();

int main() {
    int opcion;
    double n1, n2, n3;
    int nFactorial;

    do {
        cout << "\n=== CALCULADORA C++ ===" << endl;
        cout << "1. Sumar (2 numeros)" << endl;
        cout << "2. Sumar (3 numeros) [Sobrecarga]" << endl;
        cout << "3. Restar" << endl;
        cout << "4. Multiplicar" << endl;
        cout << "5. Dividir" << endl;
        cout << "6. Factorial [Recursivo]" << endl;
        cout << "7. Potencia" << endl;
        cout << "8. Raiz Cuadrada" << endl;
        cout << "9. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (cin.fail()) {
            cout << "Entrada invalida." << endl;
            limpiarBuffer();
            continue;
        }

        // 4. Manejo de Excepciones
        try {
            switch (opcion) {
            case 1:
                cout << "Ingrese primer numero: "; cin >> n1;
                cout << "Ingrese segundo numero: "; cin >> n2;
                mostrarResultado(sumar(n1, n2)); // Usa mensaje por defecto
                break;

            case 2: // Demostración de Sobrecarga
                cout << "Ingrese primer numero: "; cin >> n1;
                cout << "Ingrese segundo numero: "; cin >> n2;
                cout << "Ingrese tercer numero: "; cin >> n3;
                mostrarResultado(sumar(n1, n2, n3), "La suma de los 3 numeros es: "); // Mensaje personalizado
                break;

            case 3:
                cout << "Ingrese primer numero: "; cin >> n1;
                cout << "Ingrese segundo numero: "; cin >> n2;
                mostrarResultado(restar(n1, n2));
                break;

            case 4:
                cout << "Ingrese primer numero: "; cin >> n1;
                cout << "Ingrese segundo numero: "; cin >> n2;
                mostrarResultado(multiplicar(n1, n2));
                break;

            case 5:
                cout << "Ingrese numerador: "; cin >> n1;
                cout << "Ingrese denominador: "; cin >> n2;
                // La validación de división por cero ocurre dentro de la función dividir
                mostrarResultado(dividir(n1, n2));
                break;

            case 6: // Demostración de Recursividad
                cout << "Ingrese un numero entero positivo: ";
                cin >> nFactorial;
                // El factorial crece muy rápido, el resultado puede ser grande
                cout << "Factorial de " << nFactorial << " es: " << factorial(nFactorial) << endl;
                break;

            case 7:
                cout << "Ingrese base: "; cin >> n1;
                cout << "Ingrese exponente: "; cin >> n2;
                mostrarResultado(potencia(n1, n2));
                break;

            case 8:
                cout << "Ingrese numero: "; cin >> n1;
                // La validación de raíz negativa ocurre dentro de la función
                mostrarResultado(raizCuadrada(n1));
                break;

            case 9:
                cout << "Cerrando aplicacion..." << endl;
                break;

            default:
                cout << "Opcion no valida." << endl;
            }
        }
        catch (const char* msg) {
            // Captura de errores (char*) lanzados por las funciones
            cerr << "ERROR MATEMATICO: " << msg << endl;
        }
        catch (...) {
            cerr << "Error desconocido." << endl;
        }

    } while (opcion != 9);

    return 0;
}

// --- IMPLEMENTACIÓN DE FUNCIONES ---

// Sobrecarga 1: Suma de dos números
double sumar(double a, double b) {
    return a + b;
}

// Sobrecarga 2: Suma de tres números
double sumar(double a, double b, double c) {
    return a + b + c;
}

double restar(double a, double b) {
    return a - b;
}

double multiplicar(double a, double b) {
    return a * b;
}

double dividir(double a, double b) {
    if (b == 0) {
        throw "No es posible dividir entre cero."; // Lanza excepción
    }
    return a / b;
}

// Función Recursiva para Factorial
// Ejemplo: factorial(3) = 3 * factorial(2) -> 2 * factorial(1) -> 1
unsigned long long factorial(int n) {
    if (n < 0) {
        throw "El factorial no esta definido para numeros negativos.";
    }
    if (n == 0 || n == 1) {
        return 1; // Caso base: detiene la recursividad
    }
    return n * factorial(n - 1); // Llamada a sí misma
}

double potencia(double base, double exponente) {
    return pow(base, exponente);
}

double raizCuadrada(double numero) {
    if (numero < 0) {
        throw "No existe raiz real de un numero negativo."; // Lanza excepción
    }
    return sqrt(numero);
}

// Función con parámetro por omisión
// Si el usuario no manda 'mensaje', se usa "El resultado de la operacion es: "
void mostrarResultado(double resultado, string mensaje) {
    cout << "---------------------------------" << endl;
    cout << mensaje << resultado << endl;
    cout << "---------------------------------" << endl;
}

void limpiarBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}