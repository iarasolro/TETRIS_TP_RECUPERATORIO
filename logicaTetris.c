#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "logicaTetris.h"
#include "Vector.h"
#include "GBT/gbt.h"

const Pieza CATALOGO_PIEZAS[11] = {
    //TETROMINOS CLÁSICOS
    // 0: I
    { .forma = {{0,0,0,0,0},
                {1,1,1,1,0},
                {0,0,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0}}, .dim = 4, .color = 1 },
    // 1: J
    { .forma = {{1,0,0,0,0},
                {1,1,1,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0}}, .dim = 3, .color = 2 },
    // 2: L
    { .forma = {{0,0,1,0,0},
                {1,1,1,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0}}, .dim = 3, .color = 3 },
    // 3: O
    { .forma = {{1,1,0,0,0},
                {1,1,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0}}, .dim = 2, .color = 4 },
    // 4: S
    { .forma = {{0,1,1,0,0},
                {1,1,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0}}, .dim = 3, .color = 5 },
    // 5: T
    { .forma = {{0,1,0,0,0},
                {1,1,1,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0}}, .dim = 3, .color = 6 },
    // 6: Z
    { .forma = {{1,1,0,0,0},
                {0,1,1,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0}}, .dim = 3, .color = 7 },

    //TETROMINOS MODO DX
    // 7: ox (1 solo mino)
    { .forma = {{1,0,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0}}, .dim = 1, .color = 8 },
    // 8: C
    { .forma = {{1,1,0,0,0},
                {1,0,0,0,0},
                {1,1,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0}}, .dim = 3, .color = 9 },
    // 9: P
    { .forma = {{1,1,0,0,0},
                {1,1,0,0,0},
                {1,0,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0}}, .dim = 3, .color = 10 },
    // 10: * Q
    { .forma = {{1,1,1,0,0},
                {1,1,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0},
                {0,0,0,0,0}}, .dim = 3, .color = 11 }
};

//TABLERO
void destruirTablero(Vector* v) {
    size_t tam = vectorSize(v);
    for (size_t i = 0; i < tam; i++) {
        int** pFila = (int**) vectorObtenerElem(v, i);
        if (pFila != NULL) {
            free(*pFila);
        }
    }
    vectorDestruir(v);
}

bool esFilaLlena(int* fila, int columnas) {
    int* fin = fila + columnas;
    for (int* actual = fila; actual < fin; actual++) {
        if (*actual == 0) {
            return false;
        }
    }
    return true;
}

void procesarLineasCompletas(EstadoJuego* juego) {
    //Limpio filas
    int lineasLimpiadas = 0;
    for (int i = 0; i < juego->filas; i++) {
        int** pFila = (int**)vectorObtenerElem(&juego->tablero, i);
        if (pFila == NULL) continue;

        int* filaActual = *pFila;

        if (esFilaLlena(filaActual, juego->columnas)) {
            memset(filaActual, 0, juego->columnas * sizeof(int));

            // Reordenamos y llevamos esta fila vacia al techo
            for (int j = i; j > 0; j--) {
                vectorIntercambiar(&juego->tablero, j, j - 1);
            }
            lineasLimpiadas++;
            // La nueva fila que ahora está en i podría estar llena. Restamos 1.
            i--;
        }
    }

    //Calculo puntos y bonos
    if (lineasLimpiadas > 0) {
        int puntosBase = 100 * lineasLimpiadas;
        int bono = 0;
        if (lineasLimpiadas == 2) bono = 50;
        else if (lineasLimpiadas == 3) bono = 150;
        else if (lineasLimpiadas == 4) bono = 300;

        juego->puntaje += (puntosBase + bono);
    }

}


//PIEZAS
Pieza generarPiezaNueva(bool modoDX, int anchoTablero){
    int limite = modoDX ? 11 : 7;
    int pieza = rand()%limite;

    Pieza nueva = CATALOGO_PIEZAS[pieza];

    nueva.x = (anchoTablero / 2) - (nueva.dim / 2);
    nueva.y = 0;

    return nueva;
}

