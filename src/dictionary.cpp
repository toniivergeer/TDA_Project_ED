#include "dictionary.h"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

/**
 * @brief Constructor por defecto.
 * @post Crea un diccionario (tipo set) vacío.
 */
Dictionary::Dictionary(){};

/**
 * @brief Construcor de copia.
 * @param other Dictionary que será copiado en el nuevo.
 * @post Crea un Dictionary con el mismo contenido que \a other
 */
Dictionary::Dictionary(const Dictionary & other){
    words = other.words;
}

/**
 * @brief Destructor
 * @post Limpia todos los elementos del Dictionary antes de borrarlo.
 */
Dictionary::~Dictionary(){
    clear();
}

/**
 * @brief Limpia el Dictionary.
 * @post Elimina todas las palabras contenidas en el conjunto.
 */
void Dictionary::clear(){
    words.clear();
}

/**
 * @brief Tamaño del diccionario.
 * @return Número de palabras guardadas en el Dictionary.
 */
unsigned int Dictionary::size() const{
    return words.size();
}

/**
 * @brief Devuelve las palabras en el Dictionary con una longitud dada.
 * @param length Longitud de las palabras buscadas.
 * @return Vector de palabras con la longitud deseada.
 */
vector<string> Dictionary::wordsOfLength(int length) const{ 
    vector<string> result;
    
    if(length < 0){
        return result;
    }

    for(set<string>::const_iterator it = words.begin(); it != words.end(); ++it){
        /*  Aclaración:
            Para resolver este apartado nos hemos ayudado de la Inteligencia Artifical.
            Necesitábamos conseguir comparar el tamaño de una palabra (mediante size()),
            con la longitud que nos han pasado como parámetro.
            Hemos aprendido que static_cast<size_t>(length) convierte length a tipo size_t;
            así se pueden comparar.
        */
        if(it->size() == static_cast<size_t>(length)){
            result.push_back(*it);
        }
    }

    return result;
}


/**
 * @brief Indica el número de apariciones de una letra.
 * @param c Letra a buscar.
 * @return Un entero indicando el número de apariciones.
 */
int Dictionary::getOccurrences(const char c) const{
    int occurrences = 0;

    for(set<string>::const_iterator it = words.begin(); it != words.end(); ++it){
        occurrences += count(it->begin(), it->end(), c);
    }

    return occurrences;
}

/**
 * @brief Añade al diccionario actual el que se pasa como argumento
 * @param dic diccionario pasado como argumento.
 */
void Dictionary::anade(const Dictionary &dic){
    
    for(auto it = dic.words.begin(); it != dic.words.end(); ++it){
        insert(*it);
    }

}

/**
 * @brief Inserta una palabra en el diccionario
 *
 * @param val palaba a insertar en el diccionario
 * @return Booleano que indica si la inserción ha tenido éxito. Una palabra se inserta
 * con éxito si no existía previamente en el diccionario
 */
bool Dictionary::insert(const string &val){
    return words.insert(val).second;
}

/**
 * @brief Sobrecarga del operador de asignación.
 * @note devuelve una referencia al propio objeto Dictionary; permite encadenar asignaciones
 */
Dictionary & Dictionary::operator=(const Dictionary & dic){
    if(this != &dic){ //esto es para no asignarnos a nosotros mismos.
        words = dic.words;
    }

    return *this;
}

/**
 * @brief Sobrecarga del operador de entrada.
 * @post Lee las palabras de un fichero de texto y en las inserta el diccionario.
 * @param is Flujo de entrada.
 * @param dic Diccionario a rellenar.
 * @return Flujo de entrada para poder encadenar el operador.
 */
istream & operator>>(istream & is, Dictionary & dic){
    dic.clear();
    string word;

    while(is >> word){
        dic.insert(word);   // insert ignora repetidas.
    }
    
    return is;
}

/**
 * @brief Sobrecarga del operador de salida.
 * 
 * @post Imprime el diccionario completo a un flujo de salida.
 * @param os Flujo de salida, donde imprimir el Dictionary.
 * @param dic Dictionary a imprimir.
 * @return Flujo de salida, para poder encadenar el operador.
 */
ostream& operator<<(ostream & os, const Dictionary & dic){
    
    for(Dictionary::const_iterator it = dic.words.begin(); it !=
     dic.words.end(); ++it){

        os << *it << endl;
    }

    return os;
}