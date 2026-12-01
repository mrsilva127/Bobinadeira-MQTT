/*
License: CC BY 4.0
Author : duff.von.axel@gmail.com
Date   : 04.01.25 (d.m.y)
Link   : https://github.com/duffvonaxel

Licença: CC BY 4.0
Autor  : duff.von.axel@gmail.com
Data   : 04.01.25 (d.m.a)
Link   : https://github.com/duffvonaxel
*/
/*
================================================================================
                       Attribution 4.0 International
                                 CC BY 4.0
                                    Deed
================================================================================
Canonical URL  https://creativecommons.org/licenses/by/4.0/
--------------------------------------------------------------------------------
You are free to:
Share — copy and redistribute the material in any medium or format for any 
        purpose, even commercially.
Adapt — remix, transform, and build upon the material for any purpose, even 
        commercially.
		
The licensor cannot revoke these freedoms as long as you follow the license 
terms.

Under the following terms:
Attribution — You must give appropriate credit , provide a link to the license, 
and indicate if changes were made . You may do so in any reasonable manner, but 
not in any way that suggests the licensor endorses you or your use.
No additional restrictions — You may not apply legal terms or technological 
measures that legally restrict others from doing anything the license permits.

Notices:
You do not have to comply with the license for elements of the material in the 
public domain or where your use is permitted by an applicable exception or 
limitation .

No warranties are given. The license may not give you all of the permissions 
necessary for your intended use. For example, other rights such as publicity, 
privacy, or moral rights may limit how you use the material.

Notice
This deed highlights only some of the key features and terms of the actual 
license. It is not a license and has no legal value. You should carefully review 
all of the terms and conditions of the actual license before using the licensed 
material.

Creative Commons is not a law firm and does not provide legal services. 
Distributing, displaying, or linking to this deed or the license that it 
summarizes does not create a lawyer-client or any other relationship.

Creative Commons is the nonprofit behind the open licenses and other legal tools 
that allow creators to share their work. Our legal tools are free to use.
--------------------------------------------------------------------------------

================================================================================
					    Atribuição 4.0 Internacional
                                CC BY 4.0
                                Escritura
================================================================================
URL canônica https://creativecommons.org/licenses/by/4.0/
--------------------------------------------------------------------------------
Você tem liberdade para:
Compartilhar — copiar e redistribuir o material em qualquer meio ou formato para 
               qualquer finalidade, mesmo comercialmente.

Adaptar — remixar, transformar e criar a partir do material para qualquer
          finalidade, mesmo comercialmente.

O licenciante não pode revogar essas liberdades, desde que você siga os termos 
da licença.

Sob os seguintes termos:
Atribuição — Você deve dar o crédito apropriado, fornecer um link para a 
licença, e indicar se alterações foram feitas. Você pode fazer isso de qualquer 
maneira razoável, mas não de nenhuma forma que sugira que o licenciante endossa 
você ou seu uso.

Sem restrições adicionais — Você não pode aplicar termos legais ou medidas 
tecnológicas que restrinjam legalmente outros de fazer qualquer coisa que a 
licença permita.

Avisos:
You do not have to comply with the license for elements of the material in the 
public domain or where your use is permitted by an applicable exception or 
limitation .

Nenhuma garantia é dada. A licença pode não lhe dar todas as permissões
necessárias para o uso pretendido. Por exemplo, outros direitos como 
publicidade, privacidade ou direitos morais podem limitar como você usa o 
material.

Aviso
Esta escritura destaca apenas alguns dos principais recursos e termos da licença 
real. Não é uma licença e não tem valor legal. Você deve revisar cuidadosamente
todos os termos e condições da licença real antes de usar o material licenciado.

A Creative Commons não é um escritório de advocacia e não fornece serviços 
jurídicos. Distribuir, exibir ou vincular a esta escritura ou à licença que ela
resumiu não cria um relacionamento advogado-cliente ou qualquer outro.

A Creative Commons é a organização sem fins lucrativos por trás das licenças 
abertas e outras ferramentas legais que permitem que os criadores compartilhem 
seu trabalho. Nossas ferramentas legais são gratuitas.
--------------------------------------------------------------------------------
*/

