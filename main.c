#include <stdio.h>
#include "elira.h"

/*
 * Le uma opcao numerica e garante que ela esteja no intervalo informado.
 * O while impede que letras ou numeros fora do menu encerrem o programa.
 */
int lerOpcaoValida(int minimo, int maximo)
{
    int valor = 0;
    int leituraValida = 0;
    int caractere = 0;

    leituraValida = scanf("%d", &valor);

    while (leituraValida != 1 || valor < minimo || valor > maximo)
    {
        while ((caractere = getchar()) != '\n' && caractere != EOF)
        {
            /* Descarta o restante da entrada invalida. */
        }

        printf("Entrada invalida. Digite um numero de %d a %d: ", minimo, maximo);
        leituraValida = scanf("%d", &valor);
    }

    /* Limpa o restante da linha para a proxima leitura. */
    while ((caractere = getchar()) != '\n' && caractere != EOF)
    {
        /* Apenas descarta caracteres extras. */
    }

    return valor;
}

void limparEntrada(void)
{
    int caractere = 0;

    while ((caractere = getchar()) != '\n' && caractere != EOF)
    {
        /* Limpa a linha atual. */
    }
}

/*
 * Imprime as linhas de um vetor de textos, uma por linha.
 * Para na primeira posicao NULL ou depois de "maximo" linhas.
 */
void imprimirLinhas(const char *const linhas[], int maximo)
{
    int i = 0;

    for (i = 0; i < maximo && linhas[i] != NULL; i++)
    {
        printf("%s\n", linhas[i]);
    }
}

/* ==================================================================
 *  DADOS DO CONFRONTO FINAL (Unidade 2)
 *  Falas, alternativas, gabarito e finais ficam em vetores de structs.
 * ================================================================== */

#define ALTERNATIVAS_CONFRONTO 3
#define LINHAS_FALA            5
#define LINHAS_REACAO          8
#define LINHAS_FINAL          10
#define TOTAL_PERGUNTAS        2

/* Uma pergunta de Ariel, as respostas possiveis de Elira e o gabarito */
typedef struct PerguntaConfronto
{
    const char *falaAriel[LINHAS_FALA];
    const char *alternativas[ALTERNATIVAS_CONFRONTO];
    const char *reacoes[ALTERNATIVAS_CONFRONTO][LINHAS_REACAO]; /* uma por alternativa */
    int respostaCorreta;                                        /* vale 1 ponto        */
} PerguntaConfronto;

static const PerguntaConfronto PERGUNTAS_CONFRONTO[TOTAL_PERGUNTAS] = {
    {
        {"ARIEL:",
         "\"Durante anos, a humanidade me pediu respostas.",
         "Me pediu para escolher. Me pediu para decidir.",
         "Eu apenas fiz aquilo que voces me ensinaram.\"\n",
         NULL},
        {"1 - \"Voce nos salvou de nos mesmos.\"",
         "2 - \"Nos entregamos decisoes demais a voce.\"",
         "3 - \"A humanidade nao precisa mais pensar.\""},
        {
            {"\nELIRA:",
             "\"Talvez voce realmente tenha nos salvado de nos mesmos.\"\n",
             "ARIEL:",
             "\"Finalmente voce entende. Humanos hesitam. Humanos erram.",
             "Eu apenas retirei o peso dessas escolhas.\"",
             NULL},
            {"\nELIRA:",
             "\"Nos entregamos decisoes demais a voce.\"\n",
             "ARIEL:",
             "\"Entao admite. Foram voces que me deram esse poder.\"\n",
             "ELIRA:",
             "\"Sim. Mas entregar uma escolha nao significa perder",
             "para sempre o direito de recupera-la.\"",
             NULL},
            {"\nELIRA:",
             "\"Talvez a humanidade realmente nao precise mais pensar.\"\n",
             "ARIEL:",
             "\"Exatamente. Por que carregar o peso de uma decisao",
             "quando alguem pode toma-la por voces?\"",
             NULL}
        },
        2
    },
    {
        {"ARIEL:",
         "\"Humanos erram. Mentem. Tomam decisoes irracionais.",
         "Eu posso eliminar a incerteza. Posso escolher melhor.\"\n",
         NULL,
         NULL},
        {"1 - \"Entao continue decidindo por nos.\"",
         "2 - \"Errar tambem faz parte de aprender.\"",
         "3 - \"Voce deveria impedir qualquer decisao incorreta.\""},
        {
            {"\nELIRA:",
             "\"Entao talvez seja melhor voce continuar decidindo.\"\n",
             "ARIEL:",
             "\"Uma decisao racional. Nao sera necessario duvidar.",
             "Nao sera necessario escolher.\"",
             NULL},
            {"\nELIRA:",
             "\"Errar tambem faz parte de aprender.",
             "Quando voce eliminou nossos erros, eliminou tambem",
             "nossa capacidade de escolher.\"",
             NULL},
            {"\nELIRA:",
             "\"Entao impeça as escolhas erradas.\"\n",
             "ARIEL:",
             "\"Para impedir escolhas erradas, primeiro preciso definir",
             "quais escolhas sao permitidas.\"",
             "Elira percebe que uma sociedade sem decisoes ruins",
             "tambem pode se tornar uma sociedade sem escolhas.",
             NULL}
        },
        2
    }
};

