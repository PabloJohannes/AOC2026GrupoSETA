/*Para la resolución de este ejercicio se ha hecho uso de la IA de la siguiente manera:
En mi portátil tengo instalada una IA local (Gemma 4 12B QAT) y los chats que he tenido 
con ella para hacer este Dia, los voy a copiar y pegar completos en un fichero dentro de 
Dia6 llamado "AIChats.txt".

Casi todo lo que he hecho nuevo para el Dia6 está en este fichero(Day6_Graph.cpp).
Las únicas excepciones son:

En HashTable.h:
    modificación del método insert, para que, cuando se intente meter un valor unido a 
    un key que ya existe, no de error y simplemente le sume al valor que ya está en la 
    tabla el valor que se está intentando añadir.

    y creación del método keys que devuelve un vector con todos los keys que tiene guardados

AVISO: Al ejecutar el ejecutable sacado de este código, con los inputs grandes, se notará que tarda su tiempo
en ejecutarse. Pero esto se debe al hecho de haber usado HashTable en vez de unordered_map.
Se podría hacer el cambio a unordered_map, pero ya que se ha hecho con el HashTable y las ineficiencias no vienen
realmente del código este, se ha visto adecuado dejar las cosas como están ahora mismo.
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <queue>
#include <unordered_set>
#include "HashTable.h"

using namespace std;

struct Vecinos{
    vector<string> vv; //vector que contiene los vecinos, por tanto vector vecinos o en corto: vv.

    Vecinos(){}

    Vecinos operator+(const Vecinos &a){    //podría haberme ahorrado hacer el struct Vecinos y simplemente haber usado vectores directamente. Pero en el insert de HashTable quería usar el "+", que es más genérico y por es he hecho esto.
        vv.insert(vv.end(), a.vv.begin(), a.vv.end());  //meter en vv todos los elementos del otro vector (el atributo de a). (soy consciente de que si en los dos vectores (el que ya está asociado a key y el que se le está sumando), hay el mismo elemento, éste estará duplicado y puede conllevar a que en el BFS se llamen funciones iguales dos veces.)
        Vecinos vecinosRetornados;
        vecinosRetornados.vv = vv;
        return vecinosRetornados;
    }

    friend ostream& operator<<(ostream& out, const Vecinos& vecinos) {
    out << "[";
    for (int i = 0; i < vecinos.vv.size(); i++) {
        out << vecinos.vv[i];
        if (i < vecinos.vv.size() - 1) {
            out << ", ";
        }
    }
    out << "]";
    return out;
    }
};

void rellenarTabla(ifstream& archivo, HashTable<Vecinos>* tabla){
    string line; //Guardar la linea extraida del fichero para procesarla
    string iniID, conID; //Identificador de la luz descrita al inicio y sus possibles connexiones descritas en una fila del archivo
    //Porque las lineas están estructuradas así: iniID-conID,conID,... (puede haber 1-4 conID)
    while(getline(archivo, line)){
        replace(line.begin(), line.end(), ',', ' '); //He visto que mi compañero lo ha usado en el día 7 y me parece muy util y justo lo que necesitaba :)
        replace(line.begin(), line.end(), '-', ' ');
        stringstream ss(line);
        ss >> iniID;

        //este es el Vecinos que se le va a añadir a cada celda conectada (contiene un vector con el ID de la luz descrita al principio)
        Vecinos paraInsertarEnConID;
        vector<string> vectorInsercionConID({iniID});
        paraInsertarEnConID.vv = vectorInsercionConID;

        //en este vector se guardan los 1-4 IDs de las connexiones descritas después del "-"(los conID)
        vector<string> vectorInsercionIniID;
        while(ss >> conID){
            vectorInsercionIniID.push_back(conID);
            tabla->insert(conID, paraInsertarEnConID);
        }
        //este es el Vecinos que se le va a añadir a la celda descrita al inicio(contiene un vector con los ID de los conID(las luzes descritas después del "-"))
        Vecinos paraInsertarEnIniID;
        paraInsertarEnIniID.vv = vectorInsercionIniID;
        tabla->insert(iniID, paraInsertarEnIniID);
    }
}



int sumaDeDistanciasMinimas(string key, HashTable<Vecinos>* tabla){
    unordered_set<string> inQueue; //guarda los ID de las luces ya metidas en queue.
    queue<pair<string, int>> q;
    q.push({key, 0});
    inQueue.insert(key);
    string u; //para guardar  el ID del nodo (en este caso la luz) que se está procesando
    int dist; //para guardar la distancia de esta luz
    int suma = 0; //se le van sumando las distancias de las distintas luzes

    while(!q.empty()){
        u = q.front().first;
        dist = q.front().second;
        q.pop();
        suma += dist;
        Vecinos v = tabla->search(u);
        for(int i=0; i<v.vv.size(); i++){
            if(inQueue.find(v.vv[i]) == inQueue.end()){ 
                inQueue.insert(v.vv[i]); 
                q.push({v.vv[i], dist + 1});

            }
        }
    }
    return suma;
}


string encontrarLuzCentral(HashTable<Vecinos>* tabla){
    //Hacer BFS para cada elemento de la tabla, averiguar la suma de todas las distancias mínimas(en el grafo) a todos los demás elementos e ir guardando el elemento con el menor valor
    vector<string> keys = tabla->keys();
    int min = 999999999;    //recuerdo que la cifra mas grande con un int tenía 10 cifras, por eso pongo nueve nueves
    int temp; //para guardar la suma de las distancias mínimas de una luz a todas las demás luces
    string returnstring; //para guardar el ID de la luz central
    for(int i=0; i < keys.size(); i++){
        temp = sumaDeDistanciasMinimas(keys[i], tabla);
        if(temp < min){
            min = temp;
            returnstring = keys[i];
        }
    }
    return returnstring;
}



int main(int argc, char* argv[]){

    if (argc != 2) {//Controlamos que el usuario ejecute el programa de manera adecuada
        cout << "Uso: " << argv[0] << " <archivo_input>" << endl;
        return 1;
    }
    
    ifstream archivo(argv[1]);
    if (!archivo.is_open()) {
        cerr << "No se pudo abrir el archivo" << endl;
        return 1;
    }

    HashTable<Vecinos>* tabla = new HashTable<Vecinos>(1999);//guarda en tabla el puntero al objeto de la clase HashTable, con tipo de dato "Vecinos". (para cada luz(su nombre es su llave) se le guardan los nombres de sus vecinos). Tamaño 1999, porque es un número primo y mas o menos del tamaño que yo quería

    rellenarTabla(archivo, tabla);
  
    string luzCentral = encontrarLuzCentral(tabla);

    cout << "El identificador de la luz que está exáctamente en el centro es: " << luzCentral <<endl; 

    delete tabla;

    return 0;
}