#ifndef _MQTTLIBV4R1_H
#define _MQTTLIBV4R1_H

#include <stdlib.h>                                                                 // atoi()
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>								// Acesso as manipulacoes de strings. 
#include "freertos/FreeRTOS.h"					// Acesso aos termos.
#include "freertos/task.h"						// Acesso as prioridades da TASK.
#include "freertos/queue.h"                     // 
#include "freertos/event_groups.h"              // 
#include "esp_wifi.h"                           // 
#include "esp_event.h"          				// => esp_event_base_t
#include "nvs_flash.h"          				// => nvs_flash_init
#include "esp_http_server.h"    				// => httpd_uri_t
#include "esp_netif.h"                          // 
#include "esp_system.h"                         // Reset por software.
#include "mqtt_client.h"                        // 
#include "esp_heap_caps.h"                      // 
#include "pciv5r7_MQTT-CFG.h"                   // 

/**
 * @brief   Aviso: Tamanho total do topico e' 128 bytes.
 * @note    "cfp127/CTT4A/Exemplo/" --> 128 Max!
*/

/* RTOS */
#ifndef CONFIG_FREERTOS_HZ      // Definicao da Espressif. Escala de tempo base (vTaskDelay).
#define CONFIG_FREERTOS_HZ 100 
#endif

/* GERAL */
#ifndef bitX                    // Testa e retorna o 'bit' de 'valor'.
#define bitX(valor,bit) ((valor & (1<<bit))>>bit)
#endif

#ifndef bit1                    // Faz o 'bit' de 'valor' =1.
#define bit1(valor,bit) (valor |= (1<<bit))
#endif

#ifndef bit0                    // Faz o 'bit' de 'valor' =0.
#define bit0(valor,bit) (valor &= ~(1<<bit))
#endif

#ifndef bitI                    // Inverte o 'bit' de 'valor' 
#define bitI(valor,bit) valor ^= (1<<bit)
#endif

#define CONFIG_ESP_WIFI_STATIC_RX_BUFFER_NUM        10
#define CONFIG_ESP_WIFI_DYNAMIC_RX_BUFFER_NUM       32
#define CONFIG_ESP_WIFI_TX_BUFFER_TYPE              1
#define CONFIG_ESP_WIFI_ESPNOW_MAX_ENCRYPT_NUM      7
#define CONFIG_ESP_WIFI_DYNAMIC_RX_MGMT_BUF         0
#define CONFIG_ESP_WIFI_AUTH_WPA_WPA2_PSK                                           // Define a seguranca da conexao.
#define ESP_MAXIMUM_RETRY                           5                               // Numero de tentativas de conexao.
#define MQTT_REINICIAR_EM_ERRO                      0                               // 0 = so reconecta e mostra o erro (depuracao). 1 = reinicia a placa em erro de transporte (comportamento original).
#define MAX_HTTP_RECV_BUFFER                        512                             // Tamanho (em bytes) do buffer de entrada.
#define MAX_HTTP_OUTPUT_BUFFER                      2048                            // Tamanho (em bytes) do buffer de saida.
#define ESP_WIFI_SCAN_AUTH_MODE_THRESHOLD           WIFI_AUTH_WPA_WPA2_PSK          // Modo de autenticacao.
#define CONFIG_HTTPD_MAX_REQ_HDR_LEN                1024                            // Para o erro 431: Header fields are too long. This sets the maximum supported size of headers section in HTTP request packet to be processed by the server
#define CONFIG_HTTPD_MAX_URI_LEN                    512                             // 

