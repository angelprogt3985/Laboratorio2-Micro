#include "RTE_Components.h"
#include CMSIS_device_header

#include <math.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0

#define		PI	3.14159265358979f
float sample = 0.0f;
uint64_t n = 0;

float circular_buffer[128]; 
uint64_t k = 0; 

float BufferA[128];
float BufferB[128];

float *ActiveBuffer;
float *BackBuffer;

uint8_t BufferPtr = 0;
uint64_t currentSample = 0;
uint8_t data_ready = 0;

typedef struct {
    float mean;
    float rms;
} MeasurementType;

MeasurementType measure = {0.0f, 0.0f};


typedef struct Node_t {

    MeasurementType data;
    struct Node_t *prev;

} NODE;


typedef struct Queue {

    NODE *head;
    NODE *tail;

    int size;
    int limit;

} Queue;


Queue *ConstructQueue(int limit);
int Enqueue(Queue *pQueue, NODE *item);
int isEmpty(Queue *pQueue);
NODE *Dequeue(Queue *pQueue);


int main() {


    BufferPtr = 0;
    ActiveBuffer = BufferA;
    BackBuffer = BufferB;
    data_ready = 0;

    Queue *pQ = ConstructQueue(10);
    NODE *pN;

    SysTick_Config(SystemCoreClock/1000);	// Interrupci�n peri�dica de 1 ms
    
    for (;;) {

        if(data_ready) {

            float suma = 0.0f;
            float sumaCuadrados = 0.0f;

            for(uint16_t i = 0; i < 128; i++) {

                suma += BackBuffer[i];

                sumaCuadrados += BackBuffer[i] * BackBuffer[i];
            }

            measure.mean = suma / 128.0f;

            measure.rms = sqrtf(sumaCuadrados / 128.0f);

            if(pQ->size < 10) {

                pN = (NODE *)malloc(sizeof(NODE));

                if(pN != NULL) {

                    pN->data = measure;

                    Enqueue(pQ, pN);
                }
            }

        data_ready = 0;
        }
    }
}

void SysTick_Handler(void){
	sample = cosf(2*PI*100*(n++)*0.001f); // Generaci�n de muestras (se�al sinusoidal)
    circular_buffer[k++%128] = sample; 

    ActiveBuffer[currentSample] = sample;
    currentSample++;

    if(currentSample >= 128){

        currentSample = 0;
        data_ready = 1;

        if(BufferPtr == 0){

            BufferPtr = 1;
            ActiveBuffer = BufferB;
            BackBuffer = BufferA;

        } else {

            BufferPtr = 0;
            ActiveBuffer = BufferA;
            BackBuffer = BufferB;
        }
    }
}

Queue *ConstructQueue(int limit) {

    Queue *queue =
        (Queue *)malloc(sizeof(Queue));


    if(queue == NULL) {

        return NULL;
    }


    if(limit <= 0) {

        limit = 65535;
    }


    queue->limit = limit;

    queue->size = 0;

    queue->head = NULL;

    queue->tail = NULL;


    return queue;
}


int Enqueue(Queue *pQueue, NODE *item) {

    if((pQueue == NULL) || (item == NULL)) {

        return FALSE;
    }


    if(pQueue->size >= pQueue->limit) {

        return FALSE;
    }


    item->prev = NULL;

    if(pQueue->size == 0) {

        pQueue->head = item;

        pQueue->tail = item;
    }

    else {



        pQueue->tail->prev = item;

        pQueue->tail = item;
    }

    pQueue->size++;

    return TRUE;
}

NODE *Dequeue(Queue *pQueue) {

    NODE *item;


    if(isEmpty(pQueue)) {

        return NULL;
    }


    item = pQueue->head;


    pQueue->head =
        pQueue->head->prev;


    pQueue->size--;


    return item;
}




int isEmpty(Queue *pQueue) {

    if(pQueue == NULL) {

        return FALSE;
    }


    if(pQueue->size == 0) {

        return TRUE;
    }

    else {

        return FALSE;
    }
}

