/**
 * @file palabras_longitud.cpp
 * @brief Prueba de WordsOfLength de la clase Dictionary.
 * @author José Luis Martín García
 * @author Fernando Molina Ríos
 * @author Toni Verger Vallespir
 * @date Noviembre 29, 2026
 */

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include "dictionary.h"

using namespace std;

/**
 * @brief Muestra las palabras de una longitud determinada en un Dictionary.
 * @param argc Número de argumentos
 * @param argv Array de argumentos:
 *              - argv[0]: nombre del programa.
 *              - argv[1]: Fichero con las palabras.
 *              - argv[2]: Longitud
*/
int main(int argc, char* argv[]){
    if(argc != 3){
        cerr << "Uso: " << argv[0] << " <diccionario> <longitud> " << endl;
        
        return 1;
    }

    ifstream f(argv[1]);

    if(!f){
        cerr << "No se pudo abrir el archivo " << argv[1] << endl;
        
        return 1;
    }

    int longitud = atoi(argv[2]); // Convierte los argumentos que llegan como texto.

    Dictionary d;
    f >> d;

    vector<string> palabras = d.wordsOfLength(longitud);

    for(unsigned int i = 0; i < palabras.size(); ++i){
        cout << palabras[i] << endl;
    }

    return 0;

}
