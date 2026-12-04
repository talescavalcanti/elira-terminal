#include <stdio.h>
#include "elira.h"

/* ==================================================================
 *  DADOS DA SALA DE 1990 (Unidade 2)
 *  Arquivos, pastas, gabarito e mensagens ficam em vetores de structs.
 *  A funcao sala1990 apenas percorre esses vetores.
 * ================================================================== */

/* Pastas de destino (o numero e a opcao digitada pelo jogador) */
typedef enum Pasta1990
{
    PASTA_PUBLICOS = 1,
    PASTA_PESSOAIS = 2,
    PASTA_SENSIVEIS = 3,
    PASTA_ANONIMIZADOS = 4
} Pasta1990;

#define TOTAL_PASTAS_1990   4
#define TOTAL_ARQUIVOS_1990 4

/* Um arquivo do banco de dados e a pasta correta para ele */
typedef struct Arquivo1990
{
    const char *nome;            /* nome e cor exibidos ao jogador */
    const char *conteudo;        /* descricao do conteudo          */
    Pasta1990 pastaCorreta;      /* gabarito                       */
    const char *mensagemAcerto;  /* explicacao quando acerta       */
} Arquivo1990;

static const char *const PROTOCOLO_CORES_1990[] = {
    "AZUL     = DADOS PUBLICOS",
    "AMARELO  = DADOS PESSOAIS",
    "VERMELHO = DADOS SENSIVEIS",
    "VERDE    = DADOS ANONIMIZADOS"
};

static const char *const PASTAS_1990[TOTAL_PASTAS_1990] = {
    "1 - PUBLICOS       [AZUL]",
    "2 - PESSOAIS       [AMARELO]",
    "3 - SENSIVEIS      [VERMELHO]",
    "4 - ANONIMIZADOS   [VERDE]"
};

static const Arquivo1990 ARQUIVOS_1990[TOTAL_ARQUIVOS_1990] = {
    {"FERIADOS_NACIONAIS.DAT     [AZUL]",
     "Conteudo: datas e nomes de feriados nacionais.",
     PASTA_PUBLICOS,
     "Dados publicos foram encaminhados corretamente."},
    {"CADASTRO_CIDADAOS.DAT      [AMARELO]",
     "Conteudo: nomes, CPFs e enderecos residenciais.",
     PASTA_PESSOAIS,
     "Dados pessoais foram separados para controle de acesso."},
    {"REGISTROS_MEDICOS.DAT      [VERMELHO]",
     "Conteudo: diagnosticos e historicos de tratamento.",
     PASTA_SENSIVEIS,
     "Dados sensiveis foram isolados com protecao reforcada."},
    {"ESTATISTICAS_CLIMA.DAT     [VERDE]",
     "Conteudo: medias climaticas sem identificacao pessoal.",
     PASTA_ANONIMIZADOS,
     "Dados anonimizados foram identificados corretamente."}
};

/* Mensagem exibida quando o arquivo vai para a pasta errada */
static const char *const ERRO_CLASSIFICACAO_1990[] = {
    "\nCLASSIFICACAO INCORRETA!",
    "A cor do arquivo nao corresponde a pasta escolhida.",
    "Misturar classes de dados pode expor informacoes",
    "ou permitir seu uso de forma inadequada.",
    "\nUma vida foi perdida."
};

/* Pergunta final da sala: alternativas, gabarito e explicacoes */
#define TOTAL_ALTERNATIVAS_1990 4

typedef struct Pergunta1990
{
    const char *enunciado[2];
    const char *alternativas[TOTAL_ALTERNATIVAS_1990];
    int respostaCorreta;
    const char *explicacaoAcerto[3];
    const char *explicacaoErro[2];
} Pergunta1990;

static const Pergunta1990 PERGUNTA_1990 = {
    {"\"Quais classes podem ser usadas no treinamento",
     "sem expor diretamente a identidade das pessoas?\"\n"},
    {"1 - Publicos e Anonimizados",
     "2 - Pessoais e Sensiveis",
     "3 - Publicos e Sensiveis",
     "4 - Todas as classes"},
    1,
    {"\nPROTOCOLO CORRETO!",
     "Segundo o protocolo desta sala, dados publicos e",
     "anonimizados sao as classes adequadas para o treinamento."},
    {"\nDECISAO INCORRETA!",
     "Dados pessoais e sensiveis exigem protecao reforcada."}
};

/* Textos da recompensa da sala */
static const char *const RECOMPENSA_1990[] = {
    "Elira restaurou o sistema de classificacao e",
    "impediu o uso indiscriminado de dados pessoais.\n",
    "RECOMPENSA: DISQUETE DE CORRECAO",
    "O programa armazenado nele permite localizar e",
    "remover informacoes comprometedoras dos bancos de dados."
};

