
#include "tdas/list.h"
#include "tdas/extra.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
// la estructura de las tareas
typedef struct {
  char descripcion[200];
  time_t hora;
} tarea;
// estra estructura sera nodo que guardaran colas donde cada uno sera una categoria
typedef struct {
  char nombre[50];
  List *colaTarea;
} Categoria;
typedef struct{
  tarea *tarea;
  Categoria *categoria;
}guardado;
Categoria  *existe(List *categoria, char nombre[]){

  Categoria *comprovar = list_first(categoria);

  while(comprovar != NULL)
    {
      if(strcmp(comprovar->nombre, nombre) == 0)
      {
        return comprovar;
      }
      comprovar = list_next(categoria);
    }
  return NULL;
  
}
void mostrarMenuPrincipal() {
  limpiarPantalla();
  puts("========================================");
  puts("     Sistema de Gestión De Tareas");
  puts("========================================");

  puts("1) nueva categoria");
  puts("2) eliminar categoria");
  puts("3) mostrar categorias ");
  puts("4) agregar tarea");
  puts("5) mover siguiente");
  puts("6) mostrar tareas pendientes");
  puts("7) mostrar categoria con tareas");
  puts("8) Salir");
}
void registrar_categorias(List *categorias) {

  char nombre[50];

  printf("Registrar una nueva categoria\n");
  scanf(" %[^\n]", nombre);
  if(existe(categorias,nombre) != NULL)
  {
    printf("la categoria ya existe\n");
    return;
  }
  Categoria *nueva = malloc(sizeof(Categoria));

  strcpy(nueva ->nombre, nombre);
  nueva->colaTarea = list_create();
  list_pushBack(categorias,nueva);
  printf("la categoria se creo \n");

}
void mostrar_categorias(List *categorias) { 
  Categoria *aux = list_first(categorias);
  if(aux == NULL)
  {
    printf("no hay nignua categoria, felizidades\n");
    return;
  }
  printf("categorias:\n");

  while(aux != NULL)
    {
      printf("%s\n", aux ->nombre);
      aux = list_next(categorias);
    }
}
void eliminar_categoria(List *categorias){
  char nombre[50];
  Categoria *comprovante = NULL;
  while(comprovante ==  NULL)
    {
      printf("ingrese la categoria que quiere eliminar");
      scanf(" %[^\n]", nombre);

      comprovante = existe(categorias, nombre);

      if(comprovante == NULL)
      {
        printf("la categoria no existe pruebe nuevamente");
      }
    }
  tarea *tareas = list_first(comprovante ->colaTarea);
  while(tareas != NULL)
  {
    free(tareas);
    list_popCurrent(comprovante->colaTarea);
    tareas = list_first(comprovante->colaTarea);
  }
  Categoria *aux = list_first(categorias);
  while(aux != NULL){

    if(aux == comprovante){
      list_popCurrent(categorias);
      break;
    }

    aux = list_next(categorias);
  }
  free(comprovante);

  printf("categoria eliminada");
}
void regristar_tarea(List *categorias){
  char nombre[50];
  Categoria *comprovante = NULL;
  while(comprovante ==  NULL){
      printf("ingrese la categoria donde quiere agregar la tarea ( escriba 'salir' para cancelar)\n");
      scanf(" %[^\n]", nombre);
      if(strcmp(nombre,"salir") == 0)
      {
        printf("cancelando programa\n");
        return;
      }

      comprovante = existe(categorias, nombre);

      if(comprovante == NULL)
      {
        printf("la categoria no existe pruebe nuevamente");
      }
    }
  tarea *Tarea = malloc(sizeof(tarea));
  Tarea->hora= time(NULL);
  printf("ingrease la descripcion: \n");
  scanf(" %[^\n]",Tarea->descripcion);
  list_pushBack(comprovante->colaTarea, Tarea);
  printf("tarea insertada\n");

  
}
void atender_siguiente(List *categorias){
  Categoria *aux= list_first(categorias);
  tarea *antigua = NULL;
  Categoria *posicion = NULL;
  while(aux != NULL){
      tarea *Tarea = list_first(aux->colaTarea);
      if(Tarea != NULL)
      {
        if(antigua == NULL || Tarea->hora < antigua ->hora)
        {
          antigua = Tarea;
          posicion = aux;
        }
      }
      aux = list_next(categorias);
    
    }
  if(antigua == NULL)
  {
    printf("¡Libre de pendientes!");
    return;
  }
  struct tm *hora = localtime(&antigua->hora);

  printf("tarea por hacer\n");
  printf(" categoria: %s\n", posicion ->nombre);
  printf("descripcion : %s\n", antigua->descripcion);
  printf("hora de ingreso: %02d:%02d\n", hora->tm_hour, hora->tm_min);
  tarea *eliminar = list_first(posicion->colaTarea);
  list_popFront(posicion->colaTarea);
  free(eliminar);

}
void mostrar_todos(List *categorias){

  Categoria *aux = list_first(categorias);
  List *ordenado = list_create();
  while(aux != NULL)
    {
      tarea *Tarea = list_first(aux->colaTarea);
        while(Tarea != NULL)
          {
            guardado *nuevo = malloc(sizeof(guardado));
            nuevo->tarea = Tarea;
            nuevo ->categoria = aux;

            guardado *actual = list_first(ordenado);

            if(actual == NULL)
            {
              list_pushBack(ordenado,nuevo);
            }
            else
            {
              if(nuevo->tarea->hora < actual->tarea->hora){
                list_pushFront(ordenado,nuevo);
              }
              else{
                while(actual != NULL){
                  guardado *siguiente = list_next(ordenado);
                  if(siguiente == NULL){
                    list_pushBack(ordenado,nuevo);
                    break;
                  
                  }
                  if(nuevo->tarea->hora < siguiente ->tarea->hora){
                    list_pushCurrent(ordenado, nuevo);
                    break;
                  }
                  actual = siguiente;
                }
              }
            }

            Tarea = list_next(aux->colaTarea);
          }
      aux = list_next(categorias);
    }
  guardado *mostrar = list_first(ordenado);
  if(mostrar == NULL){
    puts("sin tareas pendiente");
    return;
  }
  while(mostrar != NULL)
    {
      struct tm *hora = localtime(&mostrar->tarea->hora);
      puts("____________________________________");
      printf("categoria = %s\n", mostrar->categoria->nombre);
      printf("descripcion de la tarea = %s\n", mostrar->tarea->descripcion);
      printf("hora de incripcion = %02d:%02d\n",hora->tm_hour, hora->tm_min);
      mostrar = list_next(ordenado);
    }
  mostrar = list_first(ordenado);
  while(mostrar != NULL)
    {
      free(mostrar);
      list_popCurrent(ordenado);
      mostrar = list_first(ordenado);
    }
  free(ordenado);
}
void mostrar_tarea(List *categorias){
  char nombre[50];

  printf("diga el nombre de la categoria a mostrar\n");
  scanf(" %[^\n]", nombre);
  if(existe(categorias,nombre) == NULL)
    {
      printf("la categoria no existe\n");
      return;
    }
  Categoria *elegida = existe(categorias,nombre);
  tarea *Tarea = list_first(elegida->colaTarea);
  if(Tarea == NULL)
  {
    puts("no hay tareas pendientes");
    return;
  }
  else
  {
    while(Tarea != NULL)
      {
        puts("___________________________________");
        puts("descripcion de la tarea:");
        printf("%s\n", Tarea ->descripcion);
        struct tm *hora = localtime(&Tarea->hora);
        printf("hora registrada = %02d:%02d\n", hora->tm_hour, hora->tm_min);

        Tarea = list_next(elegida->colaTarea);
      }
  }
}
int main()
{
  int opcion;

  List *categorias = list_create();


  do {

    mostrarMenuPrincipal();

    printf("Ingrese su opcion: ");
    scanf("%d",&opcion);

    switch(opcion)
    {

      case 1:
        registrar_categorias(categorias);
      break;

      case 2:
        eliminar_categoria(categorias);
      break;
      case 3:
        mostrar_categorias(categorias);
      break;

      case 4:
        regristar_tarea(categorias);
      break;

      case 5:
        atender_siguiente(categorias);
      break;

      case 6:
        mostrar_todos(categorias);
      break;

      case 7:
        mostrar_tarea(categorias);
      break;

      case 8:
        puts("saliendo del sistema");
      break;
      
      default:
        puts("Opcion invalida");

    }

    presioneTeclaParaContinuar();

  }while(opcion != 8);

  return 0;
}