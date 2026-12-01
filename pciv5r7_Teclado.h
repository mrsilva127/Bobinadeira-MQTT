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

#ifndef TECLADOV4R0_H
#define TECLADOV4R0_H

#include "driver/gpio.h"
#include "pciv5r7_LCD.h"

#define ___keyCK	GPIO_NUM_4							                        // Seleciona o pino de 'clock' para o registrador.
#define ___keyWR	GPIO_NUM_16							                        // Seleciona o pino de 'data out' para o registrador.
#define ___keyLD	GPIO_NUM_2							                        // Seleciona o pino de 'load' para o registrador.
#define ___keyRD	GPIO_NUM_15							                        // Seleciona o pino de 'data in' para o registrador.

#define keyAltA		'A'															// Funcao alternativa para a tecla.
#define keyAltB		'B'															// Funcao alternativa para a tecla.
#define keyAltC		'C'															// Funcao alternativa para a tecla.
#define keyAltD		'D'															// Funcao alternativa para a tecla.
#define keyCancel	'E'															// Funcao alternativa para a tecla.
#define keyEnter	'F'															// Funcao alternativa para a tecla.

unsigned char tecTecNew,tecTecOld;				                                // Variavel global para rotina anti-repeticao.

/**
 * @brief   Le as linhas do teclado. Funcao Interna.
 * @return   Valor lido das linhas.
*/
unsigned char __keyScan(void)					                                // Le as linhas.
{
	unsigned char entrada=0x00;				                                    // Var local temporaria para a entrada.
	unsigned char tst=0x00;				                                        // Var local temporaria para o laco.
	gpio_set_level(___keyLD,1);					                                // Ativa o pino da carga do dado.
	for(tst=0;tst<8;tst++)							                            // Laco para varrer os bits.
	{
		if(gpio_get_level(___keyRD)==1) bit1(entrada,(7-tst));		            // Se o pino de entrada estiver ativado...
		else			                bit0(entrada,(7-tst));		            // ... senao...
        gpio_set_level(___keyCK,1);					                            // Gera um pulso de clock no registrador.
        gpio_set_level(___keyCK,0);					                            //
	}
	gpio_set_level(___keyLD,0);						                            // Desativa o pino da carga do dado.
	return (entrada);								                            // Retorna com o valor
}

/**
 * @brief   Envia as colunas para os registradores. Funcao Interna.
 * @param   __vlrK1  Valor que sera enviado.
*/
void __keySerial(unsigned char __vlrK1)				                            // Envia as colunas para os registradores.
{
	unsigned char __tmp1;
	for(__tmp1=0;__tmp1<8;__tmp1++)					                            // Laco para serializar.
	{
        if(bitX(__vlrK1,(7-__tmp1)))gpio_set_level(___keyWR,1);		            // Verifica o valor do bit, se 1...
        else                        gpio_set_level(___keyWR,0);		            // ... e se for 0.
        gpio_set_level(___keyCK,1);					                            // Gera um pulso de clock no registrador.
        gpio_set_level(___keyCK,0);					                            //
	}
    gpio_set_level(___keyLD,1);						                            // Gera um pulso para carregar o dado.
    gpio_set_level(___keyLD,0);						                            //
}

/**
 * @brief	Matriza de definicao do conteudo das teclas.
*/
const unsigned char ___teclaMatriz[4][4]=			                            // Definicao do valor das teclas.
{
    {'1','4','7','F'},
	{'2','5','8','0'},
	{'3','6','9','E'},
	{'A','B','C','D'}
};

/**
 * @brief   Verifica e recupera valor na matriz. Funcao Interna. Funcao Interna.
 * @param   keyTmp  Valor da Coluna/Linha do teclado.
*/
void __keyTest(unsigned char keyTmp, unsigned char matPos)	                    // 
{
	if(keyTmp==1) tecTecNew=___teclaMatriz[0][matPos];	                        // Se for a 1a. linha...
	if(keyTmp==2) tecTecNew=___teclaMatriz[1][matPos];	                        // Se for a 2a. linha...
	if(keyTmp==4) tecTecNew=___teclaMatriz[2][matPos];	                        // Se for a 3a. linha...
	if(keyTmp==8) tecTecNew=___teclaMatriz[3][matPos];	                        // Se for a 4a. linha...
}

