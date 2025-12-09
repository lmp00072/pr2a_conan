#include <cstdlib>
#include <stdio.h>
#include <cmath>

#include "igvInterfaz.h"

// Aplicaci�n del patr�n de dise�o Singleton
igvInterfaz* igvInterfaz::_instancia = nullptr;

// M�todos p�blicos ----------------------------------------

/**
 * M�todo para acceder al objeto �nico de la clase, en aplicaci�n del patr�n de
 * dise�o Singleton
 * @return Una referencia al objeto �nico de la clase
 */
igvInterfaz& igvInterfaz::getInstancia()
{
    if (!_instancia)
    {
        _instancia = new igvInterfaz;
    }

    return *_instancia;
}

/**
 * Crea el mundo que se visualiza en la ventana
 */
void igvInterfaz::crear_mundo()
{
    // Cámara ajustada para ver el brazo robótico completo
    _instancia->camara.set(IGV_PARALELA,
                           {8.0, 6.0, 10.0}, // Posición más alejada
                           {0, 2.0, 0}, // Mira al centro del robot (altura media)
                           {0, 1.0, 0}, // Vector UP
                           -4.0, 4.0, // Left, Right (más ancho)
                           -4.0, 4.0, // Bottom, Top (más alto)
                           -1 * 10, 200); // Near, Far
}

/**
 * Inicializa todos los par�metros para crear una ventana de visualizaci�n
 * @param argc N�mero de par�metros por l�nea de comandos al ejecutar la
 *             aplicaci�n
 * @param argv Par�metros por l�nea de comandos al ejecutar la aplicaci�n
 * @param _ancho_ventana Ancho inicial de la ventana de visualizaci�n
 * @param _alto_ventana Alto inicial de la ventana de visualizaci�n
 * @param _pos_X Coordenada X de la posici�n inicial de la ventana de
 *               visualizaci�n
 * @param _pos_Y Coordenada Y de la posici�n inicial de la ventana de
 *               visualizaci�n
 * @param _titulo T�tulo de la ventana de visualizaci�n
 * @pre Se asume que todos los par�metros tienen valores v�lidos
 * @post Cambia el alto y ancho de ventana almacenado en el objeto
 */
void igvInterfaz::configura_entorno(int argc, char** argv, int _ancho_ventana
                                    , int _alto_ventana, int _pos_X, int _pos_Y
                                    , std::string _titulo)
{
    // inicializaci�n de las variables de la interfaz
    ancho_ventana = _ancho_ventana;
    alto_ventana = _alto_ventana;

    // inicializaci�n de la ventana de visualizaci�n
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(_ancho_ventana, _alto_ventana);
    glutInitWindowPosition(_pos_X, _pos_Y);
    glutCreateWindow(_titulo.c_str());

    glEnable(GL_DEPTH_TEST); // activa el ocultamiento de superficies por z-buffer
    glClearColor(1.0, 1.0, 1.0, 0.0); // establece el color de fondo de la ventana

    glEnable(GL_LIGHTING); // activa la iluminaci�n de la escena
    glEnable(GL_NORMALIZE); // normaliza los vectores normales para c�lculo iluminaci�n

    crear_mundo(); // crea el mundo a visualizar en la ventana
}

/**
 * M�todo para visualizar la escena y esperar a eventos sobre la interfaz
 */
void igvInterfaz::inicia_bucle_visualizacion()
{
    glutMainLoop(); // inicia el bucle de visualizaci�n de GLUT
}

/**
 * M�todo para control de eventos del teclado
 * @param key C�digo de la tecla pulsada
 * @param x Coordenada X de la posici�n del cursor del rat�n en el momento del
 *          evento de teclado
 * @param y Coordenada Y de la posici�n del cursor del rat�n en el momento del
 *          evento de teclad
 * @pre Se asume que todos los par�metros tienen valores v�lidos
 * @post Los atributos de la clase pueden cambiar, dependiendo de la tecla pulsada
 */
