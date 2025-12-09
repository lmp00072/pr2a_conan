#include "igvModeloArticulado.h"
#include "igvCilindro.h"
#include "igvEsfera.h"
#include <cmath>

igvModeloArticulado::igvModeloArticulado() {
    anguloBase    = 0.0f;
    anguloHombro  = 0.0f;
    anguloCodo    = 0.0f;
    aperturaPinza = 0.0f;

    crearPrimitivas();
}

void igvModeloArticulado::crearPrimitivas() {
    cilindro   = new igvCilindro(1.0f, 1.0f, 30, 15);
    esfera     = new igvEsfera(1.0f, 25, 25);
    pinzaParte = new igvCilindro(1.0f, 0.4f, 20, 6);
}

igvModeloArticulado::~igvModeloArticulado() {
    delete cilindro;
    delete esfera;
    delete pinzaParte;
}

void igvModeloArticulado::dibujarSoporteVertical() {
    GLfloat color[] = {0.3f, 0.3f, 0.35f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color);
    glPushMatrix();
        glScalef(dim.radioSoporte * 1.4f, dim.alturaSoporte, dim.radioSoporte * 1.4f);
        cilindro->visualizar();
    glPopMatrix();
}

void igvModeloArticulado::dibujarBrazo1() {
    GLfloat color[] = {0.9f, 0.3f, 0.1f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color);
    glPushMatrix();
        glTranslatef(0, dim.alturaSoporte, 0);
        glRotatef(anguloHombro, 0, 0, 1);
        glScalef(dim.radioBrazo1, dim.longitudBrazo1, dim.radioBrazo1);
        cilindro->visualizar();
    glPopMatrix();
}

void igvModeloArticulado::dibujarArticulacionHombro() {
    GLfloat color[] = {0.15f, 0.15f, 0.2f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color);
    glPushMatrix();
        glTranslatef(0, dim.alturaSoporte, 0);
        glRotatef(anguloHombro, 0, 0, 1);
        glTranslatef(0, dim.longitudBrazo1, 0);
        glScalef(dim.radioArticulacion, dim.radioArticulacion, dim.radioArticulacion);
        esfera->visualizar();
    glPopMatrix();
}

void igvModeloArticulado::dibujarBrazo2() {
    GLfloat color[] = {0.9f, 0.3f, 0.1f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color);
    glPushMatrix();
        glTranslatef(0, dim.alturaSoporte, 0);
        glRotatef(anguloHombro, 0, 0, 1);
        glTranslatef(0, dim.longitudBrazo1, 0);
        glRotatef(anguloCodo, 0, 0, 1);
        glScalef(dim.radioBrazo2, dim.longitudBrazo2, dim.radioBrazo2);
        cilindro->visualizar();
    glPopMatrix();
}

void igvModeloArticulado::dibujarArticulacionCodo() {
    GLfloat color[] = {0.15f, 0.15f, 0.2f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color);
    glPushMatrix();
        glTranslatef(0, dim.alturaSoporte, 0);
        glRotatef(anguloHombro, 0, 0, 1);
        glTranslatef(0, dim.longitudBrazo1, 0);
        glRotatef(anguloCodo, 0, 0, 1);
        glTranslatef(0, dim.longitudBrazo2, 0);
        glScalef(dim.radioArticulacion * 0.9f, dim.radioArticulacion * 0.9f, dim.radioArticulacion * 0.9f);
        esfera->visualizar();
    glPopMatrix();
}

void igvModeloArticulado::dibujarPinza() {
    GLfloat color[] = {0.7f, 0.7f, 0.75f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color);

    float sep = aperturaPinza;
    float offsetBase = dim.grosorPinza * 2.5f;   // separación fija en X

    glPushMatrix();
    glTranslatef(0, dim.alturaSoporte, 0);
    glRotatef(anguloHombro, 0, 0, 1);
    glTranslatef(0, dim.longitudBrazo1, 0);
    glRotatef(anguloCodo, 0, 0, 1);
    glTranslatef(0, dim.longitudBrazo2, 0);

    // --- Pinza derecha ---
    glPushMatrix();
    glTranslatef(offsetBase + sep / 2, 0, 0);
    glRotatef(90.0f, 0, 1, 0);
    glScalef(dim.grosorPinza * 0.3f, dim.longitudPinza, dim.grosorPinza * 2.5f);
    pinzaParte->visualizar();
    glPopMatrix();

    // --- Pinza izquierda ---
    glPushMatrix();
    glTranslatef(-offsetBase - sep / 2, 0, 0);
    glRotatef(90.0f, 0, 1, 0);
    glScalef(dim.grosorPinza * 0.3f, dim.longitudPinza, dim.grosorPinza * 2.5f);
    pinzaParte->visualizar();
    glPopMatrix();

    glPopMatrix();
}