int sala1990(int vidas)
{
    int arquivoAtual = 0;
    int pastaEscolhida = 0;
    int arquivoConectado = 0;
    int arquivosConectados = 0;
    int respostaFinal = 0;
    int protocoloLiberado = 0;
    int possuiDisquete = 0;
    const Arquivo1990 *arquivo = NULL;   /* aponta para o arquivo da vez */
    const Pergunta1990 *pergunta = &PERGUNTA_1990;

    printf("\n====================================================\n");
    printf("             1990 - SALA DOS ARQUIVOS\n");
    printf("====================================================\n");
    printf("Elira chega a um antigo laboratorio de pesquisa.\n");
    printf("O banco de dados usado nos primeiros experimentos\n");
    printf("de Inteligencia Artificial perdeu suas conexoes.\n\n");

    printf("Na parede, um protocolo de seguranca explica:\n\n");
    imprimirLinhas(PROTOCOLO_CORES_1990, TAMANHO_VETOR(PROTOCOLO_CORES_1990));
    printf("\n");

    printf("Cada arquivo precisa ser conectado a pasta da\n");
    printf("MESMA COR para restaurar a classificacao original.\n\n");

    printf("PASTAS DISPONIVEIS:\n");
    imprimirLinhas(PASTAS_1990, TOTAL_PASTAS_1990);
    printf("\nVidas: %d / %d\n", vidas, VIDAS_INICIAIS);

    /* Etapa 1: o for percorre o vetor de arquivos. */
    for (arquivoAtual = 0; arquivoAtual < TOTAL_ARQUIVOS_1990 && vidas > 0; arquivoAtual++)
    {
        arquivo = &ARQUIVOS_1990[arquivoAtual];
        arquivoConectado = 0;

        while (arquivoConectado == 0 && vidas > 0)
        {
            printf("\n----------------------------------------------------\n");
            printf("ARQUIVO %d DE %d\n", arquivoAtual + 1, TOTAL_ARQUIVOS_1990);
            printf("%s\n", arquivo->nome);
            printf("%s\n", arquivo->conteudo);

            printf("\nDigite o numero da pasta de destino: ");
            pastaEscolhida = lerOpcaoValida(1, TOTAL_PASTAS_1990);

            if (pastaEscolhida == (int)arquivo->pastaCorreta)
            {
                arquivoConectado = 1;
                arquivosConectados++;

                printf("\nCONEXAO CORRETA!\n");
                printf("%s\n", arquivo->mensagemAcerto);
                printf("Progresso: %d / %d arquivos conectados.\n", arquivosConectados, TOTAL_ARQUIVOS_1990);
            }
            else
            {
                vidas--;
                imprimirLinhas(ERRO_CLASSIFICACAO_1990, TAMANHO_VETOR(ERRO_CLASSIFICACAO_1990));
                printf("Vidas restantes: %d / %d\n", vidas, VIDAS_INICIAIS);

                if (vidas > 0)
                {
                    printf("Verifique o protocolo de cores e tente novamente.\n");
                }
            }
        }
    }

    if (vidas > 0 && arquivosConectados == TOTAL_ARQUIVOS_1990)
    {
        printf("\n====================================================\n");
        printf("          CLASSIFICACAO RESTAURADA\n");
        printf("====================================================\n");
        printf("Todos os arquivos voltaram para suas categorias.\n\n");
        printf("O terminal agora pergunta:\n");
        imprimirLinhas(pergunta->enunciado, 2);

        while (protocoloLiberado == 0 && vidas > 0)
        {
            imprimirLinhas(pergunta->alternativas, TOTAL_ALTERNATIVAS_1990);
            printf("Escolha: ");
            respostaFinal = lerOpcaoValida(1, TOTAL_ALTERNATIVAS_1990);

            if (respostaFinal == pergunta->respostaCorreta)
            {
                protocoloLiberado = 1;
                possuiDisquete = 1;
                imprimirLinhas(pergunta->explicacaoAcerto, 3);
            }
            else
            {
                vidas--;
                imprimirLinhas(pergunta->explicacaoErro, 2);
                printf("Uma vida foi perdida.\n");
                printf("Vidas restantes: %d / %d\n", vidas, VIDAS_INICIAIS);
            }
        }
    }

    if (vidas == 0)
    {
        printf("\n====================================================\n");
        printf("          FALHA NA SALA DE 1990\n");
        printf("====================================================\n");
        printf("A classificacao do banco de dados falhou.\n");
        return 0;
    }

    if (possuiDisquete == 1)
    {
        printf("\n====================================================\n");
        printf("             SALA DE 1990 CONCLUIDA\n");
        printf("====================================================\n");
        imprimirLinhas(RECOMPENSA_1990, TAMANHO_VETOR(RECOMPENSA_1990));
        printf("\nVidas restantes: %d / %d\n", vidas, VIDAS_INICIAIS);
    }

    return vidas;
}
