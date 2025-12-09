#include <cstdlib>
#include <stdio.h>
#include <cmath>


#include "igvEscena3D.h"
#include "igvModeloArticulado.h"


// M�todos constructores

/**
 * Constructor por defecto
 */
igvEscena3D::igvEscena3D()
{
    // === PRÁCTICA 2 ===
    // Crear brazo robótico
    robot = new igvModeloArticulado();

    // === PRÁCTICA 3 ===

    // Luces
    luz_puntual = new igvFuenteLuz(
       GL_LIGHT0,
       igvPunto3D(1.0, 1.0, 1.0),
       igvColor(0.0, 0.0, 0.0, 1.0),
       igvColor(1.0, 1.0, 1.0, 1.0),
       igvColor(1.0, 1.0, 1.0, 1.0),
       1.0, 0.0, 0.0
    );
    luz_puntual->encender();

    luz_foco = new igvFuenteLuz(
       GL_LIGHT1,
       igvPunto3D(3.0, 1.0, 1.0),
       igvColor(0.0, 0.0, 0.0, 1.0),
       igvColor(1.0, 1.0, 1.0, 1.0),
       igvColor(1.0, 1.0, 1.0, 1.0),
       1.0, 0.0, 0.0,
       igvPunto3D(0.0, -1.0, 0.0),
       45.0,
       20.0
    );
    luz_foco->encender();

    /*
    // Material del suelo (se actualizará dinámicamente)
    material_suelo = new igvMaterial(
       igvColor(0.15, 0.0, 0.0),           // Ambient (fijo)
       igvColor(material_difuso_R, 0.0, 0.0),      // Diffuse (controlable)
       igvColor(material_especular_R, 0.0, 0.0),   // Specular (controlable)
       material_phong                               // Phong (controlable)
    );*/

    // === MATERIALES PREDEFINIDOS PARA EL SUELO ===

    // Material 0: Rojo - Plástico brillante
    material_rojo = new igvMaterial(
        igvColor(0.2, 0.0, 0.0),    // Ambient
        igvColor(0.7, 0.0, 0.0),    // Diffuse (rojo intenso)
        igvColor(0.8, 0.8, 0.8),    // Specular (brillo blanco)
        100.0                        // Phong (muy brillante)
    );

    // Material 1: Verde - Metal mate
    material_verde = new igvMaterial(
        igvColor(0.0, 0.15, 0.0),   // Ambient
        igvColor(0.0, 0.5, 0.0),    // Diffuse (verde medio)
        igvColor(0.2, 0.3, 0.2),    // Specular (brillo verdoso suave)
        30.0                         // Phong (poco brillante)
    );

    // Material 2: Azul - Goma/Caucho
    material_azul = new igvMaterial(
        igvColor(0.0, 0.0, 0.2),    // Ambient
        igvColor(0.0, 0.0, 0.6),    // Diffuse (azul medio)
        igvColor(0.1, 0.1, 0.1),    // Specular (casi sin brillo)
        10.0                         // Phong (mate)
    );

    // Material activo por defecto: rojo
    material_actual = 0;
    material_suelo = material_rojo;

    // === TEXTURAS PREDEFINIDAS PARA EL SUELO ===

    std::cout << "\n=== CARGANDO TEXTURAS ===" << std::endl;

    // Textura 1: desde archivo mapa.png
    try {
        textura_map = new igvTextura("../mapa.png");
        std::cout << "[OK] Textura mapa.png cargada" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] No se pudo cargar mapa.png: " << e.what() << std::endl;
        std::cerr << "        Asegurate de que mapa.png este en la carpeta de ejecucion" << std::endl;
        textura_map = nullptr;
    }


    // Textura 2: tablero de ajedrez 8x8 (clasico)
    try {
        textura_ajedrez = igvTextura::crearTableroAjedrez(512, 8);
        std::cout << "[OK] Tablero de ajedrez 8x8 creado" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] No se pudo crear tablero de ajedrez: " << e.what() << std::endl;
        textura_ajedrez = nullptr;
    }

    // Textura 3: tablero de ajedrez 16x16 (cuadros pequeños)
    try {
        textura_extra = new igvTextura("../textura2.png");
        std::cout << "[OK] Textura textura2.png cargada" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] No se pudo cargar textura2.png: " << e.what() << std::endl;
        std::cerr << "        Asegurate de que textura2.png este en la carpeta de ejecucion" << std::endl;
        textura_map = nullptr;
    }

    std::cout << "=========================\n" << std::endl;

    // Estado inicial: sin textura
    textura_actual = 0;
    textura_activada = false;
    textura_suelo = nullptr;

    // Apartado D: Los valores ya están inicializados en la declaración
    // material_difuso_R = 0.5f;
    // material_especular_R = 0.5f;
    // material_phong = 120.0f;
}

