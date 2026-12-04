#ifndef MOTOR_FISICA_HPP
#define MOTOR_FISICA_HPP

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>
#include <iomanip>
#include <thread>
#include <chrono>
#include <fstream>
#include <string>
#include <ctime>
using namespace std;

namespace fisica {
//tipos de operaciones y guardado de datos
struct Vector2 {
    float x;
    float y;

    Vector2(float x = 0.0f, float y = 0.0f) : x(x), y(y) {}


    Vector2(const Vector2& otro) : x(otro.x), y(otro.y) {}
    Vector2 operator+(Vector2 o) const { return Vector2(x + o.x, y + o.y); }
    Vector2 operator-(Vector2 o) const { return Vector2(x - o.x, y - o.y); }
    Vector2 operator*(float s) const { return Vector2(x * s, y * s); }

    Vector2& operator+=(Vector2 o) {
        x += o.x;
        y += o.y;
        return *this;
    }

    Vector2& operator-=(Vector2 o) {
        x -= o.x;
        y -= o.y;
        return *this;
    }
    void setx(float x) { this->x = x; }
    void sety(float y) { this->y = y; }

    void getx(float x) { this->x = x; }
    void gety(float y) { this->y = y; }
};

float productoCruz(Vector2 a, Vector2 b) {
    return a.x * b.y - a.y * b.x;
}

 float productoPunto(Vector2 a, Vector2 b) {
    return a.x * b.x + a.y * b.y;
}

 Vector2 rotar(Vector2 v, float angulo) {
    const float c = cos(angulo);
    const float s = sin(angulo);
    return Vector2(c * v.x - s * v.y, s * v.x + c * v.y);
}

Vector2 velocidadPunto(Vector2 v, float w, Vector2 r) {
    return Vector2(v.x - w * r.y, v.y + w * r.x);
}


enum class Forma { Circulo, Caja };

struct Cuerpo {
    Forma forma;
    Vector2 posicion;
    Vector2 velocidad;
    Vector2 mitad_centro;
    float radio;
    float masa;
    float bota;


    float angulo = 0.0f;
    float velocidadAngular = 0.0f;
    float friccion = 0.5f;

    Cuerpo(Forma forma, Vector2 posicion, Vector2 mitad_centro,float radio, float masa, float bota)
        : forma(forma), 
        posicion(posicion), 
        mitad_centro(mitad_centro),
          radio(radio), 
          masa(masa), 
          bota(bota) 
          {}

    float masaInversa() const {
        if (masa > 0.0f) {
            return 1.0f / masa;
        }
        return 0.0f;
    }

    bool esEstatico() const { return masa == 0.0f; }


    float inerciaInversa() const {
        if (masa <= 0.0f) {
            return 0.0f;
        }
        if (forma == Forma::Circulo) {
            return 2.0f / (masa * radio * radio);
        }
        return 3.0f / (masa * (mitad_centro.x * mitad_centro.x + mitad_centro.y * mitad_centro.y));
    }
};

class Mundo {
private:
    struct Contacto {
        Vector2 normal;
        float penetracion;


        Vector2 puntos[2];
        float penetraciones[2];
        int cantidad = 0;
    };

    Vector2 gravedad_;
    vector<Cuerpo> cuerpos_;
    bool avanzarFallo_ = false;

    static void registrarError(const string& mensaje) {
        ofstream archivo("LOGS.txt", ios::app);
        if (!archivo) {
            return;
        }
        const time_t ahora = time(nullptr);
        char hora[32];
        strftime(hora, sizeof(hora), "%Y-%m-%d", localtime(&ahora));
        archivo << "[" << hora << "] " << mensaje << "\n";
    }

    void validarMaterial(float masa, float bota) {
        if ( masa < 0.0f) {
            throw invalid_argument("La masa no puede ser negativa.");
        }
        if (bota < 0.0f ) {
            throw invalid_argument("EL rebote tiene que ser positivo.");
        }
    }

