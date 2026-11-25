#include "diccionario.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <list>


/**
 * @brief Constructor por defecto
 * @post Se crea un diccionario vacío
 */
template <class T, class U>
Diccionario<T,U>::Diccionario() {
}

/**
 * @brief Vacía el diccionario y libera la memoria ocupada.
 * @post El diccionario queda vacío y la memoria ocupada por los elementos se libera.
 */
template <class T, class U>
void Diccionario<T,U>::VaciarDiccionario() {
    datos.clear();
}

/**
 * @brief Copia un diccionario en otro.
 * @param D Diccionario a copiar.
 */
template <class T, class U>
void Diccionario<T,U>::Copiar(const Diccionario<T,U> &D) {
    datos = D.datos;
}



/**
 * @brief Constructor de copia
 * @pre El diccionario a copiar debe estar inicializado
 * @post El diccionario que se crea es una copia del diccionario pasado como parámetro
 * @param D Diccionario a copiar
 */
template <class T, class U>
Diccionario<T,U>::Diccionario(const Diccionario<T,U> &D){
    Copiar(D);
}

/**
 * @brief Destructor
 * @post El diccionario se destruye y libera la memoria ocupada
 */
template <class T, class U>
Diccionario<T,U>::~Diccionario(){
    Borrar();
}

/**
 * @brief Operador de asignación
 * @pre El diccionario a asignar debe estar inicializado
 * @post El diccionario que se asigna es una copia del diccionario pasado como parámetro
 * @param D Diccionario a asignar
 * @return Referencia al diccionario asignado
 */
template <class T, class U>
Diccionario<T,U>& Diccionario<T,U>::operator=(const Diccionario<T, U> &D){
    if(this != &D){ //no asignarse a sí mismo (comparamos this con la dirección (&D))
        VaciarDiccionario();
        Copiar(D);
    }

    return *this; //devolvemos objeto para permitir encadenar asignaciones
}

/**
 * @brief Iterador para la clase Diccionario.
 * @details Permite recorrer los elementos del diccionario.
 */
class iterator{
    private:
        typename list<data<T,U> >::iterator it;
        friend class Diccionario<T,U>; //friend para que pueda acceder al iterador desde la clase Diccionario
    public:
        