esp_mqtt_client_handle_t clienteMQTT;
int mqttEvento=8;               // 0=erro, 1=conectado, 2=desconectado, 3=incrito, 4=desinscrito, 5=publicado, 6=evento, 7=Outros e 8=Valor Inicial.
int mqttErro=0;                 // 0=ok, 1=transporte, 2=conexao e 3=inscricao.
char mqttTopicoASCII[128]={0};  // Tamanho/Comprimento total da String.
char mqttDadoHex[32]={0};       // Tamanho/Comprimento total da String.
int mqttSize[2]={0};            // mqttSize[0]=tamanho topico e mqttSize[1]=tamanho valor.
volatile int mqttPararSolicitado = 0;   // 1 = chegou o comando de EMERGENCIA (payload "1" em topicoBase/emergencia). Quem trata limpa para 0.
volatile int mqttLiberarSolicitado = 0; // 1 = chegou o comando de LIBERAR (payload "0" em topicoBase/emergencia). Quem trata limpa para 0.
volatile int mqttVoltasRecebidas = 0;    // > 0 = chegou a quantidade de voltas pelo painel (topicoBase/programar, 1 a 999). Quem trata limpa para 0.
volatile int mqttControlePausa = 0;     // 1 = comando para pausar/desligar, 0 = comando para ligar/retomar via tópico "controle".

/* Prototipos */
void __char2Asc(unsigned char valor, char *buffer);
void wifiIP(void);
static void __event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data);
void __wifi_init_sta(void);
void __nvs_init(void);
static httpd_handle_t __start_webserver(void);
int mqtt_Inscrever(const char *topico);
int mqtt_Retirar(const char *topico);
int mqtt_Publicar(const char *topico, const char *dado);
int mqtt_Desconectar(void);
static void __mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data);
static void __mqtt_app_start(void);
void mqtt_Iniciar(void);

static EventGroupHandle_t s_wifi_event_group;                                       // Grupo de eventos do FreeRTOS para sinalizar quando estamos conectados.

#define WIFI_CONNECTED_BIT BIT0                                                     // Evento: estamos conectados ao AP com um IP.
#define WIFI_FAIL_BIT      BIT1                                                     // Evento: falhamos ao conectar apos a quantidade maxima de tentativas.

int ipPos1=0,ipPos2=0,ipPos3=0,ipPos4=0;                                            // Variaveis para salvar o valor IP.
static int s_retry_num = 0;                                                         // Variavel para o numero de tentativas.

/**
 * @brief   Converte o valor(0~255) em ASCII.
 * @param   valor. Numero de 0 a 255.
 * @param   buffer. Memoria onde o resultado sera salvo.
*/
void __char2Asc(unsigned char valor, char *buffer) 			        // Converte CHAR em ASCII: Valor(Bin) e Matriz. 
{
    buffer[0]=(valor/100)      +0x30; 								// Separa a centena.
    buffer[1]=((valor/10)%10)  +0x30; 								// Separa a dezena.
    buffer[2]=(valor%10)       +0x30; 								// Separa a unidade.
}

/**
 * @brief   Converte o valor binario do IP atual em ASCII.
*/
void wifiIP(void)                                                   // Mostra o valor do IP atual.
{
	char vlr[4];                                                    // Variavel local, valor em ASCII.
	__char2Asc(ipPos1,vlr);                                         // Converte o valor em ASCII(parte 1/4).
	__char2Asc(ipPos2,vlr);                                         // Converte o valor em ASCII(parte 2/4).
	__char2Asc(ipPos3,vlr);                                         // Converte o valor em ASCII(parte 3/4).
	__char2Asc(ipPos4,vlr);                                         // Converte o valor em ASCII(parte 4/4).
}