bool hayColision(Vector* tablero, Pieza* p, int nuevoX, int nuevoY, bool modoDX, int columnas, int filas){
        for(int r = 0; r < p->dim; r++){
            for(int c = 0; c < p->dim; c++){
                if(p->forma[r][c]==1){
                     int posX = nuevoX + c;
                     int posY = nuevoY + r;

                     if (modoDX) {
                    // Tablero Circular. Al sumar 'columnas' antes del módulo, solucionamos calcular el módulo de números negativos.
                    posX = (posX + columnas) % columnas;
                } else {
                    // Modo Clásico. Chocar contra las paredes es colisión
                    if (posX < 0 || posX >= columnas) {
                        return true;
                    }
                }

                if (posY >= filas) { //Choca contra el fondo
                    return true;
                }
                if (posY >= 0) {
                    int** pFila = (int**)vectorObtenerElem(tablero, posY);

                    if (pFila != NULL) {
                        int* filaActual = *pFila;
                        // Verificamos si el casillero está ocupado
                        if (*(filaActual + posX) != 0) {
                            return true; // Colisión con una pieza anterior
                        }
                    }
                }
            }
            }
        }
    return false;
}

void rotarPieza(Pieza* p, bool izquierda) {
    // Transponemos la matriz
    for (int i = 0; i < p->dim; i++) {
        for (int j = i; j < p->dim; j++) {
            int aux = p->forma[i][j];
            p->forma[i][j] = p->forma[j][i];
            p->forma[j][i] = aux;
        }
    }

    // Inversión según la dirección
    if (izquierda) {
        // Rotar a la Izquierda: Invertimos las columnas
        for (int i = 0; i < p->dim / 2; i++) {
            for (int j = 0; j < p->dim; j++) {
                int aux = p->forma[i][j];
                p->forma[i][j] = p->forma[p->dim - 1 - i][j];
                p->forma[p->dim - 1 - i][j] = aux;
            }
        }
    } else {
        // Rotar a la Derecha: Invertimos las filas
        for (int i = 0; i < p->dim; i++) {
            for (int j = 0; j < p->dim / 2; j++) {
                int aux = p->forma[i][j];
                p->forma[i][j] = p->forma[i][p->dim - 1 - j];
                p->forma[i][p->dim - 1 - j] = aux;
            }
        }
    }
}

void fijarPiezaEnTablero(Vector* tablero, Pieza* p, bool modoDX, int columnas){
    for (int r = 0; r < p->dim; r++) {
        for (int c = 0; c < p->dim; c++) {
            if (p->forma[r][c] == 1) {
                int posY = p->y + r;
                int posX = p->x + c;
                if (modoDX) {
                    posX = (posX + columnas) % columnas;
                }
                if (posY >= 0) {
                    int** pFila = (int**)vectorObtenerElem(tablero, posY);
                    if (pFila != NULL) {
                        int* filaActual = *pFila;
                        // Guardamos el ID del color
                        *(filaActual + posX) = p->color;
                    }
                }
            }
        }
    }
}

//JUEGO