void igvInterfaz::keyboardFunc(unsigned char key, int x, int y)
{
    switch (key)
    {
    // ====== CONTROL DE LA BASE ======
    case 'b':
        _instancia->escena.rotar_base(5.0f);
        break;
    case 'B':
        _instancia->escena.rotar_base(-5.0f);
        break;

    // ====== CONTROL DEL HOMBRO ======
    case 'h':
        _instancia->escena.rotar_hombro(5.0f);
        break;
    case 'H':
        _instancia->escena.rotar_hombro(-5.0f);
        break;

    // ====== CONTROL DEL CODO ======
    case 'c':
        _instancia->escena.rotar_codo(5.0f);
        break;
    case 'C':
        _instancia->escena.rotar_codo(-5.0f);
        break;

    // ====== CONTROL DE LA PINZA ======
    case 'p':
        _instancia->escena.abrir_pinza(0.01f);
        break;
    case 'P':
        _instancia->escena.abrir_pinza(-0.01f);
        break;

    // ====== CAMBIO DE VISTAS ======
    case 'v':
    case 'V':
        _instancia->cambiar_vista();
        break;

    // ====== CAMBIAR MODO DE INTERACCIÓN ======
    case 'm':
    case 'M':
        _instancia->cambiar_modo_interaccion();
        break;

    // ====== RESETEAR TRANSFORMACIONES ======
    case 't':
    case 'T':
        _instancia->escena.resetear_transformaciones();
        break;
    case '+':
        _instancia->camara.zoom(10.0);
        break;
    case '-':
        _instancia->camara.zoom(-10.0);
        break;

    // ====== ANIMACIÓN AUTOMÁTICA ======
    case 'a':
    case 'A':
        _instancia->escena.activar_desactivar_animacion();
        break;

    // ====== RESETEAR ROBOT ======
    case 'r':
    case 'R':
        _instancia->escena.resetear_robot();
        break;

    // ====== CONTROL DE NORMALES Y SOMBREADO ======
    case 'n':
    case 'N':
        _instancia->escena.cambiar_normales();
        _instancia->escena.cambiar_visualizacion();
        break;

    // ====== CAMARA ORBITAL ======
    case 'g': // Cámara orbital
    case 'G':
        _instancia->escena.activar_desactivar_camara_orbital();
        break;

    // ====== PRÁCTICA 3 - APARTADO D (NUEVO) ======

    case 'd': // Aumentar componente difuso
        _instancia->escena.incrementar_difuso(0.1f);
        break;

    case 'D': // Disminuir componente difuso
        _instancia->escena.incrementar_difuso(-0.1f);
        break;

    case 's': // Aumentar componente especular
        _instancia->escena.incrementar_especular(0.1f);
        break;

    case 'S': // Disminuir componente especular
        _instancia->escena.incrementar_especular(-0.1f);
        break;

    // NOTA: 'p'/'P' ya se usan para la pinza del robot
    // Usamos 'f'/'F' para Phong
    case 'f': // Aumentar exponente de Phong
        _instancia->escena.incrementar_phong(10.0f);
        break;

    case 'F': // Disminuir exponente de Phong
        _instancia->escena.incrementar_phong(-10.0f);
        break;

    // ====== EJES Y SALIR ======
    case 'e':
        _instancia->escena.set_ejes(!_instancia->escena.get_ejes());
        break;
    case 27:
        exit(1);
        break;
    }
    glutPostRedisplay();
}

/**
 * M�todo que define la c�mara de visi�n y el viewport. Se llama autom�ticamente
 * cuando se cambia el tama�o de la ventana.
 * @param w Nuevo ancho de la ventana
 * @param h Nuevo alto de la ventana
 * @pre Se asume que todos los par�metros tienen valores v�lidos
 */
void igvInterfaz::reshapeFunc(int w, int h)
{
    // dimensiona el viewport al nuevo ancho y alto de la ventana
    // guardamos valores nuevos de la ventana de visualizaci�n
    _instancia->set_ancho_ventana(w);
    _instancia->set_alto_ventana(h);

    // establece los par�metros de la c�mara y de la proyecci�n
    _instancia->camara.aplicar();
}


/**
 * Método para visualizar la escena
 */
