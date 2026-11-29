/**
 * @file diccionario.h
 * @brief Declaración del TDA diccionario (list).
 * @author José Luis Martín García
 * @author Fernando Molina Ríos
 * @author Toni Verger Vallespir
 * @date Noviembre 29, 2026
 * @note La IA nos ha ayudado a identificar faltas en las declaraciones, fallos
 * de ortografía y consejos sobre mejores redacciones. La implementación de la
 * documentación ha sido realizada por los autores y no se ha confiado a la IA.
 */

#ifndef DICCIONARIO_H
#define DICCIONARIO_H


#include <list>


/**
 * @brief Tipo de dato que almacena una clave y su info asociada.
 * @tparam T tipo de la clave.
 * @tparam U Tipo de la información asociada.
 * @note La Inteligencia Artifical nos ha ayudado a entender que los parámetros de template se declaran con 'tparam'.
 */
template <class T, class U>
struct datos {
    T clave;
    std::list<U> info_asoci;
};



/**
 * @brief Comparador de datos.
 * @details Ordena 2 registros de acuerdo a la clave de tipo T. Puede usarse como un funtor.
 * @param d1 Primer dato.
 * @param d2 Segundo dato.
 * @return True si la clave d1 es menor que la de d2.
 */
template <class T, class U>
bool operator<(const datos<T, U> &d1, const datos<T, U>&d2) {
    if (d1.clave < d2.clave)
        return true;
    return false;

}

/**
 * @class Diccionario
 * @brief TDA diccionario (list)
 * @details Almacena claves y su información asociada (list),
 * sin claves repetidas y ordenadas.
 * @tparam T tipo de las claves.
 * @tparam U tipo de la info. asociada.
 */
template <class T, class U>
class Diccionario {
private:

    std::list<datos<T, U> > datos_;

    /**
     * @brief Copia un diccionario en otro.
     * @param D Diccionario a copiar.
     */
    void Copiar(const Diccionario<T, U>& D);

    /**
     * @brief Vacía el diccionario y libera la memoria ocupada.
     * @post El diccionario queda vacío y la memoria ocupada por los elementos se libera.
     */
    void VaciarDiccionario();

public:

    /**
     * @brief Constructor por defecto
     * @post Se crea un diccionario vacío
     */
    Diccionario();

    /**
     * @brief Constructor de copia
     * @pre El diccionario a copiar debe estar inicializado
     * @post El diccionario que se crea es una copia del diccionario pasado como parámetro
     * @param D Diccionario a copiar
     */
    Diccionario(const Diccionario &D);    

    /**
     * @brief Destructor
     * @post El diccionario se destruye y libera la memoria ocupada
     */
    ~Diccionario();

    /**
     * @brief Operador de asignación
     * @pre El diccionario a asignar debe estar inicializado
     * @post El diccionario que se asigna es una copia del diccionario pasado como parámetro
     * @param D Diccionario a asignar
     * @return Referencia al diccionario asignado
     */
    Diccionario<T, U> & operator=(const Diccionario<T, U> &D);

    /**
     * @class iterator
     * @brief Iterador para la clase Diccionario.
     * @details Permite recorrer los elementos del diccionario.
     */
    class iterator{
        private:
            typename std::list<datos<T,U> >::iterator it;
            friend class Diccionario<T,U>; //friend para que pueda acceder al iterador desde la clase Diccionario
        public:
                
            /**
            * @brief Constructor por defecto.
            */
            iterator(){};