/**
 * Destructor
 */
igvEscena3D::~igvEscena3D()
{
    // Práctica 2
    if (robot != nullptr)
    {
        delete robot;
        robot = nullptr;
    }

    // ⬅️ NUEVO: Práctica 3
    if (luz_puntual != nullptr)
    {
        delete luz_puntual;
        luz_puntual = nullptr;
    }

    if (luz_foco != nullptr)
    {
        delete luz_foco;
        luz_foco = nullptr;
    }

    /*
    if (material_suelo != nullptr)
    {
        delete material_suelo;
        material_suelo = nullptr;
    }*/

    if (material_rojo != nullptr)
    {
        delete material_rojo;
        material_rojo = nullptr;
    }

    if (material_verde != nullptr)
    {
        delete material_verde;
        material_verde = nullptr;
    }

    if (material_azul != nullptr)
    {
        delete material_azul;
        material_azul = nullptr;
    }

    if (textura_map != nullptr)
    {
        delete textura_map;
        textura_map = nullptr;
    }

    if (textura_ajedrez != nullptr)
    {
        delete textura_ajedrez;
        textura_ajedrez = nullptr;
    }

    if (textura_extra != nullptr)
    {
        delete textura_extra;
        textura_extra = nullptr;
    }
}

// M�todos p�blicos

/**
 * M�todo para pintar los ejes coordenados llamando a funciones de OpenGL
 */
void igvEscena3D::pintar_ejes()
{
    GLfloat rojo[] = {1, 0, 0, 1.0};
    GLfloat verde[] = {0, 1, 0, 1.0};
    GLfloat azul[] = {0, 0, 1, 1.0};

    glMaterialfv(GL_FRONT, GL_EMISSION, rojo);
    glBegin(GL_LINES);
    glVertex3f(1000, 0, 0);
    glVertex3f(-1000, 0, 0);
    glEnd();

    glMaterialfv(GL_FRONT, GL_EMISSION, verde);
    glBegin(GL_LINES);
    glVertex3f(0, 1000, 0);
    glVertex3f(0, -1000, 0);
    glEnd();

    glMaterialfv(GL_FRONT, GL_EMISSION, azul);
    glBegin(GL_LINES);
    glVertex3f(0, 0, 1000);
    glVertex3f(0, 0, -1000);
    glEnd();

    // Para arreglar el problema de los colores
    GLfloat sin_emision[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_EMISSION, sin_emision);
}

/**
 * M�todo con las llamadas OpenGL para visualizar la escena
 */
