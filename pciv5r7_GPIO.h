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

#ifndef GPIOV2R3_H
#define GPIOV2R3_H

#include "freertos/FreeRTOS.h"					// Acesso aos termos.
#include "freertos/task.h"						// Acesso as prioridades da TASK.
#include "driver/gpio.h"						// Acesso ao uso das GPIOs.

/* RTOS */
#ifndef CONFIG_FREERTOS_HZ						// Definicao da Espressif. Escala de tempo base (vTaskDelay).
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

/* Entrada */
#define ___gpiCK	GPIO_NUM_12                       			                // Seleciona o pino de 'clock' para o registrador.
#define ___gpiDT	GPIO_NUM_13                       			                // Seleciona o pino de 'data in' para o registrador.
#define ___gpiLD	GPIO_NUM_14                       			                // Seleciona o pino de 'load' para o registrador.

/* Saida */
#define ___gpoCK	GPIO_NUM_12                       			                // Seleciona o pino de 'clock' para o registrador.
#define ___gpoDT	GPIO_NUM_27                       			                // Seleciona o pino de 'data out' para o registrador.
#define ___gpoLD	GPIO_NUM_14                       			                // Seleciona o pino de 'load' para o registrador.

/* Expansao */
#define ___expCK	GPIO_NUM_32                       			                // Seleciona o pino de 'clock' para o registrador.
#define ___expLD	GPIO_NUM_33                       			                // Seleciona o pino de 'load' para o registrador.
#define ___expWR	GPIO_NUM_25                       			                // Seleciona o pino de 'data out' para o registrador.
#define ___expRD	GPIO_NUM_26                       			                // Seleciona o pino de 'data in' para o registrador.

unsigned char ___charVlr=0;														// Variavel global para recerregar o valor da saida.
unsigned char ___expVlr1=0;														// Variavel global para recerregar o valor da expansao.

/* Geral */

/**
*	@brief Limpa os pinos do registrador(74HC595).
*/
void __regClear(void)															// Limpa o registrador.
{
	/* Limpa o registrador */
	unsigned char __tmp010;									                    // Var local temporaria.					
	for(__tmp010=0;__tmp010<8;__tmp010++)                                       // Laco para zerar o registrador.
	{
		gpio_set_level(___gpoCK,1);									            // Gera um pulso de clock no registrador.
		gpio_set_level(___gpoCK,0);                                             // 
	}
}

/* Bloco Inicio: GPIOs */

