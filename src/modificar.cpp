/**
 * @file modificar.cpp
 * @brief Prueba de modi() de la clase Guia_Tlf.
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
 * @brief Modifica el teléfono de un contacto en la guía telefónica y muestra la guía resultante.
 * @param argc Número de argumentos
 * @param argv Array de argumentos:
 *              - argv[0]: nombre del programa.
 *              - argv[1]: fichero con la guía telefónica.
 *              - argv[2]: contacto.
 *              - argv[3]: Nuevo teléfono.
*/
int main(int argc, char* argv[]){
    if(argc != 4){
        cerr << "Uso: " << argv[0] << " <guiatlf> <contacto> <new_tlf>" << endl;

        return 1;
    }

    ifstream f(argv[1]);

    if(!f){
        cerr << "No se pudo abrir el archivo " << argv[1] << endl;
        return 1;
    }

    Guia_Tlf g;
    f >> g;

    g.modi(argv[2], argv[3]); // Nombre y nuevo teléfono.
    cout << g << endl;

    return 0;
}