void igvEscena3D::visualizar(void)
{
    GLfloat luz0[4] = {2.0, 2.5, 3.0, 1};

    glLightfv(GL_LIGHT0, GL_POSITION, luz0);
    glEnable(GL_LIGHT0);

    glPushMatrix();

    if (ejes)
    {
        pintar_ejes();
    }

    // ⬅️ NUEVO: Aplicar luces (Práctica 3)
    if (luz_puntual != nullptr)
        luz_puntual->aplicar();

    if (luz_foco != nullptr)
        luz_foco->aplicar();

    // Actualizar animación si está activa
    animar();

    glPushMatrix();

    // Aplicar transformaciones globales (orden TRS)
    glTranslatef(traslacion_x, traslacion_y, traslacion_z); // T
    glRotatef(rotacion_global, 0.0f, 1.0f, 0.0f); // R
    glScalef(escala_global, escala_global, escala_global); // S

    if (robot != nullptr)
    {
        robot->visualizar();

        // Resaltar la parte seleccionada
        if (parte_resaltada > 0)
        {
            glDisable(GL_LIGHTING);
            glColor3f(1.0f, 1.0f, 0.0f); // Amarillo
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            glLineWidth(3.0f);

            robot->dibujarParteSeleccion(parte_resaltada);

            glLineWidth(1.0f);
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            glEnable(GL_LIGHTING);
        }
    }

    glPopMatrix();

    // ⬅️ NUEVO: SUELO (Práctica 3)
    glPushMatrix();

    /*
    // ⬅️ NUEVO: Actualizar material con valores actuales (Apartado D)
    if (material_suelo != nullptr)
    {
        // Actualizar el material con los valores controlables
        material_suelo->set(
           igvColor(0.15, 0.0, 0.0),                       // Ambient (fijo)
           igvColor(material_difuso_R, 0.0, 0.0),          // Diffuse (variable)
           igvColor(material_especular_R, 0.0, 0.0),       // Especular (variable)
           material_phong                                   // Phong (variable)
        );

        material_suelo->aplicar();
    }*/
    if (material_suelo != nullptr)
    {
        material_suelo->aplicar();
    }

    // ⬅️ MODIFICAR: Aplicar textura si está activada
    if (textura_activada && textura_suelo != nullptr)
    {
        glEnable(GL_TEXTURE_2D);
        textura_suelo->aplicar();
    }

    // Dibujar malla de quads
    pintar_quad(50, 50);

    // ⬅️ MODIFICAR: Desactivar textura
    if (textura_activada && textura_suelo != nullptr)
    {
        glDisable(GL_TEXTURE_2D);
    }

    glPopMatrix();

    glPopMatrix();
}

/**
 * Visualizar la escena en modo selección (buffer de color)
 */
void igvEscena3D::visualizar_seleccion()
{
    if (robot == nullptr) return;

    // Desactivar TODO lo que interfiera con colores puros
    glDisable(GL_LIGHTING);
    glDisable(GL_LIGHT0);
    glShadeModel(GL_FLAT);

    glPushMatrix();

    // Dibujar cada parte con su color de código único

    // Base: código 1 → RGB(1, 0, 0)
    glColor3ub(1, 0, 0);
    robot->dibujarParteSeleccion(1);

    // Hombro: código 2 → RGB(2, 0, 0)
    glColor3ub(2, 0, 0);
    robot->dibujarParteSeleccion(2);

    // Codo: código 3 → RGB(3, 0, 0)
    glColor3ub(3, 0, 0);
    robot->dibujarParteSeleccion(3);

    // Pinza: código 4 → RGB(4, 0, 0)
    glColor3ub(4, 0, 0);
    robot->dibujarParteSeleccion(4);

    glPopMatrix();

    // Reactivar iluminación
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
}

/**
 * M�todo para consultar si hay que dibujar los ejes o no
 * @retval true Si hay que dibujar los ejes
 * @retval false Si no hay que dibujar los ejes
 */
bool igvEscena3D::get_ejes()
{
    return ejes;
}

/**
 * M�todo para activar o desactivar el dibujado de los _ejes
 * @param _ejes Indica si hay que dibujar los ejes (true) o no (false)
 * @post El estado del objeto cambia en lo que respecta al dibujado de ejes,
 *       de acuerdo al valor pasado como par�metro
 */
void igvEscena3D::set_ejes(bool _ejes)
{
    ejes = _ejes;
}

/**
 * Cambiar uso de normales en todos los objetos
 */
