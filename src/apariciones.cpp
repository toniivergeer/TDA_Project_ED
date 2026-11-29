/**
 * @file apariciones.cpp
 * @brief Prueba de getOccurrences() de la clase Dictionary.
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
 * @brief Cuenta las apariciones de un caracter en un diccionario
 * @param argc Número de argumentos
 * @param argv Array de argumentos:
 *              - argv[0]: nombre del programa.
 *              - argv[1]: fichero con las palabras.
 *              - argv[2]: caracter a contar.
*/
int main(int argc, char* argv[]){
    if(argc != 3){
        cerr << "Uso: " << argv[0] << " <diccionario> <caracter>" << endl;

        return 1;
    }

    ifstream f(argv[1]);

    if(!f){
        cerr << "No se pudo abrir el archivo " << argv[1] << endl;
        return 1;
    }

    char c = argv[2][0]; //el caracter de la primera letra del texto de argv[2].

    Dictionary d;
    f >> d;

    cout << "El caracter '" << c << "' aparece " << d.getOccurrences(c) <<
    " veces en el diccionario."<< endl;

}
 
