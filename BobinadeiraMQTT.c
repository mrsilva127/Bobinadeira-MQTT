#include <stdio.h>
#include <stdlib.h>
#include "pciv5r7_MQTT-LIB.h"
#include "pciv5r7_MQTT-CFG.h"
#include "BobinadeiraMQTT.h"

void mqtt_ModuloIniciar(void)
{
    mqtt_Iniciar();
}

int mqtt_ObterVoltasRecebidas(void)
{
    return mqttVoltasRecebidas;
}

void mqtt_ZerarVoltasRecebidas(void)
{
    mqttVoltasRecebidas = 0;
}

int mqtt_VerificarParar(void)
{
    return mqttPararSolicitado;
}

void mqtt_ZerarParar(void)
{
    mqttPararSolicitado = 0;
}

int mqtt_VerificarLiberado(void)
{
    return mqttLiberarSolicitado;
}

// Estado do botao de pausa do App MQTT (topico "controle"): 1 = pausar, 0 = rodar/retomar.
// Mantem o ultimo comando recebido (nao zera ao ler), para o MESMO botao poder pausar e retomar.
int mqtt_VerificarControlePausa(void)
{
    return mqttControlePausa;
}

// Volta o botao de pausa para "rodar" (usado no inicio de cada ciclo)
void mqtt_ZerarControlePausa(void)
{
    mqttControlePausa = 0;
}

void mqtt_ZerarFlagsControle(void)
{
    mqttPararSolicitado = 0;
    mqttLiberarSolicitado = 0;
    mqttVoltasRecebidas = 0;
    mqttControlePausa = 0;
}

void mqtt_PublicarStatus(const char *status)
{
    mqtt_Publicar("status", status);
}

void mqtt_PublicarProgramado(const char *valor)
{
    mqtt_Publicar("programado", valor);
}

void mqtt_PublicarComprimento(const char *comp)
{
    mqtt_Publicar("comprimento", comp);
}

void mqtt_PublicarGraficoCm(float cm)
{
    char bufferGrafico[32];
    snprintf(bufferGrafico, sizeof(bufferGrafico), "%.1f", cm);
    mqtt_Publicar("grafico_cm", bufferGrafico);
}

void mqtt_PublicarConversoes(int conv)
{
    char bufferDado[32];
    snprintf(bufferDado, sizeof(bufferDado), "%d", conv);
    mqtt_Publicar("conversoes", bufferDado);
}

void mqtt_PublicarVoltas(int voltas)
{
    char bufferDado[32];
    snprintf(bufferDado, sizeof(bufferDado), "%d", voltas);
    mqtt_Publicar("voltas", bufferDado);
}

void mqtt_PublicarEmergenciaEstado(const char *estado)
{
    mqtt_Publicar("emergencia/estado", estado);
}

void mqtt_PublicarProgresso(const char *progresso)
{
    mqtt_Publicar("progresso_voltas", progresso);
}