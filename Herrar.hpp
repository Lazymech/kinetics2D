
#ifndef HERRAR_HPP
#define HERRAR_HPP

#include <functional>
#include <GLFW/glfw3.h>

class Boton {
public:
    float cx, cy, ancho, alto;
    bool hover = false;
    bool apretado = false;
    bool mouseAntes = false;


    Boton(float x, float y, float ancho, float alto, bool apretado);
    bool mouse(GLFWwindow* window, int button, int action, int mods) {
        if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
            apretado = true;
            return true;
        }
        if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {
            apretado = false;
            return true;
        }
        return false;
    }

    void dibujar() const;
};


#endif

/*
void responsivo(GLFWwindow *, int ancho, int alto)
{
    glViewport(0, 0, ancho, alto);
    if (ancho <= 0 || alto <= 0)
        return;

    const float aspecto = static_cast<float>(ancho) / alto;
    limiteX = aspecto >= 1.0f ? aspecto : 1.0f;
    limiteY = aspecto >= 1.0f ? 1.0f : 1.0f / aspecto;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-limiteX, limiteX, -limiteY, limiteY, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

*/