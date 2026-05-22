#include <stdio.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "model_weights.h" 

float relu(float x) {
    return x > 0.0f ? x : 0.0f;
}

float sigmoide(float x) {
    return 1.0f / (1.0f + expf(-x));
}

int rodar_inferencia(float temp_f, float umidade_p) {
    float input_scaled[2];
    input_scaled[0] = temp_f / X_MAX_TEMP;
    input_scaled[1] = umidade_p / X_MAX_HUM;

    float h1[4] = {0};
    for (int j = 0; j < 4; j++) {
        float soma = b1[j];
        for (int i = 0; i < 2; i++) {
            soma += input_scaled[i] * w1[i][j];
        }
        h1[j] = relu(soma);
    }

    float soma_saida = b2[0];
    for (int j = 0; j < 4; j++) {
        soma_saida += h1[j] * w2[j][0];
    }
    float probabilidade = sigmoide(soma_saida);

    return (probabilidade > 0.5f) ? 1 : 0;
}

void app_main(void) {
    printf("\n==================================================\n");
    printf("SISTEMA DE MONITORAMENTO SOLAR TINYML INICIALIZADO\n");
    printf("==================================================\n");
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(1000));

    float testes_temp[2] = {62.0f, 88.0f};
    float testes_hum[2]  = {45.0f, 82.0f};
    int indice_teste = 0;

    while (1) {
        float temp_atual = testes_temp[indice_teste];
        float hum_atual = testes_hum[indice_teste];

        printf("\n---------------------------------------------\n");
        printf("Sensores -> Temp: %.1f F | Umidade: %.1f%%\n", temp_atual, hum_atual);

        int resultado = rodar_inferencia(temp_atual, hum_atual);

        if (resultado == 1) {
            printf("Status IA: [ALERTA] Anomalia detectada no Painel Solar!\n");
        } else {
            printf("Status IA: [NORMAL] Operacao fotovoltaica estavel.\n");
        }
        fflush(stdout);

        indice_teste = (indice_teste + 1) % 2;
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}