/**
*	@brief Inicializa os pinos do hardware e limpa os pinos do registrador(74HC595) da saida. Obrigatorio antes da funcao de escrita.
*/
void gpo_Iniciar(void)															// Inicializa o hardware da saida.
{
    gpio_reset_pin(___gpoCK);													// Limpa configuracoes anteriores.
	gpio_reset_pin(___gpoDT);													// Limpa configuracoes anteriores.
	gpio_reset_pin(___gpoLD);													// Limpa configuracoes anteriores.
    gpio_set_direction(___gpoCK, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
    gpio_set_direction(___gpoDT, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
    gpio_set_direction(___gpoLD, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
	gpio_set_level(___gpoCK,0);													// Limpa o pino.
	gpio_set_level(___gpoDT,0);													// Limpa o pino.
	gpio_set_level(___gpoLD,0);													// Limpa o pino.
	__regClear();																// Limpa conteudo do registrador.
}

/**
*	@brief Inicializa os pinos do hardware e limpa os pinos do registrador(74HC165) da entrada. Obrigatorio antes da funcao de leitura.
*/
void gpi_Iniciar(void)															// Inicializa o hardware da entrada.
{
    gpio_reset_pin(___gpiCK);													// Limpa configuracoes anteriores.
	gpio_reset_pin(___gpiDT);													// Limpa configuracoes anteriores.
	gpio_reset_pin(___gpiLD);													// Limpa configuracoes anteriores.
    gpio_set_direction(___gpiCK, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
    gpio_set_direction(___gpiDT, GPIO_MODE_INPUT);								// Configura o pino como entrada.
    gpio_set_direction(___gpiLD, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
	gpio_set_level(___gpiCK,0);													// Limpa o pino.
	gpio_set_level(___gpiDT,0);													// Limpa o pino.
	gpio_set_level(___gpiLD,0);													// Limpa o pino.
	__regClear();																// Limpa conteudo do registrador.
}

/**
*	@brief Envia valor em binario para saida (U8 e U12, U16 e U19, U11 e U14).
*	@param vlrSaida Dado para enviar.
*/
void gpo_Dado(char vlrSaida)													// Envia um dado para o GPO (saida).
{
	unsigned char __tmp001;														// Var local temporaria.
	___charVlr=vlrSaida;														// Salva uma copia do valor da saida.  
	for(__tmp001=0;__tmp001<8;__tmp001++)										// Laco para serializar.
	{
		if(bitX(vlrSaida,(7-__tmp001)))gpio_set_level(___gpoDT,1);				// Verifica o valor do bit, se 1...
		else gpio_set_level(___gpoDT,0);										// ... e se for 0.				
		gpio_set_level(___gpoCK,1);									            // Gera um pulso de clock no registrador.
		gpio_set_level(___gpoCK,0);                                             // ...
	}							
	gpio_set_level(___gpoCK,0);													// Limpa o pino.
	gpio_set_level(___gpoDT,0);													// Limpa o pino.
	gpio_set_level(___gpoLD,1); 							                    // Gera um pulso para carregar o dado.
	gpio_set_level(___gpoLD,0);                                                 // ...
}

/**
*	@brief Faz a leitura do valor em binario da entrada (De E0 ate E7).
*	@param Retorna valor entre 0 e 255 (0x00 e 0xFF).
*/
unsigned char gpi_Dado(void)													// Le um dado da GPI (entrada).
{
	unsigned char entrada=0x00;				                                    // Var local temporaria para a entrada.
	unsigned char tmp002=0x00;				                                    // Var local temporaria para o laco.
	gpio_set_level(___gpiLD,0);													// Limpa o pino.
	gpio_set_level(___gpiLD,1);					                                // Ativa o pino da carga do dado.
	for(tmp002=0;tmp002<8;tmp002++)							                    // Laco para varrer os bits.
	{
		if(gpio_get_level(___gpiDT)==1) bit1(entrada,(7-tmp002));		        // Se o pino de entrada estiver ativado...
		else			                bit0(entrada,(7-tmp002));		        // ... senao...
        gpio_set_level(___gpiCK,1);					                            // Gera um pulso de clock no registrador.
        gpio_set_level(___gpiCK,0);					                            // ...
	}
	gpio_set_level(___gpiCK,0);													// Limpa o pino.
	gpio_set_level(___gpiDT,0);													// Limpa o pino.
	gpo_Dado(___charVlr);														// Recarrega o valor da saida.
	return (entrada);								                            // Retorna com o valor
}
/* Bloco Fim: GPIOs */

/* Bloco Inicio: Expansao */

/**
*	@brief Inicializa os pinos do hardware e limpa os pinos do registrador(74HC595) da expansao. Obrigatorio antes da funcao de escrita.
*/
void exp_Iniciar(void)															// Inicializa o hardware da expansao.
{
	gpio_reset_pin(___expCK);													// Limpa configuracoes anteriores.
	gpio_reset_pin(___expWR);													// Limpa configuracoes anteriores.
	gpio_reset_pin(___expRD);													// Limpa configuracoes anteriores.
	gpio_reset_pin(___expLD);													// Limpa configuracoes anteriores.
    gpio_set_direction(___expCK, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
	gpio_set_direction(___expWR, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
    gpio_set_direction(___expRD, GPIO_MODE_INPUT);								// Configura o pino como entrada.
    gpio_set_direction(___expLD, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
	gpio_set_level(___expCK,0);													// Limpa o pino.
	gpio_set_level(___expWR,0);													// Limpa o pino.
	gpio_set_level(___expRD,0);													// Limpa o pino.
	gpio_set_level(___expLD,0);													// Limpa o pino.
	__regClear();																// Limpa conteudo do registrador.
}

/**
*	@brief Envia valor em binario para expansao.
*	@param vlrOut Dado para enviar.
*/
void exp_GPO(char vlrOut)														// Envia um dado para saida da expansao.
{
	unsigned char __tmp003;														// Var local temporaria.
	___expVlr1=vlrOut;															// Salva uma copia do valor da expansao. 
	for(__tmp003=0;__tmp003<8;__tmp003++)										// Laco para serializar.
	{
		if(bitX(vlrOut,(7-__tmp003)))gpio_set_level(___expWR,1);				// Verifica o valor do bit, se 1...
		else gpio_set_level(___expWR,0);										// ... e se for 0.				
		gpio_set_level(___expCK,1);									            // Gera um pulso de clock no registrador.
		gpio_set_level(___expCK,0);                                             // ...
	}							
	gpio_set_level(___expLD,1); 							                    // Gera um pulso para carregar o dado.
	gpio_set_level(___expLD,0);                                                 // ...
}

/**
*	@brief Faz a leitura do valor em binario da expansao.
*	@param Retorna valor entre 0 e 255 (0x00 e 0xFF).
*/
unsigned char exp_GPI(void)													    // Le um dado da entrada da expansao.
{
	unsigned char expIn=0x00;				                                    // Var local temporaria para a entrada.
	unsigned char tmp004=0x00;				                                    // Var local temporaria para o laco.

	gpio_set_level(___expLD,1);					                                // Ativa o pino da carga do dado.
	for(tmp004=0;tmp004<8;tmp004++)							                    // Laco para varrer os bits.
	{
		if(gpio_get_level(___expRD)==1) bit1(expIn,(7-tmp004));		        	// Se o pino de entrada estiver ativado...
		else			                bit0(expIn,(7-tmp004));		        	// ... senao...
        gpio_set_level(___expCK,1);					                            // Gera um pulso de clock no registrador.
        gpio_set_level(___expCK,0);					                            // ...
	}
	gpio_set_level(___expLD,0);						                            // Desativa o pino da carga do dado.
	exp_GPO(___expVlr1);														// Recarrega o valor da expansao.
	return (expIn);								                            	// Retorna com o valor
}

/* Bloco Fim: Expansao */

#endif