void igvInterfaz::displayFunc()
{
    if (_instancia->modo == IGV_VISUALIZAR)
    {
        // ===== MODO NORMAL: Visualización estándar =====
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Actualizar cámara orbital si está activa
        if (_instancia->escena.get_camara_orbital_activa())
        {
            // Avanza el ángulo de la cámara (rotación automática)
            _instancia->escena.actualizar_camara_orbital();

            // Calcular posición en círculo
            float angulo = _instancia->escena.get_angulo_camara();
            float radio = 10.0f;
            float altura = 6.0f;

            float angulo_rad = angulo * 3.14159265f / 180.0f;

            float pos_x = radio * cos(angulo_rad);
            float pos_z = radio * sin(angulo_rad);

            // Configurar la cámara en modo PARALELA para vista orbital
            _instancia->camara.set(IGV_PARALELA,
                                   {pos_x, altura, pos_z},
                                   {0, 2.0, 0},
                                   {0, 1.0, 0},
                                   -4.0, 4.0,
                                   -4.0, 4.0,
                                   -10, 200);
        }

        // Renderizar según modo de viewport
        if (_instancia->viewports_multiples)
        {
            // MODO VIEWPORTS MÚLTIPLES (4 vistas)
            for (int i = 0; i < 4; i++)
            {
                _instancia->camara.configurarViewport(i,
                                                      _instancia->get_ancho_ventana(),
                                                      _instancia->get_alto_ventana());
                _instancia->escena.visualizar();
            }
        }
        else
        {
            // MODO VISTA ÚNICA
            glViewport(0, 0, _instancia->get_ancho_ventana(), _instancia->get_alto_ventana());
            // un solo viewport, toda la ventana
            _instancia->camara.aplicar(); // aplica la cámara actual
            _instancia->escena.visualizar(); // dibuja solo una vez
        }

        glutSwapBuffers();
    }
    else if (_instancia->modo == IGV_SELECCIONAR)
    {
        // ===== MODO SELECCIÓN: Buffer de color =====
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glViewport(0, 0, _instancia->get_ancho_ventana(), _instancia->get_alto_ventana());
        _instancia->camara.aplicar();

        _instancia->escena.visualizar_seleccion();

        glFlush();

        // LEER EL COLOR DEL PIXEL DONDE HACEMOS CLICK

        GLubyte pixel[3];
        glReadPixels(_instancia->cursorX, // x del ratón
                     _instancia->get_alto_ventana() - _instancia->cursorY, // invertir eje Y
                     1, 1, // leer 1 píxel
                     GL_RGB, GL_UNSIGNED_BYTE,
                     pixel);

        int codigo = pixel[0]; // usamos el canal rojo como ID de pieza

        // Si el código corresponde a una parte válida (1..4)
        if (codigo >= 1 && codigo <= 4)
        {
            _instancia->parte_seleccionada = codigo;
            _instancia->escena.set_parte_resaltada(codigo);
        }
        else
        {
            // No se ha seleccionado ninguna parte
            _instancia->parte_seleccionada = 0;
            _instancia->escena.set_parte_resaltada(0);
        }

        // Volver al modo visualización normal
        _instancia->modo = IGV_VISUALIZAR;

        glutPostRedisplay();
    }
}

/**
 * Método para control de eventos del ratón (clicks)
 * @param boton Botón del ratón pulsado (GLUT_LEFT_BUTTON, etc.)
 * @param estado Estado del botón (GLUT_DOWN o GLUT_UP)
 * @param x Coordenada X del cursor
 * @param y Coordenada Y del cursor
 */
void igvInterfaz::mouseFunc(int boton, int estado, int x, int y)
{
    if (boton == GLUT_LEFT_BUTTON && estado == GLUT_DOWN)
    {
        // Se ha pulsado el botón izquierdo
        _instancia->modo = IGV_SELECCIONAR;
        _instancia->cursorX = x;
        _instancia->cursorY = y;
        _instancia->boton_retenido = true;

        glutPostRedisplay(); // Redibujar para hacer la selección
    }
    else if (boton == GLUT_LEFT_BUTTON && estado == GLUT_UP)
    {
        // Se ha soltado el botón izquierdo
        _instancia->boton_retenido = false;
    }
}

/**
 * Método para control del arrastre del ratón (movimiento con botón pulsado)
 * @param x Nueva coordenada X del cursor
 * @param y Nueva coordenada Y del cursor
 */
void igvInterfaz::motionFunc(int x, int y)
{
    if (_instancia->boton_retenido && _instancia->parte_seleccionada > 0)
    {
        // Calcular desplazamiento del ratón
        int dx = x - _instancia->cursorX;
        int dy = y - _instancia->cursorY;

        // Actualizar posición del cursor
        _instancia->cursorX = x;
        _instancia->cursorY = y;

        // Mover la parte seleccionada según el desplazamiento
        float incremento = dx * 0.5f; // Sensibilidad del movimiento

        switch (_instancia->parte_seleccionada)
        {
        case 1: _instancia->escena.rotar_base(incremento);
            break;
        case 2: _instancia->escena.rotar_hombro(-dy * 0.5f);
            break; // Invertido para que sea intuitivo
        case 3: _instancia->escena.rotar_codo(-dy * 0.5f);
            break;
        case 4: _instancia->escena.abrir_pinza(dx * 0.001f);
            break;
        }

        glutPostRedisplay();
    }
}

