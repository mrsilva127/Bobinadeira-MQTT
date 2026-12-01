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
Você não precisa cumprir a licença para elementos do material no domínio público 
ou onde seu uso é permitido por uma exceção ou limitação aplicável.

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

#ifndef LCDV3R5_H
#define LCDV3R5_H

#include "freertos/FreeRTOS.h"					// Acesso aos termos.
#include "freertos/task.h"						// Acesso as prioridades da TASK.
#include "driver/gpio.h"						// Acesso ao uso das GPIOs.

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

/* LCD */
#define ___lcdCK	GPIO_NUM_17                       			                // Seleciona o pino de 'clock' para o registrador.
#define ___lcdDT	GPIO_NUM_18                       			                // Seleciona o pino de 'data' para o registrador.
#define ___lcdLD	GPIO_NUM_5                       			                // Seleciona o pino de 'load' para o registrador.
#define ___RS		GPIO_NUM_2                       			                // Bit do registrador.
#define ___EN		GPIO_NUM_3                       			                // Bit do registrador.
#define ___tempo	10															// Tempo (ms) para pulso do pino EN.

/**
*	@brief Limpa os registradores do hardware (74HC595). Impede acionamentos indevidos na inicializacao.
*/
void __lcdCls(void)										                        // Limpa o registrador.
{
	unsigned char __tmp0;									                    // Var local temporaria.
	gpio_set_level(___lcdDT,0);								                    // Desliga o bit.						
	for(__tmp0=0;__tmp0<8;__tmp0++)                                             // Laco para zerar o registrador.
	{
		gpio_set_level(___lcdCK,1);									            // Gera um pulso de clock no registrador.
		gpio_set_level(___lcdCK,0);                                             // ...
	}
}

/**
*	@brief Funcao interna: Converte valor paralelo em serial para o 74HC595.
*	@param __vlrL1 Dado para conversao.
*/
void __lcdSerial(unsigned char __vlrL1)					                        // Serializa o dado.
{
	unsigned char __tmp1;														// Var local temporaria.
	for(__tmp1=0;__tmp1<8;__tmp1++)												// Laco para serializar.
	{
		if(bitX(__vlrL1,(7-__tmp1)))gpio_set_level(___lcdDT,1);					// Verifica o valor do bit, se 1...
		else gpio_set_level(___lcdDT,0);										// ... e se for 0.				
		gpio_set_level(___lcdCK,1);									            // Gera um pulso de clock no registrador.
		gpio_set_level(___lcdCK,0);                                             // ...
	}							
	gpio_set_level(___lcdLD,1); 							                    // Gera um pulso para carregar o dado.
	gpio_set_level(___lcdLD,0);                                                 // ...
}

/**
*	@brief Funcao interna: Converte valor 8bits em 4+4bits + controle do bit RS.
*	@param valor Dado em 8bits para conversao.
*	@param pinoRs Valor do pino RS do LCD, valor: 0(comando) ou 1(dado).
*/
void __lcd1Bit(unsigned char valor, unsigned char pinoRs)                       // Rotina de acesso ao LCD por registrador.
{
	unsigned char __tmp0;														// Var local temporaria.
	__lcdCls();																	// Limpa o registrador.
	__tmp0= valor & 0xF0;														// Separa a unidade.
	bit1(__tmp0,___EN);															// Acrescenta o bit '___EN'.
	if(pinoRs)	bit1(__tmp0,___RS);												// Se dado ___RS=1...
	else		bit0(__tmp0,___RS);												// ... senao ___RS=0-.
	__lcdSerial(__tmp0);														// Serializa o dado.
	vTaskDelay(pdMS_TO_TICKS(___tempo));										// Aguarda...
	bit0(__tmp0,___EN);															// Remove o bit '___EN' (gerando a borda de descida).
	if(pinoRs)	bit1(__tmp0,___RS);												// Se dado ___RS=1
	else		bit0(__tmp0,___RS);												// Senao ___RS=0
	__lcdSerial(__tmp0);														// Serializa o dado.
	__tmp0=(valor & 0x0F)<<4;													// Separa a dezena e posiciona.
	bit1(__tmp0,___EN);															// Acrescenta o bit '___EN'.
	if(pinoRs)	bit1(__tmp0,___RS);												// Se dado ___RS=1
	else		bit0(__tmp0,___RS);												// Senao ___RS=0
	__lcdSerial(__tmp0);														// Serializa o dado.
	vTaskDelay(pdMS_TO_TICKS(___tempo));										// Aguarda...
	bit0(__tmp0,___EN);															// Remove o bit '___EN' (gerando a borda de descida).
	if(pinoRs)	bit1(__tmp0,___RS);												// Se dado ___RS=1...
	else		bit0(__tmp0,___RS);												// ... senao ___RS=0.
	__lcdSerial(__tmp0);														// Serializa o dado.
}

