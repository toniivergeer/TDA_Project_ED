/**
 * @file guiatlf.h
 * @brief Declaración de la Guía de Teléfonos (map)
 * @author José Luis Martín García
 * @author Fernando Molina Ríos
 * @author Toni Verger Vallespir
 * @date Noviembre 29, 2026
 * @note La IA nos ha ayudado a identificar faltas en las declaraciones, fallos
 * de ortografía y consejos sobre mejores redacciones. La implementación de la
 * documentación ha sido realizada por los autores y no se ha confiado a la IA.
 */

#ifndef _GUIA_TLF_H
#define _GUIA_TLF_H
#include <map>
#include <iostream>
#include <string>

using namespace std;


/**
 * @class Guia_Tlf
 * @brief TDA Guia_Tlf (map)
 * @details Una instancia @e c del tipo de datos abstracto @c Guia_Tlf es un objeto
 * formado por una colección de pares {(e11,e21),(e12,e22),(e13,e23),...,(e1n-1,e2n-1)}
 * ordenados por la el primer elemento del par denominado clave o key. No existen
 * elementos repetidos.
 * @note No existen claves repetidas.
 */
class Guia_Tlf{

private:
  // Aprovechamos el constructor por defecto de map.
  // Si admitimos nombres repetidos, usaríamos multimap.
  // Las claves se ordenan por orden lexicográfico (parecido al alfabético). En orden ascendente.
  map<string,string> datos;

public:

  /**
   * @brief Acceso a elemento. Operator[]
   * @param nombre Nombre del elemento a acceder.
   * @return valor asociado al nombre (teléfono).
   * @note Si fuese multimap no podríamos usar [], y deberíamos devolver un objeto con todos los tlf asociados.
   */
  string & operator[](const string &nombre);

  /**
   * @brief Consultor del teléfono a partir del nombre.
   * @param nombre Nombre del elemento a acceder.
   * @return Valor asociado al nombre (teléfono).
   */
  string  gettelefono(const string & nombre) const;

  /**
   * @brief Inserta un nuevo teléfono.
   * @param nombre Nombre (clave) para el nuevo teléfono (valor asociado).
   * @param tlf Teléfono asociado a \a nombre
   * @return Un pair: first es un it que apunta al nuevo elemento de map. Second es booleano (true si se ha insertado).
   */
  pair<map<string,string>::iterator,bool> insert(const string & nombre, const string & tlf);

  /**
   * @brief Inserta un nuevo teléfono.
   * @param p Pair con el nombre (clave) y teléfono asociado.
   * @return Pair donde first apunta al nuevo elemento de map, y second bool (true si se ha insertado).
   */
  pair<map<string,string>::iterator,bool>  insert(pair<string,string> p);

  /**
  * @brief Borrar un telefono
  * @param nombre: nombre que se quiere borrar
  * @note: en caso de que fuese un multimap borraria todos con ese nombre
  */
  void borrar(const string &nombre);

  /**
   * @brief Borrar un elemento de map.
   * @param nombre Nombre del elemento a eliminar.
   * @note Esta función nos permite borrar solamente aquél elem que coincida con nombre y tlf.
   * @note Con map siempre hay uno, con multimap puede haber más de uno.
   */
  void borrar(const string &nombre,const string &tlf);

  /**
  * @brief  Numero de telefonos
  * @return el numero de telefonos asociados
  */
  int size()const{
    return datos.size();
  }

  /**
  * @brief Contabiliza cuantos telefonos tenemos asociados a un nombre
  * @param nombre: nombre sobre el que queremos consultar
  * @return numero de telefonos asociados a un nombre
  * @note Al ser un map debe de ser 0 o 1. Si fuese un multimap podríamos tener mas de uno
  */
  unsigned int contabiliza(const string &nombre) const{
    return datos.count(nombre);
  }

  /**
  * @brief Limpia la guia
  */
  void clear(){
    datos.clear();
  }

  /**
   * @brief Unión de guías de teléfonos.
   * @param g Guía que se une a la original.
   * @return Nueva guía resultado de unir el objeto al que apunta this y g
   */
  Guia_Tlf operator+(const Guia_Tlf & g) const;

  /**
   * @brief Diferencia de guías de teléfonos.
   * @param g Guía a restar.
   * @return Nueva guía resultado de la diferencia del objeto al que apunta y this.
   */
  Guia_Tlf operator-(const Guia_Tlf & g) const;

