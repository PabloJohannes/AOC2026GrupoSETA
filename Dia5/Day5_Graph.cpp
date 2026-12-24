/*ejercicio de enfoque de grafos: dia 5

*/

#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include "GrafoBotones.h"

using namespace std;


// Quita los corchetes si vienen pegados, clasifica que tipo de boton es y devuelve el struct Boton que he creado en Boton.h con los datos necesarios
Boton parsearBoton(string token) {
    if (!token.empty() && token.front() == '[') token.erase(0, 1); // la IA ayudo con la sintaxis exacta para eliminar los corchetes
    if (!token.empty() && token.back() == ']') token.pop_back();

    Boton b;
    if (token == "oct") {
        b.tipo = TipoBoton::OCT;
    } else if (token == "bksp") {
        b.tipo = TipoBoton::BKSP;
    } else if (!token.empty() && token[0] == '*') {
        b.tipo = TipoBoton::MUL;
        b.valorNum = stoll(token.substr(1));
    } else if (!token.empty() && token[0] == '/') {
        b.tipo = TipoBoton::DIV;
        b.valorNum = stoll(token.substr(1));
    } else if (token.find("->") != string::npos) {
        size_t pos = token.find("->"); // la IA ayudo resaltando la existencia de .find(). Al leer las especificaciones de find en https://cplusplus.com/reference/string/string/find/ he visto que el tipo de dato que devuelve es size_t
        b.tipo = TipoBoton::REPLACE;
        b.strA = token.substr(0, pos);
        b.strB = token.substr(pos + 2);
    } else {
        b.tipo = TipoBoton::APPEND;
        b.strA = token;
    }
    return b;
}


int main(int argc, char* argv[]) {

    if (argc != 2) {//Controlamos que el usuario ejecute el programa de manera adecuada
        cout << "Uso: " << argv[0] << " <archivo_input>" << endl;
        return 1;
    }

    ifstream fin(argv[1]); // abre el input
    if (!fin.is_open()) {
        cerr << "No se pudo abrir el archivo" << endl;
        return 1;
    }

    GrafoBotones grafo;
    string token;
    while (fin >> token) {
        grafo.agregarBoton(parsearBoton(token)); // se guardan los botones en el grafo
    }

    constexpr int MAX_PROFUNDIDAD = 3; // limitamos la profundidad segun el enunciado
    constexpr long long NODO_INICIAL = 0;

    unordered_map<long long, int> dist = grafo.bfs(NODO_INICIAL, MAX_PROFUNDIDAD);

    long long sumaTotal = 0;
    for (const auto& par : dist) {
        sumaTotal += par.first;
    }

    cout << "Cantidad de numeros distintos: " << dist.size() << endl;
    cout << "Suma total: " << sumaTotal << endl;

    return 0;
}
