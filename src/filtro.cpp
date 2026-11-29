/**
 * @file filtro.cpp
 * @brief Prueba de filtro() de la clase Guia_Tlf.
 * @author José Luis Martín García
 * @author Fernando Molina Ríos
 * @author Toni Verger Vallespir
 * @date Noviembre 29, 2026
 */

#include <iostream>
#include <fstream>
#include <string>
#include "guiatlf.h"

using namespace std;

/**
 * @brief Filtra los contactos de una guía telefónica según su prefijo, y muestra los teléfonos.
 * @param argc Número de argumentos
 * @param argv Array de argumentos:
 *              - argv[0]: nombre del programa.
 *              - argv[1]: fichero con la guía telefónica.
 *              - argv[2]: prefijo usado para filtrar los contactos.
*/
int main(int argc, char* argv[]){
    if(argc != 3){
        cerr << "Uso: " << argv[0] << " <guiatlf> <prefijo>" << endl;

        return 1;
    }

    ifstream f(argv[1]);

    if(!f){
        cerr << "No se pudo abrir el archivo " << argv[1] << endl;
        return 1;
    }

    Guia_Tlf g;
    f >> g;

    Guia_Tlf resultado = g.filtro(argv[2]); // nueva guía solo con los contactos que empiezan por el prefijo.
    
    cout << resultado << endl;

    return 0;
}