#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "HashTable.h"

using namespace std;

struct Vecinos{
    string v1;
    string v2;
    string v3;
    string v4;
};

void rellenarTabla(ifstream& archivo, HashTable<Vecinos>* tabla){
    string line; //Guardar la linea extraida del fichero para procesarla
    string iniID, conID; //Identificador de la luz descrita al inicio y sus possibles connexiones descritas en una fila del archivo
    //string basura; //string "basurero", para guardar lo que no se necesita
    int i = 0;
    while(getline(archivo, line) && (i<3)){
        replace(line.begin(), line.end(), ',', ' '); //He visto que mi compañero lo ha usado en el día 7 y me parece muy util y justo lo que necesitaba :)
        replace(line.begin(), line.end(), '-', ' ');
        stringstream ss(line);
        ss >> iniID;
        while(ss >> conID){
            cout << "hacer cosas con conID: " << conID << " y con iniID: " << iniID << endl; 
        }
        i++;
    }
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

    HashTable<Vecinos>* tabla = new HashTable<Vecinos>(100);//guarda en tabla el puntero al objeto de la clase HashTable, con tipo de dato "Vecinos". (para cada luz(su nombre es su llave) se le guardan los nombres de sus vecinos)

    rellenarTabla(archivo, tabla);

    //string luzCentral = encontrarLuzCentral(tabla)

    //cout << "El identificador de la luz que está exáctamente en el centro es: " << luzCentral <<endl; 

    delete tabla;

    return 0;
}