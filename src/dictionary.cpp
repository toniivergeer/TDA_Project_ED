/**
 * @file dictionary.cpp
 * @brief Implementación del TDA diccionario (set).
 * @author José Luis Martín García
 * @author Fernando Molina Ríos
 * @author Toni Verger Vallespir
 * @date Noviembre 29, 2026
 * @note Están especificadas las partes en las que hemos necesitado estrictamente
 * consejos de la Inteligencia Artifical para resolver algunos métodos. La implementación
 * ha sido realizada por los autores y no se ha confiado a la IA.
 */

#include "dictionary.h"
#include <algorithm>

using namespace std;


Dictionary::Dictionary(){};


Dictionary::Dictionary(const Dictionary & other){
    words = other.words;
}


Dictionary::~Dictionary(){
    clear();
}


void Dictionary::clear(){
    words.clear();
}


unsigned int Dictionary::size() const{
    return words.size();
}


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


int Dictionary::getOccurrences(const char c) const{
    int occurrences = 0;

    for(set<string>::const_iterator it = words.begin(); it != words.end(); ++it){
        occurrences += count(it->begin(), it->end(), c);
    }

    return occurrences;
}


void Dictionary::anade(const Dictionary &dic){
    
    for(auto it = dic.words.begin(); it != dic.words.end(); ++it){
        insert(*it);
    }

}


bool Dictionary::insert(const string &val){
    return words.insert(val).second;
}


Dictionary & Dictionary::operator=(const Dictionary & dic){
    if(this != &dic){ //esto es para no asignarnos a nosotros mismos.
        words = dic.words;
    }

    return *this;
}


istream & operator>>(istream & is, Dictionary & dic){
    dic.clear();
    string word;

    while(is >> word){
        dic.insert(word);   // insert ignora repetidas.
    }
    
    return is;
}


ostream& operator<<(ostream & os, const Dictionary & dic){
    
    for(Dictionary::const_iterator it = dic.words.begin(); it !=
     dic.words.end(); ++it){

        os << *it << endl;
    }

    return os;
}