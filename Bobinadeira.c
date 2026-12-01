#include <stdio.h>
#include <stdlib.h>
#include "pciv5r7_GPIO.h"
#include "pciv5r7_LCD.h"
#include "pciv5r7_Teclado.h"
#include "BobinadeiraMQTT.h"                  
                
#define ESPERA_INICIAL_MS   2000    
#define USAR_LCD            1       // 1 = LCD fisico 20x2 ligado. 0 = sem LCD (as chamadas ao LCD sao ignoradas).
#define USAR_TECLADO        1       // 1 = Teclado matricial ativado.
#define QTD_DIGITOS_AUTO    2       // Inicia automaticamente ao digitar 2 digitos numericos.
#define pinoMotor 0x01                          
#define Sync GPIO_NUM_26                        
unsigned char pinoEntrada = 0;                  

// Configuração das Medidas Reais do Carretel 
const float larguraMiolo = 4.2;           
const float alturaMiolo = 3.0;            
const float alturaTotalCarretel = 6.0;    
const float espessuraFioCm = 0.05;        

// Perímetro base e taxa de crescimento 
const float perimetroBase = 18.0;
const float aumentoPorVolta = 0.0032;   

void formatar_ValorComprimento(float cm, char *dest, size_t max_len)
{
    if (cm >= 100.0f)
    {
        float metros = cm / 100.0f;
        snprintf(dest, max_len, "%.2f", metros); 
    }
    else
    {
        snprintf(dest, max_len, "%.1f", cm);    
    }

    for (int i = 0; dest[i] != '\0'; i++)
    {
        if (dest[i] == '.')
        {
            dest[i] = ',';
            break;
        }
    }
}

void lcd_ExibirNumero(int numero, int linha, int coluna)
{
    lcd_Caracter(((numero / 100) % 10) + '0', linha, coluna);
    lcd_Caracter(((numero / 10) % 10) + '0', linha, coluna + 1);
    lcd_Caracter((numero % 10) + '0', linha, coluna + 2);
}

#if USAR_LCD
// Escreve 'texto' no LCD 20x2 a partir de (linha, coluna), completando com espacos ate 'largura' colunas.
static void lcd_Campo(const char *texto, unsigned char linha, unsigned char coluna, int largura)
{
    char buf[24];
    int i = 0;
    if (largura < 1) return;
    if (largura > 20) largura = 20;
    while (texto[i] != '\0' && i < largura) { buf[i] = texto[i]; i++; }
    while (i < largura) { buf[i++] = ' '; }
    buf[i] = '\0';
    lcd_Texto(buf, linha, coluna);
}

// Texto completado com espacos ate a coluna 20 (limpa restos da linha anterior).
static void lcd_Texto20(const char *texto, unsigned char linha, unsigned char coluna)
{
    lcd_Campo(texto, linha, coluna, 20 - (coluna - 1));
}

// Comprimento + unidade: ate 99,9 cm em centimetros; a partir de 100 cm em metros. Ex.: "54,2 cm" / "1,09 m"
static void lcd_FormataComprimento(float cm, char *dest, size_t max_len)
{
    char valor[16];
    formatar_ValorComprimento(cm, valor, sizeof(valor));
    snprintf(dest, max_len, "%s %s", valor, (cm >= 100.0f) ? "m" : "cm");
}

// Redesenha as duas linhas (inicio do ciclo, pausa, retomada e fim):
//   linha 1: voltas feitas / voltas programadas (+ aviso curto: PAUSA ou FIM)    "Voltas:003/010 PAUSA"
//   linha 2: conversao real para comprimento                                      "Comp: 54,2 cm"  ou  "Comp: 1,09 m"
static void lcd_MostraContagem(int voltas, int programadas, float cm, const char *aviso)
{
    char linha[24];
    char comp[16];
    snprintf(linha, sizeof(linha), "Voltas:%03d/%03d %s", voltas % 1000, programadas % 1000, aviso);
    lcd_Texto20(linha, 1, 1);
    lcd_FormataComprimento(cm, comp, sizeof(comp));
    snprintf(linha, sizeof(linha), "Comp: %s", comp);
    lcd_Texto20(linha, 2, 1);
}

// A cada volta atualiza so o que muda (o LCD e lento e o sensor nao e lido enquanto o LCD escreve).
static void lcd_AtualizaVolta(int voltas, float cm)
{
    char comp[16];
    lcd_ExibirNumero(voltas % 1000, 1, 8);                 // "Voltas:[003]/010"
    lcd_FormataComprimento(cm, comp, sizeof(comp));
    lcd_Campo(comp, 2, 7, 8);                              // "Comp: [54,2 cm ]"
}

