#ifndef BOTON_H
#define BOTON_H

#include <string>

using namespace std;

enum class TipoBoton { APPEND, MUL, DIV, REPLACE, OCT, BKSP };

struct Boton {
    TipoBoton tipo;
    long long valorNum = 0;
    string strA;
    string strB;
};

#endif