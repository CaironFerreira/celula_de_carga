#include "pico/stdlib.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define HX711_DT 9   // Pino de dados
#define HX711_SCK 8  // Pino de clock

// Converte string binária de 24 bits para decimal com sinal (complemento de dois)
int32_t binario_para_decimal(const char *bits) {
    int32_t resultado = 0;

    for (int i = 0; i < 24; i++) {
        resultado = (resultado << 1) | (bits[i] == '1' ? 1 : 0);
    }

    // Trata o bit de sinal (bit 23 == 1) para complemento de dois
    if (bits[0] == '1') {
        resultado |= ~0xFFFFFF;
    }

    return resultado;
}

// Inicializa os pinos do HX711
void hx711_init() {
    gpio_init(HX711_DT);
    gpio_set_dir(HX711_DT, GPIO_IN);

    gpio_init(HX711_SCK);
    gpio_set_dir(HX711_SCK, GPIO_OUT);
    gpio_put(HX711_SCK, 0);  // Estado inicial LOW
}

// Verifica se o HX711 está pronto para envio de dados
bool hx711_is_ready() {
    return gpio_get(HX711_DT) == 0;
}

// Faz a leitura bruta do HX711
int32_t hx711_read_raw() {
    while (!hx711_is_ready()) {
        sleep_us(10);
    }

    uint32_t raw_data = 0;
    char bits[25];  // 24 bits + '\0'
    bits[24] = '\0';

    for (int i = 0; i < 24; i++) {
        gpio_put(HX711_SCK, 1);
        sleep_us(1);

        int bit = gpio_get(HX711_DT);
        raw_data = (raw_data << 1) | bit;
        bits[i] = bit ? '1' : '0';

        gpio_put(HX711_SCK, 0);
        sleep_us(1);
    }

    // Pulso extra (ganho 128, canal A)
    gpio_put(HX711_SCK, 1);
    sleep_us(1);
    gpio_put(HX711_SCK, 0);
    sleep_us(1);

    // Converte para signed int32_t via complemento de dois (bit 23 == 1)
    if (raw_data & 0x800000) {
        raw_data |= ~0xFFFFFF;
    }

    int32_t valor = (int32_t)raw_data;
    int32_t valor_convertido = binario_para_decimal(bits);
    // float valor_em_kg = (float)valor_convertido / 420;

    // Exibe todos os resultados
    // printf("Valor por conversão:   %.2f KG\n", valor_em_kg);

    return valor_convertido*-1;
}

int main() {
    stdio_init_all();  // Inicializa UART
    hx711_init();      // Inicializa GPIOs do HX711

    sleep_ms(1000);    // Aguarda UART estabilizar

    while (true) {
        //durante a execução, lê 35 vezes e calcula a média para gerar saídas padronizadas  
        float media = 0;  // Acumulador para média
        for (int i = 0; i < 35; i++)
        {
            float peso = hx711_read_raw();  // Leitura e conversão
            media += peso;  // Acumula média
        }
        media /= 35;  // Calcula média
        //Após testes foi verificado que o o valor inicial lidoé por volta de 130050, então é subtraído para normalizar a saída
        //e o valor é dividido por 21300 para obter o peso em kg já que foi o valor médio obtido por cada KG
        printf("Média: %.2f\n", (media-214400)/21300.0);
        
    }
}
