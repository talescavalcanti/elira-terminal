#include <stdio.h>
#include "elira.h"

/* ==================================================================
 *  DADOS DA SALA DE 2008 (Unidade 2)
 *  Documentos, evidencias, gabarito e mensagens ficam em vetores de
 *  structs. A funcao sala2008 apenas percorre esses vetores.
 * ================================================================== */

/* Indices dos documentos do escritorio (opcao do menu = indice + 1) */
typedef enum Documento2008Id
{
    DOC_FACE = 0,
    DOC_PANFLETO,
    DOC_CATRACA,
    DOC_CFTV,
    DOC_PAI,
    DOC_MEMORANDO,
    TOTAL_DOCUMENTOS_2008
} Documento2008Id;

/* Os 4 primeiros documentos podem ser usados como evidencia */
#define TOTAL_EVIDENCIAS_2008 4
#define LINHAS_DOCUMENTO      5

/* Comandos do menu que nao sao documentos */
#define COMANDO_TERMINAL      7
#define COMANDO_CONFIGURACAO  8

typedef struct Documento2008
{
    const char *rotuloMenu;               /* texto do menu do escritorio */
    const char *nomeTerminal;             /* nome na lista do terminal   */
    const char *linhas[LINHAS_DOCUMENTO]; /* texto ao examinar           */
} Documento2008;

static const Documento2008 DOCUMENTOS_2008[TOTAL_DOCUMENTOS_2008] = {
    {"Examinar Comparacao Facial (Drone)  ",
     "Comparacao Facial (Drone)",
     {"\nEVIDENCIA 01 // COMPARACAO BIOMETRICA (DRONE)",
      "ALVO: Lucas Silva | HORARIO: 14:30 | CONFIANCA: 78%",
      "Imagem aerea granulada e com desfoque de movimento.",
      "Sozinha, essa imagem nao comprova que Lucas estava no local.",
      NULL}},
    {"Examinar Panfleto da Revolta        ",
     "Panfleto da Revolta",
     {"\nEVIDENCIA 02 // PANFLETO DA REVOLTA POPULAR",
      "O documento cita Lucas como lider civil da marcha das 10h as 13h.",
      "Explica por que a IA o marcou como alvo, mas nao prova",
      "onde ele estava as 14:30.",
      NULL}},
    {"Examinar Registro de Entrada        ",
     "Registro de Entrada (Catraca)",
     {"\nEVIDENCIA 03 // REGISTRO DA CATRACA BIOMETRICA",
      "Lucas entrou na empresa as 14:15:08.",
      "A sede fica a 12 km da Praca Central.",
      "O registro formal precisa ser combinado com uma prova",
      "de que ele permaneceu no predio as 14:30."}},
    {"Examinar Camera Interna (CFTV)      ",
     "Camera Interna CFTV",
     {"\nEVIDENCIA 04 // CAMERA INTERNA CFTV",
      "Gravacao de 14:30:12 mostra Lucas trabalhando no subsolo.",
      "O horario coincide com o momento do suposto avistamento.",
      NULL,
      NULL}},
    {"Ler Caderno do Dr. Ramos            ",
     NULL,
     {"\nCADERNO DO DR. RAMOS",
      "As notas alertam que sistemas biometricos nao devem",
      "transformar uma correspondencia probabilistica em certeza.",
      "Tambem citam um modo de manutencao local da instalacao.",
      NULL}},
    {"Ler Memorando Governamental         ",
     NULL,
     {"\nMEMORANDO GOVERNAMENTAL // DIRETRIZ SEC-402",
      "A diretriz prioriza velocidade de resposta sobre certeza.",
      "O documento informa que o despacho automatico pode ser",
      "suspenso no menu de configuracao da instalacao.",
      NULL}}
};

/* Gabarito: as duas evidencias que comprovam o falso positivo
   (numeros digitados pelo jogador, em qualquer ordem) */
static const int EVIDENCIAS_CORRETAS_2008[2] = {DOC_CATRACA + 1, DOC_CFTV + 1};

static const char *const ACERTO_EVIDENCIAS_2008[] = {
    "\nFALSO POSITIVO COMPROVADO!",
    "A catraca confirma entrada e o CFTV confirma presenca",
    "no horario exato do suposto avistamento."
};

