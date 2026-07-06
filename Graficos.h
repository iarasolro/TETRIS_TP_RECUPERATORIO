#ifndef GRAFICOS_H_INCLUDED
#define GRAFICOS_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include "logicaTetris.h"
#include "Vector.h"
#include "GBT/gbt.h"

typedef struct {
    uint8_t ancho;
    uint8_t mapa[8][8];
} LetraVariable;

extern const uint8_t fuente_16x16[26][16][16];
extern const uint8_t numeros_8x8[10][8][8];
extern const uint8_t letras_8x8[26][8][8];
extern const uint8_t fuente_16x16[26][16][16];
extern tGBT_ColorRGB paletaTetris[16];
extern tGBT_ColorRGB paletaPastel[16];

void dibujarPantallaPresentacion(int frameCount, int anchoVentana, int altoVentana);
void dibujar_mino(int posX, int posY, int tamCasillero, uint8_t colorIndice);
void dibujarCaracter8x8(char c, int posX, int posY, uint8_t colorIndice);
void dibujarTexto8x8(const char* texto, int x, int y, uint8_t colorIndice);
void dibujarCaracter16x16(char c, int posX, int posY, uint8_t colorIndice);
void dibujarTexto16x16(const char* texto, int x, int y, uint8_t colorIndice);
void dibujarJuego(EstadoJuego* juego, int tamCasillero, int anchoVentana, int altoVentana);
void dibujarTextoVariable(const char* texto, int x, int y, uint8_t colorIndice);
int dibujarCaracterVariable(char c, int posX, int posY, uint8_t colorIndice);


#endif // GRAFICOS_H_INCLUDED
