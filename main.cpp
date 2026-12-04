// Ventana sencilla con OpenGL (GLFW) que dibuja cuerpos con rotacion
#include <GLFW/glfw3.h>
#include "DFormas.cpp"
#include "MotorFisica.hpp"
#include <algorithm>
#include <chrono>
#include "Herrar.cpp"

float limiteX = 8.0f;
float limiteY = 6.0f;




void ajustarVista(GLFWwindow *, int ancho, int alto)
{
    glViewport(0, 0, ancho, alto);
    if (ancho <= 0 || alto <= 0)
        return;

    const float aspecto = static_cast<float>(ancho) / static_cast<float>(alto);
    limiteX = 8.0f;
    limiteY = 8.0f/ aspecto;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-limiteX, limiteX, -limiteY, limiteY, -8.0, 8.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main()
{
    //aspecto de 4:3
    int W = 2200;
    int H = 1650;

    if (!glfwInit())
        return -1;

    GLFWwindow *ventana = glfwCreateWindow(W , H , "Prueba", nullptr, nullptr);
    if (!ventana)
    {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(ventana);
    glfwSwapInterval(1);
    glfwSetFramebufferSizeCallback(ventana, ajustarVista);

    glfwGetFramebufferSize(ventana, &W, &H);
    ajustarVista(ventana, W, H);

    fisica::Mundo mundo;

    //limites del mundo en formas de cajas

    mundo.agregarCaja(fisica::Vector2(0.0f, -5.7f), 7.5f, 0.1f, 0.0f, 0.35f);
    mundo.agregarCaja(fisica::Vector2(-7.75f, 0.0f), 0.1f, 5.7f, 0.0f, 0.35f);
    mundo.agregarCaja(fisica::Vector2(7.75f, 0.0f), 0.1f, 5.7f, 0.0f, 0.35f);

   //cosas por hay

  for(int i = 0; i < 10; i++) {
    for(int j = 0; j < 10; j++) {  
        auto f = mundo.agregarCaja(fisica::Vector2(-5.5f + i * 1.0f , 0.0f + j * 1.0f), 0.5,0.5,20.0f, 1.0f);


   }

   Boton b(0.0f, 0.0f, 1.0f, 0.5f, false);

 


    auto a = mundo.agregarCirculo(fisica::Vector2(0.0f,5.5f ), 1.0,25.0f ,6.0f);
    mundo.establecerVelocidadAngular(a, 100.0f);
   

    const float pasoFijo = 1.0f / 144.0f;
    float acumulador = 0.0f;
    chrono::steady_clock::time_point ultimoTiempo =chrono::steady_clock::now();
//ciclo principal, dibujado y eso
    while (!glfwWindowShouldClose(ventana))
    {
        glfwPollEvents();
        const chrono::steady_clock::time_point ahora = chrono::steady_clock::now();
        const float tiempoTranscurrido = chrono::duration<float>(ahora - ultimoTiempo).count();
        ultimoTiempo = ahora;
        acumulador += min(tiempoTranscurrido, 2.0f);

        while (acumulador >= pasoFijo)
        {
            mundo.avanzar(pasoFijo);
            acumulador -= pasoFijo;
        }

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glClearColor(52.0f / 255.0f, 75.0f / 255.0f, 79.0f / 255.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        const vector<fisica::Cuerpo> cuerpos = mundo.cuerpos();
        for (int i = 0; i < (int)cuerpos.size(); ++i)
        {
            const fisica::Cuerpo& cuerpo = cuerpos[i];
            if (cuerpo.esEstatico())
                glColor4f(0.35f, 0.40f, 0.45f, 1.0f);
            else if (cuerpo.forma == fisica::Forma::Circulo)
                glColor4f(1.0f, 0.15f, 0.10f, 0.9f);
            else
                glColor4f(1.0f, 0.65f, 0.10f, 0.9f);

            
            glPushMatrix();
            glTranslatef(cuerpo.posicion.x, cuerpo.posicion.y, 0.0f);
            glRotatef(cuerpo.angulo * 180.0f / 3.14159265f, 0.0f, 0.0f, 1.0f);

            if (cuerpo.forma == fisica::Forma::Circulo)
            {
                Circulo circulo(0.0f, 0.0f, cuerpo.radio);
                circulo.dibujar();

                
                glEnd();
            }
            else
            {
                const float mx = cuerpo.mitad_centro.x;
                const float my = cuerpo.mitad_centro.y;
                glBegin(GL_QUADS);
                    glVertex2f(-mx, -my);
                    glVertex2f( mx, -my);
                    glVertex2f( mx,  my);
                    glVertex2f(-mx,  my);
                glEnd();
            }
            glPopMatrix();
        }

       
        glfwSwapBuffers(ventana);

    }

    glfwDestroyWindow(ventana);
    glfwTerminate();
    return 0;
}