/**
 * @brief   Faz a leitura de uma tecla do teclado.
 * @return  Retorna o valor da tecla em formato ASCII, quando valida ou '\0' sem nenhuma tecla acionada.
*/
unsigned char teclado_LerTecla(void)						                    // Rotina de varredura e verificacao do teclado.
{
	unsigned char ___tmpKey=0x00;						                        // Var local temporaria com o valor da tecla.
	unsigned char ___tmpCol=0x01;						                        // Var local temporaria com o valor da coluna.
	unsigned char ___tmpPos=0x00;						                        // Var local temporaria com o valor da posicao.
	for(___tmpPos=0;___tmpPos<4;___tmpPos++)			                        // Laco de varredura e verificacao.
	{
		__keySerial(___tmpCol);							                        // Seleciona a coluna.
		___tmpKey=__keyScan();							                        // Faz varredura do teclado.
		__keyTest(___tmpKey,___tmpPos);					                        // Verifica o valor se a tecla for acionada.
		___tmpCol=___tmpCol<<1;							                        // Proxima coluna.
	}
	__keySerial(0x00);									                        // Limpa o registrador de deslocamento.
	if(tecTecNew!=tecTecOld)	tecTecOld=tecTecNew;	                        // Se o valor atual eh diferente da anterior, salva atual e ... 
	else	tecTecNew=0x00;								                        // ...se nao... Salva como nao acionada ou nao liberada.						
	return (tecTecNew);									                        // ...retorna com o valor.
}

