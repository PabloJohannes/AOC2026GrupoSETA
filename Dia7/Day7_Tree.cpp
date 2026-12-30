/* En este código se ha hecho uso de la IA para la resolución de errores que daba el código en dos situaciones:
 El primero se debía a que una vez se creaban los nodos vacios para su posterior sustitución con la información
 correspondiente, no se actualizaba correctamente el puntero del nodo que lo apuntaba originalmente, por lo que
 el arbol no se unía.
 El segundo era un error de lectura en el archivo de "input" debido a que la lectura de las comas de separación
 no separaban la coma correctamente ya que en el archivo las X e Y están escritas como: X,Y y no como X, Y. Esto
 producía que ss >> a >> coma >> b se leyera como "a=a", "coma=,b" y "b=nada".

Para la resolución de estor problemas se adjuntaban imágenes de secciones concretas problemáticas del código y 
se le preguntaba a la IA el error adjuntándole además el código de error.

La pregunta(el prompt) que se le daba a la IA era: “El programa falla con el error (x), sospecho que se 
encuentra en esta sección”. De no encontrarse ahí la IA servía de guía hasta el verdadero problema, que a 
veces era la solución al problema previo resuelto por esta.
 */

#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <sstream>
#include <unistd.h>
#include <unordered_map>
#include <algorithm>
using namespace std;

// Estructura coordenada que permite un manejo más rapido de lñas posiciones con las sobrecargas de la suma y la división.
struct Coord{ 
    int cx;
    int cy;

    // Constructor de coordenadas a NULL
    Coord(int x = 0, int y = 0){ 
        cx = x;
        cy = y;
    }

    Coord operator+(const Coord &a){
        return Coord(cx + a.cx, cy+ a.cy);
    }

    Coord operator/(const int d){
        return Coord(cx/d, cy/d);
    }
};


// Estructura Nodo de árbol que permite crear los nodos que punten entre ellos y recuerden sus posiciones o distancias relativas.

struct TreeNode{
    string id;
    TreeNode *left;
    TreeNode *right;
    Coord pos;

    // Constructor de nodos que requiere como mínimo el nombre para su construcción.
    TreeNode(string name, TreeNode* dep1 = nullptr, TreeNode* dep2 = nullptr, Coord ubic = Coord()){
        id = name;
        left = dep1;
        right = dep2;
        pos = ubic;
    }
};

// Función que permite hacer la búsqueda en el arbol formado por la raiz "SHOVEL".
Coord posShovel(TreeNode* nodo){
    // Caso base, se salió del arbol, se retorna la coordenada vacía
    if(nodo == nullptr){ 
        return Coord();
    }
    // Se ejecuta el recorrido en pos-orden del árbol.
    Coord l = posShovel(nodo->left);
    Coord r = posShovel(nodo->right);

    // Se trata de una hoja, se devuelve su posición sin modificar.
    if((nodo->left == nullptr) && (nodo->right == nullptr)){ 
        return nodo->pos;
    }
    // Se trata de una coordenada a distancia relativa de otra, se devuelve la posición de la coordenada de este nodo una vez calculada.
    if(nodo->right == nullptr){
        return nodo->pos + l; 
    }
    // Si no es lo anterior es un nodo dependiente de dos posiciones.
    return (l+r)/2;
}

// Función que permite la búsqueda y creación de nodos dentro del diccionario para ser modificados correspondientemente
TreeNode* getNode(unordered_map<string, TreeNode*>& d, const string& id) {
    auto it = d.find(id);
    if (it != d.end()) return it->second;
    return d[id] = new TreeNode(id);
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

    string line; // Almacena la línea.
    string token; // Almacena la palabra clave para la distinción de casos.
    string id; // Almacena el nombre del nodo.
    int val1; // Almacena distancia relativa o incremento sobre x.
    int val2; // Almacena ncremento sobre y.
    string dep1; // Almacena id del nodo que depende ya sea por distancia relativa o el primero de dos.
    string dep2; // Almacena id del segundo nodo.
    string coma; // Para ignorar palabras.
    unordered_map<string, TreeNode*> diccionario; // lugar donde se almacenan los nodos.

    //Rellenamos la tabla (que cuando hagamos el recorrido con posShovel() y se apunten los nodos, se convertirá en un árbol):

    while (getline(archivo, line)) {
        // Remplazamos las comas de la línea por espacios, dado que parece que hay problemas en la lectura
        replace(line.begin(), line.end(), ',', ' ');   // De esta forma conseguimos que se vea así: "15597,19337" -> "15597 19337"
        stringstream ss(line);
        ss >> id >> coma >> token;
        // Buscamos el nodo dentro del diccionario el nodo, si existe lo devolvemos y si no creamos uno que guardamos y operamos con lo que devuelva
        TreeNode* node = getNode(diccionario, id);

        if(token == "at"){
            ss >> val1 >> val2;
            //Es hoja, por lo que le damos valores a sus posiciones
            node->pos = Coord(val1, val2); 
        }
        else if(token == "between"){
            ss >> dep1 >> coma >> dep2;
            // En este caso hay que enlazarlo a los dos nodos de los que depende, por lo que se sigue el mismo procedimiento de búsqueda
            node->left  = getNode(diccionario, dep1);
            node->right = getNode(diccionario, dep2);    
        }
        else {
            ss >> val2 >> coma >> dep1;
            // En este caso hay que enlazarlo al nodo del que depende, por lo que se sigue el mismo procedimiento de búsqueda y se ajusta su distancia relativa
            node->pos  = Coord(stoi(token), val2);
            node->left = getNode(diccionario, dep1);
        }
    }

    //Buscamos la pala:

    auto shovel = diccionario.find("SHOVEL");

    //Recorrido del arbol:

    Coord pala = posShovel(shovel->second);

    cout << "La pala se encuentra en las coordenadas X: " << pala.cx << " Y: " << pala.cy << endl;


    return 0;
}