            /**
             * @brief Operador de desreferenciación.
             * @return Referencia al elemento que apunta el iterador.
             */
            datos<T,U>& operator*() {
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
            datos<T,U>* operator->() {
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

            iterator& operator=(const iterator& otro) = default;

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
     * @class const_iterator
     * @brief Iterador constante para la clase Diccionario.
     * @details Permite recorrer los elementos del diccionario sin modificarlos.
     */
    class const_iterator{
        private:
            typename std::list<datos<T,U> >::const_iterator it;
            friend class Diccionario<T,U>; //friend para que pueda acceder al iterador desde la clase Diccionario
        
        public:
            
            const_iterator() = default;

            const_iterator(const const_iterator&) = default;

            const_iterator& operator=(const const_iterator& otro) {
                it = otro.it;
                return *this;
            }

            /**
             * @brief Operador de desreferenciación constante.
             * @return Referencia constante al elemento que apunta el iterador.
             */
            const datos<T,U>& operator*() const{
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
            const datos<T,U>* operator->() const{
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
     * @pre El tipo T tiene que tener ya implementado el operator>().
     * @return true si la clave se encuentra, false en caso contrario.
     */
    bool Esta_Clave(const T &p, typename Diccionario<T,U>::iterator &it_out);

    /** 
     * @brief Inserta un nuevo registro en el diccionario.
     * @param clave Clave usada para insertar en el diccionario.
     * @param info Información asociada a la clave que se inserta junto con la clave.
     * @post El diccionario se actualiza con el nuevo registro, manteniendo el orden.
     */
    void Insertar(const T& clave, const std::list<U> &info);


    /**
     * @brief Añade una nueva informacion asocida a una clave que está en el diccionario.
     * @param s Información que se quiere añadir.
     * @param p Clave a la que se le asocia la información.
     * @post La nueva información se inserta al final de la lista de información.
     * @note Si no esta la clave la inserta y añade la informacion asociada.
     */
    void AddSignificado_Palabra(const U & s, const T &p);


    /**
     * @brief Devuelve la información asociada basada en una clave.
     * @param p Clave a buscar en el Diccionario.
     * @return Si lo encuentra, devuelve info_asoci. Si no lo encuentra, devuelve una lista vacía.
     */
    std::list<U> getInfo_Asoc(const T & p);

    /**
     * @brief Devuelve el tamaño del Diccionario.
     * @return Tamaño del Diccionario.
     */
    int size() const;


    /**
     * @brief Borra un datos del diccionario por su clave
     * @param c es la clave cuyo elemento queremos borrar.
     * @return Devuelve true si se ha borrado el elemento, false si no
     */
    bool Borrar(const T & c);

    /**
     * @brief Crea un diccionario basado en las uniones encontradas entre el Diccionario y D.
     * @param D Diccionario adjuntado para encontrar uniones.
     * @pre D debe ser un diccionario inicializado correctamente.
     * @post Se crea un nuevo diccionario que almacena los elementos de Diccionario unión D.
     * @return Diccionario de uniones entre Diccionario y D.
     */
    Diccionario union_diccionarios(const Diccionario & D) const;

    /**
     * @brief Crea un diccionario formado por las diferencias entre el original y D.
     * @param D Diccionario a comparar con el original.
     * @pre D debe estar inicializado correctamente.
     * @return Diccionario nuevo formado por las diferencias entre ambos.
     */
    Diccionario diferencia(const Diccionario &D) const;

    /**
     * @brief Crea un diccionario formado por la intersección entre el original y D.
     * @param D diccionario con el que se interseca el original.
     * @pre D debe estar inicializado correctamente.
     * @return Diccionario intersecado.
     */
    Diccionario interseccion(const Diccionario & D);

    /**
     * @brief Devuelve un Diccionario con las claves en el intervalo [i,f)
     * @param i Clave de rango inicial.
     * @param f Clave de rango final.
     * @pre La clave i debe ser menor que la clave f
     * @post Se crea un diccionario formado exclusivamente por las claves e informaciones asociadas del rango.
     * @return Diccionario con claves de [i,f)
     */
    Diccionario Devolver_rango(const T &i, const T & f) const;


    /** Funciones begin y end para los iteradores**/

    /**
     * @brief Devuelve el iterador al principio del Diccionario.
     * @return Iterador a la pos del primer elemento del Diccionario.
     */
    iterator begin();

    
    iterator end();

    /**
     * @brief Devuelve el iterador constante al principio del Diccionario.
     * @return Iterador constante a la pos del primer elemento del Diccionario.
     */
    const_iterator begin() const;

    /**
     * @brief Devuelve el iterador constante al final del Diccionario.
     * @return Iterador constante a la pos posterior del último elemento del Diccionario.
     */
    const_iterator end() const;

};
#include "../src/diccionario.cpp"
#endif
