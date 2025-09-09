/*
	Curso: Bacharelado em Ciência da Computação
	Disciplina: Sistemas Operacionais Ciberfísicos
	Período: 4
	Turma: U
	Integrante:
		-Hassan Ali El Gazouini
		-Hussein Ali El Gazouini
		- Murilo Zimerman Fortaleza
*/

#include "FreeRTOS.h"
#include "task.h"
#include "basic_io.h"
#include "semphr.h"
#include <time.h>
#include <stdio.h>
#define ENGINE_MIN 0
#define ENGINE_MAX 1000

SemaphoreHandle_t xSemaphore; // Defines a semaphore

int engine0, engine1, engine2, engine3;
int randint(int min, int max);

void yawTask(void* pvParameters);
void pitchTask(void* pvParameters);
void rollTask(void* pvParameters);

//  Creates random seed //
int randint(int min, int max){
        srand(time(NULL));	
	int value = rand();
	return value % (max - min + 1) + min;
}
// Controls min/max speed //
void clampEngines(){
    if(engine0 < ENGINE_MIN) engine0 = ENGINE_MIN;
    if(engine1 < ENGINE_MIN) engine1 = ENGINE_MIN;
    if(engine2 < ENGINE_MIN) engine2 = ENGINE_MIN;
    if(engine3 < ENGINE_MIN) engine3 = ENGINE_MIN;

    if(engine0 > ENGINE_MAX) engine0 = ENGINE_MAX;
    if(engine1 > ENGINE_MAX) engine1 = ENGINE_MAX;
    if(engine2 > ENGINE_MAX) engine2 = ENGINE_MAX;
    if(engine3 > ENGINE_MAX) engine3 = ENGINE_MAX;
}

void yawTask(void* pvParameters){
	char* taskName = (char*) pvParameters;
	for(;;){
		//Locks semaphore
		if(xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE){
			vPrintString(taskName);
			if(engine0 > engine1 && engine0 > engine3){
				vPrintString(": The quadcopter is yawing clockwise\n");
				vPrintStringAndNumber("Engine 0: ", engine0);
				vPrintStringAndNumber("Engine 1: ", engine1);
				vPrintStringAndNumber("Engine 2: ", engine2);
				vPrintStringAndNumber("Engine 3: ", engine3);

				//Changes direction
				engine0 -= 100;
				engine2 -= 100;
				engine1 += 100;
				engine3 += 100;
			}
			else{
				vPrintString(": The quadcopter is yawing counterclockwise\n");
				vPrintStringAndNumber("Engine 0: ", engine0);
				vPrintStringAndNumber("Engine 1: ", engine1);
				vPrintStringAndNumber("Engine 2: ", engine2);
				vPrintStringAndNumber("Engine 3: ", engine3);

				//Changes direction
				engine0 += 100;
				engine2 += 100;
				engine1 -= 100;
				engine3 -= 100;
			}
			clampEngines();
			//Unlocks Semaphore
			xSemaphoreGive(xSemaphore);
		}
		vTaskDelay(pdMS_TO_TICKS(10));	
	}
	vTaskDelete(NULL);
}

void pitchTask(void* pvParameters){
	char* taskName = (char*) pvParameters;
	for(;;){
		//Locks semaphore
		if(xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE){
			vPrintString(taskName);
			if(engine2 > engine0 && engine2 > engine1){
				vPrintString(": The quadcopter is pitching forward\n");
				vPrintStringAndNumber("Engine 0: ", engine0);
				vPrintStringAndNumber("Engine 1: ", engine1);
				vPrintStringAndNumber("Engine 2: ", engine2);
				vPrintStringAndNumber("Engine 3: ", engine3);

				//Changes direction
				engine0 += 25;
				engine1 += 25;
				engine2 -= 25;
				engine3 -= 25;
			}
			else{
				vPrintString(": The quadcopter is pitching backward\n");
				vPrintStringAndNumber("Engine 0: ", engine0);
				vPrintStringAndNumber("Engine 1: ", engine1);
				vPrintStringAndNumber("Engine 2: ", engine2);
				vPrintStringAndNumber("Engine 3: ", engine3);

				//Changes direction
				engine0 -= 25;
				engine1 -= 25;
				engine2 += 25;
				engine3 += 25;

			}
			clampEngines();
			//Unlocks Semaphore
			xSemaphoreGive(xSemaphore);
		}
		vTaskDelay(pdMS_TO_TICKS(40));
	}
	vTaskDelete(NULL);
}

void rollTask(void* pvParameters){
	char* taskName = (char*) pvParameters;
	for(;;){
		//Locks semaphore
		if(xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE){
			vPrintString(taskName);
			if(engine0 > engine2 && engine0 > engine1){
				vPrintString(": The quadcopter is rolling to the right\n");
				vPrintStringAndNumber("Engine 0: ", engine0);
				vPrintStringAndNumber("Engine 1: ", engine1);
				vPrintStringAndNumber("Engine 2: ", engine2);
				vPrintStringAndNumber("Engine 3: ", engine3);

				//Changes direction
				engine0 -= 50;
				engine1 += 50;
				engine2 += 50;
				engine3 -= 50;
			}
			else{
				vPrintString(": The quadcopter is rolling to the left\n");
				vPrintStringAndNumber("Engine 0: ", engine0);
				vPrintStringAndNumber("Engine 1: ", engine1);
				vPrintStringAndNumber("Engine 2: ", engine2);
				vPrintStringAndNumber("Engine 3: ", engine3);

				//Changes direction
				engine0 += 50;
				engine1 -= 50;
				engine2 -= 50;
				engine3 += 50;

			}
			clampEngines();
			//Unlocks Semaphore
			xSemaphoreGive(xSemaphore);
		}
		vTaskDelay(pdMS_TO_TICKS(20));
	}
	vTaskDelete(NULL);
}

void main_(void){
	// Create Semaphore Mutex
	xSemaphore = xSemaphoreCreateMutex();
	// Gives a initial speed value to the engines
	engine0 = randint(0, 1000);
	engine1 = engine0;
	engine2 = randint(0, 1000);
	engine3 = engine2;

	xTaskCreate(yawTask, "yaw", 1000, (void*) "yawTask", 1, NULL);
	xTaskCreate(pitchTask, "pitch", 1000, (void*) "pitchTask", 1, NULL);
	xTaskCreate(rollTask, "roll", 1000, (void*) "rollTask", 1, NULL);
	vTaskStartScheduler();
	for(;;);
}