#define LCD_TEXTO(t,l,c)                lcd_Texto20(t,l,c)
#define LCD_NUMERO(n,l,c)               lcd_ExibirNumero(n,l,c)
#define LCD_CONTAGEM(v,p,cm,aviso)      lcd_MostraContagem(v,p,cm,aviso)
#define LCD_VOLTA(v,cm)                 lcd_AtualizaVolta(v,cm)
#else
#define LCD_TEXTO(t,l,c)                ((void)0)
#define LCD_NUMERO(n,l,c)               ((void)0)
#define LCD_CONTAGEM(v,p,cm,aviso)      ((void)0)
#define LCD_VOLTA(v,cm)                 ((void)0)
#endif

static void emergencia_Tratar(void)
{
    int tempo = 0;                                                  

    gpo_Dado(0);                                                    
    mqtt_ZerarFlagsControle();

    printf("\n[EMERGENCIA] Botao de emergencia pressionado! Motor DESLIGADO.\n");
    LCD_TEXTO("Emergencia", 1, 1);
    LCD_TEXTO("Pressionado!    ", 2, 1);
    mqtt_PublicarStatus("EMERGÊNCIA");
    mqtt_PublicarEmergenciaEstado("ATIVA");                    

    while (!mqtt_VerificarLiberado())                                  
    {
        gpo_Dado(0);                                                
        mqtt_ZerarFlagsControle();

        if (mqtt_VerificarParar())                                    
        {
            mqtt_ZerarParar();
            mqtt_PublicarEmergenciaEstado("ATIVA");
        }

        tempo++;
        if (tempo >= 50)                                            
        {
            tempo = 0;
            mqtt_PublicarEmergenciaEstado("ATIVA");
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }

    mqtt_ZerarFlagsControle();
    printf("[EMERGENCIA] Liberada. Recomecando...\n");
    mqtt_PublicarEmergenciaEstado("LIBERADA");
    mqtt_PublicarStatus("Liberado");
    LCD_TEXTO("Emergencia      ", 1, 1);
    LCD_TEXTO("liberada        ", 2, 1);
    vTaskDelay(pdMS_TO_TICKS(1500));
}

static void lcd_MostraEntrada(const char *buf, int n)
{
    char linha[24];
    snprintf(linha, sizeof(linha), "Espiras: %c%c    ",
             n > 0 ? buf[0] : '_', n > 1 ? buf[1] : '_');
    LCD_TEXTO(linha, 2, 1);
}

static int entrada_Caractere(int c, char *buf, int *n)
{
    if (c >= '0' && c <= '9' && *n < QTD_DIGITOS_AUTO)
    {
        buf[(*n)++] = (char)c;
        buf[*n] = 0;
        lcd_MostraEntrada(buf, *n);

        // Dispara automaticamente assim que completar 2 digitos numericos
        if (*n >= QTD_DIGITOS_AUTO)
        {
            int valor = atoi(buf);
            *n = 0;
            buf[0] = 0;
            if (valor >= 1)
            {
                return valor;
            }
            lcd_MostraEntrada(buf, *n);
        }
        return 0;
    }
    else if ((c == 8 || c == 127) && *n > 0)
    {
        buf[--(*n)] = 0;
    }
    else if (c == 24)
    {
        *n = 0;
        buf[0] = 0;
    }
    else if (c == '\r' || c == '\n')
    {
        if (*n > 0)
        {
            int valor = atoi(buf);
            *n = 0;
            buf[0] = 0;
            lcd_MostraEntrada(buf, *n);
            if (valor >= 1) return valor;
            return 0;
        }
        *n = 0;
        buf[0] = 0;
    }
    lcd_MostraEntrada(buf, *n);
    return 0;
}

static int entrada_Voltas(void)
{
    char buf[4] = {0};
    int n = 0;
    int valor = 0;
    char linha[24];

    LCD_TEXTO("Bobinadeira     ", 1, 1);
    lcd_MostraEntrada(buf, n);
    
#if ENTRADA_SERIAL
    printf("\n>>> Digite 2 digitos para iniciar (01-99): \n");
    fflush(stdout);
#endif

    while (1)
    {
        if (mqtt_VerificarParar()) return -1;                         

        int voltasPainel = mqtt_ObterVoltasRecebidas();
        if (voltasPainel > 0)                                
        {
            valor = voltasPainel;
            printf("\n[Painel MQTT] Voltas recebidas: %d\n", valor);
            snprintf(linha, sizeof(linha), "Espiras: %03d    ", valor);
            LCD_TEXTO("Via painel      ", 1, 1);
            LCD_TEXTO(linha, 2, 1);
            vTaskDelay(pdMS_TO_TICKS(200));                        
            return valor;
        }

#if USAR_TECLADO
        unsigned char tecla = teclado_LerTecla();                   
        if (tecla != '\0')
        {
            int c = tecla;
            if (tecla == keyEnter)  c = '\n';
            if (tecla == keyCancel) c = 24;
            valor = entrada_Caractere(c, buf, &n);
            if (valor > 0)
            {
                vTaskDelay(pdMS_TO_TICKS(150));
                return valor;
            }
        }
#endif

        vTaskDelay(pdMS_TO_TICKS(20));                              
    }
}

void app_main(void)
{
    int contador = 0;                   
    int valorProgramado = 0;            
    float comprimentoTotalCm = 0.0;     
    float cmVolta = 0.0;                
    int interrompido = 0;               
    char texto[32];                     
    char compFormatado[16];             

    int nivelEstavel = 1;               
    int nivelLido = 1;                  
    int repeticoes = 0;                 

    gpi_Iniciar();
    gpo_Iniciar();
    gpo_Dado(0);                        
#if USAR_LCD
    lcd_Iniciar();
#endif
#if USAR_TECLADO
    teclado_Iniciar();
#endif

    vTaskDelay(pdMS_TO_TICKS(ESPERA_INICIAL_MS));
    
    // Inicializa o subsistema MQTT
    mqtt_ModuloIniciar();

    gpio_reset_pin(Sync);
    gpio_set_direction(Sync, GPIO_MODE_INPUT);
    gpio_set_pull_mode(Sync, GPIO_PULLUP_ONLY);

    LCD_TEXTO("     Sync B     ", 1, 1);
    LCD_TEXTO("                ", 2, 1);

    while (1)
    {
        gpo_Dado(0);
        mqtt_PublicarStatus("Definir espiras");
        mqtt_PublicarProgramado("0");
        mqtt_PublicarComprimento("0,0"); 
        mqtt_PublicarGraficoCm(0.0f);
        mqtt_PublicarConversoes(0); 
        mqtt_PublicarProgresso("0 / 0");

#if VOLTAS_FIXAS > 0
        valorProgramado = VOLTAS_FIXAS;
        vTaskDelay(pdMS_TO_TICKS(1000));
#else
        valorProgramado = entrada_Voltas();                         
#endif

        if (valorProgramado < 0 || mqtt_VerificarParar())             
        {
            emergencia_Tratar();
            continue;
        }

        contador = 0;
        comprimentoTotalCm = 0.0;
        cmVolta = perimetroBase;                                    
        interrompido = 0;
        mqtt_ZerarVoltasRecebidas();
        mqtt_ZerarControlePausa();                                  // Pausa do app volta para 'rodar' no inicio do ciclo.
        printf("[Bobinadeira] Programado: %d voltas. Motor LIGADO.\n", valorProgramado);

        snprintf(texto, sizeof(texto), "%d", valorProgramado);
        mqtt_PublicarProgramado(texto);                         
        mqtt_PublicarComprimento("0,0");                        
        mqtt_PublicarGraficoCm(0.0f);
        mqtt_PublicarConversoes(0);                           
        mqtt_PublicarStatus("Bobinando...");
        mqtt_PublicarProgresso("0 /"); 

        LCD_CONTAGEM(0, valorProgramado, 0.0f, "");                 // Linha 1: voltas / linha 2: comprimento

        nivelEstavel = gpio_get_level(Sync);
        nivelLido = nivelEstavel;
        repeticoes = 3;

        if (mqtt_VerificarParar())                                    
        {
            emergencia_Tratar();
            continue;
        }
        gpo_Dado(pinoMotor);

        while (contador < valorProgramado)
        {
            if (mqtt_VerificarParar())                                
            {
                emergencia_Tratar();                                
                interrompido = 1;
                break;
            }

            // --- CONTROLE DE PAUSA / RETOMADA VIA APP MQTT (TÓPICO "controle") ---
            // Se o app mandar payload '0' (Pausar/Desligar)
            if (mqtt_VerificarControlePausa() == 1)
            {
                gpo_Dado(0); // Desliga o motor imediatamente
                mqtt_PublicarStatus("Em Pausa");
                printf("\n[Bobinadeira] PAUSADO via App MQTT na espira %d/%d. Valor salvo.\n", contador, valorProgramado);
                LCD_CONTAGEM(contador, valorProgramado, comprimentoTotalCm, "PAUSA");

                // Fica parado ate o MESMO botao do app mandar o comando de religar (payload "1").
                // Durante a pausa nada e contado nem publicado: contador e comprimento ficam salvos.
                while (1)
                {
                    if (mqtt_VerificarParar()) 
                    {
                        interrompido = 1;
                        break;
                    }

                    gpo_Dado(0);                                    // Mantem o motor desligado durante a pausa.

                    if (mqtt_VerificarControlePausa() == 0)         // Comando "1" do app = retomar.
                    {
                        nivelEstavel = gpio_get_level(Sync);        // Ignora o que o sensor fez durante a pausa (sem volta fantasma).
                        nivelLido = nivelEstavel;
                        repeticoes = 3;
                        gpo_Dado(pinoMotor);                        // Religa o motor.
                        mqtt_PublicarStatus("Bobinando...");
                        printf("[Bobinadeira] Retomando o ciclo na espira %d/%d (valor salvo).\n", contador, valorProgramado);
                        LCD_CONTAGEM(contador, valorProgramado, comprimentoTotalCm, "");
                        break;
                    }
                    vTaskDelay(pdMS_TO_TICKS(50));
                }

                if (interrompido) break;
            }

            // Também mantemos a opção de pausa física pelo teclado da placa se desejar
#if USAR_TECLADO
            unsigned char teclaPausaCheck = teclado_LerTecla();
            if (teclaPausaCheck == keyCancel)
            {
                gpo_Dado(0);
                mqtt_PublicarStatus("Pausado");
                printf("\n[Bobinadeira] PAUSADO via Teclado na espira %d/%d.\n", contador, valorProgramado);
                LCD_CONTAGEM(contador, valorProgramado, comprimentoTotalCm, "PAUSA");

                while (1)
                {
                    if (mqtt_VerificarParar()) 
                    {
                        interrompido = 1;
                        break;
                    }

                    unsigned char teclaRetomar = teclado_LerTecla();
                    if (teclaRetomar == keyCancel)
                    {
                        nivelEstavel = gpio_get_level(Sync);        // Ignora o que o sensor fez durante a pausa (sem volta fantasma).
                        nivelLido = nivelEstavel;
                        repeticoes = 3;
                        gpo_Dado(pinoMotor);
                        mqtt_PublicarStatus("Bobinando...");
                        printf("[Bobinadeira] Retomando o ciclo na espira %d...\n", contador);
                        LCD_CONTAGEM(contador, valorProgramado, comprimentoTotalCm, "");
                        vTaskDelay(pdMS_TO_TICKS(400));
                        break;
                    }
                    vTaskDelay(pdMS_TO_TICKS(50));
                }

                if (interrompido) break;
            }
#endif

            mqtt_ZerarVoltasRecebidas();                                

            int nivel = gpio_get_level(Sync);

            if (nivel == nivelLido)
            {
                if (repeticoes < 3) repeticoes++;
            }
            else
            {
                nivelLido = nivel;
                repeticoes = 1;
            }

            if (repeticoes >= 3 && nivelLido != nivelEstavel)
            {
                nivelEstavel = nivelLido;

                if (nivelEstavel == 0)                              
                {
                    contador++;

                    if (contador >= valorProgramado)
                    {
                        gpo_Dado(0);                                
                    }

                    comprimentoTotalCm += cmVolta;                          
                    cmVolta *= (1.0f + aumentoPorVolta);                    

                    formatar_ValorComprimento(comprimentoTotalCm, compFormatado, sizeof(compFormatado));
                    
                    // --- IMPRESSÃO NA SERIAL ---
                    printf("[Volta] %d/%d  comprimento=%s\n", contador, valorProgramado, compFormatado);

                    // --- STRING FORMATADA PARA O APLICATIVO ---
                    char progressoApp[32];
                    snprintf(progressoApp, sizeof(progressoApp), "%d / %d", contador, valorProgramado);

                    // ATUALIZAÇÃO MQTT
                    mqtt_PublicarVoltas(contador);
                    mqtt_PublicarComprimento(compFormatado);
                    mqtt_PublicarGraficoCm(comprimentoTotalCm);
                    mqtt_PublicarConversoes(contador);
                    mqtt_PublicarProgresso(progressoApp);

                    // ATUALIZAÇÃO DO LCD
                    LCD_VOLTA(contador, comprimentoTotalCm);
                }
            }

            pinoEntrada = gpi_Dado();                               
            vTaskDelay(pdMS_TO_TICKS(10));          
        }

        if (interrompido)                                           
        {
            continue;
        }

        // Concluído (Delay de 3 segundos)
        gpo_Dado(0);                                                
        formatar_ValorComprimento(comprimentoTotalCm, compFormatado, sizeof(compFormatado));
        printf("[Bobinadeira] Concluido: %d voltas, %s. Motor DESLIGADO.\n", contador, compFormatado);
        LCD_CONTAGEM(contador, valorProgramado, comprimentoTotalCm, "FIM");
        mqtt_PublicarStatus("Concluido");

        vTaskDelay(pdMS_TO_TICKS(3000));

        contador = 0;
        comprimentoTotalCm = 0.0;

        mqtt_PublicarVoltas(contador);
        mqtt_PublicarComprimento("0,0");
        mqtt_PublicarGraficoCm(0.0f);
        mqtt_PublicarConversoes(0);
        mqtt_PublicarProgresso("0 / 0"); 
    }   
}