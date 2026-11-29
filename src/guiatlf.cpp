/**
 * @file guiatlf.cpp
 * @brief Implementación de la Guía de Teléfonos (map)
 * @author José Luis Martín García
 * @author Fernando Molina Ríos
 * @author Toni Verger Vallespir
 * @date Noviembre 29, 2026
 * @note Están especificadas las partes en las que hemos necesitado estrictamente
 * consejos de la Inteligencia Artifical para resolver algunos métodos. La implementación
 * ha sido realizada por los autores y no se ha confiado a la IA.
 */

#include "guiatlf.h"


string & Guia_Tlf::operator[](const string & nombre){
    return datos[nombre];
}


string Guia_Tlf::gettelefono(const string & nombre) const{
    auto it = datos.find(nombre);

    if(it != datos.end()){
        return it->second;
    }else{
        return string(); // Devolvemos un string vacío en caso contrario.
    }
}


pair<map<string,string>::iterator,bool> Guia_Tlf::insert(
    const string & nombre, const string & tlf){

        return datos.insert(pair <string,string> (nombre,tlf));
}


pair<map<string,string>::iterator,bool> Guia_Tlf::insert(pair<string,string> p){
    return datos.insert(p);
}


void Guia_Tlf::borrar(const string & nombre){
    datos.erase(nombre);
}


void Guia_Tlf::borrar(const string & nombre, const string & tlf){
    auto it = datos.find(nombre);

    if(it != datos.end() && it->second == tlf){
        datos.erase(it);
    }
}


Guia_Tlf Guia_Tlf::operator+(const Guia_Tlf & g) const{
    Guia_Tlf res(*this);
    for(auto it = g.datos.begin(); it != g.datos.end(); ++it){
        res.insert(it->first, it->second);
    }

    return res;
}


Guia_Tlf Guia_Tlf::operator-(const Guia_Tlf & g) const{
    Guia_Tlf res(*this);
    
    for(auto it = g.datos.begin(); it != g.datos.end(); ++it){
        
        auto it_find = res.datos.find(it->first);
        if( it_find != res.datos.end()){
            res.borrar(it->first);
        }
    }

    return res;
}


Guia_Tlf Guia_Tlf::previos(const string & nombre, const string & tlf) const{
    Guia_Tlf res;
    auto it_find = datos.find(nombre);
    
    if(it_find != datos.end() && it_find->second == tlf){

        for(auto it = datos.begin(); it != it_find; ++it){

            res.insert(it->first,it->second);

        }
    }

    return res;
    
}

/**
 * @brief Intersección de guías de teléfonos
 * @param g Guía a intersecar con la guía original (this).
 * @return Nueva guía resultado de la intersección.
 */
Guia_Tlf Guia_Tlf::inter(const Guia_Tlf & g) const{
    Guia_Tlf res;

    for(auto itG = g.datos.begin(); itG != g.datos.end(); ++itG){
        
        auto it = datos.find(itG->first);

        if(it != datos.end() && it->second == itG->second){
            res.insert(it->first, it->second);
        }
    }

    return res;
}


void Guia_Tlf::modi(const string & nombre, const string & newtlf){
    auto it_find = datos.find(nombre);

    if(it_find != datos.end()){
        it_find->second = newtlf;
    }
}


Guia_Tlf Guia_Tlf::filtro(const string & c) const{
    Guia_Tlf res;

    for(auto it = datos.begin(); it != datos.end(); ++it){
        
        /*  Aclaración:
            Para resolver este apartado nos hemos ayudado de la Inteligencia Artifical.
            Necesitábamos un modo de comparar los nombres que comenzaran por los mismos
            carácteres que c. Entonces, nos ha propuesto esta solución: substr(0, c.size())
            extrae del nombre tantos caracteres como tenga c.
        */
        if(it->first.substr(0,c.size()) == c){
            res.insert(it->first, it->second);
        }
    }

    return res;

}

/**
 * @brief Escritura de la guía de teléfonos.
 * @param os Flujo de salida. Es MODIFICADO.
 * @param g Guía de teléfonos que se escribe.
 * @return Flujo de salida.
 * @note Como es un método friend, no hay que ponerle Guia_Tlf::<nombre_metodo>
 */
ostream & operator<<(ostream & os, const Guia_Tlf & g){
    for(auto it = g.datos.begin(); it != g.datos.end(); ++it){

        os << it->first << ": " << it->second << endl;
    }

    return os;
}


istream & operator>>(istream & is, Guia_Tlf & g){
    string nombre, tlf;

    /*  Aclaración:
        Para resolver este apartado nos hemos ayudado de la Inteligencia Artifical.
        Necesitábamos un modo de leer indefinidamente datos hasta que llegue al final
        o no pueda leer los dos datos correctamente. Se nos ha proporcionado esta solución.
    */
    while(is >> nombre >> tlf){
        g.insert(nombre,tlf);
    }

    return is;
}

/**
 * @brief Inicializa un iterator al comienzo de la guía.
 * @return Iterador a la pos del primer elemento del objeto de Guia_Tlf.
 */
Guia_Tlf::iterator Guia_Tlf::begin(){
    iterator i;
    i.it = datos.begin();
    return i;
}

/**
 * @brief Inicializa un iterator al final de la guía.
 * @return Iterador a la pos posterior al último elemento del objeto de Guia_Tlf.
 */
Guia_Tlf::iterator Guia_Tlf::end(){
    iterator i;
    i.it = datos.end();
    return i;
}

