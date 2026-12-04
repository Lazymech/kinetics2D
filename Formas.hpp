#ifndef FORMAS
#define FORMAS
#include <cmath>
#include "Figura.hpp"

using namespace std;
class Cuadrado : public Figura
{
public:
    Cuadrado(float x, float y, float l): Figura(x, y, l) {}
    ~Cuadrado() {};
    void dibujar() const override;

    void setX(float x) { cx = x; }
    void setY(float y) { cy = y; }
    void setL(float lado) { l = lado; }
};

class Triangulo : public Figura
{

public:
    Triangulo(float x, float y, float l) : Figura(x, y, l) {}
    ~Triangulo() {};
    void dibujar() const override;
    void setX(float x) { cx = x; }
    void setY(float y) { cy = y; }
    void setL(float lado) { l = lado; }
};

class Circulo : public Figura
{
public:
    Circulo(float x, float y, float l)
        : Figura(x, y, l) {}
    ~Circulo() {};
    void dibujar() const override;
    void setX(float x) { cx = x; }
    void setY(float y) { cy = y; }
    void setL(float lado) { l = lado; }
};

#endif
