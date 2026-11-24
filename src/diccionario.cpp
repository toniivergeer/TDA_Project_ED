#include "diccionario.h"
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
void Diccionario<T,U>::Borrar() {
    datos.clear();
}


/**
 * @brief Constructor de copia
 * @pre El diccionario a copiar debe estar inicializado
 * @post El diccionario que se crea es una copia del diccionario pasado como parámetro
 * @param D Diccionario a copiar
 */
template <class T, class U>
Diccionario<T, U>::Diccionario(const Diccionario &D){
    datos = D.datos;
}

/**
 * @brief Destructor
 * @post El diccionario se destruye y libera la memoria ocupada
 */
template <class T, class U>
Diccionario<T, U>::~Diccionario(){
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
Diccionario<T, U> & operator=(const Diccionario<T, U> &D){
    if(this != &D){ //no asignarse a sí mismo
        Borrar();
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
        const data<T,U>& operator*() {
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
        const data<T,U>* operator->() {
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

/** ESTE TIENE ERRORES
 * @brief Busca la clave p en el diccionario.
 * @param p Clave a buscar.
 * @param it_out Iterador que apuntará al elemento con esa clave si se encuentra, o a la posición donde debería estar si no se encuentra.
 * @return true si la clave se encuentra, false en caso contrario.
 */
template <class T, class U>
bool Diccionario<T, U>::Esta_Clave(const T &p, typename Diccionario<T,U>::iterator &it_out){
    for(auto it = datos.begin(); it != datos.end(); ++it){
        if((*it).clave == p){
            it_out = it;
            return true;
        }
    }
    return false;
}

/**
 * @brief Comprueba si el diccionario está ordenado (por claves).
 * @return true si el diccionario está ordenado, false en caso contrario.
 */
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

/** 
 * @brief Inserta un nuevo registro en el diccionario.
 * @param clave Clave usada para insertar en el diccionario.
 * @param info Información asociada a la clave que se inserta junto con la clave.
 * @post El diccionario se actualiza con el nuevo registro, manteniendo el orden.
 */
template <class T, class U>
void Diccionario<T, U>::Insertar(const T& clave, const list<U> &info){
    //Buscar la posicion para insertarla en orden.
    //con un bucle for y un iterador.
    data<T, U> nuevo;
    nuevo.clave = clave;
    nuevo.info_asoci = info;
    datos.push_back(nuevo);

    if(!EstaOrdenado()){
        datos.sort();
    }
}


/**
 * Añade una nueva informacion asocida a una clave que está en el diccionario.
 * La nueva información se inserta al final de la lista de información.
 * Si no esta la clave la inserta y añade la informacion asociada.
 */
void AddSignificado_Palabra(const U & s, const T &p){
    
}

/**
 * @brief Devuelve la información asociada basada en una clave.
 * @param p Clave a buscar en el Diccionario.
 * @return Si lo encuentra, devuelve info_asoci. Si no lo encuentra, devuelve una lista vacía.
 */
list<U> getInfo_Asoc(const T & p){
    
    for(auto it = begin(); it != end(); it++){
        if(it->clave <= p){ 
            
            if(it->clave == p){ //Si la clave es igual a p, devuelve su info_asociada.
                return  it->info_asoci;
            }
        } else{ //Al estar ordenado, si la clave del iterator es mayor que p ya nunca lo va a encontrar.
            break;
        }
    //Si no encuentra la clave, devuelve una lista vacía.
    return list<U>();
    }
}

/**
 * @brief Devuelve el tamaño del Diccionario.
 * @return Tamaño del Diccionario.
 */
int size()const{
    return datos.size();
}


/**
 * @brief Borra un data del diccionario por su clave
 * @param c es la clave cuyo elemento queremos borrar.
 * @return Devuelve true si se ha borrado el elemento, false si no
 */
bool Borrar(const T & c){
    for (auto it = datos.begin(); it != datos.end(); ++it) {
        if (it->clave == c) {
            datos.erase(it);
            return true;
        }
    }
    return false;
}

/**
 * Union de 2 diccionarios
 * Si una clave aparece en ambos diccionarios en el resultante aparece una sola vez con la union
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
/**
 * @brief Devuelve un Diccionario con las claves en el intervalo [i,f)
 * @param i Clave de rango inicial.
 * @param f Clave de rango final.
 * @pre La clave i debe ser menor que la clave f
 * @post Se crea un diccionario formado exclusivamente por las claves e informaciones asociadas del rango.
 * @return Diccionario con claves de [i,f)
 */
Diccionario Devolver_rango(const T &i, const T & f){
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
iterator begin(){
    iterator i;
    i.it = datos.begin();
    return i;
}

/**
 * @brief Devuelve el iterador al final del Diccionario.
 * @return Iterador a la pos posterior del último elemento del Diccionario.
 */
iterator end(){
    iterator i;
    i.it = datos.end();
    return i;
}

/**
 * @brief Devuelve el iterador constante al principio del Diccionario.
 * @return Iterador constante a la pos del primer elemento del Diccionario.
 */
const_iterator begin(){
    const_iterator i_const;
    i_const.it = datos.cbegin(); //usamos el begin constante (cbegin)
    return i_const;
}

/**
 * @brief Devuelve el iterador constante al final del Diccionario.
 * @return Iterador constante a la pos posterior del último elemento del Diccionario.
 */
const_iterator end(){
    const_iterator i_const;
    i_const.it = datos.cend(); //usamos el end constante (cend)
    return i_const;
}