void igvEscena3D::cambiar_normales()
{
    if (robot != nullptr)
        robot->cambiarUsoNormales();
}

/**
 * Cambiar modo de sombreado en todos los objetos
 */
void igvEscena3D::cambiar_visualizacion()
{
    if (robot != nullptr)
        robot->cambiarModoSombreado();
}

/**
 * Rotar la base del robot directamente
 */
void igvEscena3D::rotar_base(float incremento)
{
    if (robot != nullptr)
        robot->rotarBase(incremento);
}

/**
 * Rotar el hombro del robot directamente
 */
void igvEscena3D::rotar_hombro(float incremento)
{
    if (robot != nullptr)
        robot->rotarHombro(incremento);
}

/**
 * Rotar el codo del robot directamente
 */
void igvEscena3D::rotar_codo(float incremento)
{
    if (robot != nullptr)
        robot->rotarCodo(incremento);
}

/**
 * Abrir/cerrar la pinza del robot directamente
 */
void igvEscena3D::abrir_pinza(float incremento)
{
    if (robot != nullptr)
        robot->abrirCerrarPinza(incremento);
}

/**
 * Resetear el robot a su pose inicial
 */
void igvEscena3D::resetear_robot()
{
    if (robot != nullptr)
        robot->resetearPose();
}

/**
 * Activa o desactiva la animación automática
 */
void igvEscena3D::activar_desactivar_animacion()
{
    animacion_activa = !animacion_activa;
    if (!animacion_activa)
    {
        tiempo_animacion = 0.0f; // Reiniciar el contador al desactivar
    }
}

/**
 * Actualiza la animación del robot
 * Se llama automáticamente cuando la animación está activa
 */
void igvEscena3D::animar()
{
    if (!animacion_activa || robot == nullptr) return;

    tiempo_animacion += 0.0020f;

    // Calcular ángulos
    float angulo_base_anim = tiempo_animacion * 10.0f;
    float angulo_hombro_anim = 45.0f * sin(tiempo_animacion * 0.8f);
    float angulo_codo_anim = 25.0f * sin(tiempo_animacion * 1.0f);
    float apertura_pinza_anim = 0.125f + 0.125f * sin(tiempo_animacion * 1.0f);

    // Aplicar directamente (valores absolutos)
    robot->setAnguloBase(angulo_base_anim);
    robot->setAnguloHombro(angulo_hombro_anim);
    robot->setAnguloCodo(angulo_codo_anim);
    robot->setAperturaPinza(apertura_pinza_anim);
}

/**
 * Activa o desactiva la cámara orbital automática
 */
void igvEscena3D::activar_desactivar_camara_orbital()
{
    camara_orbital_activa = !camara_orbital_activa;
    if (!camara_orbital_activa)
    {
        angulo_camara = 0.0f; // Reiniciar el ángulo al desactivar
    }
}

/**
 * Actualiza la posición de la cámara orbital
 */
void igvEscena3D::actualizar_camara_orbital()
{
    if (!camara_orbital_activa) return;


    angulo_camara += 0.010f;


    if (angulo_camara >= 360.0f)
    {
        angulo_camara -= 360.0f;
    }
}

/**
 * Traslada el robot completo
 */
void igvEscena3D::trasladar_robot(float dx, float dy, float dz)
{
    traslacion_x += dx;
    traslacion_y += dy;
    traslacion_z += dz;
}

/**
 * Rota el robot completo alrededor del eje Y
 */
void igvEscena3D::rotar_robot_global(float angulo)
{
    rotacion_global += angulo;
    // Normalizar entre 0 y 360
    while (rotacion_global >= 360.0f) rotacion_global -= 360.0f;
    while (rotacion_global < 0.0f) rotacion_global += 360.0f;
}

/**
 * Escala el robot completo
 */
void igvEscena3D::escalar_robot(float factor)
{
    escala_global += factor;
    // Limitar escala entre 0.1 y 5.0
    if (escala_global < 0.1f) escala_global = 0.1f;
    if (escala_global > 5.0f) escala_global = 5.0f;
}

