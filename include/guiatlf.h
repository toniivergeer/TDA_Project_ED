/**
 * @ file : guiatlf.h
 * @brief: TDA guia de telefonos
 * */

#ifndef _GUIA_TLF_H
#define _GUIA_TLF_H
#include <map>
#include <iostream>
#include <string>
using namespace std;




/**
  *  @brief T.D.A. Guia_Tlf
  *
  * Una instancia @e c del tipo de datos abstracto @c Guia_Tlf es un objeto
  * formado por una colección de pares {(e11,e21),(e12,e22),(e13,e23),...,(e1n-1,e2n-1)}
  * ordenados por la el primer elemento del par denominado clave o key. No existen
  * elementos repetidos.
  *
  *
  * Un ejemplo de su uso:
  *
  *
  * @author Rosa Rodríguez
  * @date Marzo 2012
  */

class Guia_Tlf{
  /**
  * @page repGuia_Tlf Rep del TDA Guia_Tlf
  *
  * @section invGuia_Tlf Invariante de la representación
  *
  * El invariante es \e para todo \e i y \e j tal que i<j entonces \e e1i y e1j son distintos
  *
  * @section faGuia_Tlf Función de abstracción
  *
  * Un objeto válido @e rep del TDA Guia_Tlf representa al valor
  *
  * {(rep.begin().first,rep.begin().second),(rep.begin()+1.first,rep.begin()+1.second),....,(rep.begin()+n-1.first,rep.begin()+n-1.second)}
  *
  */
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
  @brief Insert un nuevo telefono
  @param nombre: nombre clave del nuevo telefono
  @param tlf: numero de telefono
  @return : un pair donde first apunta al nuevo elemento insertado y bool es true si se ha ins
  insertado el nuevo tlf o false en caso contrario
  */
pair<map<string,string>::iterator,bool> insert(const string & nombre, const string & tlf);

  /**
  @brief Insert un nuevo telefono
  @param p: pair con el nombre y el telefono asociado
  @return : un pair donde first apunta al nuevo elemento insertado y bool es true si se ha
  insertado el nuevo tlf o false en caso contrario
  */
pair<map<string,string>::iterator,bool>  insert(pair<string,string> p);

  /**
  @brief Borrar un telefono
  @param nombre: nombre que se quiere borrar
  @note: en caso de que fuese un multimap borraria todos con ese nombre
  */
void borrar(const string &nombre);

  /**
  @brief Borrar un telefono
  @param nombre: nombre que se quiere borrar y telefono asociado
  @note: esta funcion nos permite borrar solamente aquel que coincida en nombre y tlf
  */
  //con map siempre hay uno con multimap puede existir mas de uno
void borrar(const string &nombre,const string &tlf);

  /**
  @brief  Numero de telefonos
  @return el numero de telefonos asociados
  */
int size()const{
  return datos.size();
}

  /**
  @brief Contabiliza cuantos telefonos tenemos asociados a un nombre
  @param nombre: nombre sobre el que queremos consultar
  @return numero de telefonos asociados a un nombre
  */
//al ser un map debe de ser 0 o 1. Si fuese un multimap podríamos tener mas de uno
unsigned int contabiliza(const string &nombre) const{
  return datos.count(nombre);
}

  /**
  @brief Limpia la guia
  */
void clear(){
  datos.clear();
}

  /**
  @brief Union de guias de telefonos
  @param g: guia que se une
  @return: una nueva guia resultado de unir el objeto al que apunta this y g
  */
Guia_Tlf operator+(const Guia_Tlf & g) const;

  /**
  @brief Diferencia de guias de telefonos
  @param g: guia a restar
  @return: una nueva guia resultado de la diferencia del objeto al que apunta this y g
  */
Guia_Tlf operator-(const Guia_Tlf & g) const;

  /**
  @brief  Obtiene una guia con los nombre previos a uno dado
  @param nombre: nombre delimitador
  @param tlf: telefono asociado a nombre
  @return nueva guia sin nombres mayores que \a  nombre
  */
Guia_Tlf previos(const string &nombre,const string &tlf) const;

  /**
  @brief Interseccion de guias de telefonos
  @param g  guia a hacer la interseccion con la guia apuntada por this
  @return: una nueva guia resultado de la interseccion del objeto al que apunta this y g
  */
Guia_Tlf inter(const Guia_Tlf & g) const;

  /**
  @brief Modificamos el telefono asociado a un nombre
  @param nombre es el nombre al que le vamos a cambiar el telefono
  @param newtlf es el nuevo telefono para ese nombre
  @return Nada
  */
void modi(const string &nombre, const string &newtlf);

  /**
  @brief obtiene una guia con los nombres que comiencen por un string
  @param c string con el comienzo de los nombres
  @return: una nueva guia con los nombres que comienzan por c
  */
Guia_Tlf filtro(const string & c) const;

  /**
  @brief Escritura de la guia de telefonos
  @param os: flujo de salida. Es MODIFICADO
  @param g: guia de telefonos que se escribe
  @return el flujo de salida
  */
friend ostream & operator<<(ostream & os, const Guia_Tlf & g);

  /**
  @brief Lectura de  la guia de telefonos
  @param is: flujo de entrada. ES MODIFICADO
  @param g: guia de telefonos. ES MODIFICADO
  @return el flujo de entrada
  */
friend istream & operator>>(istream & is, Guia_Tlf & g);

/**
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
  * @brief Inicializa un iterator al comienzo de la guia
  * */
iterator  begin();

  /**
  * @brief Inicializa un iterator al final de la guia
  * */
iterator  end();




}; //del class Guia_Tlf
#endif

