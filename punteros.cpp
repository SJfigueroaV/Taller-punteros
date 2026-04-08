#include <iostream>
#include <iomanip>

// intercambiar valores usando punteros
void intercambiar(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void punto1() {
    std::cout << "\n1.intercambio con punteros\n";
    int x, y;
    std::cout << "ingrese el primer numero: ";
    std::cin >> x;
    std::cout << "ingrese el segundo numero: ";
    std::cin >> y;

    std::cout << "antes x = " << x << ", y = " << y << std::endl;
    intercambiar(&x, &y);
    std::cout << "despues x = " << x << ", y = " << y << std::endl;
}
//sumar elementos de un arreglo dinamico
int sumaArreglo(int* arr, int n) {
    int suma = 0;
    for (int i = 0; i < n; i++) {
        suma += *(arr + i);
    }
    return suma;
}
void punto2() {
    std::cout << "\n2.suma de arreglo dinamico\n";
    int n;
    std::cout << "cuantos elementos tendra el arreglo? ";
    std::cin >> n;

    int* arr = new int[n];

    for (int i = 0; i < n; i++) {
        std::cout << "Elemento [" << i << "]: ";
        std::cin >> *(arr + i);
    }

    std::cout << "suma total: " << sumaArreglo(arr, n) << std::endl;

    delete[] arr;
}
//mayor elemento usando solo punteros, sin arr[i]
int* mayorElemento(int* arr, int n) {
    if (n <= 0 || arr == nullptr) {
        std::cout << "Error: esta vacio o no es valido\n";
        return nullptr;
    }

    int* mayor = arr;
    for (int* p = arr + 1; p < arr + n; p++) {
        if (*p > *mayor) {
            mayor = p;
        }
    }
    return mayor;
}
void punto3() {
    std::cout << "\n3.encontrar el mayor elemento\n";
    int n;
    std::cout << "Cuantos elementos? ";
    std::cin >> n;

    if (n <= 0) {
        std::cout << "el arreglo no puede estar vacio.\n";
        return;
    }

    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        std::cout << "elemento [" << i << "]: ";
        std::cin >> *(arr + i);
    }

    int* mx = mayorElemento(arr, n);
    if (mx != nullptr) {
        std::cout << "el mayor elemento es: " << *mx << std::endl;
    }

    delete[] arr;
}
// 4.Puntero a funcion (callback simple)
void duplicar(int* x) { *x *= 2; }
void triplicar(int* x) { *x *= 3; }

void aplicarOperacion(int* arr, int n, void (*op)(int*)) {
    for (int i = 0; i < n; i++) {
        op(arr + i);
    }
}
void punto4() {
    std::cout << "\n4.uso de punteros con funciones (callback simple)\n";
    int n;
    std::cout << "Cuantos elementos? ";
    std::cin >> n;

    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        std::cout << "Elemento [" << i << "]: ";
        std::cin >> *(arr + i);
    }

    int op;
    std::cout << "Operacion: 1) duplicar  2) triplicar -> ";
    std::cin >> op;

    if (op == 1)
        aplicarOperacion(arr, n, duplicar);
    else if (op == 2)
        aplicarOperacion(arr, n, triplicar);
    else {
        std::cout << "Opcion no valida\n";
        delete[] arr;
        return;
    }

    std::cout << "resultado: ";
    for (int i = 0; i < n; i++) {
        std::cout << *(arr + i) << " ";
    }
    std::cout << std::endl;

    delete[] arr;
}
// 5.reinterpretacion de memoria con casting
void imprimirComoEntero(int* ptr) {
    std::cout << "\nfuncion 1 - reinterpretacion como int\n";
    std::cout << "Direccion del puntero int*: " << ptr << std::endl;
    std::cout << "Valor entero (bits reinterpretados del float): " << *ptr << std::endl;
}
void imprimirByteAByte(char* ptr, int tam) {
    std::cout << "\nFuncion 2 - Representacion byte a byte\n";
    std::cout << "Representacion en memoria (" << tam << " bytes):\n";
    for (int i = 0; i < tam; i++) {
        unsigned char b = *(ptr + i);
        std::cout << "  Byte " << i << " | Dir: " << (void*)(ptr + i)
             << " | Hex: 0x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0') 
             << (int)b
             << " | Dec: " << std::dec << (int)b << std::endl;
    }
}
void punto5() {
    std::cout << "\n5.reinterpretacion de memoria con casting\n";
    float val;
    std::cout << "ingrese un valor float: ";
    std::cin >> val;

    float* pf = &val;
    std::cout << "\nvariable float: " << val << std::endl;
    std::cout << "direccion del float: " << pf << std::endl;

    int* pi = reinterpret_cast<int*>(pf);
    imprimirComoEntero(pi);

    char* pc = reinterpret_cast<char*>(pf);
    imprimirByteAByte(pc, sizeof(float));

    std::cout << "\nvalor original: " << val << std::endl;
}
void run() {
    std::cout << "Taller punteros\n";
    int op;
    do {
        std::cout << "\nMenu\n";
        std::cout << "1.intercambio de valores con punteros\n";
        std::cout << "2.suma de arreglo dinamico\n";
        std::cout << "3.encontrar mayor elemento (solo punteros)\n";
        std::cout << "4.puntero a funcion (callback)\n";
        std::cout << "5.reinterpretacion de memoria con casting\n";
        std::cout << "0.exit\n";
        std::cout << "seleccione: ";
        std::cin >> op;
        switch (op) {
            case 1: punto1(); break;
            case 2: punto2(); break;
            case 3: punto3(); break;
            case 4: punto4(); break;
            case 5: punto5(); break;
            case 0: std::cout << "salir\n"; break;
            default: std::cout << "opcion invalida.\n";
        }
    } while (op != 0);
}
int main() {
  run();
  return 0;
}