/**
 * Resetea todas las transformaciones geométricas
 */
void igvEscena3D::resetear_transformaciones()
{
    traslacion_x = 0.0f;
    traslacion_y = 0.0f;
    traslacion_z = 0.0f;
    rotacion_global = 0.0f;
    escala_global = 1.0f;
}

/**
 * Método para pintar un cuadrilátero simple en la escena (4 vértices)
 */
void igvEscena3D::pintar_quad()
{
    float ini_x = 0.0;
    float ini_z = 0.0;
    float tam_x = 5.0;
    float tam_z = 5.0;

    glNormal3f(0, 1, 0);  // Normal hacia arriba
    glBegin(GL_QUADS);
    glVertex3f(ini_x, 0.0, ini_z);
    glVertex3f(ini_x, 0.0, ini_z + tam_z);
    glVertex3f(ini_x + tam_x, 0.0, ini_z + tam_z);
    glVertex3f(ini_x + tam_x, 0.0, ini_z);
    glEnd();
}

/**
 * Método para pintar una malla de quads subdividida (Apartado C)
 * @param div_x Número de divisiones en el eje X
 * @param div_z Número de divisiones en el eje Z
 */
void igvEscena3D::pintar_quad(float div_x, float div_z)
{
    float ini_x = 0.0;
    float ini_z = 0.0;
    float tam_x = 5.0;
    float tam_z = 5.0;

    float longX = tam_x / div_x;  // Tamaño de cada quad en X
    float longZ = tam_z / div_z;  // Tamaño de cada quad en Z

    glNormal3f(0, 1, 0);  // Normal hacia arriba (constante para todo el suelo)

    for (int i = 0; i < div_x; i++)
    {
        for (int j = 0; j < div_z; j++)
        {
            glBegin(GL_QUADS);

            // Vértice inferior izquierdo
            glTexCoord2f((ini_x + i * longX) / tam_x, (ini_z + j * longZ) / tam_z);
            glVertex3f(ini_x + i * longX, 0.0f, ini_z + j * longZ);

            // Vértice superior izquierdo
            glTexCoord2f((ini_x + i * longX) / tam_x, (ini_z + (j + 1) * longZ) / tam_z);
            glVertex3f(ini_x + i * longX, 0.0f, ini_z + (j + 1) * longZ);

            // Vértice superior derecho
            glTexCoord2f((ini_x + (i + 1) * longX) / tam_x, (ini_z + (j + 1) * longZ) / tam_z);
            glVertex3f(ini_x + (i + 1) * longX, 0.0f, ini_z + (j + 1) * longZ);

            // Vértice inferior derecho
            glTexCoord2f((ini_x + (i + 1) * longX) / tam_x, (ini_z + j * longZ) / tam_z);
            glVertex3f(ini_x + (i + 1) * longX, 0.0f, ini_z + j * longZ);

            glEnd();
        }
    }
}

/**
 * Incrementa la componente roja del coeficiente difuso del material
 * @param incremento Cantidad a sumar (puede ser negativa)
 */
void igvEscena3D::incrementar_difuso(float incremento)
{
    material_difuso_R += incremento;

    // Limitar al rango [0.0, 1.0]
    if (material_difuso_R < 0.0f) material_difuso_R = 0.0f;
    if (material_difuso_R > 1.0f) material_difuso_R = 1.0f;
}

/**
 * Incrementa la componente roja del coeficiente especular del material
 * @param incremento Cantidad a sumar (puede ser negativa)
 */
void igvEscena3D::incrementar_especular(float incremento)
{
    material_especular_R += incremento;

    // Limitar al rango [0.0, 1.0]
    if (material_especular_R < 0.0f) material_especular_R = 0.0f;
    if (material_especular_R > 1.0f) material_especular_R = 1.0f;
}

/**
 * Incrementa el exponente de Phong del material
 * @param incremento Cantidad a sumar (puede ser negativa)
 */
