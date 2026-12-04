#include <GLFW/glfw3.h>
#include "Herrar.hpp"
#include <iostream>


//boton, no olvidar poner para el sandbox
Boton::Boton(float x, float y, float ancho, float alto, bool apretado)
    : cx(x), cy(y), ancho(ancho), alto(alto), apretado(apretado) {}



    
void Boton::dibujar() const {
    const float mitadAncho = ancho / 2.0f;
    const float mitadAlto = alto / 2.0f;

    if (apretado) {
        glColor3f(0.25f, 0.25f, 0.30f);
    } else if (hover) {
        glColor3f(0.55f, 0.55f, 0.65f);
    } else {
        glColor3f(0.40f, 0.40f, 0.48f);
    }

    glBegin(GL_QUADS);
        glVertex2f(cx - mitadAncho, cy - mitadAlto);
        glVertex2f(cx + mitadAncho, cy - mitadAlto);
        glVertex2f(cx + mitadAncho, cy + mitadAlto);
        glVertex2f(cx - mitadAncho, cy + mitadAlto);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(cx - mitadAncho, cy - mitadAlto);
        glVertex2f(cx + mitadAncho, cy - mitadAlto);
        glVertex2f(cx + mitadAncho, cy + mitadAlto);
        glVertex2f(cx - mitadAncho, cy + mitadAlto);
    glEnd();
}


