#include "Formas.hpp"
#include <GLFW/glfw3.h>
using namespace std;


void Cuadrado::dibujar() const {
    const float m  = l / 2.0f;

    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx - m , cy - m );
        glVertex2f(cx + m , cy - m );
        glVertex2f(cx + m , cy + m );
        glVertex2f(cx - m , cy + m);
    glEnd();
}

void Triangulo::dibujar() const{
    float m = l / 2.0f;
         glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx + m, cy + m);
        glVertex2f(cx - m, cy + m);
        glVertex2f(cx, cy + m);
    glEnd();
}
int sum = seg+1;

void Circulo::dibujar() const{
 glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy); // centro
        for (int i = 0; i <= seg; i++) {
            float angulo = 2.0f * PI * i/seg;
            glVertex2f(cx + l * cos(angulo), cy + l * sin(angulo));
        }
    glEnd();
}