    bool colisionCirculoCirculo(Cuerpo a, Cuerpo b,Contacto& toque) {

        const Vector2 diferencia = b.posicion - a.posicion;
        const float distanciaCuadrada = productoPunto(diferencia, diferencia);
        const float sumaRadios = a.radio + b.radio;
        
        if (distanciaCuadrada >= sumaRadios * sumaRadios) {
            return false;
        }

        if (distanciaCuadrada > 0.0000001f) {
            const float distancia = sqrt(distanciaCuadrada);
            toque.normal = diferencia * (1.0f / distancia);
            toque.penetracion = sumaRadios - distancia;
        } else {
            toque.normal = Vector2(1.0f, 0.0f);
            toque.penetracion = sumaRadios;
        }
        return true;
    }

    bool colisionCajaCaja(Cuerpo a, Cuerpo b, Contacto& toque) {


         float dx = b.posicion.x - a.posicion.x;
         float dy = b.posicion.y - a.posicion.y;
         float solapamientoX = a.mitad_centro.x + b.mitad_centro.x - abs(dx);
         float solapamientoY = a.mitad_centro.y + b.mitad_centro.y - abs(dy);

        if (solapamientoX <= 0.0f || solapamientoY <= 0.0f) {
            return false;
        }

        if (solapamientoX < solapamientoY) {
            float signo = 1.0f;
            if (dx < 0.0f) {
                signo = -1.0f;
            }
            toque.normal = Vector2(signo, 0.0f);
            toque.penetracion = solapamientoX;
        } else {
            float signo = 1.0f;
            if (dy < 0.0f) {
                signo = -1.0f;
            }
            toque.normal = Vector2(0.0f, signo);
            toque.penetracion = solapamientoY;
        }
        return true;
    }

     bool colisionCirculoCaja(Cuerpo circulo, Cuerpo caja, Contacto& toque) {


        const float izquierda = caja.posicion.x - caja.mitad_centro.x;
        const float derecha = caja.posicion.x + caja.mitad_centro.x;
        const float abajo = caja.posicion.y - caja.mitad_centro.y;
        const float arriba = caja.posicion.y + caja.mitad_centro.y;

        const Vector2 puntoMasCercano(max(izquierda, min(circulo.posicion.x, derecha)), max(abajo, min(circulo.posicion.y, arriba)));


        const Vector2 haciaCaja= puntoMasCercano - circulo.posicion; 
      
        const float distanciaCuadrada = productoPunto(haciaCaja, haciaCaja);
        if (distanciaCuadrada >= circulo.radio * circulo.radio) {
            return false;
        }

        if (distanciaCuadrada > 1.0e-8f) {
            const float distancia = sqrt(distanciaCuadrada);
            toque.normal = haciaCaja * (1.0f / distancia);
            toque.penetracion = circulo.radio - distancia;
        } else {
            // Centro del circulo dentro de la caja: salir por el lado mas cercano.
            float distanciaSalida = circulo.posicion.x - izquierda;
            toque.normal = Vector2(1.0f, 0.0f);

            if (derecha - circulo.posicion.x < distanciaSalida) {
                distanciaSalida = derecha - circulo.posicion.x;
                toque.normal = Vector2(-1.0f, 0.0f);
            }
            if (circulo.posicion.y - abajo < distanciaSalida) {
                distanciaSalida = circulo.posicion.y - abajo;
                toque.normal = Vector2(0.0f, 1.0f);
            }
            if (arriba - circulo.posicion.y < distanciaSalida) {
                distanciaSalida = arriba - circulo.posicion.y;
                toque.normal = Vector2(0.0f, -1.0f);
            }
            toque.penetracion = circulo.radio + distanciaSalida;
        }
        return true;
    }

