#ifndef MQTTCFGV2R0_H
#define MQTTCFGV2R0_H

/**
 * @brief   Defina aqui o nome (SSID) e senha para se conectar no Access Point(AP).
*/
#define CONFIG_ESP_WIFI_SSID_STA            "IoT_AP"                // SSID da Estacao (STA).
#define CONFIG_ESP_WIFI_PASSWORD_STA        "12345678"              // Senha da Estacao (STA).

/**
 * @brief   Defina aqui o Nome de identificacao (ID).
 * @note    -=: ATENCAO! :=- NAO USE Caracteres especiais, espaco em Branco e no maximo 16 caracteres! 
 * @note    -=: ATENCAO! :=- O nome deve ser unico dentro da turma atual.
*/
#define CONFIG_BROKER_ID    "BobinadeiraMQTT"                            // Identifique com seu nome e/ou apelido.

/**
 * @brief   Defina aqui o endereco de acesso ao Broker(O valor sera fornecido).
 * @note    -=: ATENCAO! :=- E' obrigatorio comecar com: mqtt://
*/
#define CONFIG_BROKER_URL   "mqtt://192.168.3.165"                  // Endereco fisico do Broker.

/**
 * @brief   Defina aqui a sua turma.
 * @note    -=: ATENCAO! :=- Habilite somente UMA opcao!
*/
// #define caiM3A                                // CAI M3 Turma: A.
// #define caiM3B                                // CAI M3 Turma: B.
// #define caiM4A                                // CAI M4 Turma: A.
// #define caiM4B                                // CAI M4 Turma: B.
// #define caiT3A                                // CAI T3 Turma: A.
// #define caiT3B                                // CAI T3 Turma: B.
// #define caiT4A                                // CAI T4 Turma: A.
// #define caiT4B                                // CAI T4 Turma: B.
// #define tecM3A                                // TEC M3 Turma: A.
// #define tecM3B                                // TEC M3 Turma: B.
// #define tecM4A                                // TEC M4 Turma: A.
// #define tecM4B                                // TEC M4 Turma: B.
// #define tecT3A                                // TEC T3 Turma: A.
// #define tecT3B                                // TEC T3 Turma: B.
// #define tecT4A                                // TEC T4 Turma: A.
// #define tecT4B                                // TEC T4 Turma: B.

/**
 * @brief   Defina aqui a senha conforme sua turma.
 * @note    A senha sera fornecida.
*/
#define CONFIG_BROKER_PASS  "12345678"          // Existe uma senha especifica para cada turma.

/**
 * @brief   Definicao automatica do topico e usuario conforme Turma selecionada.
 * @note    -=: ATENCAO! :=- NAO Altere nenhuma informacao apartir deste ponto!
*/
#ifdef caiM3A                                   // CAI M3 Turma: A.
#define topicoBase "cfp127/CM3A/"
#define CONFIG_BROKER_USER  "caiM3A"
#endif

#ifdef caiM3B                                   // CAI M3 Turma: B.
#define topicoBase "cfp127/CM3B/"
#define CONFIG_BROKER_USER  "caiM3B"
#endif

#ifdef caiM4A                                   // CAI M4 Turma: A.
#define topicoBase "cfp127/CM4A/"
#define CONFIG_BROKER_USER  "caiM4A"
#endif

#ifdef caiM4B                                   // CAI M4 Turma: B.
#define topicoBase "cfp127/CM4B/"
#define CONFIG_BROKER_USER  "caiM4B"
#endif

#ifdef caiT3A                                   // CAI T3 Turma: A.
#define topicoBase "cfp127/CT3A/"
#define CONFIG_BROKER_USER  "caiT3A"
#endif

#ifdef caiT3B                                   // CAI T3 Turma: B.
#define topicoBase "cfp127/CT3B/"
#define CONFIG_BROKER_USER  "caiT3B"
#endif

#ifdef caiT4A                                   // CAI T4 Turma: A.
#define topicoBase "cfp127/CT4A/"
#define CONFIG_BROKER_USER  "caiT4A"
#endif

#ifdef caiT4B                                   // CAI T4 Turma: B.
#define topicoBase "cfp127/CT4B/"
#define CONFIG_BROKER_USER  "caiT4B"
#endif

#ifdef tecM3A                                   // TEC M3 Turma: A.
#define topicoBase "cfp127/TM3A/"
#define CONFIG_BROKER_USER  "tecM3A"
#endif

#ifdef tecM3B                                   // TEC M3 Turma: B.
#define topicoBase "cfp127/TM3B/"
#define CONFIG_BROKER_USER  "tecM3B"
#endif

#ifdef tecM4A                                   // TEC M4 Turma: A.
#define topicoBase "cfp127/TM4A/"
#define CONFIG_BROKER_USER  "tecM4A"
#endif

#ifdef tecM4B                                   // TEC M4 Turma: B.
#define topicoBase "cfp127/TM4B/"
#define CONFIG_BROKER_USER  "tecM4B"
#endif

#ifdef tecT3A                                   // TEC T3 Turma: A.
#define topicoBase "cfp127/TT3A/"
#define CONFIG_BROKER_USER  "tecT3A"
#endif

#ifdef tecT3B                                   // TEC T3 Turma: B.
#define topicoBase "cfp127/TT3B/"
#define CONFIG_BROKER_USER  "tecT3B"
#endif

#ifdef tecT4A                                   // TEC T4 Turma: A.
#define topicoBase "cfp127/TT4A/"
#define CONFIG_BROKER_USER  "tecT4A"
#endif

#ifdef tecT4B                                   // TEC T4 Turma: B.
#define topicoBase "cfp127/TT4B/"
#define CONFIG_BROKER_USER  "tecT4B"
#endif

#endif