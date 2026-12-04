
/*
#include <cmath>
const double PI = 3.14159265358979;
// this_thread::sleep_for(chrono::seconds(1));
// Dibuja un cuadrado centrado en (cx, cy) con el lado indicado
void dibujarCuadrado(float cx, float cy, float lado) {
    float m = lado / 1.0f;
    float prom = (cx + cy) / 2.0f; // Promedio de las coordenadas para el color
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx + m, cy + m);
        glVertex2f(cx - m, cy + m);
        glVertex2f(cx - m, cy - m);
        glVertex2d(cx + m, cy - m);   
        
     
    glEnd();
}

void dibujarTriangulo(float cx, float cy, float lado) {
    float m = lado / 2.0f;
    float prom = (cx + cy) / 2.0f; // Promedio de las coordenadas para el color
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx + m, cy + m);
        glVertex2f(cx - m, cy + m);
        glVertex2f(cx  , (cy - m)/2.0f);   
        
     
    glEnd();
}

// Dibuja un círculo centrado en (cx, cy) con el radio indicado
void dibujarcirculo(float cx, float cy, float radio, int segmentos = 32) {
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy); // centro
        for (int i = 0; i <= segmentos; i++) {
            float angulo = 2.0f * PI * i/segmentos;
            glVertex2f(cx + radio * cos(angulo), cy + radio * sin(angulo));
        }
    glEnd();
}

*/