void igvEscena3D::incrementar_phong(float incremento)
{
    material_phong += incremento;

    // Limitar al rango [0.0, 128.0]
    // OpenGL acepta valores hasta 128 para shininess
    if (material_phong < 0.0f) material_phong = 0.0f;
    if (material_phong > 128.0f) material_phong = 128.0f;
}

/**
 * Mueve la posición del foco de luz (Apartado E)
 * La dirección del foco siempre apunta hacia abajo (0, -1, 0)
 * @param dx Desplazamiento en X
 * @param dy Desplazamiento en Y
 * @param dz Desplazamiento en Z
 */
void igvEscena3D::mover_foco(float dx, float dy, float dz)
{
    if (luz_foco == nullptr) return;

    // Usar el método mover() que ya existe en igvFuenteLuz
    luz_foco->mover(dx, dy, dz);

    // NOTA: La dirección ya está configurada en (0, -1, 0)
    // en el constructor y no cambia
}

/**
 * Cambia el material del suelo entre los 3 predefinidos
 * @param tipo_material 0=rojo, 1=verde, 2=azul
 */
void igvEscena3D::cambiar_material_suelo(int tipo_material)
{
    material_actual = tipo_material;

    switch (material_actual)
    {
    case 0:
        material_suelo = material_rojo;
        break;
    case 1:
        material_suelo = material_verde;
        break;
    case 2:
        material_suelo = material_azul;
        break;
    default:
        material_suelo = material_rojo;
        material_actual = 0;
        break;
    }
}

/**
 * Cambia la textura del suelo entre las 3 predefinidas
 * @param tipo_textura 0=sin textura, 1=mapa.png, 2=ajedrez, 3=extra
 */
void igvEscena3D::cambiar_textura_suelo(int tipo_textura)
{
    textura_actual = tipo_textura;

    switch (textura_actual)
    {
    case 0: // Sin textura
        textura_suelo = nullptr;
        textura_activada = false;
        std::cout << "[INFO] Textura desactivada" << std::endl;
        break;

    case 1: // Textura mapa.png
        if (textura_map != nullptr) {
            textura_suelo = textura_map;
            textura_activada = true;
            std::cout << "[INFO] Textura mapa.png activada" << std::endl;
        } else {
            std::cerr << "[ERROR] textura_map es nullptr!" << std::endl;
            textura_suelo = nullptr;
            textura_activada = false;
        }
        break;

    case 2: // Tablero de ajedrez 8x8
        if (textura_ajedrez != nullptr) {
            textura_suelo = textura_ajedrez;
            textura_activada = true;
            std::cout << "[INFO] Tablero ajedrez 8x8 activado" << std::endl;
        } else {
            std::cerr << "[ERROR] textura_ajedrez es nullptr!" << std::endl;
            textura_suelo = nullptr;
            textura_activada = false;
        }
        break;

    case 3: // Textura extra
        if (textura_extra != nullptr) {
            textura_suelo = textura_extra;
            textura_activada = true;
            std::cout << "[INFO] Textura extra activada" << std::endl;
        } else {
            std::cerr << "[ERROR] textura_extra es nullptr!" << std::endl;
            textura_suelo = nullptr;
            textura_activada = false;
        }
        break;

    default:
        textura_suelo = nullptr;
        textura_activada = false;
        textura_actual = 0;
        std::cout << "[INFO] Opción no válida, textura desactivada" << std::endl;
        break;
    }
}

/**
 * Activa o desactiva el uso de texturas en el suelo
 */
void igvEscena3D::activar_desactivar_textura()
{
    textura_activada = !textura_activada;

    // Si se desactiva, poner sin textura
    if (!textura_activada)
    {
        textura_suelo = nullptr;
        textura_actual = 0;
    }
    // Si se activa y no hay textura seleccionada, poner la primera
    else if (textura_actual == 0)
    {
        cambiar_textura_suelo(1); // Activar textura map.png por defecto
    }
}