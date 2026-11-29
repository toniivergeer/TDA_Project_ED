/**
 * @file inter.cpp
 * @brief Prueba de inter() de la clase Guia_Tlf.
 * @author José Luis Martín García
 * @author Fernando Molina Ríos
 * @author Toni Verger Vallespir
 * @date Noviembre 29, 2026
 */

#include <iostream>
#include <fstream>
#include "guiatlf.h"

using namespace std;

/**
 * @brief Muestra la intersección de dos guías de teléfonos e imprime el resultado.
 * @param argc Número de argumentos
 * @param argv Array de argumentos:
 *              - argv[0]: nombre del programa.
 *              - argv[1]: fichero con la primera guía telefónica.
 *              - argv[2]: fichero con la segunda guía telefónica.
*/
int main(int argc, char* argv[]){
    if(argc != 3){
        cerr << "Uso: " << argv[0] << " <guiatlf1> <guiatlf2>" << endl;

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

    Guia_Tlf g1, g2;
    f1 >> g1;
    f2 >> g2;

    Guia_Tlf resultado = g1.inter(g2); // Resultado pasa a tener la intersección de las dos guías.

    cout << resultado << endl;

    return 0;
}