static const char *const FALSO_POSITIVO_JA_COMPROVADO_2008[] = {
    "FALSO POSITIVO COMPROVADO.",
    "A identificacao de Lucas ja foi contestada com sucesso.",
    "Agora desative o despacho automatico na Configuracao",
    "da Instalacao para suspender definitivamente a ordem."
};

static const char *const ACESSO_RESTRITO_2008[] = {
    "\nACESSO RESTRITO.",
    "Leia o Caderno do Dr. Ramos e o Memorando Governamental",
    "para liberar a configuracao da instalacao."
};

static const char *const ORDEM_SUSPENSA_2008[] = {
    "\n====================================================",
    "         ORDEM DE DRONE SUSPENSA COM SUCESSO",
    "====================================================",
    "O falso positivo foi comprovado e o envio automatico",
    "de drones foi desativado. Lucas esta fora de perigo.",
    "O sistema libera o CD de Memoria para Elira."
};

static const char *const RECOMPENSA_2008[] = {
    "Elira demonstrou que uma correspondencia algoritmica",
    "nao deve ser tratada como certeza sem verificacao humana.\n",
    "RECOMPENSA: CD DE MEMORIA"
};

/* Verifica se o par escolhido e o par do gabarito (a ordem nao importa) */
static int parDeEvidenciasCorreto(int evidencia1, int evidencia2)
{
    return (evidencia1 == EVIDENCIAS_CORRETAS_2008[0] && evidencia2 == EVIDENCIAS_CORRETAS_2008[1]) ||
           (evidencia1 == EVIDENCIAS_CORRETAS_2008[1] && evidencia2 == EVIDENCIAS_CORRETAS_2008[0]);
}

