#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"
#include "comunes.h"

/* ==== FUNCIONES LOCALES PARA EVITAR REPETICIONES ==== */
static int *grafo_mapear_ids(s_Grafo *grafo, int *out)
{
    int n = grafo->num_vertices;
    int *ids = malloc(n * sizeof(int));
    if (!ids) return NULL;
    int m = 0;

    for (s_Vertice *v = grafo->vertices; v && m < n; v = v->siguiente) 
    {
        ids[m++] = v->id;
    }
    *out = m;
    return ids;
}

static int grafo_indice_por_id(int *ids, int n, int id)
{
    for (int i = 0; i < n; i++)
        if (ids[i] == id) return i;
    return -1;
}

static s_Vertice *grafo_vertice_por_indice(s_Grafo *grafo, int idx)
{
    s_Vertice *v = grafo->vertices;
    for (int i = 0; i < idx && v; i++) v = v->siguiente;
    return v;
}

/* ==== FUNCIONES: INICIAR/DESTRUIR ==== */
void grafo_crear(s_Grafo *grafo)
{
    if (grafo == NULL) return;

    grafo->vertices = NULL;
    grafo->num_vertices = 0;
    grafo->num_aristas = 0;
}

void grafo_destruir(s_Grafo *grafo)
{
    if(grafo == NULL)
    {
        error("Grafo inexistente");
        return;
    }

    s_Vertice *v = grafo->vertices;

    while(v != NULL) // Recorre todos los vertices hasta que sea NULL
    {
        s_Adyacente *adyacente = v->adyacentes;

        while(adyacente != NULL) // Recorre los vertices adyacentes hasta que sea NULL
        {
            s_Adyacente *sig_adyacente = adyacente->siguiente;
            free(adyacente);
            adyacente = sig_adyacente; 
        }

        s_Vertice *sig_v = v->siguiente;
        free(v);
        v = sig_v;
    }

    grafo->vertices = NULL;
    grafo->num_vertices = 0;
    grafo->num_aristas = 0;
}

/* ==== VERTICES ==== */
bool grafo_agregar_vertice(s_Grafo *grafo, int id)
{
    if(grafo == NULL)
    {
        error("Grafo inexistente");
        return false;
    }

    s_Vertice *v = grafo->vertices;
    s_Vertice *ultimo_v = NULL; 

    while(v != NULL) // Comprueba si el id ya existe
    {
        if(v->id == id) 
        {
            error("El vertice ya existe");
            return false;
        }
        ultimo_v = v;
        v = v->siguiente;
    }

    s_Vertice *nuevo_v= malloc(sizeof(struct s_Vertice));

    if(nuevo_v == NULL)
    {
        error("Memoria insuficiente");
        return false;
    }

    nuevo_v->adyacentes = NULL;
    nuevo_v->id = id;
    nuevo_v->siguiente = NULL;

    if(ultimo_v == NULL)
        grafo->vertices = nuevo_v;
    else
        ultimo_v->siguiente = nuevo_v;

    grafo->num_vertices++;

    return true;
}

bool grafo_eliminar_vertice(s_Grafo *grafo, int id)
{
    if (grafo == NULL)
    {
        error("Grafo inexistente");
        return false;
    }
    // 1. Encontrar y desligar el vértice de la lista de vértices
    s_Vertice *ant = NULL;
    s_Vertice *v = grafo->vertices;
    while (v != NULL && v->id != id)
    {
        ant = v;
        v = v->siguiente;
    }
    if (v == NULL) return false;

    // 2. Contar cuántas aristas se destruyen (para actualizar num_aristas)
    int eliminadas = 0;
    s_Adyacente *ady = v->adyacentes;
    while (ady != NULL)
    {
        s_Adyacente *sig = ady->siguiente;
        free(ady);
        eliminadas++;
        ady = sig;
    }
    grafo->num_aristas -= eliminadas;

    // 3. Recorrer cada vértice restante y eliminar aristas hacia 'id'
    for (s_Vertice *u = grafo->vertices; u != NULL; u = u->siguiente)
    {
        if (u == v) continue;
        quitar_adyacente(u, id);
    }

    // 4. Liberar la lista de adyacencia del vértice eliminado y el nodo
    if (ant == NULL)
        grafo->vertices = v->siguiente;
    else
        ant->siguiente = v->siguiente;
    
    free(v);
    grafo->num_vertices--;
    return true;
}

