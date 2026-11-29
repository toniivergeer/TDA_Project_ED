/**
 * @file diccionario.cpp
 * @brief Implementación del TDA diccionario (list).
 * @author José Luis Martín García
 * @author Fernando Molina Ríos
 * @author Toni Verger Vallespir
 * @date Noviembre 29, 2026
 * @note Están especificadas las partes en las que hemos necesitado estrictamente
 * consejos de la Inteligencia Artifical para resolver algunos métodos. La implementación
 * ha sido realizada por los autores y no se ha confiado a la IA.
 */

#include "diccionario.h"
#include <algorithm>


template <class T, class U>
Diccionario<T,U>::Diccionario() {
}


template <class T, class U>
void Diccionario<T,U>::VaciarDiccionario() {
    datos.clear();
}


template <class T, class U>
void Diccionario<T,U>::Copiar(const Diccionario<T,U> &D) {
    datos = D.datos;
}


template <class T, class U>
Diccionario<T,U>::Diccionario(const Diccionario<T,U> &D){
    Copiar(D);
}


template <class T, class U>
Diccionario<T,U>::~Diccionario(){
    VaciarDiccionario();
}


template <class T, class U>
Diccionario<T,U>& Diccionario<T,U>::operator=(const Diccionario<T, U> &D){
    if(this != &D){ //no asignarse a sí mismo (comparamos this con la dirección (&D))
        VaciarDiccionario();
        Copiar(D);
    }

    return *this; //devolvemos objeto para permitir encadenar asignaciones
}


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
    it_out.it = datos.end(); //si no lo encuentra, apunta a end().
    return false;
}


template <class T, class U>
void Diccionario<T, U>::Insertar(const T& clave, const std::list<U> &info){

    iterator it;

    if(!Esta_Clave(clave, it)){
        data<T,U> nuevo;
        nuevo.clave = clave;
        nuevo.info_asoci = info;

        datos.insert(it.it, nuevo);
    }
}


template <class T, class U>
void Diccionario<T,U>::AddSignificado_Palabra(const U& s, const T& p) {
    iterator it;

    if (Esta_Clave(p, it)) { //Si existe la clave, comprueba que el significado NO esté repetido.
        if (find(it->info_asoci.begin(), it->info_asoci.end(), s) == it->info_asoci.end()) {
            it->info_asoci.push_back(s);
        }
    }
    else { //Si no existe la clave, la inserta.
        std::list<U> nueva_info;
        nueva_info.push_back(s);
        Insertar(p, nueva_info);
    }
}


template <class T, class U>
std::list<U> Diccionario<T,U>::getInfo_Asoc(const T & p){
    iterator it;

    if(Esta_Clave(p,it)){
        return it->info_asoci;
    }
    
    return std::list<U>();
}


template <class T, class U>
int Diccionario<T,U>::size() const{
    return datos.size();
}


template <class T, class U>
bool Diccionario<T,U>::Borrar(const T & c){
    iterator it;
    
    if(Esta_Clave(c,it)){
        datos.erase(it.it); //Usamos el iterador interno de list.
        return true;
    }
    
    return false;
}


template <class T, class U>
Diccionario<T,U> Diccionario<T,U>::union_diccionarios(const Diccionario<T,U>& D) const{
    Diccionario<T,U> res(*this);

    for (auto itD = D.datos.begin(); itD != D.datos.end(); ++itD) {

        for (auto i = itD->info_asoc.begin(); i != itD->info_asoc.end(); ++i) {
            res.AddSignificado_Palabra(*i, itD->clave); // Este método ya hace las comprobaciones necesarias.
        }
    }       

    return res;
}


template <class T, class U>
Diccionario<T,U> Diccionario<T,U>::diferencia(const Diccionario &D) const{
    Diccionario<T,U> res(*this);
    
    for (auto itD = D.datos.begin(); itD != D.datos.end(); ++itD){
        res.Borrar(itD->clave); //Borrar ya comprueba si existe la clave. 
    }

    return res;

}


template <class T, class U>
Diccionario<T,U> Diccionario<T,U>::interseccion(const Diccionario & D){
    Diccionario<T,U> res;

    for (auto itD = D.datos.begin(); itD != D.datos.end(); itD++){
        iterator it_insert;

        if(Esta_Clave(itD->clave, it_insert)){
            res.Insertar(itD->clave, itD->info_asoci);
        }
    }

    return res;
}


template <class T, class U>
Diccionario<T,U> Diccionario<T,U>::Devolver_rango(const T &i, const T & f) const{
    Diccionario<T,U> dic_result;
    
    for(auto it = datos.begin(); it != datos.end(); it++){
        
        if(it->clave >= i && it->clave < f){ //comprobamos que se encuentre dentro de [i,f)
            dic_result.Insertar(it->clave, it->info_asoci);
        }
    } 
    return dic_result;
}


/** Funciones begin y end para los iteradores**/


template <class T, class U>
typename Diccionario<T,U>::iterator Diccionario<T,U>::begin(){
    iterator i;
    i.it = datos.begin();
    return i;
}


template <class T, class U>
typename Diccionario<T,U>::iterator Diccionario<T,U>::end(){
    iterator i;
    i.it = datos.end();
    return i;
}


template <class T, class U>
typename Diccionario<T,U>::const_iterator Diccionario<T,U>::begin() const{
    const_iterator i_const;
    i_const.it = datos.cbegin(); //usamos el begin constante (cbegin)
    return i_const;
}


template <class T, class U>
typename Diccionario<T,U>::const_iterator Diccionario<T,U>::end() const{
    const_iterator i_const;
    i_const.it = datos.cend(); //usamos el end constante (cend)
    return i_const;
}