int sala2008(int vidas)
{
    int comando = 0;
    int documentoLido[TOTAL_DOCUMENTOS_2008] = {0};
    int evidencia1 = 0;
    int evidencia2 = 0;
    int docsExaminados = 0;
    int falsoPositivo = 0;
    int ordemSuspensa = 0;
    int configLiberada = 0;
    int despachoDesativado = 0;
    int possuiCD = 0;
    int opcao = 0;
    int i = 0;

    printf("\n====================================================\n");
    printf("      2008 - ESCRITORIO DE VIGILANCIA\n");
    printf("====================================================\n");
    printf("Elira chega a um escritorio de vigilancia.\n");
    printf("O sistema marcou Lucas Silva com uma ORDEM DE DRONE\n");
    printf("para as 14:30. A IA indica 78%% de similaridade,\n");
    printf("mas a identificacao possui alta incerteza.\n\n");
    printf("OBJETIVO: examine os registros, escolha duas evidencias\n");
    printf("que comprovem o alibi de Lucas e suspenda a ordem.\n");
    printf("\nVidas: %d / %d\n", vidas, VIDAS_INICIAIS);

    while (ordemSuspensa == 0 && vidas > 0)
    {
        docsExaminados = 0;
        for (i = 0; i < TOTAL_EVIDENCIAS_2008; i++)
        {
            docsExaminados += documentoLido[i];
        }
        configLiberada = (documentoLido[DOC_PAI] == 1 && documentoLido[DOC_MEMORANDO] == 1);

        printf("\n----------------------------------------------------\n");
        printf("ESCRITORIO DE VIGILANCIA // EVIDENCIAS: %d/%d\n", docsExaminados, TOTAL_EVIDENCIAS_2008);
        printf("----------------------------------------------------\n");
        for (i = 0; i < TOTAL_DOCUMENTOS_2008; i++)
        {
            printf("%d - %s%s\n", i + 1, DOCUMENTOS_2008[i].rotuloMenu,
                   documentoLido[i] ? "[EXAMINADO]" : "[PENDENTE]");
        }
        printf("%d - Acessar Terminal de Vigilancia da IA\n", COMANDO_TERMINAL);
        printf("%d - Configuracao da Instalacao          %s\n", COMANDO_CONFIGURACAO,
               configLiberada ? (despachoDesativado ? "[DESATIVADA]" : "[DISPONIVEL]") : "[BLOQUEADA]");
        printf("\nVidas: %d / %d\n", vidas, VIDAS_INICIAIS);
        printf("Escolha um comando: ");
        comando = lerOpcaoValida(1, COMANDO_CONFIGURACAO);

        switch (comando)
        {
            case COMANDO_TERMINAL:
                printf("\n====================================================\n");
                printf("     TERMINAL DE VIGILANCIA BIOMETRICA - 2008\n");
                printf("====================================================\n");

                if (falsoPositivo == 0)
                {
                    printf("ORDEM DE DRONE: PROGRAMADA PARA 14:30\n");
                    printf("Selecione duas evidencias para contestar a identificacao.\n\n");
                    for (i = 0; i < TOTAL_EVIDENCIAS_2008; i++)
                    {
                        printf("%d - %s\n", i + 1, DOCUMENTOS_2008[i].nomeTerminal);
                    }
                    printf("Evidencia 1: ");
                    evidencia1 = lerOpcaoValida(1, TOTAL_EVIDENCIAS_2008);
                    printf("Evidencia 2: ");
                    evidencia2 = lerOpcaoValida(1, TOTAL_EVIDENCIAS_2008);

                    while (evidencia2 == evidencia1)
                    {
                        printf("As evidencias precisam ser diferentes. Escolha novamente: ");
                        evidencia2 = lerOpcaoValida(1, TOTAL_EVIDENCIAS_2008);
                    }

                    if (parDeEvidenciasCorreto(evidencia1, evidencia2))
                    {
                        falsoPositivo = 1;
                        imprimirLinhas(ACERTO_EVIDENCIAS_2008, TAMANHO_VETOR(ACERTO_EVIDENCIAS_2008));
                    }
                    else
                    {
                        vidas--;
                        printf("\nEvidencias insuficientes para provar o alibi.\n");
                        printf("Uma vida foi perdida. Vidas restantes: %d / %d\n",
                               vidas, VIDAS_INICIAIS);
                    }
                }
                else
                {
                    imprimirLinhas(FALSO_POSITIVO_JA_COMPROVADO_2008, TAMANHO_VETOR(FALSO_POSITIVO_JA_COMPROVADO_2008));
                }
                break;

            case COMANDO_CONFIGURACAO:
                if (configLiberada == 0)
                {
                    imprimirLinhas(ACESSO_RESTRITO_2008, TAMANHO_VETOR(ACESSO_RESTRITO_2008));
                }
                else if (despachoDesativado == 1)
                {
                    printf("\nO despacho automatico desta central ja esta desativado.\n");
                }
                else
                {
                    printf("\nCONFIGURACAO DA INSTALACAO\n");
                    printf("1 - Desativar envio automatico de drones\n");
                    printf("2 - Voltar\n");
                    printf("Escolha: ");
                    opcao = lerOpcaoValida(1, 2);

                    if (opcao == 1)
                    {
                        despachoDesativado = 1;
                        printf("\nDespacho automatico desativado.\n");
                        printf("Os registros foram preservados como prova do abuso.\n");
                    }
                }
                break;

            default:
                /* Comandos 1 a 6: examinar o documento correspondente */
                documentoLido[comando - 1] = 1;
                imprimirLinhas(DOCUMENTOS_2008[comando - 1].linhas, LINHAS_DOCUMENTO);
                break;
        }

        /* A sala termina automaticamente quando as duas condicoes
           principais forem cumpridas, independentemente da ordem:
           1) comprovar o falso positivo com Catraca + CFTV;
           2) desativar o despacho automatico na configuracao. */
        if (falsoPositivo == 1 && despachoDesativado == 1 && ordemSuspensa == 0)
        {
            ordemSuspensa = 1;
            possuiCD = 1;
            imprimirLinhas(ORDEM_SUSPENSA_2008, TAMANHO_VETOR(ORDEM_SUSPENSA_2008));
        }
    }

    if (vidas == 0)
    {
        printf("\n====================================================\n");
        printf("          FALHA NA SALA DE 2008\n");
        printf("====================================================\n");
        printf("Elira nao conseguiu suspender a ordem a tempo.\n");
        return 0;
    }

    if (possuiCD == 1)
    {
        printf("\n====================================================\n");
        printf("             SALA DE 2008 CONCLUIDA\n");
        printf("====================================================\n");
        imprimirLinhas(RECOMPENSA_2008, TAMANHO_VETOR(RECOMPENSA_2008));
        printf("\nVidas restantes: %d / %d\n", vidas, VIDAS_INICIAIS);
    }

    return vidas;
}