    bool detectarColision(Cuerpo a, Cuerpo b, Contacto& contacto) {
        if (a.forma == Forma::Circulo && b.forma == Forma::Circulo) {
            return colisionCirculoCirculo(a, b, contacto);
        }
        if (a.forma == Forma::Caja && b.forma == Forma::Caja) {
            return colisionCajaCaja(a, b, contacto);
        }
        if (a.forma == Forma::Circulo) {
            return colisionCirculoCaja(a, b, contacto);
        }

        if (!colisionCirculoCaja(b, a, contacto)) {
            return false;
        }
        contacto.normal = contacto.normal * -1.0f;
        return true;
    }


    Vector2 ejeX(Cuerpo c) { return Vector2(cos(c.angulo), sin(c.angulo)); }
    Vector2 ejeY(Cuerpo c) { return Vector2(-sin(c.angulo), cos(c.angulo)); }

    // Mitad del ancho de la caja (rotada) medido a lo largo de una direccion.
    float extension(Cuerpo c, Vector2 dir) {
        return c.mitad_centro.x * abs(productoPunto(ejeX(c), dir)) +
               c.mitad_centro.y * abs(productoPunto(ejeY(c), dir));
    }

    // Recorta el segmento p0-p1 para que cumpla dot(p, dir) <= limite.
    bool recortar(Vector2& p0, Vector2& p1, Vector2 dir, float limite) {
        const float d0 = productoPunto(p0, dir) - limite;
        const float d1 = productoPunto(p1, dir) - limite;
        if (d0 > 0.0f && d1 > 0.0f) {
            return false;
        }
        if (d0 > 0.0f) {
            p0 = p0 + (p1 - p0) * (d0 / (d0 - d1));
        } else if (d1 > 0.0f) {
            p1 = p1 + (p0 - p1) * (d1 / (d1 - d0));
        }
        return true;
    }


    bool colisionCajaCajaRotada(Cuerpo a, Cuerpo b, Contacto& contacto) {
        const Vector2 ejes[4] = {ejeX(a), ejeY(a), ejeX(b), ejeY(b)};
        const Vector2 d = b.posicion - a.posicion;
        float mejor = 1.0e30f;
        Vector2 normal;
        int indice = 0;

        for (int i = 0; i < 4; ++i) {
            const float distancia = productoPunto(d, ejes[i]);
            const float solape = extension(a, ejes[i]) + extension(b, ejes[i]) - abs(distancia);
            if (solape <= 0.0f) {
                return false;
            }
            bool mejora = solape < mejor;
            if (i >= 2) {
                mejora = solape < mejor * 0.95f - 0.001f;
            }
            if (mejora) {
                mejor = solape;
                indice = i;
                normal = ejes[i];
                if (distancia < 0.0f) {
                    normal = ejes[i] * -1.0f;
                }
            }
        }
        contacto.normal = normal;

        Cuerpo ref = a;
        Cuerpo inc = b;
        Vector2 normalRef = normal;
        if (indice >= 2) {
            ref = b;
            inc = a;
            normalRef = normal * -1.0f;
        }

      
        const Vector2 ejesInc[2] = {ejeX(inc), ejeY(inc)};
        Vector2 m;
        float menor = 1.0e30f;
        for (int j = 0; j < 2; ++j) {
            Vector2 e = ejesInc[j];
            float p = productoPunto(e, normalRef);
            if (p > 0.0f) {
                e = e * -1.0f;
                p = -p;
            }
            if (p < menor) {
                menor = p;
                m = e;
            }
        }
        const Vector2 t(-m.y, m.x);
        const Vector2 centroInc = inc.posicion + m * extension(inc, m);
        const float mitad = extension(inc, t);
        Vector2 p0 = centroInc - t * mitad;
        Vector2 p1 = centroInc + t * mitad;

  
        const Vector2 tRef(-normalRef.y, normalRef.x);
        const float ancho = extension(ref, tRef);
        const float centroT = productoPunto(ref.posicion, tRef);
        if (!recortar(p0, p1, tRef, centroT + ancho)) {
            return false;
        }
        if (!recortar(p0, p1, tRef * -1.0f, -centroT + ancho)) {
            return false;
        }


        const Vector2 centroRef = ref.posicion + normalRef * extension(ref, normalRef);
        const float prof0 = -productoPunto(p0 - centroRef, normalRef);
        const float prof1 = -productoPunto(p1 - centroRef, normalRef);
        contacto.cantidad = 0;
        if (prof0 >= 0.0f) {
            contacto.puntos[contacto.cantidad] = p0;
            contacto.penetraciones[contacto.cantidad] = prof0;
            contacto.cantidad++;
        }
        if (prof1 >= 0.0f) {
            contacto.puntos[contacto.cantidad] = p1;
            contacto.penetraciones[contacto.cantidad] = prof1;
            contacto.cantidad++;
        }
        if (contacto.cantidad == 0) {
            contacto.puntos[0] = (p0 + p1) * 0.5f;
            contacto.penetraciones[0] = mejor;
            contacto.cantidad = 1;
        }

        contacto.penetracion = 0.0f;
        for (int k = 0; k < contacto.cantidad; ++k) {
            contacto.penetracion = max(contacto.penetracion, contacto.penetraciones[k]);
        }
        return true;
    }

