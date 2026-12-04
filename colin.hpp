#ifndef COLISIONES
#define COLISIONES
#include <algorithm>




class Hitbox{
        
    public:
        float primerX;
        float segundoX;
        float primerY;
        float segundoY;

        Hitbox(float pX, float sX, float pY, float sY) : primerX(pX), segundoX(sX), primerY(pY), segundoY(sY) {}

        bool colisiona(const Hitbox &otra) const {
            const float izquierda = std::min(primerX, segundoX);
            const float derecha = std::max(primerX, segundoX);
            const float abajo = std::min(primerY, segundoY);
            const float arriba = std::max(primerY, segundoY);
            const float otraIzquierda = std::min(otra.primerX, otra.segundoX);
            const float otraDerecha = std::max(otra.primerX, otra.segundoX);
            const float otraAbajo = std::min(otra.primerY, otra.segundoY);
            const float otraArriba = std::max(otra.primerY, otra.segundoY);

            return izquierda <= otraDerecha && derecha >= otraIzquierda &&
                   abajo <= otraArriba && arriba >= otraAbajo;
        }

};

#endif