        /**
         * @brief Operador de desreferenciación.
         * @return Referencia al elemento que apunta el iterador.
         */
        data<T,U>& operator*() {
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
        data<T,U>* operator->() {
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
 * @brief Iterador constante para la clase Diccionario.
 * @details Permite recorrer los elementos del diccionario sin modificarlos.
 */
class const_iterator{
    private:
        typename list<data<T,U> >::const_iterator it;
        friend class Diccionario<T,U>; //friend para que pueda acceder al iterador desde la clase Diccionario
    
    public:
        
        /**
         * @brief Operador de desreferenciación constante.
         * @return Referencia constante al elemento que apunta el iterador.
         */
        const data<T,U>& operator*() const{
            return *it;
        }

        /**
         * @brief Operación de incremento constante.
         * @return Referencia al iterador constante (ya incrementado).
         */
        const_iterator& operator++() {
            ++it;
            return *this;
        }

        /**
         * @brief Operador de acceso a miembros constante.
         * @return Puntero constanteal elemento que apunta el iterador.
         */
        const data<T,U>* operator->() const{
            return &(*it);
        }

        /**
         * @brief Operador de comparación de desigualdad constante.
         * @param other iterador a comparar. 
         * @return true si los iteradores apuntan a elementos diferentes, false en caso contrario.
         */
        bool operator!=(const const_iterator &other) const {
            return it != other.it;
        }

        /**
         * @brief Operador de comparación de igualdad constante.
         * @param other iterador a comparar.
         * @return true si los iteradores apuntan a elementos iguales, false en caso contrario.
         */
        bool operator==(const const_iterator &other) const {
            return it == other.it;
        }
};

/** 
 * @brief Busca la clave p en el diccionario.
 * @param p Clave a buscar.
 * @param it_out Iterador que apuntará al elemento con esa clave si se encuentra, o a la posición donde debería estar si no se encuentra.
 * @pre La clase de la clave p tiene que tener ya implementado el operator>().
 * @return true si la clave se encuentra, false en caso contrario.
 */
template <class T, class U>
bool Diccionario<T, U>::Esta_Clave(const T &p, typename Diccionario<T,U>::iterator &it_out){
    
    for(auto it = datos.begin(); it != datos.end(); ++it){
        
        if(it->clave == p){ //si encontramos la clave, devolvemos true y el iterador.
            it_out.it = it;
            return true;
        }

        /*
        Si encontramos una clave mayor (al estar ordenados), significa que no existe la clave
        que buscamos. Entonces devolveremos false, pero también el iterador para que la función
        Insertar() pueda hacer su función ordenando las claves.
        */
        if (it->clave > p) { 
            it_out.it = it;
            return false;
        }
    }
    it_out.it = datos.end() //si no lo encuentra, apunta a end().
    return false;
}
/*
METODO AUXILIAR. CAE EN DESUSO.
@brief Comprueba si el diccionario está ordenado (por claves).
@return true si el diccionario está ordenado, false en caso contrario.

template <class T, class U>
bool Diccionario<T,U>::Esta_Ordenado() const {
    bool estaOrdenado = true;
    if(datos.size() > 1) { //Un diccionario vacío o con un solo elemento está ordenado
        auto it = datos.begin();
        auto next_it = std::next(it);
        while(next_it != datos.end() && estaOrdenado) {
            if((*it).clave > (*next_it).clave) {
                estaOrdenado = false;
            }
            ++it;
            ++next_it;
        }
    }
    return estaOrdenado;
}
*/

/** 
 * @brief Inserta un nuevo registro en el diccionario.
 * @param clave Clave usada para insertar en el diccionario.
 * @param info Información asociada a la clave que se inserta junto con la clave.
 * @post El diccionario se actualiza con el nuevo registro, manteniendo el orden.
 */
template <class T, class U>
void Diccionario<T, U>::Insertar(const T& clave, const list<U> &info){

    iterator it;

    if(!Esta_Clave(clave, it)){
        data<T,U> nuevo;
        nuevo.clave = clave;
        nuevo.info_asoci = info;

        datos.insert(it.it, nuevo);
    }
}


/**
 * @brief Añade una nueva informacion asocida a una clave que está en el diccionario.
 * @post La nueva información se inserta al final de la lista de información.
 * @post Si no esta la clave la inserta y añade la informacion asociada.
 */
template <class T, class U>
void Diccionario<T,U>::AddSignificado_Palabra(const U& s, const T& p) {
    iterator it;

    if (Esta_Clave(p, it)) { //Si existe la clave, comprueba que el significado NO esté repetido.
        if (find(it->info_asoci.begin(), it->info_asoci.end(), s) == it->info_asoci.end()) {
            it->info_asoci.push_back(s);
        }
    }
    else { //Si no existe la clave, la inserta.
        list<U> nueva_info;
        nueva_info.push_back(s);
        Insertar(p, nueva_info);
    }
}

/**
 * @brief Devuelve la información asociada basada en una clave.
 * @param p Clave a buscar en el Diccionario.
 * @return Si lo encuentra, devuelve info_asoci. Si no lo encuentra, devuelve una lista vacía.
 */
template <class T, class U>
list<U> Diccionario<T,U>::getInfo_Asoc(const T & p){
    iterator it;

    if(Esta_Clave(p,it)){
        return it->info_asoci;
    }
    
    return list<U>();
}

/**
 * @brief Devuelve el tamaño del Diccionario.
 * @return Tamaño del Diccionario.
 */
template <class T, class U>
int Diccionario<T,U>::size()const{
    return datos.size();
}


/**
 * @brief Borra un data del diccionario por su clave
 * @param c es la clave cuyo elemento queremos borrar.
 * @return Devuelve true si se ha borrado el elemento, false si no
 */
template <class T, class U>
bool Diccionario<T,U>::Borrar(const T & c){
    iterator it;
    
    if(Esta_Clave(c,it)){
        datos.erase(it.it); //Usamos el iterador interno de list.
        return true;
    }
    
    return false;
}

/**
 * @brief Crea un diccionario basado en las uniones encontradas entre el Diccionario y D.
 * @param D Diccionario adjuntado para encontrar uniones.
 * @pre D debe ser un diccionario inicializado correctamente.
 * @post Se crea un nuevo diccionario que almacena los elementos de Diccionario unión D.
 * @return Diccionario de uniones entre Diccionario y D.
 */
template <class T, class U>
Diccionario<T,U> Diccionario<T,U>::union_diccionarios(const Diccionario<T,U>& D){
    Diccionario<T,U> res(*this);

    for (auto itD = D.datos.begin(); itD != D.datos.end(); ++itD) {

        for (auto i = itD->info_asoc.begin(); i != itD->info_asoc.end(); ++i) {
            res.AddSignificado_Palabra(*i, itD->clave); //Este método ya hace las comprobaciones necesarias.
        }
    }       

    return res;
}

/**
 * @brief Crea un diccionario formado por las diferencias entre el original y D.
 * @param D Diccionario a comparar con el original.
 * @pre D debe estar inicializado correctamente.
 * @return Diccionario nuevo formado por las diferencias entre ambos.
 */
template <class T, class U>
Diccionario<T,U> Diccionario<T,U>::diferencia(const Diccionario &D){
    Diccionario<T,U> res(*this);
    
    for (auto itD = D.datos.begin(); itD != D.datos.end(); ++itD){
        res.Borrar(itD->clave); //Borrar ya comprueba si existe la clave. 
    }

    return res;

}

/**
 * @brief Crea un diccionario formado por la intersección entre el original y D.
 * @param D diccionario con el que se interseca el original.
 * @pre D debe estar inicializado correctamente.
 * @return Diccionario intersecado.
 */
template <class T, class U>
Diccionario Diccionario<T,U>::interseccion(const Diccionario & D){
    Diccionario<T,U> res;

    for (auto itD = D.datos.begin(); itD != datos.end(); itD++){
        const_iterator it_insert;

        if(D.Esta_Clave(itD->clave, it_insert)){
            res.Insertar(itD->clave, itD->info_asoci);
        }
    }

    return res;
}


/**
 * @brief Devuelve un Diccionario con las claves en el intervalo [i,f)
 * @param i Clave de rango inicial.
 * @param f Clave de rango final.
 * @pre La clave i debe ser menor que la clave f
 * @post Se crea un diccionario formado exclusivamente por las claves e informaciones asociadas del rango.
 * @return Diccionario con claves de [i,f)
 */
template <class T, class U>
Diccionario Diccionario<T,U>::Devolver_rango(const T &i, const T & f){
    auto dic_result = new Diccionario();
    
    for(auto it = datos.begin(); it != datos.end(); it++){
        
        if(it->clave >= i && it->clave < f){ //comprobamos que se encuentre dentro de [i,f)
            dic_result.Insertar(it->clave, it->info_asoci);
        }
    } 
    return dic_result;
}


/** Funciones begin y end para los iteradores**/

/**
 * @brief Devuelve el iterador al principio del Diccionario.
 * @return Iterador a la pos del primer elemento del Diccionario.
 */
template <class T, class U>
iterator Diccionario<T,U>::begin(){
    iterator i;
    i.it = datos.begin();
    return i;
}

/**
 * @brief Devuelve el iterador al final del Diccionario.
 * @return Iterador a la pos posterior del último elemento del Diccionario.
 */
template <class T, class U>
iterator Diccionario<T,U>::end(){
    iterator i;
    i.it = datos.end();
    return i;
}

/**
 * @brief Devuelve el iterador constante al principio del Diccionario.
 * @return Iterador constante a la pos del primer elemento del Diccionario.
 */
template <class T, class U>
const_iterator Diccionario<T,U>::begin(){
    const_iterator i_const;
    i_const.it = datos.cbegin(); //usamos el begin constante (cbegin)
    return i_const;
}

/**
 * @brief Devuelve el iterador constante al final del Diccionario.
 * @return Iterador constante a la pos posterior del último elemento del Diccionario.
 */
template <class T, class U>
const_iterator Diccionario<T,U>::end(){
    const_iterator i_const;
    i_const.it = datos.cend(); //usamos el end constante (cend)
    return i_const;
}