    bool colisionCirculoCajaRotada(Cuerpo circulo, Cuerpo caja, Contacto& contacto) {
        const Vector2 local = rotar(circulo.posicion - caja.posicion, -caja.angulo);
        const float hx = caja.mitad_centro.x;
        const float hy = caja.mitad_centro.y;

        const Vector2 cercano(max(-hx, min(local.x, hx)), max(-hy, min(local.y, hy)));
        const Vector2 haciaCaja = cercano - local;
        const float distanciaCuadrada = productoPunto(haciaCaja, haciaCaja);
        if (distanciaCuadrada >= circulo.radio * circulo.radio) {
            return false;
        }

        Vector2 normalLocal;
        float penetracion;
        if (distanciaCuadrada > 1.0e-8f) {
            const float distancia = sqrt(distanciaCuadrada);
            normalLocal = haciaCaja * (1.0f / distancia);
            penetracion = circulo.radio - distancia;
        } else {
            float salida = local.x + hx;
            normalLocal = Vector2(1.0f, 0.0f);

            if (hx - local.x < salida) {
                salida = hx - local.x;
                normalLocal = Vector2(-1.0f, 0.0f);
            }
            if (local.y + hy < salida) {
                salida = local.y + hy;
                normalLocal = Vector2(0.0f, 1.0f);
            }
            if (hy - local.y < salida) {
                salida = hy - local.y;
                normalLocal = Vector2(0.0f, -1.0f);
            }
            penetracion = circulo.radio + salida;
        }

        contacto.normal = rotar(normalLocal, caja.angulo);
        contacto.penetracion = penetracion;
        contacto.puntos[0] = circulo.posicion + contacto.normal * circulo.radio;
        contacto.penetraciones[0] = penetracion;
        contacto.cantidad = 1;
        return true;
    }

    bool detectarContacto(Cuerpo a, Cuerpo b, Contacto& contacto) {
        if (a.forma == Forma::Circulo && b.forma == Forma::Circulo) {
            if (!colisionCirculoCirculo(a, b, contacto)) {
                return false;
            }
            contacto.puntos[0] = a.posicion + contacto.normal * a.radio;
            contacto.penetraciones[0] = contacto.penetracion;
            contacto.cantidad = 1;
            return true;
        }
        if (a.forma == Forma::Caja && b.forma == Forma::Caja) {
            return colisionCajaCajaRotada(a, b, contacto);
        }
        if (a.forma == Forma::Circulo) {
            return colisionCirculoCajaRotada(a, b, contacto);
        }

        if (!colisionCirculoCajaRotada(b, a, contacto)) {
            return false;
        }
        contacto.normal = contacto.normal * -1.0f;
        return true;
    }

    // calculo de impulso angular
    void aplicarImpulso(Cuerpo& a, Cuerpo& b, Vector2 ra, Vector2 rb, Vector2 impulso) {
        a.velocidad -= impulso * a.masaInversa();
        a.velocidadAngular -= a.inerciaInversa() * productoCruz(ra, impulso);
        b.velocidad += impulso * b.masaInversa();
        b.velocidadAngular += b.inerciaInversa() * productoCruz(rb, impulso);
    }