EstadoJuego* iniciarJuego(bool modoDX, int ancho, int alto) {
    if (!modoDX) {
        ancho = 10;
        alto = 20;
    }

    EstadoJuego* juego = (EstadoJuego*)malloc(sizeof(EstadoJuego));
    if (!juego) return NULL;

    juego->modoDX = modoDX;
    juego->columnas = ancho;
    juego->filas = alto;

    // Inicializamos el tablero vacío
    if (!vectorCrear(&juego->tablero, sizeof(int*))) {
        free(juego);
        return NULL;
    }

    bool inicializacionExitosa = true;
    int resultado;

    for (int i = 0; i < alto; i++) {
        int* nuevaFila = (int*)calloc(ancho, sizeof(int));

        if (!nuevaFila) {
            inicializacionExitosa = false;
            break;
        }

        resultado = vectorInsertar(&juego->tablero, &nuevaFila, i);

        if (resultado != TODO_OK) {
             free(nuevaFila);
             inicializacionExitosa = false;
             break;
        }
    }

    if (!inicializacionExitosa) {
        destruirTablero(&juego->tablero);
        free(juego);
        return NULL;
    }

    // Estadísticas iniciales
    juego->puntaje = 0;
    juego->piezasCaidas = 0;
    juego->enPausa = false;
    juego->gameOver = false;
    juego->cheatActivo = false;
    juego->antimateriaActiva = false;

    // Tiempos iniciales según requerimientos
    juego->velocidadCaidaMs = 1000.0f; // 1 segundo
    juego->toleranciaFijacionMs = juego->velocidadCaidaMs * 0.5f; // 50% de la velocidad
    juego->tiempoUltimoMovimiento = 0;
    juego->framesMostrarGuardado = 0;
    // Nombre (Lo llenamos después usando el input de GBT)
    juego->nombreJugador[0] = '\0';

    // Generamos las primeras dos piezas
    juego->piezaActual = generarPiezaNueva(juego->modoDX, juego->columnas);
    juego->piezaSiguiente = generarPiezaNueva(juego->modoDX, juego->columnas);

    return juego;
}

void juegoActualizarTick(EstadoJuego* juego, float msTranscurridos) {
    if (juego->framesMostrarGuardado > 0) {
        juego->framesMostrarGuardado--;
    }
    if (juego->gameOver || juego->enPausa) {
        return; // Si el juego terminó o está pausado, el tiempo no avanza
    }
    // Intentamos mover la pieza un casillero hacia abajo
    bool chocaAbajo = hayColision(&juego->tablero, &juego->piezaActual, juego->piezaActual.x, juego->piezaActual.y + 1, juego->modoDX, juego->columnas, juego->filas);

    if (!chocaAbajo) {
        // Camino libre. La pieza cae normalmente por la gravedad
        juego->tiempoUltimoMovimiento += msTranscurridos;

        if (juego->tiempoUltimoMovimiento >= juego->velocidadCaidaMs) {
            juego->piezaActual.y++;
            juego->tiempoUltimoMovimiento = 0;
        }
    }
    else {
        // Chocó contra el fondo u otra pieza. Comienza la tolerancia de fijación
        juego->tiempoUltimoMovimiento += msTranscurridos;

        if (juego->tiempoUltimoMovimiento >= juego->toleranciaFijacionMs) {

            if (juego->antimateriaActiva) {
                bool chocaPiso = false;
                for (int r = 0; r < juego->piezaActual.dim; r++) {
                    for (int c = 0; c < juego->piezaActual.dim; c++) {
                        if (juego->piezaActual.forma[r][c] == 1) {
                            if (juego->piezaActual.y + 1 + r >= juego->filas) chocaPiso = true;
                        }
                    }
                }

                if (!chocaPiso) {
                    juego->piezaActual.y++;
                    fijarPiezaAntimateria(&juego->tablero, &juego->piezaActual, juego->modoDX, juego->columnas);
                } else {
                    fijarPiezaEnTablero(&juego->tablero, &juego->piezaActual, juego->modoDX, juego->columnas);
                }
            } else {
                fijarPiezaEnTablero(&juego->tablero, &juego->piezaActual, juego->modoDX, juego->columnas);
            }

            procesarLineasCompletas(juego);

            if (hayColision(&juego->tablero, &juego->piezaActual, juego->piezaActual.x, juego->piezaActual.y, juego->modoDX, juego->columnas, juego->filas)) {
                 // Si al mover las filas, la pieza chocó, la fijamos en la posición donde está
                 fijarPiezaEnTablero(&juego->tablero, &juego->piezaActual, juego->modoDX, juego->columnas);
            }

            juego->piezasCaidas++;
            if (juego->piezasCaidas % 10 == 0) {
                juego->velocidadCaidaMs = juego->velocidadCaidaMs * 0.97f;
                juego->toleranciaFijacionMs = juego->velocidadCaidaMs * 0.5f;
            }

            // Preparo la nueva pieza
            juego->piezaActual = juego->piezaSiguiente;
            juego->piezaSiguiente = generarPiezaNueva(juego->modoDX, juego->columnas);
            juego->tiempoUltimoMovimiento = 0;

            // Verifico game over
            if (hayColision(&juego->tablero, &juego->piezaActual, juego->piezaActual.x, juego->piezaActual.y, juego->modoDX, juego->columnas, juego->filas)) {
                juego->gameOver = true;
            }
        }
    }
}