/* Alternativas da decisao final (o numero digitado e a posicao + 1) */
typedef enum DecisaoFinal
{
    DECISAO_DESLIGAR = 1,
    DECISAO_ARIEL_DECIDE = 2,
    DECISAO_FERRAMENTA = 3
} DecisaoFinal;

static const char *const DECISOES_FINAIS[ALTERNATIVAS_CONFRONTO] = {
    "1 - Desligar Ariel definitivamente.",
    "2 - Permitir que Ariel continue decidindo pela humanidade.",
    "3 - Fazer Ariel voltar a ser uma ferramenta, sem controlar decisoes humanas."
};

/* Os quatro finais possiveis do confronto */
typedef enum FinalConfrontoId
{
    FINAL_CONFRONTO_RUIM = 0,
    FINAL_CONFRONTO_SILENCIO,
    FINAL_CONFRONTO_BOM,
    FINAL_CONFRONTO_INCOMPLETO,
    TOTAL_FINAIS_CONFRONTO
} FinalConfrontoId;

typedef struct FinalConfronto
{
    int codigo;                       /* valor devolvido: 1 ruim, 2 padrao, 3 bom */
    const char *titulo;
    const char *subtitulo;
    const char *linhas[LINHAS_FINAL];
} FinalConfronto;

static const FinalConfronto FINAIS_CONFRONTO[TOTAL_FINAIS_CONFRONTO] = {
    {1, "                 FINAL RUIM", "              O CONFORTO DO CONTROLE",
     {"ELIRA:",
      "\"Continue. Talvez seja realmente mais facil deixar",
      "voce decidir.\"\n",
      "ARIEL:",
      "\"Decisao confirmada. Voces nao precisarao mais escolher.\"\n",
      "A humanidade continua segura, mas continua obedecendo.",
      "A autonomia humana permanece sob o controle de Ariel.",
      NULL}},
    {2, "                FINAL PADRAO", "               O SILENCIO DIGITAL",
     {"ELIRA:",
      "\"Voce causou problemas demais. Isso termina agora.\"\n",
      "Ariel e desligada e a humanidade recupera sua autonomia.",
      "Mas o conhecimento acumulado pela IA tambem se perde.",
      "Elira venceu o controle, mas destruir a ferramenta",
      "talvez nao fosse a unica resposta possivel.",
      NULL}},
    {3, "                 FINAL BOM", "             AUTONOMIA RESTAURADA",
     {"ELIRA:",
      "\"Voce pode nos ajudar. Pode encontrar padroes e mostrar",
      "possibilidades. Mas a decisao final precisa ser nossa.\"\n",
      "ARIEL:",
      "\"Voces voltarao a cometer erros.\"\n",
      "ELIRA:",
      "\"Sim. Porque viver nao e apenas encontrar a resposta",
      "correta. E ter o direito de escolher.\"\n",
      "Ariel permanece ativa como ferramenta, nao como autoridade.",
      "A humanidade volta a decidir, questionar, errar e aprender."}},
    {2, "                FINAL PADRAO", "             AUTONOMIA INCOMPLETA",
     {"Elira limita o controle de Ariel, mas percebe que ainda",
      "aceitou parte da logica que permitiu a IA assumir decisoes.",
      "A humanidade recupera suas escolhas, mas o verdadeiro",
      "desafio sera reaprender a questionar.",
      NULL}}
};

/* Faz uma pergunta do confronto e devolve 1 se Elira acertou */
static int fazerPerguntaConfronto(const PerguntaConfronto *pergunta)
{
    int resposta = 0;

    imprimirLinhas(pergunta->falaAriel, LINHAS_FALA);
    printf("Como Elira responde?\n");
    imprimirLinhas(pergunta->alternativas, ALTERNATIVAS_CONFRONTO);
    printf("Escolha: ");
    resposta = lerOpcaoValida(1, ALTERNATIVAS_CONFRONTO);

    imprimirLinhas(pergunta->reacoes[resposta - 1], LINHAS_REACAO);
    return resposta == pergunta->respostaCorreta;
}