bool grafo_existe_vertice(s_Grafo *grafo, int id)
{
    if(grafo_buscar_vertice(grafo, id) != NULL) return true;
    else return false;
}

s_Vertice *grafo_buscar_vertice(s_Grafo *grafo, int id) // NULL si no existe
{
    if(grafo == NULL)
    {
        error("Grafo inexistente");
        return NULL;
    }

    s_Vertice *v = grafo->vertices;

    while(v != NULL)
    {
        if(v->id == id) return v;
        v = v->siguiente;
    }

    return NULL;
}

/* ==== ARISTAS ==== */
bool agregar_adyacente(s_Vertice *v, int id_vecino)
{
    if (v == NULL) return false;
    s_Adyacente *nuevo_a = malloc(sizeof(s_Adyacente));

    if(nuevo_a == NULL)
    {
        error("Memoria insuficiente");
        return false;
    }

    nuevo_a->id_vecino = id_vecino;
    nuevo_a->siguiente = v->adyacentes; 
    v->adyacentes = nuevo_a;

    return true;
}

bool quitar_adyacente(s_Vertice *v, int id_vecino)
{
    s_Adyacente *adyacente = v->adyacentes;
    s_Adyacente *anterior_a = NULL;

    while(adyacente != NULL)
    {
        if(adyacente->id_vecino == id_vecino)
        {
            if(anterior_a == NULL)
                v->adyacentes = adyacente->siguiente;
            else
                anterior_a->siguiente = adyacente->siguiente;

            free(adyacente);
            return true;
        }
        anterior_a = adyacente;
        adyacente = adyacente->siguiente;
    }

    return false;
}

bool grafo_agregar_arista(s_Grafo *grafo, int id_a, int id_b)
{
    if(grafo == NULL)
    {
        error("Grafo inexistente");
        return false;
    }

    if(id_a == id_b)
    {
        error("No se permiten los mismos vertices");
        return false;
    }

    s_Vertice *a = grafo_buscar_vertice(grafo, id_a);
    s_Vertice *b = grafo_buscar_vertice(grafo, id_b);

    if(a == NULL || b == NULL)
    {
        error("Vertice inexistente");
        return false;
    }

    s_Adyacente *adyacente = a->adyacentes;

    while(adyacente != NULL) // Comprueba si la arista ya existe
    {
        if(adyacente->id_vecino == id_b)
        {
            //error("La arista ya existe");
            return false;
        }
        adyacente = adyacente->siguiente;
    }

    if(agregar_adyacente(a, id_b) == false) return false;

    if(agregar_adyacente(b, id_a) == false)
    {
        quitar_adyacente(a, id_b); 
        return false;
    }

    grafo->num_aristas++;

    return true;
}

bool grafo_eliminar_arista(s_Grafo *grafo, int id_a, int id_b)
{
    if(grafo == NULL)
    {
        error("Grafo inexistente");
        return false;
    }

    if(id_a == id_b)
    {
        error("No se permiten los mismos vertices");
        return false;
    }

    s_Vertice *a = grafo_buscar_vertice(grafo, id_a);
    s_Vertice *b = grafo_buscar_vertice(grafo, id_b);

    if(a == NULL || b == NULL)
    {
        error("Vertice inexistente");
        return false;
    }

    if(quitar_adyacente(a, id_b) == false)
    {
        error("La arista no existe");
        return false;
    }

    if(quitar_adyacente(b, id_a) == false)
    {
        error("Aristas mal conectadas");
        return false;
    }

    grafo->num_aristas--;

    return true;
}

int grafo_grado(s_Grafo *grafo, int id)
{
    if(grafo == NULL)
    {
        error("Grafo inexistente");
        return -1;
    }

    s_Vertice *v = grafo_buscar_vertice(grafo, id);

    if(v == NULL)
    {
        error("Vertice inexistente");
        return -1;
    }

    int grado = 0;
    s_Adyacente *adyacente = v->adyacentes;
    
    while(adyacente != NULL)
    {
        grado++;
        adyacente = adyacente->siguiente;
    }

    return grado;
}