/**
 * Función idle - se llama continuamente cuando no hay eventos
 */
void igvInterfaz::idleFunc()
{
    // Si la animación o la cámara orbital están activas, redibujar
    if (_instancia->escena.get_animacion_activa() ||
        _instancia->escena.get_camara_orbital_activa())
    {
        glutPostRedisplay();
    }
}

/**
 * Callback para gestionar las opciones del menú
 */
void igvInterfaz::menuFunc(int opcion)
{
    switch (opcion)
    {
    case MENU_EJES:
        _instancia->escena.set_ejes(!_instancia->escena.get_ejes());
        break;

    case MENU_NORMALES:
        _instancia->escena.cambiar_normales();
        break;

    case MENU_SOMBREADO:
        _instancia->escena.cambiar_visualizacion();
        break;

    case MENU_ANIMACION:
        _instancia->escena.activar_desactivar_animacion();
        break;

    case MENU_CAMARA_ORBITAL:
        _instancia->escena.activar_desactivar_camara_orbital();
        break;

    case MENU_CAMBIAR_VISTA:
        _instancia->cambiar_vista();
        break;

    case MENU_VIEWPORTS:
        _instancia->activar_viewports_multiples();
        break;

    case MENU_CAMBIAR_MODO:
        _instancia->cambiar_modo_interaccion();
        break;

    case MENU_RESETEAR_TRANS:
        _instancia->escena.resetear_transformaciones();
        break;

    case MENU_RESETEAR:
        _instancia->escena.resetear_robot();
        break;

    // ⬅️ NUEVO: Modos de flechas (Apartado E)
    case MENU_MODO_CAMARA:
        _instancia->cambiar_modo_flechas(MODO_CAMARA);
        break;

    case MENU_MODO_ROBOT:
        _instancia->cambiar_modo_flechas(MODO_ROBOT);
        break;

    case MENU_MODO_FOCO:
        _instancia->cambiar_modo_flechas(MODO_LUZ_FOCO);
        break;

        // ⬅️ NUEVO: Materiales del suelo
    case MENU_MATERIAL_ROJO:
        _instancia->escena.cambiar_material_suelo(0);
        break;

    case MENU_MATERIAL_VERDE:
        _instancia->escena.cambiar_material_suelo(1);
        break;

    case MENU_MATERIAL_AZUL:
        _instancia->escena.cambiar_material_suelo(2);
        break;

        // ⬅️ NUEVO: Texturas del suelo
    case MENU_TEXTURA_NINGUNA:
        _instancia->escena.cambiar_textura_suelo(0);
        break;

    case MENU_TEXTURA_MAPA:
        _instancia->escena.cambiar_textura_suelo(1);
        break;

    case MENU_TEXTURA_AJEDREZ:
        _instancia->escena.cambiar_textura_suelo(2);
        break;

    case MENU_TEXTURA_EXTRA:
        _instancia->escena.cambiar_textura_suelo(3);
        break;

    case MENU_ACTIVAR_TEXTURA:
        _instancia->escena.activar_desactivar_textura();
        break;

    case MENU_SALIR:
        exit(0);
        break;
    }

    glutPostRedisplay();
}

/**
 * Crear el menú contextual
 */
