//#include <GL/glut.h>
#include <math.h>

#include "igvCamara.h"

// M�todos constructores

/**
 * Constructor parametrizado
 * @param _tipo Tipo de c�mara (IGV_PARALELA, IGV_FRUSTUM o IGV_PERSPECTIVA)
 * @param _P0 Posici�n de la c�mara (punto de visi�n)
 * @param _r Punto al que mira la c�mara (punto de referencia)
 * @param _V Vector que indica la vertical
 * @pre Se asume que todos los par�metros tienen valores v�lidos
 * @post Los atributos de la nueva c�mara ser�n iguales a los par�metros que se
 *       le pasan
 */
igvCamara::igvCamara ( tipoCamara _tipo, igvPunto3D _P0, igvPunto3D _r
   , igvPunto3D _V ): P0 ( _P0 ), r ( _r ), V ( _V )
                      , tipo ( _tipo )
{ }

// M�todos p�blicos
/**
 * Define la posici�n de la c�mara
 * @param _P0 Posici�n de la c�mara (punto de visi�n)
 * @param _r Punto al que mira la c�mara (punto de referencia)
 * @param _V Vector que indica la vertical
 * @pre Se asume que todos los par�metros tienen valores v�lidos
 * @post Los atributos de la c�mara cambian a los valores pasados como par�metro
 */
void igvCamara::set ( igvPunto3D _P0, igvPunto3D _r, igvPunto3D _V )
{  P0 = _P0;
   r  = _r;
   V  = _V;
}

/**
 * Define una c�mara de tipo paralela o frustum
 * @param _tipo Tipo de la c�mara (IGV_PARALELA o IGV_FRUSTUM)
 * @param _P0 Posici�n de la c�mara
 * @param _r Punto al que mira la c�mara
 * @param _V Vector que indica la vertical
 * @param _xwmin Coordenada X m�nima del frustum
 * @param _xwmax Coordenada X m�xima del frustum
 * @param _ywmin Coordenada Y m�nima del frustum
 * @param _ywmax Coordenada Y m�xima del frustum
 * @param _znear Distancia de la c�mara al plano Z near
 * @param _zfar Distancia de la c�mara al plano Z far
 * @pre Se asume que todos los par�metros tienen valores v�lidos
 * @post Los atributos de la c�mara cambian a los valores pasados como par�metro
 */
void igvCamara::set ( tipoCamara _tipo, igvPunto3D _P0, igvPunto3D _r
   , igvPunto3D _V, double _xwmin, double _xwmax, double _ywmin
   , double _ywmax, double _znear, double _zfar )
{  tipo = _tipo;

   P0 = _P0;
   r  = _r;
   V  = _V;

   xwmin = _xwmin;
   xwmax = _xwmax;
   ywmin = _ywmin;
   ywmax = _ywmax;
   znear = _znear;
   zfar  = _zfar;
}

/**
 * Define una c�mara de tipo perspectiva
 * @param _tipo Tipo de la c�mara (IGV_PERSPECTIVA)
 * @param _P0 Posici�n de la c�mara
 * @param _r Punto al que mira la c�mara
 * @param _V Vector que indica la vertical
 * @param _angulo �ngulo de apertura
 * @param _raspecto Raz�n de aspecto
 * @param _znear Distancia de la c�mara al plano Z near
 * @param _zfar Distancia de la c�mara al plano Z far
 * @pre Se asume que todos los par�metros tienen valores v�lidos
 * @post Los atributos de la c�mara cambian a los valores que se pasan como
 *       par�metros
 */
void igvCamara::set ( tipoCamara _tipo, igvPunto3D _P0, igvPunto3D _r
   , igvPunto3D _V, double _angulo, double _raspecto
   , double _znear, double _zfar )
{  tipo = _tipo;

   P0 = _P0;
   r  = _r;
   V  = _V;

   angulo   = _angulo;
   raspecto = _raspecto;
   znear    = _znear;
   zfar     = _zfar;
}

/**
 * Aplica a los objetos de la escena la transformaci�n de visi�n y la
 * transformaci�n de proyecci�n asociadas a los par�metros de la c�mara
 */
