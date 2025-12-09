#ifndef __IGVINTERFAZ
#define __IGVINTERFAZ

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else

#include <GL/glut.h>

#endif   // defined(__APPLE__) && defined(__MACH__)

#include <string>

#include "igvEscena3D.h"
#include "igvCamara.h"

// Modos de visualización
enum Modo
{
    IGV_VISUALIZAR,
    IGV_SELECCIONAR
};

// IDs para las opciones del menú
enum OpcionesMenu {
    MENU_EJES = 1,
    MENU_NORMALES,
    MENU_SOMBREADO,
    MENU_ANIMACION,
    MENU_CAMARA_ORBITAL,
    MENU_CAMBIAR_VISTA,
    MENU_VIEWPORTS,
    MENU_CAMBIAR_MODO,
    MENU_RESETEAR_TRANS,
    MENU_RESETEAR,
    // ⬅️ NUEVO: Opciones para modos de flechas (Apartado E)
    MENU_MODO_CAMARA,
    MENU_MODO_ROBOT,
    MENU_MODO_FOCO,

    // Materiales del suelo
    MENU_MATERIAL_ROJO,
    MENU_MATERIAL_VERDE,
    MENU_MATERIAL_AZUL,

    // Texturas del suelo
    MENU_TEXTURA_NINGUNA,
    MENU_TEXTURA_MAPA,
    MENU_TEXTURA_AJEDREZ,
    MENU_TEXTURA_EXTRA,
    MENU_ACTIVAR_TEXTURA,

    MENU_SALIR
 };

/**
 * Los objetos de esta clase encapsulan la interfaz y el estado de la aplicaci�n
 */
class igvInterfaz
{
private:
    // Atributos
    int ancho_ventana = 0; ///< Ancho de la ventana de visualizaci�n
    int alto_ventana = 0; ///< Alto de la ventana de visualizaci�n

    igvEscena3D escena; ///< Escena que se visualiza en la ventana definida por igvInterfaz
    igvCamara camara; ///< C�mara que se utiliza para visualizar la escena

    // Aplicaci�n del patr�n de dise�o Singleton
    static igvInterfaz* _instancia; ///< Direcci�n de memoria del objeto �nico de la clase
    /// Constructor por defecto
    igvInterfaz() = default;

    //------------------------------------------------------------------------------------------

    // Atributos para selección con ratón
    Modo modo = IGV_VISUALIZAR; ///< Modo actual (visualizar o seleccionar)
    int cursorX = 0; ///< Posición X del cursor
    int cursorY = 0; ///< Posición Y del cursor
    int parte_seleccionada = 0; ///< Parte seleccionada (0=ninguna)
    bool boton_retenido = false; ///< Estado del botón del ratón

    // Control de vistas
    int vista_actual = 0;        ///< 0=panorámica, 1=planta, 2=perfil, 3=alzado, 4=múltiples
    bool viewports_multiples = false;  ///< Indica si se muestran 4 viewports

    //  Control de modo de interacción
    bool modo_transformar_robot = false;  ///< true: transforma robot, false: mueve cámara

    // ⬅️ NUEVO: Apartado E - Modo para mover luces
    enum ModoFlechas {
        MODO_CAMARA,           // Flechas mueven cámara (por defecto)
        MODO_ROBOT,            // Flechas mueven robot
        MODO_LUZ_FOCO          // Flechas mueven foco (NUEVO)
     };
    ModoFlechas modo_flechas = MODO_CAMARA;

public:
    // Aplicaci�n del patr�n de dise�o Singleton
    static igvInterfaz& getInstancia();
    // Constructores por defecto y destructor

    /// Destructor
    ~igvInterfaz() = default;

    // M�todos est�ticos
    // callbacks de eventos
    // callbacks de eventos
    static void keyboardFunc(unsigned char key, int x, int y); // m�todo para control de eventos del teclado. MODIFICADO PARA ESTA PRÁCTICA CON RESPECTO A LA ANTERIOR
    static void reshapeFunc(int w, int h); // m�todo que define la camara de vision y el viewport
    // se llama autom�ticamente cuando se cambia el tama�o de la ventana
    static void displayFunc(); // m�todo para visualizar la escena. MODIFICADO PARA ESTA PRÁCTICA CON RESPECTO A LA ANTERIOR

    // Metodos
    // crea el mundo que se visualiza en la ventana
    void crear_mundo();

    // inicializa todos los par�metros para crear una ventana de visualizaci�n
    void configura_entorno(int argc, char** argv // par�metros del main
                           , int _ancho_ventana, int _alto_ventana // ancho y alto de la ventana de visualizaci�n
                           , int _pos_X, int _pos_Y // posici�n inicial de la ventana de visualizaci�n
                           , std::string _titulo // t�tulo de la ventana de visualizaci�n
    );

    void inicializa_callbacks(); // inicializa todos los callbacks. MODIFICADO PARA ESTA PRÁCTICA CON RESPECTO A LA ANTERIOR

    void inicia_bucle_visualizacion(); // visualiza la escena y espera a eventos sobre la interfaz

    // m�todos get_ y set_ de acceso a los atributos
    int get_ancho_ventana();

    int get_alto_ventana();

    void set_ancho_ventana(int _ancho_ventana);

    void set_alto_ventana(int _alto_ventana);

    //---------------------------------------------------------------------------------------------

    // TODO: Apartado A y B: m�todos para el control de la pulsaci�n y el arrastre del rat�n
    static void mouseFunc ( GLint boton, GLint estado, GLint x, GLint y ); // control de pulsacion del raton
    static void motionFunc ( GLint x, GLint y ); // control del desplazamiento del raton con boton pulsado

    static void idleFunc();

    static void menuFunc(int opcion);
    void crear_menu();

    //  Acceso a la cámara
    igvCamara& get_camara() { return camara; }

    //  Métodos para control de vistas
    void cambiar_vista();
    void activar_viewports_multiples();

    //  Métodos para cambiar modo
    void cambiar_modo_interaccion();
    bool get_modo_transformar_robot() const { return modo_transformar_robot; }

    //  Callback para teclas especiales (flechas)
    static void specialFunc(int key, int x, int y);

    // ⬅️ NUEVO: Métodos para cambiar modo de flechas
    void cambiar_modo_flechas(ModoFlechas nuevo_modo) { modo_flechas = nuevo_modo; }
    ModoFlechas get_modo_flechas() const { return modo_flechas; }
};

#endif   // __IGVINTERFAZ