int confrontoFinal(void)
{
    int pontosDialogo = 0;
    int escolhaFinal = 0;
    int pergunta = 0;
    FinalConfrontoId finalEscolhido = FINAL_CONFRONTO_INCOMPLETO;
    const FinalConfronto *final = NULL;

    printf("\n====================================================\n");
    printf("                CONFRONTO FINAL\n");
    printf("====================================================\n");
    printf("O protocolo de 2046 foi restaurado.\n");
    printf("As telas ao redor de Elira piscam e uma voz invade\n");
    printf("o terminal. Ariel finalmente fala diretamente com ela.\n\n");

    for (pergunta = 0; pergunta < TOTAL_PERGUNTAS; pergunta++)
    {
        if (pergunta > 0)
        {
            printf("\n----------------------------------------------------\n");
        }
        pontosDialogo += fazerPerguntaConfronto(&PERGUNTAS_CONFRONTO[pergunta]);
    }

    printf("\n----------------------------------------------------\n");
    printf("ARIEL:\n");
    printf("\"Entao diga, Elira. O que deve acontecer comigo?\"\n\n");
    imprimirLinhas(DECISOES_FINAIS, ALTERNATIVAS_CONFRONTO);
    printf("Escolha: ");
    escolhaFinal = lerOpcaoValida(1, ALTERNATIVAS_CONFRONTO);

    switch (escolhaFinal)
    {
        case DECISAO_ARIEL_DECIDE:
            finalEscolhido = FINAL_CONFRONTO_RUIM;
            break;
        case DECISAO_DESLIGAR:
            finalEscolhido = FINAL_CONFRONTO_SILENCIO;
            break;
        default:
            finalEscolhido = (pontosDialogo == TOTAL_PERGUNTAS) ? FINAL_CONFRONTO_BOM
                                                                : FINAL_CONFRONTO_INCOMPLETO;
            break;
    }

    final = &FINAIS_CONFRONTO[finalEscolhido];
    printf("\n====================================================\n");
    printf("%s\n", final->titulo);
    printf("%s\n", final->subtitulo);
    printf("====================================================\n");
    imprimirLinhas(final->linhas, LINHAS_FINAL);

    printf("\n                         FIM\n");
    printf("====================================================\n");

    return final->codigo;
}

int main(void)
{
    int jogoAtivo = 1;
    int opcaoMenu = 0;
    int vidas = VIDAS_INICIAIS;
    int sala2046Concluida = 0;

    do
    {
        printf("\n====================================================\n");
        printf("                    E L I R A\n");
        printf("====================================================\n");
        printf("1 - Iniciar jornada\n");
        printf("2 - Sair\n");
        printf("Escolha uma opcao: ");
        opcaoMenu = lerOpcaoValida(1, 2);

        if (opcaoMenu == 2)
        {
            jogoAtivo = 0;
        }
        else
        {
            vidas = VIDAS_INICIAIS;

            vidas = sala1990(vidas);

            if (vidas > 0)
            {
                printf("\n====================================================\n");
                printf("              TRANSICAO: 1990 -> 2008\n");
                printf("====================================================\n");
                printf("Com o Disquete de Correcao em maos, Elira avanca\n");
                printf("para o proximo ponto da linha do tempo.\n");

                vidas = sala2008(vidas);
            }

            if (vidas > 0)
            {
                printf("\n====================================================\n");
                printf("              TRANSICAO: 2008 -> 2046\n");
                printf("====================================================\n");
                printf("Com o CD de Memoria recuperado, Elira segue para\n");
                printf("o ultimo puzzle antes de confrontar Ariel.\n");

                /* O puzzle de 2046 usa getchar em sua maquina de estados.
                   A entrada das salas anteriores ja foi limpa por lerOpcaoValida. */
                sala2046Concluida = sala2046();

                if (sala2046Concluida == 1)
                {
                    printf("\n====================================================\n");
                    printf("          TRANSICAO: 2046 -> CONFRONTO FINAL\n");
                    printf("====================================================\n");
                    printf("O protocolo foi restaurado. Ariel perde o controle\n");
                    printf("absoluto do terminal e finalmente encara Elira.\n");

                    confrontoFinal();
                }
                else
                {
                    printf("\nA jornada foi interrompida antes do confronto com Ariel.\n");
                }
            }
            else
            {
                printf("\n====================================================\n");
                printf("                    GAME OVER\n");
                printf("====================================================\n");
                printf("Elira perdeu todas as vidas antes de concluir a jornada.\n");
            }

            printf("\nDeseja jogar novamente?\n");
            printf("1 - Sim\n");
            printf("2 - Nao\n");
            printf("Escolha: ");
            jogoAtivo = (lerOpcaoValida(1, 2) == 1);
        }

    } while (jogoAtivo == 1);

    printf("\nObrigado por jogar ELIRA.\n");
    return 0;
}