void moverPiezaLateral(EstadoJuego* juego, int direccion) {
    // direccion: -1 (Izquierda) o 1 (Derecha)
    int nuevoX = juego->piezaActual.x + direccion;

    if (!hayColision(&juego->tablero, &juego->piezaActual, nuevoX, juego->piezaActual.y, juego->modoDX, juego->columnas, juego->filas)) {
        juego->piezaActual.x = nuevoX;
        juego->tiempoUltimoMovimiento = 0;
    }
}

void forzarCaidaPieza(EstadoJuego* juego) {
    if (juego->gameOver || juego->enPausa) {
        return;
    }

    bool chocaAbajo = hayColision(&juego->tablero, &juego->piezaActual,
                                  juego->piezaActual.x, juego->piezaActual.y + 1,
                                  juego->modoDX, juego->columnas, juego->filas);

    if (!chocaAbajo) {
        juego->piezaActual.y++;
        juego->tiempoUltimoMovimiento = 0;


        int puntosCaida = 5;

        if (juego->velocidadCaidaMs < 800.0f) puntosCaida += 5;
        if (juego->velocidadCaidaMs < 500.0f) puntosCaida += 15;

        juego->puntaje += puntosCaida;
    } else {
        // Forzamos la fijación saltando la tolerancia
        juego->tiempoUltimoMovimiento = juego->toleranciaFijacionMs;
    }
}

bool guardarPartida(EstadoJuego* juego, const char* rutaArchivo) {
    FILE* arch = fopen(rutaArchivo, "wb");
    if (!arch) return false;

    fwrite(juego, sizeof(EstadoJuego), 1, arch);

    for (int i = 0; i < juego->filas; i++) {
        int** pFila = (int**)vectorObtenerElem(&juego->tablero, i);
        if (pFila != NULL) {
            int* filaActual = *pFila;
            fwrite(filaActual, sizeof(int), juego->columnas, arch);
        }
    }

    fclose(arch);
    return true;
}

EstadoJuego* cargarPartida(const char* rutaArchivo) {
    FILE* arch = fopen(rutaArchivo, "rb");
    if (!arch) return NULL;

    EstadoJuego* juego = (EstadoJuego*)malloc(sizeof(EstadoJuego));
    if (!juego) {
        fclose(arch);
        return NULL;
    }

    fread(juego, sizeof(EstadoJuego), 1, arch);

    vectorCrear(&juego->tablero, sizeof(int*));

    for (int i = 0; i < juego->filas; i++) {
        int* nuevaFila = (int*)calloc(juego->columnas, sizeof(int));
        if (nuevaFila) {
            fread(nuevaFila, sizeof(int), juego->columnas, arch);
            vectorInsertar(&juego->tablero, &nuevaFila, i);
        }
    }
    fclose(arch);
    return juego;
}

void guardarConfiguracion(ConfiguracionJuego* config) {
    FILE* arch = fopen("config.dat", "wb");
    if (arch) {
        fwrite(config, sizeof(ConfiguracionJuego), 1, arch);
        fclose(arch);
    }
}

void cargarConfiguracion(ConfiguracionJuego* config) {
    FILE* arch = fopen("config.dat", "rb");
    if (arch) {
        fread(config, sizeof(ConfiguracionJuego), 1, arch);
        fclose(arch);
    } else {
        // Valores por defecto
        config->modoDX = false;
        config->anchoTablero = 10;
        config->velocidadInicial = 1000.0f;
        config->anchoLogico = 320;
        config->altoLogico = 200;
        config->usarPaletaPastel = false;
    }
}

