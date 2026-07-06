#ifndef LOGICATETRIS_H_INCLUDED
#define LOGICATETRIS_H_INCLUDED
#include "Vector.h"
#include <stdbool.h>

#define MAX_DIM 5
#define MAX_NOMBRE 20

typedef struct {
    int forma[MAX_DIM][MAX_DIM]; // matriz que dibuja la pieza (0 = vacío, 1 = mino)
    int dim;                     // La dimensión de giro (2 para 'O', 3 para 'T', 4 para 'I')
    int x;                       // Posición eje X en el tablero (columnas)
    int y;                       // Posición eje Y en el tablero (filas)
    int color;                   // ID del color para la interfaz gráfica GBT
} Pieza;

typedef struct {
    bool modoDX;
    int anchoTablero;
    float velocidadInicial;
    int anchoLogico;
    int altoLogico;
    bool usarPaletaPastel;
} ConfiguracionJuego;

typedef struct {
    char nombreJugador[MAX_NOMBRE];
    int puntajeMaximo;
} Estadistica;

typedef struct {
    Vector tablero;
    int filas;
    int columnas;
    bool modoDX;

    // Piezas
    Pieza piezaActual;
    Pieza piezaSiguiente;

    // Datos del Jugador y Partida
    char nombreJugador[MAX_NOMBRE];
    int puntaje;
    int piezasCaidas;
    bool enPausa;
    bool gameOver;
    bool cheatActivo;
    // Tiempos y Dificultad
    float velocidadCaidaMs;       // baja 3% cada 10 piezas
    float toleranciaFijacionMs;   // 50% de la velocidad de caída
    int tiempoUltimoMovimiento;   // Para resetear la tolerancia si el jugador sigue moviendo la pieza
    int puntajeMaximoJugador;
    int framesMostrarGuardado;
    bool antimateriaActiva;
} EstadoJuego;


extern const Pieza CATALOGO_PIEZAS[11];

//TABLERO
void destruirTablero(Vector* v);
bool esFilaLlena(int* fila, int columnas);
void fijarPiezaEnTablero(Vector* tablero, Pieza* p, bool modoDX, int columnas);

//PIEZAS
Pieza generarPiezaNueva(bool modoDX, int anchoTablero);
bool hayColision(Vector* tablero, Pieza* p, int nuevoX, int nuevoY, bool modoDX, int columnas, int filas);
void rotarPieza(Pieza* p, bool izquierda);

//JUEGO
void procesarLineasCompletas(EstadoJuego* juego);
void juegoActualizarTick(EstadoJuego* juego, float msTranscurridos);
EstadoJuego* iniciarJuego(bool modoDX, int ancho, int alto);
void moverPiezaLateral(EstadoJuego* juego, int direccion);
void forzarCaidaPieza(EstadoJuego* juego);
bool guardarPartida(EstadoJuego* juego, const char* rutaArchivo);
EstadoJuego* cargarPartida(const char* rutaArchivo);

//CONFIGURACION
void guardarConfiguracion(ConfiguracionJuego* config);
void cargarConfiguracion(ConfiguracionJuego* config);
void registrarEstadistica(const char* nombre, int puntaje);
int obtenerEstadistica(const char* nombre);

//EXTRA
void espejarTablero(EstadoJuego* juego);
void fijarPiezaAntimateria(Vector* tablero, Pieza* p, bool modoDX, int columnas);

#endif // LOGICATETRIS_H_INCLUDED