/* ==== BUSQUEDA ==== */
// BFS: ruta + corta entre origen-destino. retorna true si hay ruta, false si no
bool grafo_bfs_ruta(s_Grafo *grafo, int origen, int dest, int *ruta, int max_ruta, int *longitud)
{
    if (grafo == NULL || ruta == NULL || longitud == NULL) return false;
    *longitud = 0;
    if (grafo->vertices == NULL) return false;

    int n = grafo->num_vertices;

    /* Arreglo con los IDs de todos los vertices (para mapear ID <-> indices) */
    int *ids = malloc(n * sizeof(int));
    if (ids == NULL) return false;
    int m = 0;
    for (s_Vertice *v = grafo->vertices; v != NULL && m < n; v = v->siguiente)
    {
        ids[m++] = v->id;
    }

    int i_origen = -1;
    int i_dest = -1;

    for (int i = 0; i < m; i++)
    {
        if (ids[i] == origen) i_origen = i;
        if (ids[i] == dest) i_dest = i;
    }
    if (i_origen < 0 || i_dest < 0)
    {
        free(ids);
        return false;
    }

    bool *visitado = malloc(m * sizeof(bool));
    int *padre = malloc(m * sizeof(int));
    int *cola = malloc(m * sizeof(int));
    if (visitado == NULL || padre == NULL || cola == NULL)
    {
        free(ids);
        free(visitado);
        free(padre);
        free(cola);
        return false;
    }
    for (int i=0; i < m; i++)
    {
        visitado[i] = false;
        padre[i] = -1;
    }

    int frente = 0;
    int fin = 0;
    cola[fin++] = i_origen;
    visitado[i_origen] = true;

    while (frente < fin)
    {
        int actual = cola[frente++];
        if (actual == i_dest) break;

        s_Vertice *v = grafo_vertice_por_indice(grafo, actual);

        // Recorrer adyacentes
        for (s_Adyacente *a = v->adyacentes; a != NULL; a = a->siguiente)
        {
            // Buscar indice del vecino en el array ids[]
            int i_vecino = grafo_indice_por_id(ids, m, a->id_vecino);
            // Si se encontro y no visitado, encolar
            if (i_vecino >= 0 && !visitado[i_vecino])
            {
                visitado[i_vecino] = true;
                padre[i_vecino] = actual;
                cola[fin++] = i_vecino;
            }
        }
    }

    if (!visitado[i_dest]) {
        free(ids); 
        free(visitado); 
        free(padre); 
        free(cola);
        return false;
    }

    // Reconstruir camino hacia atras
    int idx = i_dest;
    int len = 0;
    while (idx != -1 && len < max_ruta)
    {
        ruta[len++] = ids[idx];
        idx = padre[idx];
    }
    // Verificar que la ruta este completa
    if (idx != -1)
    {
        free(ids);
        free(visitado);
        free(padre);
        free(cola);
        return false;
    }
    // Invertir
    for (int i = 0; i < len / 2; i++)
    {
        int tmp = ruta[i];
        ruta[i] = ruta[len - 1 - i];
        ruta[len - 1 - i] = tmp;
    }
    *longitud = len;

    free(ids); 
    free(visitado); 
    free(padre); 
    free(cola);
    return true;
}

void dfs_recursivo(s_Grafo *grafo, int id_actual, int *recorrido, int *cantidad)
{
    s_Vertice *v = grafo_buscar_vertice(grafo, id_actual);
    if (v == NULL) return;

    recorrido[*cantidad] = id_actual;
    (*cantidad)++;

    s_Adyacente *ady = v->adyacentes;

    while (ady != NULL)
    {
        if (grafo_indice_por_id(recorrido, *cantidad, ady->id_vecino) == -1)
        {
            dfs_recursivo(grafo, ady->id_vecino, recorrido, cantidad);
        }

        ady = ady->siguiente;
    }
}

int *grafo_dfs_alc(s_Grafo *grafo, int origen, int *cantidad)
{
    if (cantidad == NULL) return NULL;
    *cantidad = 0;

    if (grafo == NULL || grafo->vertices == NULL) return NULL;

    int *recorrido = malloc(grafo->num_vertices * sizeof(int));
    if (recorrido == NULL) return NULL;

    dfs_recursivo(grafo, origen, recorrido, cantidad);

    if (*cantidad == 0)
    {
        free(recorrido);
        return NULL;
    }

    return recorrido;
}

