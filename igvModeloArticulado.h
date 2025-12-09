#ifndef IGVMODELOARTICULADO_H
#define IGVMODELOARTICULADO_H

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/glut.h>
#endif

#include "igvMallaTriangulos.h"

class igvModeloArticulado {
private:
    igvMallaTriangulos* cilindro;
    igvMallaTriangulos* esfera;
    igvMallaTriangulos* pinzaParte;

    // Ángulos del robot
    float anguloBase;
    float anguloHombro;
    float anguloCodo;
    float aperturaPinza;

    struct Dimensiones {
        float radioBase = 0.6f;
        float alturaBase = 0.3f;

        float alturaSoporte = 0.8f;
        float radioSoporte = 0.15f;

        float longitudBrazo1 = 2.2f;
        float radioBrazo1 = 0.12f;

        float longitudBrazo2 = 1.8f;
        float radioBrazo2 = 0.10f;

        float radioArticulacion = 0.18f;

        float longitudPinza = 1.5f;
        float grosorPinza = 0.08f;
        float separacionPinzaMax = 0.25f;
    } dim;

    void dibujarSoporteVertical();
    void dibujarBrazo1();
    void dibujarArticulacionHombro();
    void dibujarBrazo2();
    void dibujarArticulacionCodo();
    void dibujarPinza();

    void crearPrimitivas();

public:
    igvModeloArticulado();
    ~igvModeloArticulado();

    void visualizar();
    void cambiarModoSombreado();
    void cambiarUsoNormales();

    void rotarBase(float incremento);
    void rotarHombro(float incremento);
    void rotarCodo(float incremento);
    void abrirCerrarPinza(float incremento);

    void resetearPose();

    void dibujarParteSeleccion(int parte);

    void setAnguloBase(float angulo) { anguloBase = angulo; }
    void setAnguloHombro(float angulo) { anguloHombro = angulo; }
    void setAnguloCodo(float angulo) { anguloCodo = angulo; }
    void setAperturaPinza(float apertura) { aperturaPinza = apertura; }
};

#endif //IGVMODELOARTICULADO_H