void igvModeloArticulado::visualizar() {
    glPushMatrix();
        glRotatef(anguloBase, 0, 1, 0);
        dibujarSoporteVertical();
        dibujarBrazo1();
        dibujarArticulacionHombro();
        dibujarBrazo2();
        dibujarArticulacionCodo();
        dibujarPinza();
    glPopMatrix();
}

// MÉTODOS DE CONTROL CON LÍMITES REALISTAS
void igvModeloArticulado::rotarBase(float incremento) {
    anguloBase += incremento;
    while (anguloBase >= 360.0f) anguloBase -= 360.0f;
    while (anguloBase < 0.0f)    anguloBase += 360.0f;
}

void igvModeloArticulado::rotarHombro(float incremento) {
    anguloHombro += incremento;
    if (anguloHombro > 60.0f)  anguloHombro = 60.0f;
    if (anguloHombro < -60.0f)  anguloHombro = -60.0f;
}

void igvModeloArticulado::rotarCodo(float incremento) {
    anguloCodo += incremento;
    if (anguloCodo > 30.0f)    anguloCodo = 30.0f;
    if (anguloCodo < -30.0f)  anguloCodo = -30.0f;
}

void igvModeloArticulado::abrirCerrarPinza(float incremento) {
    aperturaPinza += incremento;
    if (aperturaPinza > dim.separacionPinzaMax) aperturaPinza = dim.separacionPinzaMax;
    if (aperturaPinza < 0.0f) aperturaPinza = 0.0f;
}

void igvModeloArticulado::resetearPose() {
    anguloBase    = 0.0f;
    anguloHombro  = 0.0f;
    anguloCodo    = 0.0f;
    aperturaPinza = 0.0f;
}

void igvModeloArticulado::cambiarModoSombreado() {
    cilindro->cambiarvis();
    esfera->cambiarvis();
    pinzaParte->cambiarvis();
}

void igvModeloArticulado::cambiarUsoNormales() {
    cilindro->cambiarnormales();
    esfera->cambiarnormales();
    pinzaParte->cambiarnormales();
}

/**
 * Dibuja solo una parte específica del robot (para selección)
 */
void igvModeloArticulado::dibujarParteSeleccion(int parte)
{
   glPushMatrix();
   glRotatef(anguloBase, 0, 1, 0);

   switch(parte)
   {
      case 1: // Base + soporte
         dibujarSoporteVertical();
         break;

      case 2: // Brazo 1 + articulación hombro
         glTranslatef(0, dim.alturaSoporte, 0);
         glRotatef(anguloHombro, 0, 0, 1);
         glPushMatrix();
            glScalef(dim.radioBrazo1, dim.longitudBrazo1, dim.radioBrazo1);
            cilindro->visualizar();
         glPopMatrix();
         glTranslatef(0, dim.longitudBrazo1, 0);
         glPushMatrix();
            glScalef(dim.radioArticulacion, dim.radioArticulacion, dim.radioArticulacion);
            esfera->visualizar();
         glPopMatrix();
         break;

      case 3: // Brazo 2 + articulación codo
         glTranslatef(0, dim.alturaSoporte, 0);
         glRotatef(anguloHombro, 0, 0, 1);
         glTranslatef(0, dim.longitudBrazo1, 0);
         glRotatef(anguloCodo, 0, 0, 1);
         glPushMatrix();
            glScalef(dim.radioBrazo2, dim.longitudBrazo2, dim.radioBrazo2);
            cilindro->visualizar();
         glPopMatrix();
         glTranslatef(0, dim.longitudBrazo2, 0);
         glPushMatrix();
            glScalef(dim.radioArticulacion * 0.9f, dim.radioArticulacion * 0.9f, dim.radioArticulacion * 0.9f);
            esfera->visualizar();
         glPopMatrix();
         break;

      case 4: // Pinza
         {
            glTranslatef(0, dim.alturaSoporte, 0);
            glRotatef(anguloHombro, 0, 0, 1);
            glTranslatef(0, dim.longitudBrazo1, 0);
            glRotatef(anguloCodo, 0, 0, 1);
            glTranslatef(0, dim.longitudBrazo2, 0);

            float sep = aperturaPinza;
            float offsetBase = dim.grosorPinza * 2.5f;

            // Pinza derecha
            glPushMatrix();
               glTranslatef(offsetBase + sep / 2, 0, 0);
               glRotatef(90.0f, 0, 1, 0);
               glScalef(dim.grosorPinza * 0.3f, dim.longitudPinza, dim.grosorPinza * 2.5f);
               pinzaParte->visualizar();
            glPopMatrix();

            // Pinza izquierda
            glPushMatrix();
               glTranslatef(-offsetBase - sep / 2, 0, 0);
               glRotatef(90.0f, 0, 1, 0);
               glScalef(dim.grosorPinza * 0.3f, dim.longitudPinza, dim.grosorPinza * 2.5f);
               pinzaParte->visualizar();
            glPopMatrix();
         }
         break;
   }

   glPopMatrix();
}