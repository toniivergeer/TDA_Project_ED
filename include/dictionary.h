/**
 * @file dictionary.h
 * @brief Declaración del TDA diccionario (set).
 * @author José Luis Martín García
 * @author Fernando Molina Ríos
 * @author Toni Verger Vallespir
 * @date Noviembre 29, 2026
 * @note La IA nos ha ayudado a identificar faltas en las declaraciones, fallos
 * de ortografía y consejos sobre mejores redacciones. La implementación de la
 * documentación ha sido realizada por los autores y no se ha confiado a la IA.
 */

#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <set>
#include <string>
#include <iostream>
#include <vector>  

using namespace std;

/**
 * @class Dictionary.
 * @brief TDA Dictionary (set)
 * @details Almacena las palabras de un fichero de texto y permite iterar sobre ellas
 */
class Dictionary{
private:
  set<string> words;

public:

  /**
   * @brief Constructor por defecto.
   * @post Crea un diccionario (tipo set) vacío.
   */
  Dictionary();


  /**
   * @brief Constructor de copia.
   * @param other Dictionary que será copiado en el nuevo.
   * @post Crea un Dictionary con el mismo contenido que \a other
   */
  Dictionary(const Dictionary& other);


  /**
   * @brief Destructor
   * @post Limpia todos los elementos del Dictionary antes de borrarlo.
   */
  ~Dictionary();


  /**
   * @brief Limpia el Dictionary.
   * @post Elimina todas las palabras contenidas en el conjunto.
   */
  void clear();


  /**
   * @brief Tamaño del diccionario.
   * @return Número de palabras guardadas en el Dictionary.
   */
  unsigned int size()const;


  /**
   * @brief Devuelve las palabras en el Dictionary con una longitud dada.
   * @param length Longitud de las palabras buscadas.
   * @return Vector de palabras con la longitud deseada.
   * @note En este método se ha servido de la ayuda de la IA (especificado en .cpp)
   */
  vector<string> wordsOfLength(int length) const;


  /**
   * @brief Indica si una palabra esta en el diccionario o no.
   * @note Este método comprueba si una determinada palabra se encuentra o no en el diccionario
   * @param val: la palabra que se quiere buscar.
   * @return Booleano indicando si la palabra existe o no en el diccionario
   */
  bool exists(const string& val)const{
    return words.count(val) > 0;
  }


  /**
   * @brief Indica el número de apariciones de una letra.
   * @param c Letra a buscar.
   * @return Un entero indicando el número de apariciones.
   */
  int getOccurrences(const char c) const;


  /**
   * @brief Añade al diccionario actual el que se pasa como argumento
   * @param dic diccionario pasado como argumento.
   */
  void anade(const Dictionary &dic);


  /**
   * @brief Comprueba si el diccionario está vacio.
   * @return true si el diccionario está vacío, false en caso contrario
   */
  bool empty()const{
    return words.empty();
  }


  /**
   * @brief Elimina una palabra del diccionario
   * @param val Palabra a borrar del diccionario
   * @return Booleano que indica si la palabra se ha borrado del diccionario
   */
  bool erase(const string &val){
    return words.erase(val) > 0;
  }


  /**
   * @brief Inserta una palabra en el diccionario
   * @param val palabra a insertar en el diccionario
   * @return Booleano que indica si la inserción ha tenido éxito. Una palabra se inserta
   * con éxito si no existía previamente en el diccionario
   */
  bool insert(const string &val);


  /**
   * @brief Sobrecarga del operador de asignación.
   * @note devuelve una referencia al propio objeto Dictionary; permite encadenar asignaciones
   */
  Dictionary& operator=(const Dictionary &dic);


  /**
   * @brief Sobrecarga del operador de entrada.
   * @post Lee las palabras de un fichero de texto y en las inserta el diccionario.
   * @param is Flujo de entrada.
   * @param dic Diccionario a rellenar.
   * @return Flujo de entrada para poder encadenar el operador.
   */
  friend istream& operator>>(istream &is, Dictionary &dic);


  /**
   * @brief Sobrecarga del operador de salida.
   * @post Imprime el diccionario completo a un flujo de salida.
   * @param os Flujo de salida, donde imprimir el Dictionary.
   * @param dic Dictionary a imprimir.
   * @return Flujo de salida, para poder encadenar el operador.
   */
  friend ostream& operator<<(ostream &os, const Dictionary &dic);


  /**
   * @class iterator
   * @brief Iterador del TDA Dictionary.
   * @details Nos permite recorrer los elementos del dictionary.
   */
  class iterator{
  private:
    set<string>::iterator it;
  public:
    iterator(){}
    iterator(const set<string>::iterator& otro):it(otro){}
    iterator(const iterator& otro):it(otro.it){}
    ~iterator(){}
    iterator& operator=(const set<string>::iterator& otro){it=otro;return *this;}
    iterator& operator=(const iterator& otro){it=otro.it;return *this;}
    string operator*()const{return *it;}
    iterator& operator++(){++it;return *this;}
    iterator& operator--(){--it;return *this;}
    iterator& operator++(int){it++;return *this;}
    iterator& operator--(int){it--;return *this;}
    bool operator!=(const iterator& otro){return it != otro.it;}
    bool operator==(const iterator& otro){return it == otro.it;}
  };


  /**
   * @class const_iterator
   * @brief Iterador constante del TDA Dictionary.
   * @details Nos permite recorrer los elementos del dictionary (sin modificarlos).
   */
  class const_iterator{
  private:
    set<string>::const_iterator const_it;
  public:
    const_iterator(){}
    const_iterator(const set<string>::const_iterator& otro):const_it(otro){}
    const_iterator(const const_iterator& otro):const_it(otro.const_it){}
    ~const_iterator(){}
    const_iterator& operator=(const set<string>::const_iterator& otro){const_it = otro;return *this;}
    const_iterator& operator=(const const_iterator& otro){const_it = otro.const_it;return *this;}
    const string operator*()const{return *const_it;}
    const_iterator& operator++(){++const_it;return *this;}
    const_iterator& operator--(){--const_it;return *this;}
    const_iterator& operator++(int){const_it++;return *this;}
    const_iterator& operator--(int){const_it--;return *this;}
    bool operator!=(const const_iterator& otro){return const_it != otro.const_it;}
    bool operator==(const const_iterator& otro){return const_it == otro.const_it;}
  };

  /**
   * @brief Devuelve el iterador al principio del Dictionary.
   * @return Iterador a la pos del primer elemento del Dictionary.
   */
  iterator begin(){
    iterator i = words.begin();
    return i;
  }

  /**
   * @brief Devuelve el iterador al final del Dictionary.
   * @return Iterador a la pos posterior del último elemento del Dictionary.
   */  
  iterator end(){
    iterator i = words.end();
    return i;
  }

  /**
   * @brief Devuelve el iterador constante al principio del Dictionary.
   * @return Iterador constante a la pos del primer elemento del Dictionary.
   */
  const_iterator begin()const{
    const_iterator i = words.begin();
    return i;
  }
  
  /**
   * @brief Devuelve el iterador constante al final del Dictionary.
   * @return Iterador constante a la pos posterior del último elemento del Dictionary.
   */
  const_iterator end()const{
    const_iterator i = words.end();
    return i;
  }

};

#endif
