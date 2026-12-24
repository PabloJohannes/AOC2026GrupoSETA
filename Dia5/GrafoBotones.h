#ifndef GRAFOBOTONES_H
#define GRAFOBOTONES_H

#include <vector>
#include <queue>
#include <unordered_map>
#include <string>
#include <sstream>
#include <cstddef>
#include "Boton.h"

using namespace std;

class GrafoBotones {
private:
    vector<Boton> botones;

    // Funcion de transicion del grafo: dado el nodo actual y un boton, calcula el valor del siguiente nodo
    static long long aplicarBoton(long long actual, const Boton& b) {
        switch (b.tipo) {
            case TipoBoton::APPEND: {
                if (actual == 0) return stoll(b.strA);
                return stoll(to_string(actual) + b.strA);
            }
            case TipoBoton::MUL:
                return actual * b.valorNum;

            case TipoBoton::DIV:
                // por si acaso en algun input raro viene un 0 para que no explote
                return (b.valorNum == 0) ? actual : actual / b.valorNum; // operadior terciario usado :D

            case TipoBoton::REPLACE: {
                string s = to_string(actual);
                if (b.strA.empty()) return actual; // Evita bucle infinito si strA esta vacio, adicionde de la IA

                string resultado;
                resultado.reserve(s.size());
                size_t i = 0;
                while (i < s.size()) {
                    if (s.compare(i, b.strA.size(), b.strA) == 0) {
                        resultado += b.strB;
                        i += b.strA.size();
                    } else {
                        resultado.push_back(s[i]);
                        ++i;
                    }
                }
                return resultado.empty() ? 0 : stoll(resultado);
            }
            case TipoBoton::OCT: {
                stringstream ss;
                ss << oct << actual; // interpreta el decimal como octal
                return stoll(ss.str());
            }
            case TipoBoton::BKSP:
                return actual / 10;
        }
        return actual;
    }

public:
    void agregarBoton(const Boton& b) {
        botones.push_back(b);
    }

    unordered_map<long long, int> bfs(long long inicio, int maxProfundidad) const {
        // dist[nodo] actua como conjunto de visitados y guarda la distancia minima desde inicio.
        unordered_map<long long, int> dist;
        queue<long long> cola;

        dist[inicio] = 0;
        cola.push(inicio);

        // Recorrido tipo BFS, grafos
        while (!cola.empty()) {
            long long actual = cola.front();
            cola.pop();

            int d = dist[actual];
            if (d == maxProfundidad) continue; // si alcanzamos el limite de profundidad paramos

            for (const Boton& b : botones) {
                long long siguiente = aplicarBoton(actual, b);

                if (dist.find(siguiente) == dist.end()) {
                    dist[siguiente] = d + 1;
                    cola.push(siguiente);
                }
            }
        }
        return dist;
    }
};



#endif