/**
 * @brief   Inicializa o hardware do sistema para uso do teclado.
*/
void teclado_Iniciar(void)							                            // Rotina para iniciar o hardware.
{
	gpio_reset_pin(___keyCK);													// Limpa configuracoes anteriores.
	gpio_reset_pin(___keyWR);													// Limpa configuracoes anteriores.
	gpio_reset_pin(___keyLD);													// Limpa configuracoes anteriores.
	gpio_reset_pin(___keyRD);													// Limpa configuracoes anteriores.
    gpio_set_direction(___keyCK, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
    gpio_set_direction(___keyWR, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
    gpio_set_direction(___keyLD, GPIO_MODE_OUTPUT);								// Configura o pino como saida.
    gpio_set_direction(___keyRD, GPIO_MODE_INPUT);								// Configura o pino como entrada.
	gpio_set_level(___keyCK,0);													// Limpa o pino.
	gpio_set_level(___keyWR,0);													// Limpa o pino.
	gpio_set_level(___keyLD,0);													// Limpa o pino.
	gpio_set_level(___keyRD,0);													// Limpa o pino.
}

/**
 * @brief   Tamanho de uma String. Funcao Interna.
 * @param   texto   Variavel(numerica ou nao) tipo matriz.
 * @return  Retorna o tamanho em bytes da 'string' dada.
 */
unsigned char __sizeString(unsigned char *texto)
{
	unsigned char vlrTamanho=0;                                                 // Variavel local para calcular.
	while(*texto)                                                               // Enquanto houver caracteres...
	{
		vlrTamanho++;                                                           // Incrementa o contador.
		texto++;                                                                // Proximo caracter na matriz(tem que ser diferente de '\0').
	}
	return (vlrTamanho);                                                        // Retorna com o tamanho.
}

/**
 * @brief Converte sequencia ASCII (ate 255) em valor tipo INT .
 * @param   a2hV1r1 Sequencia em ASCII.
 * @return  Retorna com o valor de 0 ate 65535.
 */
unsigned int __asc2Int(unsigned char *a2hVlr1)	// Converte sequencia ASCII em INT.
{
	unsigned int  a2ha=0,a2hb=0,a2hc=0,a2hz=0;
	unsigned char a2hd=0,a2he=0,a2hf=0;
	a2hz=__sizeString(a2hVlr1);			// Calcula a quantidade de algarismos.
	
	switch(a2hz)						// Seleciona conforme a quantidade de algarismos.
	{
		case 5:							// Sendo 5, converter dezMil, mil, cent, dez e unid ASCII em hexadecimal.
			a2ha=(a2hVlr1[0]-'0')*10000;// Dezena de Milhar.
			a2hb=(a2hVlr1[1]-'0')*1000;	// Milhar.
			a2hc=(a2hVlr1[2]-'0')*100;	// Centena.
			a2hd=(a2hVlr1[3]-'0')*10;	// Dezena.
			a2he=(a2hVlr1[4]-'0');		// Unidade.
			break;
		case 4:							// Sendo 4, converter mil, centena, dezena e unidade ASCII em hexadecimal.
			a2ha=(a2hVlr1[0]-'0')*1000;	// Milhar.
			a2hb=(a2hVlr1[1]-'0')*100;	// Centena.
			a2hc=(a2hVlr1[2]-'0')*10;	// Dezena.
			a2hd=(a2hVlr1[3]-'0');		// Unidade.
			break;
		case 3:							// Sendo 3, converter centena, dezena e unidade ASCII em hexadecimal.
			a2ha=(a2hVlr1[0]-'0')*100;	// Centena.
			a2hb=(a2hVlr1[1]-'0')*10;	// Dezena.
			a2hc=(a2hVlr1[2]-'0');		// Unidade.
			break;
		case 2:							// Sendo 2, converter dezena e unidade ASCII em hexadecimal.
			a2ha=(a2hVlr1[0]-'0')*10;	// Dezena.
			a2hb=(a2hVlr1[1]-'0');		// Unidade.
			a2hc=0;						// Limpa variavel.
			break;
		case 1:							// Sendo 1, converter unidade ASCII em hexadecimal.
			a2ha=(a2hVlr1[0]-'0');		// Unidade.
			a2hb=0;						// Limpa variavel.
			a2hc=0;						// Limpa variavel.
			break;
	}
	a2hz=a2ha+a2hb+a2hc+a2hd+a2he+a2hf;	// Soma as parciais.
	return(a2hz);						// Retorna resultado.
}

/**
 * @brief   Faz a leitura do teclado em busca de valores digitados.
 * @param   vlrLin  Linha do LCD para visualizar o valor digitado.
 * @param   vlrCol  Coluna do LCD para visualizar o valor digitado.
 * @param   qtdChar  Quantidade de caracteres aguardados(No Maximo 5).
 * @return  Retorna com o valor(INT) convertido(Valor Maximo: 65535).
*/
unsigned int teclado_LerValor(unsigned char vlrLin,unsigned char vlrCol,unsigned char qtdChar)
{
	unsigned char tecTecla='\0';                                                // Inicia valor da tecla.
	unsigned char vlrTecla[]={"00000"};                                         // Pre definicao dos valores.
	unsigned int  vlrTotal=0;                                                   // Contador totalizador.
	unsigned char vlrCnt=0;                                                     // Contador de itens.
	unsigned char tecFlag=1;                                                    // Flag indicadora de digitacao: 0=Fim, 1=Aguadando.
	__lcd1Bit(0x0F,0);															// Liga o display e o cursor.	
	__lcdPos(vlrLin,vlrCol);                                                    // Posiciona o cursor.
	vlrCol--;																	// Corrige a coluna para digitar.
	do                                                                          // Faca...
	{
		tecTecla=teclado_LerTecla();                                            // Leitura do teclado.
		if(tecTecla!='\0')                                                      // Se for tecla valida...
		{
			if(tecTecla>='0' && tecTecla<='9')vlrTecla[vlrCnt]=tecTecla;        // ...se for numerica, salva valor na matriz, senao...
			switch(tecTecla)                                                    // Seleciona valor nao numerico...
			{
				case 'A':                                                       // ...caso seja 'A'...
					vlrTecla[vlrCnt]='1', vlrTecla[vlrCnt+1]='0',vlrTecla[vlrCnt+2]=0;// ... agrega valor ASCII="10", e...
					tecFlag=0;                                                  // Fim da digitacao.
					break;                                                      // Interrompe o processo.
				case 'B':                                                       // ...caso seja 'B'...
					vlrTecla[vlrCnt]='1', vlrTecla[vlrCnt+1]='1',vlrTecla[vlrCnt+2]=0;// ... agrega valor ASCII="11", e...
					tecFlag=0;                                                  // Fim da digitacao.
					break;                                                      // Interrompe o processo.
				case 'C':                                                       // ...caso seja 'C'...
					vlrTecla[vlrCnt]='1', vlrTecla[vlrCnt+1]='2',vlrTecla[vlrCnt+2]=0;// ... agrega valor ASCII="12", e...
					tecFlag=0;                                                  // Fim da digitacao.
					break;	                                                    // Interrompe o processo.
				case 'D':                                                       // ...caso seja 'D'...
					vlrTecla[vlrCnt]='1', vlrTecla[vlrCnt+1]='3',vlrTecla[vlrCnt+2]=0;// ... agrega valor ASCII="13", e...
					tecFlag=0;                                                  // Fim da digitacao.
					break;                                                      // Interrompe o processo.
			}
			vlrCnt++;                                                           // Proxima posicao na matriz.
			if(vlrCnt>=qtdChar)tecFlag=0,vlrTecla[vlrCnt]='\0';                	// Se o contador maior que quantidade de caracteres, finaliza.
			if(tecTecla==keyEnter)tecFlag=0,vlrTecla[vlrCnt-1]='\0';            // Se a tecla for o "Enter", salva valores e finaliza.
			if(tecTecla==keyCancel)tecFlag=0;                                   // Se a tecla for o "Cancel", descarta valores e finaliza.
			if(vlrLin>0)if(tecTecla>='0' && tecTecla<='9')lcd_Caracter(tecTecla,vlrLin,vlrCnt+vlrCol);// Se for valor numerico mostra no LCD.
			tecTecla='\0';                                                      // Reinicia valor da tecla.
		}
		vTaskDelay(1);                                                          // Aguarda 10ms.
	}while (tecFlag);                                                           // Repetir enquando nao for fim de digitacao.
	vlrTotal=__asc2Int(vlrTecla);                                               // Converte o valor ASCII em INT.
    __lcd1Bit(0x0C,0);															// Liga somente o display.
	return(vlrTotal);                                                           // Retorna com o valor convertido.
}

/**
 * @brief   Faz a leitura do teclado em busca de valores digitados(Nao mostra os valores digitados).
 * @param   vlrLin  Linha do LCD para visualizar o valor digitado.
 * @param   vlrCol  Coluna do LCD para visualizar o valor digitado.
 * @param   qtdChar  Quantidade de caracteres aguardados(No Maximo 5).
 * @return  Retorna com o valor(INT) convertido(Valor Maximo: 65535).
 * @note	As teclas 'A', 'B', 'C', 'D', 'E' e 'F' nao tem funcao.
*/
unsigned int teclado_LerSenha(unsigned char vlrLin,unsigned char vlrCol,unsigned char qtdChar, unsigned char simbolo)
{
	unsigned char tecTecla='\0';                                                // Inicia valor da tecla.
	unsigned char vlrTecla[]={"00000"};                                         // Pre definicao dos valores.
	unsigned int  vlrTotal=0;                                                   // Contador totalizador.
	unsigned char vlrCnt=0;                                                     // Contador de itens.
	unsigned char tecFlag=1;                                                    // Flag indicadora de digitacao: 0=Fim, 1=Aguadando.
	__lcd1Bit(0x0F,0);															// Liga o display e o cursor.	
	__lcdPos(vlrLin,vlrCol);                                                    // Posiciona o cursor.
	vlrCol--;																	// Corrige a coluna para digitar.
	do                                                                          // Faca...
	{
		tecTecla=teclado_LerTecla();                                             // Leitura do teclado.
		if(tecTecla!='\0')                                                      // Se for tecla valida...
		{
			if(tecTecla>='0' && tecTecla<='9')vlrTecla[vlrCnt]=tecTecla;        // ...se for numerica, salva valor na matriz, senao...			
			vlrCnt++;                                                           // Proxima posicao na matriz.
			if(vlrCnt>=qtdChar)tecFlag=0,vlrTecla[vlrCnt]='\0';                	// Se o contador maior que quantidade de caracteres, finaliza.
			if(tecTecla==keyEnter)tecFlag=0,vlrTecla[vlrCnt-1]='\0';            // Se a tecla for o "Enter", salva valores e finaliza.
			if(tecTecla==keyCancel)tecFlag=0;                                   // Se a tecla for o "Cancel", descarta valores e finaliza.
			if(vlrLin>0)if(tecTecla>='0' && tecTecla<='9')lcd_Caracter(simbolo,vlrLin,vlrCnt+vlrCol);// Se for valor numerico mostra no LCD.
			tecTecla='\0';                                                      // Reinicia valor da tecla.
		}
		vTaskDelay(1);                                                          // Aguarda 10ms.
	}while (tecFlag);                                                           // Repetir enquando nao for fim de digitacao.
	vlrTotal=__asc2Int(vlrTecla);                                               // Converte o valor ASCII em INT.
    __lcd1Bit(0x0C,0);															// Liga somente o display.
	return(vlrTotal);                                                           // Retorna com o valor convertido.
}

#endif