/**
 * @brief   Manipulador de eventos. Responsavel pelos eventos do WiFi.
*/
static void __event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START)               // Se ocorreu um evento do WiFi, E, o modo foi Station iniciou...
    {
        esp_wifi_connect();                                                         // Tenta conectar o WiFi do ESP ao Hub(AP).
    } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) // Se ocorreu um evento do WiFi, E, o modo foi Station desconectou...
    {
        wifi_event_sta_disconnected_t *dadosDesc = (wifi_event_sta_disconnected_t*) event_data; // Dados da desconexao.
        printf("[WiFi] Desconectado, motivo=%d, tentativa=%d\n", dadosDesc->reason, s_retry_num);   // 201=rede nao encontrada, 202/15=senha errada.
        if (s_retry_num < ESP_MAXIMUM_RETRY)                                        // Se nao atingiu o limite de tentativas...
        {
            esp_wifi_connect();                                                     // Tenta conectar o WiFi do ESP ao Hub(AP).
            s_retry_num++;                                                          // Incrementa o numero de tentativas.
        } else                                                                      // Se acabou o numero de tentativas...
        {
            xEventGroupSetBits(s_wifi_event_group, WIFI_FAIL_BIT);                  // Ativa o bit de falha no grupo de eventos.
        }
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)           // Se ocorreu o evento do IP, E, pegou um IP.
    {
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;                 // Carrega os dados do evento.
        printf("[WiFi] IP obtido: " IPSTR "\n", IP2STR(&event->ip_info.ip));                    // Mostra o IP da placa.
        ipPos1=esp_ip4_addr1(&event->ip_info.ip);                                   // Copia o valor do grupo 1 do endereco IP.
        ipPos2=esp_ip4_addr2(&event->ip_info.ip);                                   // Copia o valor do grupo 2 do endereco IP.
        ipPos3=esp_ip4_addr3(&event->ip_info.ip);                                   // Copia o valor do grupo 3 do endereco IP.
        ipPos4=esp_ip4_addr4(&event->ip_info.ip);                                   // Copia o valor do grupo 4 do endereco IP.
        s_retry_num = 0;                                                            // Zera o numero de tentativas de conexao.
        xEventGroupSetBits(s_wifi_event_group, WIFI_CONNECTED_BIT);                 // Ativa o bit de conectado no grupo de eventos.
    }
}

/**
 * @brief   Inicializador do WiFi no modo Station(STA).
 * @note    O evento nao sera processado apos o cancelamento do registro.
*/
void __wifi_init_sta(void)
{
    s_wifi_event_group = xEventGroupCreate();                                       // Cria instancia do grupo de eventos.
    ESP_ERROR_CHECK(esp_netif_init());                                              // Verifica a inicializacao da interface.
    esp_netif_create_default_wifi_sta();                                            // Cria instancia no modo Station.
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();                            // Carrega a estrutura de itens basicos de configuracao.
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));                                           // Carrega os itens que compoe a configuracao.
    esp_event_handler_instance_t instance_any_id;                                   // Cria instancia para o manipulador de: Id.
    esp_event_handler_instance_t instance_got_ip;                                   // Cria instancia para o manipulador de: IP.
    ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &__event_handler, NULL, &instance_any_id)); // Verifica o registro de instancias para os eventos de: WiFi (Id).
    ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &__event_handler, NULL, &instance_got_ip));// Verifica o registro de instancias para os eventos de: WiFi (IP).
    wifi_config_t wifi_config =                                                     // Carrega os itens que compoe a configuracao.
    {
        .sta =                                                                      // Configuracao do Modulo Station.
        {
            .ssid = CONFIG_ESP_WIFI_SSID_STA,                                       // Nome do Hub AP (SSID).
            .password = CONFIG_ESP_WIFI_PASSWORD_STA,                               // Senha de acesso ao Hub AP.
	        .threshold.authmode = ESP_WIFI_SCAN_AUTH_MODE_THRESHOLD,                // Metodo de busca do wifi.
	        .sae_pwe_h2e = WPA3_SAE_PWE_BOTH,                                       // Tipo de seguranca interna.
        },
    };
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA) );                             // Verifica se foi aceito o ajuste para o modo Station.
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config) );               // Verifica se foi aceito as configuracoes para o modo.
    ESP_ERROR_CHECK(esp_wifi_start() );                                             // Verifica se foi inicializado o modulo WiFi.

    EventBits_t bits = xEventGroupWaitBits(s_wifi_event_group, WIFI_CONNECTED_BIT | WIFI_FAIL_BIT, pdFALSE, pdFALSE, portMAX_DELAY);
    if (bits & WIFI_CONNECTED_BIT)                                                  // Se houve conexao...
    {
        printf("[WiFi] Conectado ao AP: %s\n", CONFIG_ESP_WIFI_SSID_STA);
    } else if (bits & WIFI_FAIL_BIT)                                                // Se falhou ao conectar...
    {
        printf("[WiFi] FALHOU ao conectar em: %s\n", CONFIG_ESP_WIFI_SSID_STA);
    }
    ESP_ERROR_CHECK(esp_event_handler_instance_unregister(IP_EVENT, IP_EVENT_STA_GOT_IP, instance_got_ip)); 
    ESP_ERROR_CHECK(esp_event_handler_instance_unregister(WIFI_EVENT, ESP_EVENT_ANY_ID, instance_any_id));  
    vEventGroupDelete(s_wifi_event_group);                                                                  
}

