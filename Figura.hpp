#ifndef FIGURA
#define FIGURA

#include <iostream>
#include <GLFW/glfw3.h>
const double PI = 3.14159265358979;
const int seg = 32; // recorrido de sen y cos, en 2*pi/*32
class Figura
{
protected:
    float cx;
    float cy;
    float l;
    float primerX = cx + l;
    float segundoX = cx - l;
    float primerY = cy + l;
    float segundoY = cy - l;

public:
    Figura() {}
    Figura(float &x, float &y, float &lado) : cx(x), cy(y), l(lado) {}

    ~Figura() {}
    float getCx() const { return cx; }
    float getCy() const { return cy; }
    float getL() const { return l; }
    float getPrimerX() const { return primerX; }
    float getSegundoX() const { return segundoX; }
    float getPrimerY() const { return primerY; }
    float getSegundoY() const { return segundoY; }
    friend class boton;
protected:
    virtual void dibujar() const = 0;
   
};
#endif