void igvInterfaz::crear_menu()
{
    int menu_id = glutCreateMenu(menuFunc);

    glutAddMenuEntry("Ejes (E)", MENU_EJES);
    glutAddMenuEntry("Normales (n)", MENU_NORMALES);
    glutAddMenuEntry("Sombreado Flat/Smooth (N)", MENU_SOMBREADO);
    glutAddMenuEntry("------------------------", -1);
    glutAddMenuEntry("Cambiar Vista (V)", MENU_CAMBIAR_VISTA);
    glutAddMenuEntry("Viewports Multiples", MENU_VIEWPORTS);
    glutAddMenuEntry("------------------------", -1);
    glutAddMenuEntry("Animacion Robot (A)", MENU_ANIMACION);
    glutAddMenuEntry("Camara Orbital (O)", MENU_CAMARA_ORBITAL);
    glutAddMenuEntry("------------------------", -1);

    // ⬅️ NUEVO: Submenú de modos de flechas
    glutAddMenuEntry("MODO FLECHAS", -1);
    glutAddMenuEntry("  Modo Camara", MENU_MODO_CAMARA);
    glutAddMenuEntry("  Modo Robot", MENU_MODO_ROBOT);
    glutAddMenuEntry("  Modo Foco", MENU_MODO_FOCO);
    glutAddMenuEntry("------------------------", -1);

    // ⬅️ NUEVO: Submenú de materiales
    glutAddMenuEntry("MATERIALES SUELO", -1);
    glutAddMenuEntry("  Material Rojo (Plastico)", MENU_MATERIAL_ROJO);
    glutAddMenuEntry("  Material Verde (Metal)", MENU_MATERIAL_VERDE);
    glutAddMenuEntry("  Material Azul (Goma)", MENU_MATERIAL_AZUL);
    glutAddMenuEntry("------------------------", -1);

    // ⬅️ NUEVO: Texturas
    glutAddMenuEntry("TEXTURAS SUELO", -1);
    glutAddMenuEntry("  Activar/Desactivar Textura", MENU_ACTIVAR_TEXTURA);
    glutAddMenuEntry("  Sin Textura", MENU_TEXTURA_NINGUNA);
    glutAddMenuEntry("  Textura Mapa.png", MENU_TEXTURA_MAPA);
    glutAddMenuEntry("  Textura Ajedrez", MENU_TEXTURA_AJEDREZ);
    glutAddMenuEntry("  Textura Extra", MENU_TEXTURA_EXTRA);
    glutAddMenuEntry("------------------------", -1);

    glutAddMenuEntry("Resetear Transformaciones (T)", MENU_RESETEAR_TRANS);
    glutAddMenuEntry("Resetear Robot (R)", MENU_RESETEAR);
    glutAddMenuEntry("------------------------", -1);
    glutAddMenuEntry("Salir (ESC)", MENU_SALIR);

    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

/**
 * M�todo para inicializar los callbacks GLUT
 */
void igvInterfaz::inicializa_callbacks()
{
    glutKeyboardFunc(keyboardFunc);
    glutReshapeFunc(reshapeFunc);
    glutDisplayFunc(displayFunc);

    glutMouseFunc(mouseFunc);
    glutMotionFunc(motionFunc);

    glutIdleFunc(idleFunc);

    crear_menu();

    glutSpecialFunc(specialFunc);
}

/**
 * M�todo para consultar el ancho de la ventana de visualizaci�n
 * @return El valor almacenado como ancho de la ventana de visualizaci�n
 */
int igvInterfaz::get_ancho_ventana()
{
    return ancho_ventana;
}

/**
 * M�todo para consultar el alto de la ventana de visualizaci�n
 * @return El valor almacenado como alto de la ventana de visualizaci�n
 */
int igvInterfaz::get_alto_ventana()
{
    return alto_ventana;
}

/**
 * M�todo para cambiar el ancho de la ventana de visualizaci�n
 * @param _ancho_ventana Nuevo valor para el ancho de la ventana de visualizaci�n
 * @pre Se asume que el par�metro tiene un valor v�lido
 * @post El ancho de ventana almacenado en la aplicaci�n cambia al nuevo valor
 */
void igvInterfaz::set_ancho_ventana(int _ancho_ventana)
{
    ancho_ventana = _ancho_ventana;
}

/**
 * M�todo para cambiar el alto de la ventana de visualizaci�n
 * @param _alto_ventana Nuevo valor para el alto de la ventana de visualizaci�n
 * @pre Se asume que el par�metro tiene un valor v�lido
 * @post El alto de ventana almacenado en la aplicaci�n cambia al nuevo valor
 */
void igvInterfaz::set_alto_ventana(int _alto_ventana)
{
    alto_ventana = _alto_ventana;
}

/**
 * Cambia entre las diferentes vistas de cámara
 */
void igvInterfaz::cambiar_vista()
{
    vista_actual++;
    if (vista_actual > 4) vista_actual = 0;

    // Desactivar viewports múltiples al cambiar vista individual
    if (vista_actual < 4)
    {
        viewports_multiples = false;
    }
    else
    {
        viewports_multiples = true;
    }

    // Configurar la cámara según la vista
    switch (vista_actual)
    {
    case 0: // Vista panorámica (por defecto)
        camara.set(IGV_PARALELA,
                   {8.0, 6.0, 10.0},
                   {0, 2.0, 0},
                   {0, 1.0, 0},
                   -4.0, 4.0, -4.0, 4.0,
                   -10, 200);
        break;

    case 1: // Vista de planta (desde arriba)
        camara.set(IGV_PARALELA,
                   {0, 10.0, 0}, // Posición arriba
                   {0, 0, 0}, // Mira al centro
                   {0, 0, -1}, // Up apunta al -Z
                   -5.0, 5.0, -5.0, 5.0,
                   -10, 200);
        break;

    case 2: // Vista de perfil (lateral derecha)
        camara.set(IGV_PARALELA,
                   {10.0, 2.0, 0}, // Posición lateral
                   {0, 2.0, 0}, // Mira al centro
                   {0, 1.0, 0}, // Up normal
                   -5.0, 5.0, -5.0, 5.0,
                   -10, 200);
        break;

    case 3: // Vista de alzado (frontal)
        camara.set(IGV_PARALELA,
                   {0, 2.0, 10.0}, // Posición frontal
                   {0, 2.0, 0}, // Mira al centro
                   {0, 1.0, 0}, // Up normal
                   -5.0, 5.0, -5.0, 5.0,
                   -10, 200);
        break;

    case 4: // Viewports múltiples
        viewports_multiples = true;
        break;
    }
}

/**
 * Activa/desactiva el modo de viewports múltiples
 */
void igvInterfaz::activar_viewports_multiples()
{
    viewports_multiples = !viewports_multiples;
    vista_actual = viewports_multiples ? 4 : 0;
}

/**
 * Callback para teclas especiales (flechas, Page Up/Down, etc.)
 */
void igvInterfaz::specialFunc(int key, int x, int y)
{
   int mod = glutGetModifiers();

   switch (_instancia->modo_flechas)
   {
      case MODO_ROBOT:
         // === MODO TRANSFORMAR ROBOT ===
         switch (key)
         {
            case GLUT_KEY_LEFT:
               if (mod == GLUT_ACTIVE_SHIFT)
                  _instancia->escena.rotar_robot_global(-5.0f); // Shift: rotar
               else
                  _instancia->escena.trasladar_robot(-0.2f, 0.0f, 0.0f); // Trasladar X
               break;

            case GLUT_KEY_RIGHT:
               if (mod == GLUT_ACTIVE_SHIFT)
                  _instancia->escena.rotar_robot_global(5.0f);
               else
                  _instancia->escena.trasladar_robot(0.2f, 0.0f, 0.0f);
               break;

            case GLUT_KEY_UP:
               if (mod == GLUT_ACTIVE_SHIFT)
                  _instancia->escena.trasladar_robot(0.0f, 0.0f, -0.2f); // Shift: Z
               else
                  _instancia->escena.trasladar_robot(0.0f, 0.2f, 0.0f); // Normal: Y
               break;

            case GLUT_KEY_DOWN:
               if (mod == GLUT_ACTIVE_SHIFT)
                  _instancia->escena.trasladar_robot(0.0f, 0.0f, 0.2f);
               else
                  _instancia->escena.trasladar_robot(0.0f, -0.2f, 0.0f);
               break;

            case GLUT_KEY_PAGE_UP:
               _instancia->escena.escalar_robot(0.1f); // Aumentar escala
               break;

            case GLUT_KEY_PAGE_DOWN:
               _instancia->escena.escalar_robot(-0.1f); // Reducir escala
               break;
         }
         break;

      case MODO_LUZ_FOCO:
         // ⬅️ NUEVO: === MODO MOVER LUZ FOCO ===
         switch (key)
         {
            case GLUT_KEY_LEFT:
               // Mover foco a la izquierda en X
               _instancia->escena.mover_foco(-0.2f, 0.0f, 0.0f);
               break;

            case GLUT_KEY_RIGHT:
               // Mover foco a la derecha en X
               _instancia->escena.mover_foco(0.2f, 0.0f, 0.0f);
               break;

            case GLUT_KEY_UP:
               // Subir foco en Y
               _instancia->escena.mover_foco(0.0f, 0.2f, 0.0f);
               break;

            case GLUT_KEY_DOWN:
               // Bajar foco en Y
               _instancia->escena.mover_foco(0.0f, -0.2f, 0.0f);
               break;

            // Page Up/Down no hacen nada en modo foco
         }
         break;
   }

   glutPostRedisplay();
}


/**
 * Cambia entre modo transformar robot y modo mover cámara
 */
void igvInterfaz::cambiar_modo_interaccion()
{
    modo_transformar_robot = !modo_transformar_robot;
}
