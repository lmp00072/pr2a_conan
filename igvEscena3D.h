#ifndef __IGVESCENA3D
#define __IGVESCENA3D

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else

#include <GL/glut.h>

#endif // defined(__APPLE__) && defined(__MACH__)

#include <iostream>
#include "igvModeloArticulado.h"
#include "igvFuenteLuz.h"      // ⬅️ NUEVO
#include "igvMaterial.h"       // ⬅️ NUEVO
#include "igvTextura.h"        // ⬅️ NUEVO

/**
 * Los objetos de esta clase representan escenas 3D para su visualizaci�n
 */
class igvEscena3D
{
private:
    // Atributos
    bool ejes = true; ///< Indica si hay que dibujar los _ejes coordenados o no

    igvModeloArticulado *robot = nullptr;      ///< Brazo robótico articulado

    int parte_resaltada = 0;  ///< Parte que se resalta visualmente (0=ninguna)

    // Atributos para animación automática
    bool animacion_activa = false;        ///< Indica si la animación está activa
    float tiempo_animacion = 0.0f;        ///< Contador de tiempo para la animación

    // Atributos para cámara orbital
    bool camara_orbital_activa = false;   ///< Indica si la cámara orbital está activa
    float angulo_camara = 0.0f;           ///< Ángulo actual de la cámara alrededor del robot

    // Transformaciones geométricas del robot completo
    float traslacion_x = 0.0f;     ///< Traslación en X del robot
    float traslacion_y = 0.0f;     ///< Traslación en Y del robot
    float traslacion_z = 0.0f;     ///< Traslación en Z del robot
    float rotacion_global = 0.0f;  ///< Rotación global del robot en Y
    float escala_global = 1.0f;    ///< Escala global del robot

    // ⬅️ NUEVO: Práctica 3 - Iluminación y texturas
    igvFuenteLuz *luz_puntual = nullptr;     // Luz posicional
    igvFuenteLuz *luz_foco = nullptr;        // Spotlight
    igvMaterial *material_suelo = nullptr;   // Material del suelo
    igvTextura *textura_suelo = nullptr;     // Textura del suelo

    // ⬅️ NUEVO: Apartado D - Propiedades del material controlables
    float material_difuso_R = 0.5f;      // Componente roja del difuso [0, 1]
    float material_especular_R = 0.5f;   // Componente roja del especular [0, 1]
    float material_phong = 120.0f;       // Exponente de Phong [0, 128]

    // Materiales predefinidos para el suelo
    igvMaterial* material_rojo;     // Plástico brillante rojo
    igvMaterial* material_verde;    // Metal mate verde
    igvMaterial* material_azul;     // Goma/caucho azul

    int material_actual;  // Índice del material activo (0=rojo, 1=verde, 2=azul)

    // Texturas predefinidas para el suelo
    igvTextura* textura_map;        // Textura desde archivo map.png
    igvTextura* textura_ajedrez;    // Tablero de ajedrez generado
    igvTextura* textura_extra;      // Tercera textura desde archivo

    int textura_actual;     // Índice de textura activa (0=sin textura, 1=map, 2=ajedrez, 3=extra)
    bool textura_activada;  // Si las texturas están activadas o no

public:
    // Constructores por defecto y destructor
    igvEscena3D();
    ~igvEscena3D();

    // M�todos
    // m�todo con las llamadas OpenGL para visualizar la escena
    void visualizar();
    void visualizar_seleccion();  // para el buffer de color

    bool get_ejes();

    void set_ejes(bool _ejes);

    // Métodos para control de sombreado y normales
    void cambiar_normales();
    void cambiar_visualizacion();

    // Métodos para controlar el robot
    void rotar_base(float incremento);
    void rotar_hombro(float incremento);
    void rotar_codo(float incremento);
    void abrir_pinza(float incremento);
    void resetear_robot();

    // Métodos para selección
    void set_parte_resaltada(int parte) { parte_resaltada = parte; }
    int get_parte_resaltada() const { return parte_resaltada; }

    // Métodos para animación
    void activar_desactivar_animacion();
    void animar();
    bool get_animacion_activa() const { return animacion_activa; }

    // Métodos para cámara orbital
    void activar_desactivar_camara_orbital();
    bool get_camara_orbital_activa() const { return camara_orbital_activa; }
    float get_angulo_camara() const { return angulo_camara; }
    void actualizar_camara_orbital();

    // Métodos para transformaciones geométricas
    void trasladar_robot(float dx, float dy, float dz);
    void rotar_robot_global(float angulo);
    void escalar_robot(float factor);
    void resetear_transformaciones();

    // ⬅️ NUEVO: Métodos Práctica 3
    igvFuenteLuz* getLuzFoco() { return luz_foco; }
    igvMaterial* getMaterialSuelo() { return material_suelo; }

    // ⬅️ NUEVO: Método para mover el foco
    void mover_foco(float dx, float dy, float dz);

    // ⬅️ NUEVO: Métodos para control del material (Apartado D)
    void incrementar_difuso(float incremento);
    void incrementar_especular(float incremento);
    void incrementar_phong(float incremento);

    // Getters (opcional, para debug)
    float get_material_difuso_R() const { return material_difuso_R; }
    float get_material_especular_R() const { return material_especular_R; }
    float get_material_phong() const { return material_phong; }

    // Método para cambiar el material del suelo
    void cambiar_material_suelo(int tipo_material);

    // Métodos para gestionar texturas
    void cambiar_textura_suelo(int tipo_textura);
    void activar_desactivar_textura();

private:
    void pintar_ejes();

    // ⬅️ NUEVO: Métodos para el suelo
    void pintar_quad();                      // Quad simple (4 vértices)
    void pintar_quad(float div_x, float div_z);  // Malla de quads subdividida
};

#endif   // __IGVESCENA3D