void registrarEstadistica(const char* nombre, int puntaje) {
    Estadistica est;
    FILE* arch = fopen("stats.dat", "rb+");
    bool encontrado = false;

    if (!arch) {
        arch = fopen("stats.dat", "wb+");
    }

    if (arch) {
        while (fread(&est, sizeof(Estadistica), 1, arch)) {
            if (strcmp(est.nombreJugador, nombre) == 0) {
                encontrado = true;
                if (puntaje > est.puntajeMaximo) {
                    est.puntajeMaximo = puntaje;
                    fseek(arch, -(long int)sizeof(Estadistica), SEEK_CUR);
                    fwrite(&est, (long int)sizeof(Estadistica), 1, arch);
                }
                break;
            }
        }
        if (!encontrado) {
            strcpy(est.nombreJugador, nombre);
            est.puntajeMaximo = puntaje;
            fseek(arch, 0, SEEK_END);
            fwrite(&est, sizeof(Estadistica), 1, arch);
        }
        fclose(arch);
    }
}

int obtenerEstadistica(const char* nombre) {
    Estadistica est;
    FILE* arch = fopen("stats.dat", "rb");
    if (arch) {
        while (fread(&est, sizeof(Estadistica), 1, arch)) {
            if (strcmp(est.nombreJugador, nombre) == 0) {
                fclose(arch);
                return est.puntajeMaximo;
            }
        }
        fclose(arch);
    }
    return 0; // Si no existe el jugador, su record es 0
}

void espejarTablero(EstadoJuego* juego) {
    // Tablero temporal para hacer el reflejo
    Vector tableroTemp;
    vectorCrear(&tableroTemp, sizeof(int*));
    for (int i = 0; i < juego->filas; i++) {
        int* nuevaFila = (int*)calloc(juego->columnas, sizeof(int));
        int* filaOriginal = *(int**)vectorObtenerElem(&juego->tablero, i);
        // Volteamos horizontalmente
        for (int c = 0; c < juego->columnas; c++) {
            nuevaFila[c] = filaOriginal[juego->columnas - 1 - c];
        }
        vectorInsertar(&tableroTemp, &nuevaFila, i);
    }

    // Verificamos si este nuevo tablero choca contra la pieza que está cayendo
    bool colision = false;
    for (int r = 0; r < juego->piezaActual.dim; r++) {
        for (int c = 0; c < juego->piezaActual.dim; c++) {
            if (juego->piezaActual.forma[r][c] == 1) {
                int posX = juego->piezaActual.x + c;
                if (juego->modoDX) posX = (posX + juego->columnas) % juego->columnas;
                int posY = juego->piezaActual.y + r;

                if (posY >= 0 && posY < juego->filas && posX >= 0 && posX < juego->columnas) {
                    int* filaEspejada = *(int**)vectorObtenerElem(&tableroTemp, posY);
                    if (filaEspejada[posX] != 0) colision = true; // Choca
                }
            }
        }
    }

    if (!colision) {
        for (int i = 0; i < juego->filas; i++) {
            int* filaOriginal = *(int**)vectorObtenerElem(&juego->tablero, i);
            int* filaNueva = *(int**)vectorObtenerElem(&tableroTemp, i);
            memcpy(filaOriginal, filaNueva, juego->columnas * sizeof(int));
        }
    }
    for (int i = 0; i < juego->filas; i++) {
        free(*(int**)vectorObtenerElem(&tableroTemp, i));
    }
    vectorDestruir(&tableroTemp);
}

void fijarPiezaAntimateria(Vector* tablero, Pieza* p, bool modoDX, int columnas) {
    for (int r = 0; r < p->dim; r++) {
        for (int c = 0; c < p->dim; c++) {
            if (p->forma[r][c] == 1) {
                int posY = p->y + r;
                int posX = p->x + c;
                if (modoDX) posX = (posX + columnas) % columnas;

                if (posY >= 0 && posY < vectorSize(tablero)) {
                    int* filaActual = *(int**)vectorObtenerElem(tablero, posY);
                    if (filaActual[posX] != 0) {
                        filaActual[posX] = 0;
                    } else {
                        filaActual[posX] = p->color;
                    }
                }
            }
        }
    }
}
