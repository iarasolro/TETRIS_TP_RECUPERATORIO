/*
Apellido: Rodriguez, Iara Sol
DNI: 42247089
Usuario: iarasolro
Entrega: Si
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include "logicaTetris.h"
#include "GBT/gbt.h"
#include "Graficos.h"

int main(int argc, char* argv[])
{   srand(time(NULL));

    // Cargar configuración perdurable
    ConfiguracionJuego config;
    cargarConfiguracion(&config);

    // FORZAR 10 COLUMNAS SI EL MODO ES CLASICO AL INICIAR
    if (!config.modoDX) {
        config.anchoTablero = 10;
    }

    // Leer argumentos de consola (Sobreescriben la configuración guardada)
    int escala = 2;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-vga") == 0) {
            config.anchoLogico = 640;
            config.altoLogico = 480;
        } else if (strcmp(argv[i], "-cga") == 0) {
            config.anchoLogico = 320;
            config.altoLogico = 200;
        } else if (strncmp(argv[i], "-escala=", 8) == 0) {
            escala = atoi(argv[i] + 8);
        }
    }

    // INICIALIZACIÓN
    gbt_iniciar();
    gbt_crear_ventana("TETRIS", config.anchoLogico, config.altoLogico, escala);
    gbt_aplicar_paleta(config.usarPaletaPastel ? paletaPastel : paletaTetris, 16, GBT_FORMATO_888);

    bool aplicacionCorriendo = true;
    char nombreJugador[MAX_NOMBRE] = "";
    bool nombreIngresado = false;

    // BUCLE DEL JUEGO
    while (aplicacionCorriendo) {
        if (!nombreIngresado) {
            bool esperandoInicio = true;
            int frameCounter = 0;
            while(esperandoInicio) {
                gbt_procesar_entrada();
                if (gbt_obtener_tecla_presionada() == GBTK_ENTER) esperandoInicio = false;

                gbt_borrar_backbuffer(0);
                dibujarPantallaPresentacion(frameCounter, config.anchoLogico, config.altoLogico);
                gbt_volcar_backbuffer();
                gbt_esperar(16);
                frameCounter++;
            }

            int indiceNombre = 0;
            bool enMenuNombre = true;
            while(enMenuNombre) {
                gbt_procesar_entrada();
                eGBT_Tecla tecla = gbt_obtener_tecla_presionada();
                if (tecla != GBTK_DESCONOCIDA) {
                    if (tecla == GBTK_ENTER && indiceNombre > 0) {
                        enMenuNombre = false;
                        nombreIngresado = true;
                    } else if (tecla == GBTK_RETROCESO && indiceNombre > 0) {
                        indiceNombre--;
                        nombreJugador[indiceNombre] = '\0';
                    } else {
                        int valorTecla = (int)tecla & 0xFF;
                        if (((valorTecla >= 65 && valorTecla <= 90) || (valorTecla >= 97 && valorTecla <= 122)) && indiceNombre < MAX_NOMBRE - 1) {
                            if (valorTecla >= 97) valorTecla -= 32;
                            nombreJugador[indiceNombre] = (char)valorTecla;
                            indiceNombre++;
                            nombreJugador[indiceNombre] = '\0';
                        }
                    }
                }
                gbt_borrar_backbuffer(3); // Fondo azul para nombre
                dibujarTexto8x8("INGRESE SU NOMBRE:", 20, 50, 10);
                dibujarTexto16x16(nombreJugador, 20, 70, 6);
                gbt_volcar_backbuffer();
                gbt_esperar(16);
            }
        }

        // MENÚ DE CONFIGURACIONES
        int opcion = 0;
        bool enMenu = true;
        bool cargarPartidaFlag = false;

        while(enMenu) {
            gbt_procesar_entrada();
            eGBT_Tecla tecla = gbt_obtener_tecla_presionada();

            if (tecla != GBTK_DESCONOCIDA) {
                if (tecla == GBTK_ABAJO) opcion = (opcion + 1) % 7;
                else if (tecla == GBTK_ARRIBA) opcion = (opcion - 1 + 7) % 7;

                if (tecla == GBTK_DERECHA || tecla == GBTK_IZQUIERDA) {
                    if (opcion == 0) {
                        config.modoDX = !config.modoDX;
                        // Forzamos el ancho a 10 si pasamos a clasico
                        if (!config.modoDX) {
                            config.anchoTablero = 10;
                        }
                    }
                    else if (opcion == 1 && config.modoDX) {
                        int dir = (tecla == GBTK_DERECHA) ? 1 : -1;
                        config.anchoTablero += dir;
                        if (config.anchoTablero < 8) config.anchoTablero = 8;
                        if (config.anchoTablero > 16) config.anchoTablero = 16;
                    } else if (opcion == 2) {
                        if (tecla == GBTK_DERECHA && config.velocidadInicial > 200.0f) config.velocidadInicial -= 100.0f;
                        if (tecla == GBTK_IZQUIERDA && config.velocidadInicial < 2000.0f) config.velocidadInicial += 100.0f;
                    } else if (opcion == 3) {
                        if (config.anchoLogico == 320) { config.anchoLogico = 640; config.altoLogico = 480; }
                        else { config.anchoLogico = 320; config.altoLogico = 200; }
                        gbt_destruir_ventana();
                        gbt_crear_ventana("TETRIS", config.anchoLogico, config.altoLogico, escala);
                        gbt_aplicar_paleta(config.usarPaletaPastel ? paletaPastel : paletaTetris, 16, GBT_FORMATO_888);
                    } else if (opcion == 4) {
                        config.usarPaletaPastel = !config.usarPaletaPastel;
                        gbt_aplicar_paleta(config.usarPaletaPastel ? paletaPastel : paletaTetris, 16, GBT_FORMATO_888);
                    }
                    guardarConfiguracion(&config);
                }
                if (tecla == GBTK_ENTER) {
                    if (opcion == 5) enMenu = false;
                    else if (opcion == 6) { cargarPartidaFlag = true; enMenu = false; }
                }
                if (tecla == GBTK_ESCAPE) { aplicacionCorriendo = false; break; }
            }

            gbt_borrar_backbuffer(13);

            // Menu responsive
            int margenX = config.anchoLogico / 6;  // Margen izquierdo al 16% de la pantalla
            int inicioY = config.altoLogico / 10;  // Título al 10% desde arriba
            int pasoY   = config.altoLogico / 14;  // Espaciado uniforme entre opciones

            char buffer[50];
            dibujarTexto16x16("OPCIONES", margenX, inicioY, 10);
            sprintf(buffer, "MODO %s", config.modoDX ? "DX" : "CLASICO");
            dibujarTexto8x8(buffer, margenX, inicioY + (pasoY * 2), opcion == 0 ? 10 : 2);
            sprintf(buffer, "ANCHO %d", config.anchoTablero);
            dibujarTexto8x8(buffer, margenX, inicioY + (pasoY * 3), opcion == 1 ? 10 : (config.modoDX ? 2 : 1));
            sprintf(buffer, "VELOCIDAD %d", (int)config.velocidadInicial);
            dibujarTexto8x8(buffer, margenX, inicioY + (pasoY * 4), opcion == 2 ? 10 : 2);
            sprintf(buffer, "RESOLUCION %dx%d", config.anchoLogico, config.altoLogico);
            dibujarTexto8x8(buffer, margenX, inicioY + (pasoY * 5), opcion == 3 ? 10 : 2);
            sprintf(buffer, "PALETA %s", config.usarPaletaPastel ? "PASTEL" : "CLASICA");
            dibujarTexto8x8(buffer, margenX, inicioY + (pasoY * 6), opcion == 4 ? 10 : 2);
            dibujarTexto8x8("JUGAR", margenX, inicioY + (pasoY * 8), opcion == 5 ? 10 : 2);
            dibujarTexto8x8("CARGAR PARTIDA", margenX, inicioY + (pasoY * 9), opcion == 6 ? 10 : 2);
            dibujarTexto8x8("ESC PARA SALIR DEL JUEGO", margenX, inicioY + (pasoY * 10), 10);

            gbt_volcar_backbuffer();
            gbt_esperar(16);
        }

        if (!aplicacionCorriendo) break;

        // BUCLE PRINCIPAL DEL JUEGO
        EstadoJuego* juego = NULL;
        if (cargarPartidaFlag) {
            juego = cargarPartida("partida.dat");
            if (!juego) juego = iniciarJuego(config.modoDX, config.anchoTablero, 20);
        } else {
            juego = iniciarJuego(config.modoDX, config.anchoTablero, 20);
            juego->velocidadCaidaMs = config.velocidadInicial;
        }

        // Copiar nombre y cargar estadística
        if (juego) {
            strcpy(juego->nombreJugador, nombreJugador);
            juego->puntajeMaximoJugador = obtenerEstadistica(nombreJugador);
        }

        int tamCasillero = (config.altoLogico == 480) ? 20 : 10;
        bool enPartida = true;

        int delayAbajo = 0, delayIzq = 0, delayDer = 0;

        while (enPartida && juego != NULL) {
            gbt_procesar_entrada();
            eGBT_Tecla tecla = gbt_obtener_tecla_presionada();

            // Lógica de escape y movimiento con retardos
            if (juego->gameOver) {
                if (tecla == GBTK_ENTER) {
                    registrarEstadistica(juego->nombreJugador, juego->puntaje);
                    char nombreTemp[MAX_NOMBRE];
                    strcpy(nombreTemp, juego->nombreJugador);
                    destruirTablero(&juego->tablero);
                    free(juego);

                    // Creo un juego nuevo instantáneamente
                    juego = iniciarJuego(config.modoDX, config.anchoTablero, 20);
                    juego->velocidadCaidaMs = config.velocidadInicial;
                    strcpy(juego->nombreJugador, nombreTemp);
                    juego->puntajeMaximoJugador = obtenerEstadistica(nombreTemp);

                } else if (tecla == GBTK_ESCAPE) {
                    // ESCAPE sale al menú
                    registrarEstadistica(juego->nombreJugador, juego->puntaje);
                    enPartida = false;
                }

                }
                else {
                if (tecla == GBTK_p) juego->enPausa = !juego->enPausa;
                else if (tecla == GBTK_ESCAPE) enPartida = false; // Sale al menú

                if (!juego->enPausa) {
                    // Control ABAJO (Caída rápida)
                    if (tecla == GBTK_ABAJO) {
                        forzarCaidaPieza(juego);
                        delayAbajo = 0;
                    } else if (gbt_tecla_sostenida(GBTK_ABAJO)) {
                        delayAbajo++;
                        if (delayAbajo > 2) { forzarCaidaPieza(juego); delayAbajo = 2; }
                    }

                    // Control IZQUIERDA
                    if (tecla == GBTK_IZQUIERDA) {
                        moverPiezaLateral(juego, -1);
                        delayIzq = 0;
                    } else if (gbt_tecla_sostenida(GBTK_IZQUIERDA)) {
                        delayIzq++;
                        if (delayIzq > 4) { moverPiezaLateral(juego, -1); delayIzq = 4; }
                    }

                    // Control DERECHA
                    if (tecla == GBTK_DERECHA) {
                        moverPiezaLateral(juego, 1);
                        delayDer = 0;
                    } else if (gbt_tecla_sostenida(GBTK_DERECHA)) {
                        delayDer++;
                        if (delayDer > 4) { moverPiezaLateral(juego, 1); delayDer = 4; }
                    }

                    // Controles de Rotación y Guardado
                    if (tecla == GBTK_z) rotarPieza(&juego->piezaActual, true);
                    else if (tecla == GBTK_x) rotarPieza(&juego->piezaActual, false);
                    else if (tecla == GBTK_g) {
                        if (guardarPartida(juego, "partida.dat")) {
                            juego->framesMostrarGuardado = 120; // Aproximadamente 2 segundos a 60fps
                        }
                    }
                    else if (tecla == GBTK_c) {
                    // ACTIVAR CHEAT (Más lento)
                        if (!juego->cheatActivo) {
                            juego->velocidadCaidaMs += 500.0f;
                            juego->toleranciaFijacionMs = juego->velocidadCaidaMs * 0.5f;
                            juego->cheatActivo = true;
                        }
                    }
                    else if (tecla == GBTK_v) {
                    // DESACTIVAR CHEAT (Vuelve a la normalidad)
                        if (juego->cheatActivo) { // Solo resta si estaba prendido
                            if(juego->velocidadCaidaMs > 500.0f){
                                    juego->velocidadCaidaMs -= 500.0f;
                                    juego->toleranciaFijacionMs = juego->velocidadCaidaMs * 0.5f;
                            }
                            juego->cheatActivo = false;
                        }
                    }
                    else if (tecla == GBTK_m) {
                        espejarTablero(juego);
                    }
                    else if (tecla == GBTK_n) {
                        juego->antimateriaActiva = !juego->antimateriaActiva;
                    }
                    juegoActualizarTick(juego, 16.0f);
                }
            }

            dibujarJuego(juego, tamCasillero, config.anchoLogico, config.altoLogico);
            gbt_esperar(16);
        }

        if (juego != NULL) {
            destruirTablero(&juego->tablero);
            free(juego);
        }
    }

    gbt_destruir_ventana();
    gbt_cerrar();
    return 0;
}