void igvCamara::aplicar ( void )
{  glMatrixMode ( GL_PROJECTION );
   glLoadIdentity ();

   if ( tipo == IGV_PARALELA )
   {  glOrtho ( xwmin, xwmax, ywmin, ywmax, znear, zfar );
   }
   if ( tipo == IGV_FRUSTUM )
   {  glFrustum ( xwmin, xwmax, ywmin, ywmax, znear, zfar );
   }
   if ( tipo == IGV_PERSPECTIVA )
   {  gluPerspective ( angulo, raspecto, znear, zfar );
   }

   glMatrixMode ( GL_MODELVIEW );
   glLoadIdentity ();
   gluLookAt ( P0[X], P0[Y], P0[Z], r[X], r[Y], r[Z], V[X], V[Y], V[Z] );
}

/**
 * Realiza un zoom sobre la c�mara
 * @param factor Factor (en tanto por 100) que se aplica al zoom. Si el valor es
 *        positivo, se aumenta el zoom. Si es negativo, se reduce.
 * @pre Se asume que el par�metro tiene un valor v�lido
 */
void igvCamara::zoom ( double factor ) {
    if (tipo == IGV_PARALELA || tipo == IGV_FRUSTUM)
    {
        double factor_escala = 1.0 - (factor / 100.0);
        xwmin *= factor_escala;
        xwmax *= factor_escala;
        ywmin *= factor_escala;
        ywmax *= factor_escala;
    }
    else if (tipo == IGV_PERSPECTIVA)
    {
        double factor_escala = 1.0 - (factor / 100.0);
        angulo *= factor_escala;
        if (angulo < 10.0) angulo = 10.0;
        if (angulo > 120.0) angulo = 120.0;
    }
}

/**
 * Configura el viewport y establece las matrices de proyección y vista según el tipo de cámara
 * @param id_viewport Identificador del viewport (0..3). Se usan posiciones en cuadrantes.
 * @param ancho_total Ancho total de la ventana en píxeles
 * @param alto_total Alto total de la ventana en píxeles
 * @pre Los parámetros de la cámara (tipo, P0, r, V, parámetros de proyección) deben estar inicializados
 * @post Se define el área de dibujo con glViewport, se establece la proyección y la vista (gluLookAt)
 */
void igvCamara::configurarViewport(int id_viewport, int ancho_total, int alto_total)
{
    int mitad_x = ancho_total / 2;
    int mitad_y = alto_total / 2;

    switch (id_viewport)
    {
    case 0: // Planta → inferior derecha
        glViewport(mitad_x, 0, mitad_x, mitad_y);
        break;
    case 1: // Perfil → superior izquierda
        glViewport(0, mitad_y, mitad_x, mitad_y);
        break;
    case 2: // General → superior derecha
        glViewport(mitad_x, mitad_y, mitad_x, mitad_y);
        break;
    case 3: // Alzado → inferior izquierda
        glViewport(0, 0, mitad_x, mitad_y);
        break;
    default:
        glViewport(0, 0, ancho_total, alto_total);
        break;
    }

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (tipo == IGV_PARALELA)
    {
        glOrtho(xwmin, xwmax, ywmin, ywmax, znear, zfar); // Proyección paralela
    }
    else if (tipo == IGV_FRUSTUM)
    {
        glFrustum(xwmin, xwmax, ywmin, ywmax, znear, zfar); // Proyección en frustum
    }
    else if (tipo == IGV_PERSPECTIVA)
    {
        double relacion_aspecto = (double)mitad_x / (double)mitad_y;
        gluPerspective(angulo, relacion_aspecto, znear, zfar); // Proyección en perspectiva
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    igvPunto3D posicion_camara, referencia, eje_up;

    switch (id_viewport)
    {
    case 0:
        posicion_camara = igvPunto3D(r[X], r[Y], r[Z] + 6.0); // Vista frontal
        referencia = r;
        eje_up = igvPunto3D(0.0, 1.0, 0.0);
        break;
    case 1:
        posicion_camara = igvPunto3D(r[X], r[Y] + 6.0, r[Z]); // Vista superior
        referencia = r;
        eje_up = igvPunto3D(0.0, 0.0, -1.0);
        break;
    case 2:
        posicion_camara = igvPunto3D(r[X] + 6.0, r[Y], r[Z]); // Vista lateral
        referencia = r;
        eje_up = igvPunto3D(0.0, 1.0, 0.0);
        break;

        /*
        case 3:
        posicion_camara = P0; // Vista general/perspectiva
        referencia = r;
        eje_up = V;
        break;*/
    }

    gluLookAt(posicion_camara[X], posicion_camara[Y], posicion_camara[Z],
              referencia[X], referencia[Y], referencia[Z],
              eje_up[X], eje_up[Y], eje_up[Z]);
}