/**
*	@brief Funcao interna: Envia comando de posicao do cursor para o LCD.
*	@param linha Linha onde o cursor sera posicionado, valor: 1 ate' 4.
*	@param col Coluna onde o cursor sera posicionado, valor: 1 ate' 20.
*/
void __lcdPos(unsigned char linha, unsigned char coluna)// Posiciona o cursor.
{
	unsigned char ___lcdTmp=0;							// Variavel local tipo 'char'.
	if(linha<1){linha=1;}								// Controla o limite minimo.
	if(linha>4){linha=4;}								// Controla o limite maximo.
	if(coluna<1){coluna=1;}								// Controla o limite minimo.
	if(coluna>20){coluna=20;}							// Controla o limite maximo.
	if (linha == 1) ___lcdTmp = (unsigned)127 + coluna;	// A soma define posicao da coluna.
	if (linha == 2) ___lcdTmp = (unsigned)191 + coluna;	// A soma define posicao da coluna.
	if (linha == 3) ___lcdTmp = (unsigned)147 + coluna;	// A soma define posicao da coluna.
	if (linha == 4) ___lcdTmp = (unsigned)211 + coluna;	// A soma define posicao da coluna.
	__lcd1Bit(___lcdTmp,0);								// Chama sub rotina de comando (linha e coluna).
}

/**
*	@brief Inicializa os pinos do hardware e o LCD. Obrigatorio antes de qualquer funcao.
*/
void lcd_Iniciar(void)									                        // Inicializa o LCD.
{
	gpio_reset_pin(___lcdCK);													// Reinicia o pino.
	gpio_set_direction(___lcdCK, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
	gpio_reset_pin(___lcdDT);													// Reinicia o pino.
	gpio_set_direction(___lcdDT, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
	gpio_reset_pin(___lcdLD);													// Reinicia o pino.
	gpio_set_direction(___lcdLD, GPIO_MODE_OUTPUT);								// Configura o pino como saida.

	__lcd1Bit(0x02,0);															// Habilita o uso em 4 bits.
	__lcd1Bit(0x28,0);															// Habilita  duas linhas, 5x7 e cursor simples.
//	__lcd1Bit(0x0E,0);															// Liga o display e o cursor.
	__lcd1Bit(0x0C,0);															// Liga somente o display.
	__lcd1Bit(0x01,0);															// Limpa memoria do LCD e posiciona em HOME.
}

/**
*	@brief Envia texto para o LCD.
*	@param letras Texto a ser enviado. Exemplo: "Teste".
*	@param linha Linha onde o texto sera posicionado, valor: 1 ou 2.
*	@param col Coluna onde o texto sera posicionado, valor: 1 ate 16.
*/
void lcd_Texto(char *letras, unsigned char linha, unsigned char coluna)	        // Envia um texto para o LCD.
{
	__lcdPos(linha,coluna);														// Posiciona o cursor.
	while(*letras)											                    // Enquanto houver caracteres validos...
	{
		if(*letras>0x19) __lcd1Bit(*letras,1);                					// ...envia o caracter e...
		letras++;											                    // ...avanca para o proximo caracter.
	}
}

/**
*	@brief Envia caracter unico para o LCD.
*	@param letra Caracter a ser enviado. Exemplo: 'A' ou 0x30.
*	@param linha Linha onde o caracter sera posicionado, valor: 1 ou 2.
*	@param col Coluna onde o caracter sera posicionado, valor: 1 ate 16.
*/
void lcd_Caracter(char letra, unsigned char linha, unsigned char coluna)	        	// Envia um caracter para o LCD.
{
	__lcdPos(linha,coluna);															// Posiciona o cursor.
	__lcd1Bit(letra,1);								                    			// ...envia o caracter.
}

/**
*	@brief Carrega caracter customizado.
*	@param ender Endereco com valor de 0 a 7.
*	@param nome Nome da variavel Matriz com os dados.
*/
void lcd_Custom(unsigned char ender, unsigned char *nome)
{
	unsigned char ___tmp01=0;				// Variavel temporaria para o laco.
	if(ender>0x07){ender=0x07;}				// Previne erro de digitacao.
	__lcd1Bit(0x40+(ender*8),0);				// Envia o endereco da posicao do caracter.
	for (___tmp01=0;___tmp01<8;___tmp01++)	// Laco de carga dos dados.
	{
		__lcd1Bit(nome[___tmp01],1);		// Envia o caracter da matriz.
	}
	__lcd1Bit(0x01,0);						// Finaliza processo.
}

#endif
