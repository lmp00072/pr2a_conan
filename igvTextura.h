#ifndef IGVTEXTURA_H
#define IGVTEXTURA_H


#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else

#include <GL/glut.h>

#endif   // defined(__APPLE__) && defined(__MACH__)

#include <string>

/**
 * Los objetos de esta clase representan texturas OpenGL
 */
class igvTextura
{  private:
    // Atributos
    unsigned int idTextura = 0; ///< Identificador de la textura OpenGL
    unsigned int alto = 0  ///< Alto de la textura
                 , ancho = 0; ///< Ancho de la textura

    // M�todos

    //AÑADIDOS POR NOSOTROS
    GLenum filtroMag = GL_LINEAR;
    GLenum filtroMin = GL_LINEAR;

public:
    // Constructores por defecto y destructor
    /// Constructor por defecto
    igvTextura () = default;
    igvTextura ( std::string fichero ); // Textura cargada desde un fichero
    ~igvTextura ();

    // M�todos
    void aplicar (); //Establece la textura como la activa

    //AÑADIDO POR NOSOTROS
    void desactivar();

    void setIdTextura ( unsigned int id );
    unsigned int getIdTextura ();

    //AÑADIDOS POR NOSOTROS
    void setFiltroMag(GLenum filtro);
    void setFiltroMin(GLenum filtro);

    static igvTextura* crearTableroAjedrez(int tamano, int numCuadros);
};


#endif //IGVTEXTURA_H