    // Impulso de choque 
    // con giro y con friccion.
    void aplicarImpulsos(Cuerpo& a, Cuerpo& b, Contacto toca) {
        const float invA = a.masaInversa();
        const float invB = b.masaInversa();
        const float iA = a.inerciaInversa();
        const float iB = b.inerciaInversa();
        const Vector2 tangente(-toca.normal.y, toca.normal.x);

        for (int k = 0; k < toca.cantidad; ++k) {
            const Vector2 ra = toca.puntos[k] - a.posicion;
            const Vector2 rb = toca.puntos[k] - b.posicion;

            Vector2 relativa = velocidadPunto(b.velocidad, b.velocidadAngular, rb) -
                               velocidadPunto(a.velocidad, a.velocidadAngular, ra);
            const float velocidadNormal = productoPunto(relativa, toca.normal);
            if (velocidadNormal >= 0.0f) {
                continue;
            }

            const float raN = productoCruz(ra, toca.normal);
            const float rbN = productoCruz(rb, toca.normal);
            const float masaEfectiva = invA + invB + raN * raN * iA + rbN * rbN * iB;
            const float rebote = min(a.bota, b.bota);
            const float impulso = -(1.0f + rebote) * velocidadNormal / masaEfectiva;
            aplicarImpulso(a, b, ra, rb, toca.normal * impulso);

            // Friccion: frena el deslizamiento y hace rodar o girar al rozar.
            relativa = velocidadPunto(b.velocidad, b.velocidadAngular, rb) -
                       velocidadPunto(a.velocidad, a.velocidadAngular, ra);
            const float raT = productoCruz(ra, tangente);
            const float rbT = productoCruz(rb, tangente);
            const float masaTangente = invA + invB + raT * raT * iA + rbT * rbT * iB;
            const float limite = sqrt(a.friccion * b.friccion) * impulso;
            const float impulsoT = max(-limite, min(-productoPunto(relativa, tangente) / masaTangente, limite));
            aplicarImpulso(a, b, ra, rb, tangente * impulsoT);
        }
    }


     void resolverColision(Cuerpo& a, Cuerpo& b) {
        const float invA = a.masaInversa();
        const float invB = b.masaInversa();
        const float sumaInversas = invA + invB;
        if (sumaInversas == 0.0f) {
            return;
        }

        Contacto toca;
        if (!detectarContacto(a, b, toca)) {   
            return;
        }

        
        /*
        const float velocidadNormal = productoPunto(b.velocidad - a.velocidad, toca.normal);
        if (velocidadNormal < 0.0f) {
            const float rebote = min(a.bota, b.bota);
            const float impulso = -(1.0f + rebote) * velocidadNormal / sumaInversas;
            const Vector2 vectorImpulso = toca.normal * impulso;
            a.velocidad -= vectorImpulso * invA;
            b.velocidad += vectorImpulso * invB;
       

        }
        */
        aplicarImpulsos(a, b, toca);


        // Correccion de posicion para evitar que los cuerpos se hundan.
        const float correccion =max(toca.penetracion - 0.001f, 0.0f) * 0.8f / sumaInversas;
        const Vector2 desplazamiento = toca.normal * correccion;
        a.posicion -= desplazamiento * invA;
        b.posicion += desplazamiento * invB;

           if(Forma::Caja == a.forma || Forma::Caja == b.forma){
            if(Forma::Caja == a.forma ){
                a.velocidad -= desplazamiento * invA*0.2f;
                if(Forma::Caja == b.forma){
                     b.velocidad -= desplazamiento * invB*0.2f;
                 }
            }
        }
    }

public:
    Mundo(Vector2 gravedad = Vector2(0.0f, -9.81f)) : gravedad_(gravedad) {}