/**
 * @brief   Inicializador da memoria flash interna.
 * @note    Memoria para os dados do WiFi (SSID, Senha, IP, etc).
*/
void __nvs_init(void)
{
    esp_err_t ret = nvs_flash_init();                                               
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)   
    {
      ESP_ERROR_CHECK(nvs_flash_erase());                                           
      ret = nvs_flash_init();                                                       
    }
    ESP_ERROR_CHECK(ret);                                                           
    ESP_ERROR_CHECK(esp_netif_init());                                              
    ESP_ERROR_CHECK(esp_event_loop_create_default());                               
}

/**
 * @brief   Inicializa o Servidor Web Basico.
 * @return  O 'Status' se 'Ok' ou 'Nulo'.
*/
static httpd_handle_t __start_webserver(void)
{
    httpd_handle_t server = NULL;                                                   
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();                                 
    config.lru_purge_enable = true;                                                 
    config.max_uri_handlers = 10;                                                   
    if (httpd_start(&server, &config) == ESP_OK) return (server);                   
    return (NULL);                                                                  
}

int mqtt_Inscrever(const char *topico)
{
    int msg_id=0;                                                       
    char topicoFull[128]={0};                                           
    strcat(topicoFull,topicoBase);                                      
    strcat(topicoFull,topico);                                          
    msg_id = esp_mqtt_client_subscribe(clienteMQTT, topicoFull, 0);     
    return (msg_id);                                                    
}

int mqtt_Retirar(const char *topico)
{
    int msg_id=0;                                                       
    msg_id = esp_mqtt_client_unsubscribe(clienteMQTT, topico);          
    return (msg_id);                                                    
}

int mqtt_Publicar(const char *topico, const char *dado)
{
    int msg_id=0;                                                           
    char topicoFull[128]={0};                                               
    strcat(topicoFull,topicoBase);                                          
    strcat(topicoFull,topico);                                              
    msg_id=esp_mqtt_client_publish(clienteMQTT, topicoFull, dado, 0, 1, 0); 
    return (msg_id);                                                        
}

unsigned char mqtt_Checar(const char *topico)
{
    unsigned char __strRet=1;                           
    char topicoTeste[128]={0};                          
    if(mqttEvento==6)                                   
    {
        strcat(topicoTeste,topicoBase);                 
        strcat(topicoTeste,topico);                     
        __strRet=strcmp(mqttTopicoASCII,topicoTeste);   
    }
    return (__strRet);                                  
}

void mqtt_RecuperarDado(const char *topico, char *dadoTopico)
{
    unsigned char __strRet=1;                         
    __strRet = mqtt_Checar(topico);
    if(__strRet==0)                                   
    {
        strcpy(dadoTopico,mqttDadoHex);                 
    }
    mqttEvento=8;                                       
}

int mqtt_Desconectar(void)
{
    int msg_id=0;                                                       
    msg_id=esp_mqtt_client_disconnect(clienteMQTT);                     
    return (msg_id);                                                    
}

