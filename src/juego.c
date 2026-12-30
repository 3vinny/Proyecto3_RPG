#include "juego.h"
#include "comunes.h"

void juego_inicializar(s_GameState *gs)
{
    if (gs == NULL) return;
    gs->ejecutando = false;
    gs->id_actual  = -1;
    grafo_crear(&gs->grafo); 
    abb_crear(&gs->abb);
    lista_crear(&gs->visitadas);
    // pendientes_crear(&gs->pendientes); comentado para avanzar otras cosas
}

void juego_destruir(s_GameState *gs)
{
    if (gs == NULL) return;
    grafo_destruir(&gs->grafo);
    abb_destruir(&gs->abb);
    lista_destruir(&gs->visitadas);
    // pendientes_destruir(&gs->pendientes); 
    gs->ejecutando = false;
}

int seleccionar_opcion(void)
{
    printf("Elige una opcion: ");
    return leer_entero_en_rango(1, 11);
}