    int agregarCirculo(Vector2 posicion, float radio, float masa,float bota) {
        try {
            if (!(radio > 0.0f)) {
                throw invalid_argument("El radio debe ser positivo.");
            }
            validarMaterial(masa, bota);
            cuerpos_.push_back(Cuerpo(Forma::Circulo, posicion, Vector2(),
                                      radio, masa, bota));
            return (int)cuerpos_.size() - 1;
        } catch (const exception& e) {
            registrarError(string("agregarCirculo: ") + e.what());
            return -1;
        }
    }

    int agregarCaja(Vector2 posicion, float semiancho, float semialto,float masa, float bota) {
        try {
            if (!(semiancho > 0.0f) || !(semialto > 0.0f)) {
                throw invalid_argument("Las dimensiones de la caja deben ser positivas.");
            }
            validarMaterial(masa, bota);

            cuerpos_.push_back(Cuerpo(Forma::Caja, posicion,Vector2(semiancho, semialto),0.0f, masa, bota));
            return (int)cuerpos_.size() - 1;
        } catch (const exception& e) {
            registrarError(string("agregarCaja: ") + e.what());
            return -1;
        }
    }

    void establecerVelocidad(int id, Vector2 velocidad) {
        try {
            Cuerpo& cuerpo = cuerpos_.at(id);
            if (cuerpo.esEstatico() && (velocidad.x != 0.0f || velocidad.y != 0.0f)) {
                throw invalid_argument("Un cuerpo estatico no puede tener velocidad.");
            }
            cuerpo.velocidad = velocidad;
        } catch (const exception& e) {
            registrarError(string("establecerVelocidad (id ") + to_string(id) + "): " + e.what());
        }
    }

    // rotacion
    void establecerAngulo(int id, float angulo) {
        try {
            cuerpos_.at(id).angulo = angulo;
        } catch (const exception& e) {
            registrarError(string("establecerAngulo (id ") + to_string(id) + "): " + e.what());
        }
    }

    void establecerVelocidadAngular(int id, float velocidadAngular) {
        try {
            Cuerpo& cuerpo = cuerpos_.at(id);
            if (cuerpo.esEstatico() && velocidadAngular != 0.0f) {
                throw invalid_argument("Un cuerpo estatico no puede girar.");
            }
            cuerpo.velocidadAngular = velocidadAngular;
        } catch (const exception& e) {
            registrarError(string("establecerVelocidadAngular (id ") + to_string(id) + "): " + e.what());
        }
    }

    vector<Cuerpo> cuerpos() const { return cuerpos_; }
//    velocidad/tiempo; m/s
    void avanzar(float dt) {
        try {
            avanzarPaso(dt);
            avanzarFallo_ = false;
        } catch (const exception& e) {
            if (!avanzarFallo_) {
                registrarError(string("avanzar: ") + e.what());
                avanzarFallo_ = true;
            }
        }
    }

private:
    void avanzarPaso(float dt) {
        if (!(dt > 0.0f)) {
            throw invalid_argument("El paso de simulacion debe ser positivo.");
        }

        for (int i = 0; i < (int)cuerpos_.size(); ++i) {
            Cuerpo& cuerpo = cuerpos_[i];
            if (cuerpo.esEstatico()) {
                continue;
            }
            cuerpo.velocidad += gravedad_ * dt;
            cuerpo.posicion += cuerpo.velocidad * dt;
            cuerpo.angulo += cuerpo.velocidadAngular * dt;   
        }

        for (int i= 0; i< 4;i++) {
            for (int j= 0; j < (int)cuerpos_.size();j++) {
                for (int k = j + 1; k < (int)cuerpos_.size(); k++) {
                    resolverColision(cuerpos_[j], cuerpos_[k]);

                }

                 std::this_thread::sleep_for(std::chrono::microseconds(5));
               // cout << setprecision(2)<< "Posicion del cuerpo "<<j-3<<": ("<<cuerpos_[j].posicion.x<<", "
                 //     <<cuerpos_[j].posicion.y<<")"<<endl;
                     
            
            }
                    
        }
    }
};

} 

#endif