/************************************************************************************
 *  RTOS
 *  Valentino Parma
 *  2025
 *  Trabajo practico Nº1
 *  Ejercicio 5
 *
 ************************************************************************************/


 /* FreeRTOS.org includes. */
#include "FreeRTOS.h"
#include "task.h"


/* Demo includes. */
#include "supporting_functions.h"


/* Usado como contador de loop para implementar un delay bloqueante */
#define mainDELAY_LOOP_COUNT    ( 0xffffff )


/*-----------------------------------------------------------*/


char frase1[] = "Tarea 1 ejecutando \n";

char frase2[] = "Tarea 2 ejecutando \n";

void vTask1(void*);

#define MODO_EJECUCION  3


/* Handles de tareas */
TaskHandle_t task1Handle = NULL;
TaskHandle_t task2Handle = NULL;


int main(void)
{
    /* Creación de una tarea. */
    xTaskCreate(vTask1,   /* Puntero a la función que implimenta la tarea. */
        "Task 1", /* Nombre de texto de la tarea, solo se usa en debugging. */
        1000,     /* Profundidad de la pila - la mayoria de los microcontroladores chicos usan mucho menos que esto. */
        frase1,     /* parámetros de tarea. */
        1,        /* Esta tarea se ejecutará en prioridad 1. */
        &task1Handle);   /* No usamos handle de tarea. */

    /* Creación de una tarea. */
    xTaskCreate(vTask1,   /* Puntero a la función que implimenta la tarea. */
        "Task 2", /* Nombre de texto de la tarea, solo se usa en debugging. */
        1000,     /* Profundidad de la pila - la mayoria de los microcontroladores chicos usan mucho menos que esto. */
        frase2,     /* parámetros de tarea. */
        2,        /* Esta tarea se ejecutará en prioridad 2. */
        &task2Handle);   /* No usamos handle de tarea. */



    /* Arranque del scheduler. */
    vTaskStartScheduler();


    /* Esta linea no debería ser alcanzada porque vTaskStartScheduler()
    *  solo retornará si no hay suficiente memoria en la heap de FreeRTOS disponible para
    *  crear la tarea Idle. */
    for (; ; )
    {
    }


    return 0;
}
/*-----------------------------------------------------------*/


void vTask1(void* pvParameters)
{

    volatile uint32_t ul;


    /* Como la mayoria, esta tarea esta implementada con un loop infinito. */
    for (; ; )
    {
        if (MODO_EJECUCION == 1) {
            // Task1 80%, Task2 20%
            vTaskPrioritySet(task1Handle, 3);
            vTaskPrioritySet(task2Handle, 1);
        }
        else if (MODO_EJECUCION == 2) { 
            // 50%-50%
            vTaskPrioritySet(task1Handle, 2);
            vTaskPrioritySet(task2Handle, 2);
        }
        else if (MODO_EJECUCION == 3)  {
            // Task1 30%, Task2 70%
            vTaskPrioritySet(task1Handle, 1);
            vTaskPrioritySet(task2Handle, 3);
        }
        else {
            // Igual prioridad
            vTaskPrioritySet(task1Handle, 2);
            vTaskPrioritySet(task2Handle, 2);
        }


        /* Imprime el nombre de la tarea. */
        vPrintString(pvParameters);




        /* Delay bloqueante. */
        for (ul = 0; ul < mainDELAY_LOOP_COUNT; ul++)
        {
            /* Este delay no hace nada. Más adelante se utilizará
             * una función apropiada para hacer delay/ sleep. */
        }
    }
}