static void __mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = event_data;                                             
    clienteMQTT = event->client;                                                            
    switch ((esp_mqtt_event_id_t)event_id)                                                  
    {
    case MQTT_EVENT_CONNECTED:                                                              
        printf("[MQTT] Conectado ao broker!\n");
        esp_mqtt_client_subscribe(event->client, topicoBase "controle", 1);                 // Assina o tópico de controle do app
        esp_mqtt_client_subscribe(event->client, topicoBase "emergencia", 1);                 
        esp_mqtt_client_subscribe(event->client, topicoBase "programar", 1);                  
        mqttEvento=1;                                                                       
        break;                                                                              
    case MQTT_EVENT_DISCONNECTED:                                                           
        printf("[MQTT] Desconectado do broker.\n");
        mqttEvento=2;                                                                       
        break;                                                                              
    case MQTT_EVENT_SUBSCRIBED:                                                             
        mqttEvento=3;                                                                       
        break;                                                                              
    case MQTT_EVENT_UNSUBSCRIBED:                                                           
        mqttEvento=4;                                                                       
        break;                                                                              
    case MQTT_EVENT_PUBLISHED:                                                              
        mqttEvento=5;                                                                       
        break;                                                                              
    case MQTT_EVENT_DATA:                                                                   
        mqttEvento=6;                                                                       
        mqttSize[0]=snprintf(mqttTopicoASCII,((event->topic_len)+1),"%s",event->topic);     
        mqttSize[1]=snprintf(mqttDadoHex,((event->data_len)+1),"%s",event->data);           
        
    
        if (strcmp(mqttTopicoASCII, topicoBase "controle") == 0)
        {
            if (mqttDadoHex[0] == '0')      mqttControlePausa = 1; // 0 = Pausar / Desligar
            else if (mqttDadoHex[0] == '1') mqttControlePausa = 0; // 1 = Ligar / Retomar
        }
        if (strcmp(mqttTopicoASCII, topicoBase "emergencia") == 0)                            
        {
            if (mqttDadoHex[0]=='1')      mqttPararSolicitado = 1;                          
            else if (mqttDadoHex[0]=='0') mqttLiberarSolicitado = 1;                        
        }
        if (strcmp(mqttTopicoASCII, topicoBase "programar") == 0)                             
        {
            int voltasRecebidas = atoi(mqttDadoHex);                                          
            if (voltasRecebidas >= 1 && voltasRecebidas <= 99) mqttVoltasRecebidas = voltasRecebidas; 
        }
        break;                                                                              
    case MQTT_EVENT_ERROR:                                                                  
        printf("[MQTT] Erro: tipo=%d (1=transporte, 2=recusado), retorno_conexao=%d, errno_socket=%d\n",
               event->error_handle->error_type, event->error_handle->connect_return_code, event->error_handle->esp_transport_sock_errno);
        mqttEvento=0;                                                                       
        if (event->error_handle->error_type==MQTT_ERROR_TYPE_TCP_TRANSPORT)     mqttErro=1; 
        if (event->error_handle->error_type==MQTT_ERROR_TYPE_CONNECTION_REFUSED)mqttErro=2; 
        if (event->error_handle->error_type==MQTT_ERROR_TYPE_SUBSCRIBE_FAILED)  mqttErro=3; 
#if MQTT_REINICIAR_EM_ERRO
        if (mqttErro==1)
        {
            vTaskDelay(300);                                                                
            esp_restart();                                                                  
        }
#endif
        break;                                                                              
    default:                                                                                
        mqttEvento=7;                                                                       
        break;                                                                              
    }
}

static void __mqtt_app_start(void)
{
    esp_mqtt_client_config_t mqtt_cfg =                                                     
    {
        .broker.address.uri = CONFIG_BROKER_URL,                                            
        .credentials.username = CONFIG_BROKER_USER,                                         
        .credentials.client_id = CONFIG_BROKER_ID,                                          
        .credentials.authentication.password = CONFIG_BROKER_PASS,                          
        .network.reconnect_timeout_ms = 5000,                                               
    };
    printf("[MQTT] Conectando em %s | id=%s | usuario=%s\n", CONFIG_BROKER_URL, CONFIG_BROKER_ID, CONFIG_BROKER_USER);
    esp_mqtt_client_handle_t client = esp_mqtt_client_init(&mqtt_cfg);                      
    esp_mqtt_client_register_event(client, ESP_EVENT_ANY_ID, __mqtt_event_handler, NULL);   
    esp_mqtt_client_start(client);                                                          
}

void mqtt_Iniciar(void)
{
    __nvs_init();                           
    __wifi_init_sta();                      
    __start_webserver();                    
    __mqtt_app_start();                     
    vTaskDelay(200);                        
}

#endif