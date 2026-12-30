#ifndef MAZMORRA_H
#define MAZMORRA_H
#include "juego.h"

void consultar_habitacion(s_GameState *gs);
void mostrar_vecinas(s_GameState *gs);
void moverse_habitacion(s_GameState *gs);
void imprimir_recorrido(int *recorrido, int cantidad);
void explorar_habitaciones(s_GameState *gs);
void mostrar_habitaciones_k(s_GameState *gs);
void buscar_ruta(s_GameState *gs);
bool cargar_mazmorra(s_GameState *gs, const char *nombre_archivo);
#endif