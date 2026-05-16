#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include "Matrix.h"

using std::cout;
using std::endl;
using std::string;
using std::getline;
using std::cin;

int readInt() {
    string input;
    while (true) {
        getline(cin, input);
        try {
            return stoi(input);
        }
        catch (...) {
            cout << "Entrada invalida, ingrese un numero entero: ";
        }
    }
}

int main() {
    srand(time(0));

    cout << "=== Programa de Matrices ===" << endl;

    cout << "Ingrese la cantidad de filas: ";
    int rows = readInt();

    cout << "Ingrese la cantidad de columnas: ";
    int columns = readInt();

    Matrix<int>* matrix = nullptr;

    try {
        matrix = new Matrix<int>(rows, columns);
    }
    catch (runtime_error& e) {
        cout << "Error al crear la matriz: " << e.what() << endl;
        return 1;
    }

    int option;

    do {
        cout << "Matriz actual:" << endl;
        matrix->print();

        cout << endl;
        cout << "Menu:" << endl;
        cout << "  1.  getValue" << endl;
        cout << "  2.  setValue" << endl;
        cout << "  3.  getRows" << endl;
        cout << "  4.  getColumns" << endl;
        cout << "  5.  setAll" << endl;
        cout << "  6.  transpose" << endl;
        cout << "  7.  addRow" << endl;
        cout << "  8.  addColumn" << endl;
        cout << "  9.  removeRow" << endl;
        cout << "  10. removeColumn" << endl;
        cout << "  11. Cargar numeros aleatorios (0-99)" << endl;
        cout << "  0.  Salir" << endl;
        cout << "\nElija una opcion: ";
        option = readInt();

        if (option == 1) {
            cout << "Ingrese la fila: ";
            int row = readInt();
            cout << "Ingrese la columna: ";
            int col = readInt();

            if (row < 0 || row >= matrix->getRows() || col < 0 || col >= matrix->getColumns()) {
                cout << "Error: fila o columna invalida, la operacion no puede realizarse." << endl;
            }
            else {
                cout << "Valor en (" << row << ", " << col << "): " << matrix->getValue(row, col) << endl;
            }

        }
        else if (option == 2) {
            cout << "Ingrese la fila (0 -> " << matrix->getRows() - 1 << "): ";
            int row = readInt();
            cout << "Ingrese la columna (0 -> " << matrix->getColumns() - 1 << "): ";
            int col = readInt();
            cout << "Ingrese el valor: ";
            int value = readInt();

            if (row < 0 || row >= matrix->getRows() || col < 0 || col >= matrix->getColumns()) {
                cout << "Error: fila o columna invalida, la operacion no puede realizarse." << endl;
            }
            else {
                matrix->setValue(row, col, value);
                cout << "Valor asignado correctamente." << endl;
            }

        }
        else if (option == 3) {
            cout << "Cantidad de filas: " << matrix->getRows() << endl;

        }
        else if (option == 4) {
            cout << "Cantidad de columnas: " << matrix->getColumns() << endl;

        }
        else if (option == 5) {
            cout << "Ingrese el valor para llenar todas las celdas: ";
            int value = readInt();
            matrix->setAll(value);
            cout << "Todas las celdas fueron asignadas con " << value << "." << endl;

        }
        else if (option == 6) {
            matrix->transpose();
            cout << "Matriz transpuesta correctamente." << endl;

        }
        else if (option == 7) {
            cout << "Ingrese el valor para llenar la nueva fila: ";
            int value = readInt();
            matrix->addRow(value);
            cout << "Fila agregada correctamente." << endl;

        }
        else if (option == 8) {
            cout << "Ingrese el valor para llenar la nueva columna: ";
            int value = readInt();
            matrix->addColumn(value);
            cout << "Columna agregada correctamente." << endl;

        }
        else if (option == 9) {
            cout << "Ingrese la fila a eliminar (0 -> " << matrix->getRows() - 1 << "): ";
            int row = readInt();

            if (row < 0 || row >= matrix->getRows()) {
                cout << "Error: fila invalida, la operacion no puede realizarse." << endl;
            }
            else if (matrix->getRows() == 1) {
                cout << "Error: no se puede eliminar la unica fila restante." << endl;
            }
            else {
                matrix->removeRow(row);
                cout << "Fila eliminada correctamente." << endl;
            }

        }
        else if (option == 10) {
            cout << "Ingrese la columna a eliminar (0 -> " << matrix->getColumns() - 1 << "): ";
            int col = readInt();

            if (col < 0 || col >= matrix->getColumns()) {
                cout << "Error: columna invalida, la operacion no puede realizarse." << endl;
            }
            else if (matrix->getColumns() == 1) {
                cout << "Error: no se puede eliminar la unica columna restante." << endl;
            }
            else {
                matrix->removeColumn(col);
                cout << "Columna eliminada correctamente." << endl;
            }

        }
        else if (option == 11) {
            for (int r = 0; r < matrix->getRows(); r++) {
                for (int c = 0; c < matrix->getColumns(); c++) {
                    matrix->setValue(r, c, rand() % 100);
                }
            }
            cout << "Matriz cargada con numeros aleatorios." << endl;

        }
        else if (option == 0) {
            cout << "Saliendo del programa..." << endl;

        }
        else {
            cout << "Opcion invalida, intente de nuevo." << endl;
        }

    } while (option != 0);

    delete matrix;

    return 0;
}