#include "diccionario.h"
#include <iostream>
#include <string>
#include <list>


template <class T, class U>
Diccionario<T,U>::Diccionario() {
    // inicializar
}

template <class T, class U>
void Diccionario<T,U>::Borrar() {
    // vaciar la lista
}

    /**
     *Constructor por defecto
     */
    template <class T, class U>
    Diccionario<T, U>::Diccionario(){
        datos.clear();
    }

    /**
     *Constructor de copias
     */
    template <class T, class U>
    Diccionario<T, U>::Diccionario(const Diccionario &D){
        datos = D.datos;
    }

    /**
     * Destructor
     */
    template <class T, class U>
    Diccionario<T, U>::~Diccionario(){
        Borrar();
    }

    /**
     *Operador de asignación
     */
    template <class T, class U>
    Diccionario<T, U> & operator=(const Diccionario<T, U> &D){
        if(this != &D){
            Borrar();
            Copiar(D);
        }
    }

    class iterator{
        //Completar el iterador


    };
    class const_iterator{
        //Completar el const_iterator

    };

    /**
     * Busca la clave p en el diccionario.
     * p es la clave a buscar. it_out apuntara al elemento con esa clave y en caso
     * contrario de que no este la clave it_out apuntara a donde debería estar.
     */
    template <class T, class U>
    bool Diccionario<T, U>::Esta_Clave(const T &p, typename Diccionario<T,U>::iterator &it_out){
        for(auto it = datos.begin(): it != datos.end(); ++it){
            if((*it).clave == p){
                it_out = it;
                return true;
            }
        }
        return false;
    }


    /**
     * Inserta un nuevo registro en el diccionario.
     * clave clave usada para insertar en el diccionario
     * info informacion asociada a la clave que se inserta junto con clave
     * el diccionario se supone ordenado, ya que insertar inserta en orden
     */
    template <class T, class U>
    void Diccionario<T, U>::Insertar(const T& clave, const list<U> &info){
        //Buscar la posicion para insertarla en orden
        //con un bucle for y un iterador

        data<T, U> nuevo;
        nuevo.clave = clave;
        nuevo.info = info;
        datos.push_back(nuevo);
    }


    /**
     * Añade una nueva informacion asocida a una clave que está en el diccionario.
     * La nueva información se inserta al final de la lista de información.
     * Si no esta la clave la inserta y añade la informacion asociada.
     */
    void AddSignificado_Palabra(const U & s, const T &p);


    /**
     * Devuelve la información (una lista) asociada a una clave p.
     * devuelve una lista con la informacion asociada a la clave.
     */

    list<U> getInfo_Asoc(const T & p);

    /**
     * Devuelve el tamaño del diccionario
     * tamaño del diccionario
     */
    int size()const;


    /**
     * borra un data del diccionario por su clave
     * c es la clave cuyo elemento queremos borrar. Devuelve
     * true si se ha borrado el elemento, false si no
     */
    bool Borrar(const T & c);

    /**
     * Union de 2 diccionarios
     * Si una clave aparece en ambos diccionarios en el resultante aparece una sola vez con la union
     * de las informaciones asociadas.
     */
    Diccionario union_d(const Diccionario & D);

    /**
     * elimina las claves del diccionario que aprecen en D
     * D diccionario cuyas claves queremos eliminar
     */
    Diccionario diferencia(const Diccionario &D);

    /**
     * Interssecion d 2 diccionarios;
     * diccionario con el que se interseca
     */
    Diccionario interseccion(const Diccionario & D);


    /**
     * Devuelve un diccionario con las claves en el
     * 	intervalo [i,f)

     */

    Diccionario Devolver_rango(const T &i, const T & f);


    /** Funciones begin y end para los iteradores**/

    iterator begin();

    iterator end();

    const_iterator begin();

    const_iterator end();