// BFS POR NIVELES: a k pasos del origen.
// arreglo dinamico (hacer free) | NULL si error | k=0 es origen
int *grafo_bfs_nivel(s_Grafo *grafo, int origen, int k, int *cantidad)
{
    if (grafo == NULL || cantidad == NULL || k < 0) return NULL;
    *cantidad = 0;
    if (grafo->vertices == NULL) return NULL;

    int m = 0;
    int *ids = grafo_mapear_ids(grafo, &m);
    if (ids == NULL) return NULL;

    int i_origen = grafo_indice_por_id(ids, m, origen);

    if (i_origen < 0)
    { 
        free(ids); 
        return NULL;
    }
    if (k == 0)
    {
        int *res = malloc(sizeof(int));
        if (res)
        { 
            res[0] = origen; 
            *cantidad = 1;
        }
        free(ids);
        return res;
    }

    bool *visitado = calloc(m, sizeof(bool));
    int *dist = malloc(m * sizeof(int));
    int *cola = malloc(m * sizeof(int));
    if (!visitado || !dist || !cola)
    {
        free(ids); 
        free(visitado); 
        free(dist); 
        free(cola);
        return NULL;
    }
    // Inicializar las distancias de los vertices
    for (int i = 0; i < m; i++)
    {
        dist[i] = -1;
    }
    int frente = 0, fin = 0;
    cola[fin++] = i_origen;
    visitado[i_origen] = true;
    dist[i_origen] = 0;

    while (frente < fin)
    {
        int actual = cola[frente++];
        if (dist[actual] == k) continue; // no expandir más allá de k

        s_Vertice *v = grafo_vertice_por_indice(grafo, actual);
        
        for (s_Adyacente *a = v->adyacentes; a != NULL; a = a->siguiente)
        {
            int idx = grafo_indice_por_id(ids, m, a->id_vecino);
                
            if (idx >= 0 && !visitado[idx])
            {
                visitado[idx] = true;
                dist[idx] = dist[actual] + 1;
                cola[fin++] = idx;
            }
        }
    }
    // Contar y recolectar los de nivel k
    int count = 0;
    for (int i = 0; i < m; i++)
    {
        if (dist[i] == k) 
            count++;
    }

    int *resultado = NULL;
    if (count > 0)
    {
        resultado = malloc(count * sizeof(int));
        if (resultado)
        {
            int j = 0;
            for (int i = 0; i < m; i++)
            {
                if (dist[i] == k)
                    resultado[j++] = ids[i];
            }   
        }
    }

    free(ids);
    free(visitado);
    free(dist);
    free(cola);
    *cantidad = count;
    return resultado;
}

/* ==== UTILIDADES ==== */
bool grafo_isempty(s_Grafo *grafo)
{
    if(grafo == NULL)
    {
        error("Grafo inexistente");
        return true;
    }

    return (grafo->num_vertices == 0);
}

int grafo_num_vertices(s_Grafo *grafo)
{
    if (grafo == NULL)
    {
        error("Grafo inexistente");
        return 0;
    }

    return grafo->num_vertices;
}

int grafo_num_aristas(s_Grafo *grafo)
{
    if (grafo == NULL)
    {
        error("Grafo inexistente");
        return 0;
    }

    return grafo->num_aristas;
}

void grafo_imprimir(s_Grafo *grafo)
{
    if(grafo == NULL)
    {
        error("Grafo inexistente");
        return;
    }

    if(grafo->vertices == NULL)
    {
        printf("Grafo vacio\n");
        return;
    }

    s_Vertice *v = grafo->vertices;

    while(v != NULL) // Recorre todos los vertices
    {
        printf("\nVertice %d:", v->id);

        s_Adyacente *adyacente = v->adyacentes;

        while(adyacente != NULL) // Recorre los vecinos del vertice
        {
            printf(" [%d] -", adyacente->id_vecino);
            adyacente = adyacente->siguiente;
        }

        printf("\n");
        v = v->siguiente;
    }
}