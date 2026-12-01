#ifndef BOBINADEIRA_MQTT_H
#define BOBINADEIRA_MQTT_H

void mqtt_ModuloIniciar(void);

// Funções de leitura e controle seguro das flags MQTT
int mqtt_ObterVoltasRecebidas(void);
void mqtt_ZerarVoltasRecebidas(void);
int mqtt_VerificarParar(void);
void mqtt_ZerarParar(void);
int mqtt_VerificarLiberado(void);
void mqtt_ZerarFlagsControle(void);
int mqtt_VerificarControlePausa(void);
void mqtt_ZerarControlePausa(void);

// Funções de publicação MQTT
void mqtt_PublicarStatus(const char *status);
void mqtt_PublicarProgramado(const char *valor);
void mqtt_PublicarComprimento(const char *comp);
void mqtt_PublicarGraficoCm(float cm);
void mqtt_PublicarConversoes(int conv);
void mqtt_PublicarVoltas(int voltas);
void mqtt_PublicarEmergenciaEstado(const char *estado);
void mqtt_PublicarProgresso(const char *progresso);

#endif