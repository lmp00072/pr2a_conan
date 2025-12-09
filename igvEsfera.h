#ifndef IGVESFERA_H
#define IGVESFERA_H

#include "igvMallaTriangulos.h"

/**
 * Los objetos de esta clase representan esferas en 3D
 */
class igvEsfera : public igvMallaTriangulos
{
public:
    // Constructores y destructor
    igvEsfera();
    igvEsfera(float radio, int meridianos, int paralelos);
    ~igvEsfera();
};

#endif //IGVESFERA_H
