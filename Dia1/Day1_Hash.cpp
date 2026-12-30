/* En este código se ha hecho uso de la IA para la resolución de errores que daba el código
 en relación a accesos a memoria no autorizados. Estos se debían a que se adaptó de forma errónea 
 el paso a usar la clase HashTable desde map y se hacían operaciones que no estaban soportadas por la clase.

Para la resolución de estos problemas se adjuntaban imágenes de secciones concretas problemáticas del 
código y se le preguntaba a la IA el error adjuntándole además el código de error.

La pregunta(el prompt) que se le dio a la IA fue: “El programa me da el error (x), que más de una vez ha 
resultado ser un acceso a la memoria no permitido, ayúdame a encontrar de dónde sale"

 Conviene revisar el archivo HashTable.h ya que incluye más información sobre la clase. Para
 este ejercicio se han implementado dos nuevas funciones que ayudan a sacar los valores máximos
 y mínimos:
    bool maxEntry(std::string& maxKey, V& maxVal) {
    	bool found = false;
    	for (int i = 0; i < max; i++) {
        	for (int j = 0; j < table[i].size(); j++) {
            	TableEntry<V> e = table[i].get(j);
            	if (!found || e.value > maxVal) {
                	maxKey = e.key;
                	maxVal = e.value;
                	found = true;
            	}
        	}
    	}
    	return found;
	}

	bool minEntry(std::string& minKey, V& minVal) {
    	bool found = false;
		for (int i = 0; i < max; i++) {
   	    	for (int j = 0; j < table[i].size(); j++) {
    	        TableEntry<V> e = table[i].get(j);
    	        if (!found || e.value < minVal) {   // < en lugar de >
    	            minKey = e.key;
    	            minVal = e.value;
    	            found = true;
    	        }
    	    }
    	}
    	return found;
	}
 */


#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <unistd.h>
#include "Dict.h"
#include "HashTable.h"
#include "TableEntry.h"
#include "Node.h"
#include "List.h"
#include "ListLinked.h"

using namespace std;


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
    int id; // Identificador de un número repetible.
    int maxid = 0; // Variable para almacenar el número más repetido.
    int maxidrep = 0; // Variable para almacenar el número de veces que ha sido repetido el número más repetido.
    long long mult = 1; // Variable para poder realizar la multiplicación de los números más repetidos.
    int veces; // Variable que permite manipular en la tabla hash la cantidad de veces que aparece el número en el input.
    HashTable<int> dict = HashTable<int>(27); // Tabla Hash creada para manipular todos los ID que aparezcan

    while (archivo >> id) { // Para cada entrada
        string key = to_string(id);
        // ¿Está en la tabla?
        try {
            // existe: se extrae de la tabla y se suma 1 las apariciones.
            veces = dict.remove(key) + 1;
        } catch (const std::runtime_error&) {
            // no existía: primera aparición
            veces = 1;                      
        }
        dict.insert(key, veces); // Se inserta en la tabla
    }

    cout << dict << endl;

    for (int i = 0; i < 3; i++) {
        string key;

        // Se llama a la función booleana implementada para recibir por referencia los parámetros y modificar maxidrep.
        if (!dict.maxEntry(key, maxidrep)) {
            cerr << "No hay suficientes ids distintos" << endl;
            return 1; // Acaba el main
        } 

        // Se pasa el identificador a un entero
        maxid = stoi(key);
        cout << "La de id más repetida tiene: " << maxidrep << endl;
        mult = mult * maxid;
        // Tras guardar el número en la multiplicación, se elimina de la tabla
        dict.remove(key);
    }
    cout << "La multiplicación de id da: " << mult << endl;

    return 0;
}