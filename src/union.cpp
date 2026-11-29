/**
 * @file union.cpp
 * @brief Prueba de anade() de la clase Dictionary.
 * @author José Luis Martín García
 * @author Fernando Molina Ríos
 * @author Toni Verger Vallespir
 * @date Noviembre 29, 2026
 */

#include <iostream>
#include <fstream>
#include "dictionary.h"

using namespace std;

/**
 * @brief Muestra la unión de dos Dictionary.
 * @param argc Número de argumentos
 * @param argv Array de argumentos:
 *              - argv[0]: nombre del programa.
 *              - argv[1]: fichero con las palabras del primer Dictionary.
 *              - argv[2]: fichero con las palabras del segundo Dictionary.
*/
int main(int argc, char* argv[]){
    if(argc != 3){
        cerr << "Uso: " << argv[0] << " <diccionario1> <diccionario2>" << endl;

        return 1;
    }

    ifstream f1(argv[1]);

    if(!f1){
        cerr << "No se pudo abrir el archivo " << argv[1] << endl;
        return 1;
    }

    ifstream f2(argv[2]);

    if(!f2){
        cerr << "No se pudo abrir el archivo " << argv[2] << endl;
        return 1;
    }

    Dictionary d1, d2;

    f1 >> d1;
    f2 >> d2;

    d1.anade(d2); // d1 pasa a tener la unión de los dos Dictionary.

    cout << d1 << endl;

    return 0;
}