  /**
   * @brief Obtiene una guía con los nombres previos a uno dado.
   * @param nombre Nombre delimitador.
   * @param tlf Teléfono asociado a \a nombre.
   * @return Nueva guía sin nombres mayores que \a nombre 
   * @note En este caso, no hemos incluido el dato que nos dan, ya que hablamos de nombres PREVIOS.
   * @note Si se quiere incluir dicho nombre, hay que cambiar el for para que se detenga al final, y un break después del insert si it == it_find
   */
  Guia_Tlf previos(const string &nombre,const string &tlf) const;

  /**
   * @brief Intersección de guías de teléfonos
   * @param g Guía a intersecar con la guía original (this).
   * @return Nueva guía resultado de la intersección.
   */
  Guia_Tlf inter(const Guia_Tlf & g) const;

  /**
   * @brief Modificamos el teléfono asociado a un nombre.
   * @param nombre Nombre al que le vamos a cambiar el teléfono.
   * @param newtlf Nuevo teléfono para \a nombre
   */
  void modi(const string &nombre, const string &newtlf);

  /**
   * @brief Obtiene una guía con los nombres que comiencen por un string.
   * @param c String con el comienz de los nombres.
   * @return Nueva guía con los nombres que comienzan por c.
   * @note Recordar que la guía está ordenada por orden alfabético.
   * @note En este método se ha servido de la ayuda de la IA (especificado en .cpp)
   */
  Guia_Tlf filtro(const string & c) const;

  /**
   * @brief Escritura de la guía de teléfonos.
   * @param os Flujo de salida. Es MODIFICADO.
   * @param g Guía de teléfonos que se escribe.
   * @return Flujo de salida.
   * @note Como es un método friend, no hay que ponerle Guia_Tlf::<nombre_metodo>
   */
  friend ostream & operator<<(ostream & os, const Guia_Tlf & g);

  /**
   * @brief Lectura de la guía de teléfonos.
   * @param is Flujo de entrada. Es MODIFICADO.
   * @param g Guía de teléfonos. Es MODIFICADO.
   * @return Flujo de entrada.
   * @note Como es un método friend, no hay que ponerle Guia_Tlf::<nombre_metodo>
   * @note En este método se ha servido de la ayuda de la IA (especificado en .cpp)
   */
  friend istream & operator>>(istream & is, Guia_Tlf & g);

  /**
   * @class iterator
   * @brief Iterador para la clase Map.
   * @details Permite recorrer los elementos de la Guía de teléfonos.
   */
  class iterator{
      private:
          typename map<string,string>::iterator it;
          friend class Guia_Tlf; //friend para que pueda acceder al iterador desde la clase Guia_Tlf
      public:
          
          /**
           * @brief Constructor por defecto
           */
          iterator(){}

          /**
           * @brief Operador de desreferenciación.
           * @return Referencia al elemento que apunta el iterador.
           */
          pair<const string,string>& operator*() {
              return *it;
          }

          /**
           * @brief Operación de incremento.
           * @return Referencia al iterador (ya incrementado).
           */
          iterator& operator++() {
              ++it;
              return *this;
          }

          /**
           * @brief Operador de acceso a miembros.
           * @return Puntero al elemento que apunta el iterador.
           */
          pair<const string,string>* operator->() {
              return &(*it);
          }

          /**
           * @brief Operador de comparación de desigualdad.
           * @param other iterador a comparar. 
           * @return true si los iteradores apuntan a elementos diferentes, false en caso contrario.
           */
          bool operator!=(const iterator &other) const {
              return it != other.it;
          }

          /**
           * @brief Operador de comparación de igualdad.
           * @param other iterador a comparar.
           * @return true si los iteradores apuntan a elementos iguales, false en caso contrario.
           */
          bool operator==(const iterator &other) const {
              return it == other.it;
          }

    };

  /**
   * @brief Inicializa un iterator al comienzo de la guía.
   * @return Iterador a la pos del primer elemento del objeto de Guia_Tlf.
   */
  iterator  begin();

  /**
   * @brief Inicializa un iterator al final de la guía.
   * @return Iterador a la pos posterior al último elemento del objeto de Guia_Tlf.
   */
  iterator  end();




}; //del class Guia_Tlf
#endif

