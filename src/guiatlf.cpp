#include "guiatlf.h"
#include <map>
#include <iostream>
#include <string>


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
        string & operator[](const string & nombre){
            return datos[nombre];
        }

        /**
         * @brief Consultor del teléfono a partir del nombre.
         * @param nombre Nombre del elemento a acceder.
         * @return Valor asociado al nombre (teléfono).
         */
        string getTelefono(const string & nombre){
            auto it = datos.find(nombre);

            if(it != datos.end()){
                return it->second;
            }else{
                return string(); // Devolvemos un string vacío en caso contrario.
            }
        }

        /**
         * @brief Inserta un nuevo teléfono.
         * @param nombre Nombre (clave) para el nuevo teléfono (valor asociado).
         * @param tlf Teléfono asociado a \a nombre
         * @return Un pair: first es un it que apunta al nuevo elemento de map. Second es booleano (true si se ha insertado).
         */
        pair<map<string,string>::iterator,bool> insert(
            const string & nombre, const string & tlf){

                return datos.insert(pair <string,string> (nombre,tlf));
        }

        /**
         * @brief Inserta un nuevo teléfono.
         * @param p Pair con el nombre (clave) y teléfono asociado.
         * @return Pair donde first apunta al nuevo elemento de map, y second bool (true si se ha insertado).
         */
        pair<map<string,string>::iterator,bool> insert(pair<string,string> p){
            return datos.insert(p);
        }

        /**
         * @brief Borra un elemento de map.
         * @param nombre Nombre (clave) del elemento a eliminar.
         * @note En caso de que fuese un multimap, borraría todos los elementos con ese nombre.
         */
        void borrar(const string & nombre){
            datos.erase(nombre);
        }

        /**
         * @brief Borrar un elemento de map.
         * @param nombre Nombre del elemento a eliminar.
         * @note Esta función nos permite borrar solamente aquél elem que coincida con nombre y tlf.
         * @note Con map siempre hay uno, con multimap puede haber más de uno.
         */
        void borrar(const string & nombre, const string & tlf){
            auto it = datos.find(nombre);

            if(it != datos.end() && it->second == tlf){
                datos.erase(it);
            }
        }

        /**
         * @brief Tamaño del map.
         * @return Número de elementos (nombres con teléfonos asociados).
         */
        int size() const {
            return datos.size();
        }

        /**
         * @brief Contabiliza cuántos números de tlf tenemos asociados a un nombre.
         * @param nombre Nombre sobre el que queremos consultar.
         * @return Cantidad de teléfonos asociados al nombre.
         * @note Al ser map debe ser 0 o 1. Si fuese multimap, podría ser más de uno.
         */
        unsigned int contabiliza(const string & nombre) const{
            return datos.count(nombre);
        }

        /**
         * @brief Limpia la guía.
         */
        void clear(){
            datos.clear();
        }

        /**
         * @brief Unión de guías de teléfonos.
         * @param g Guía que se une a la original.
         * @return Nueva guía resultado de unir el objeto al que apunta this y g
         */
        Guia_Tlf operator+(const Guia_Tlf & g) const{
            Guia_Tlf res(*this);
            for(auto it = g.datos.begin(); it != g.datos.end(); ++it){
                res.insert(it->first, it->second);
            }

            return res;
        }

        /**
         * @brief Diferencia de guías de teléfonos.
         * @param g Guía a restar.
         * @return Nueva guía resultado de la diferencia del objeto al que apunta y this.
         */
        Guia_Tlf operator-(const Guia_Tlf & g) const{
            Guia_Tlf res(*this);
            
            for(auto it = g.datos.begin(); it != g.datos.end(); ++it){
                
                auto it_find = res.datos.find(it->first);
                if( it_find != res.datos.end()){
                    res.borrar(it->first);
                }
            }

            return res;
        }

        /**
         * @brief Obtiene una guía con los nombres previos a uno dado.
         * @param nombre Nombre delimitador.
         * @param tlf Teléfono asociado a \a nombre.
         * @return Nueva guía sin nombres mayores que \a nombre 
         * @note En este caso, no hemos incluido el dato que nos dan, ya que hablamos de nombres PREVIOS.
         * @note Si se quiere incluir dicho nombre, hay que cambiar el for para que se detenga al final, y un break después del insert si it == it_find
         */
        Guia_Tlf previos(const string & nombre, const string & tlf) const{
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
        Guia_Tlf inter(const Guia_Tlf & g) const{
            Guia_Tlf res;

            for(auto itG = g.datos.begin(); itG != g.datos.end(); ++itG){
                
                auto it = datos.find(itG->first);

                if(it != datos.end() && it->second == itG->second){
                    res.insert(it->first, it->second);
                }
            }

            return res;
        }

        /**
         * @brief Modificamos el teléfono asociado a un nombre.
         * @param nombre Nombre al que le vamos a cambiar el teléfono.
         * @param newtlf Nuevo teléfono para \a nombre
         */
        void modi(const string & nombre, const string & newtlf){
            auto it_find = datos.find(nombre);

            if(it_find != datos.end()){
                it_find->second = newtlf;
            }
        }

        /**
         * @brief Obtiene una guía con los nombres que comiencen por un string.
         * @param c String con el comienz de los nombres.
         * @return Nueva guía con los nombres que comienzan por c.
         * @note Recordar que la guía está ordenada por orden alfabético.
         */
        Guia_Tlf filtro(const string & c) const{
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
         */
        friend ostream & operator<<(ostream & os, const Guia_Tlf & g){
            for(auto it = g.datos.begin(); it != g.datos.end(); ++it){

                os << it->first << ": " << it->second << endl;
            }

            return os;
        }

        /**
         * @brief Lectura de la guía de teléfonos.
         * @param is Flujo de entrada. Es MODIFICADO.
         * @param g Guía de teléfonos. Es MODIFICADO.
         * @return Flujo de entrada.
         */
        friend istream & operator>>(istream & is, Guia_Tlf & g){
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
         * @brief Iterador para la clase Map.
         * @details Permite recorrer los elementos de la Guía de teléfonos.
         */
        class iterator{
            private:
                typename map<string,string>::iterator it;
                friend class Guia_Tlf; //friend para que pueda acceder al iterador desde la clase Guia_Tlf
            public:
                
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
        iterator begin(){
            iterator i;
            i.it = datos.begin();
            return i;
        }

        /**
         * @brief Inicializa un iterator al final de la guía.
         * @return Iterador a la pos posterior al último elemento del objeto de Guia_Tlf.
         */
        iterator end(){
            iterator i;
            i.it = datos.end();
            return i;
        }

}; // Fin de la clase Guia_Tlf

#endif