#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "raylib.h"
#include "rachacuca.h"

const char* nome_direcao(Direcao d) {
    if (d == CIMA)     return "Vazio para CIMA";
    if (d == BAIXO)    return "Vazio para BAIXO";
    if (d == ESQUERDA) return "Vazio para ESQUERDA";
    return "Vazio para DIREITA";
}

int main() {
    srand((unsigned int)time(NULL));

    char caminho[256];
    int N;

    printf(" === SIMULADOR RACHA CUCA (SIN 216 - UFV) ===\n");
    printf("Digite o nome da imagem (ex: caobobo.jpg): ");
    scanf("%255s", caminho);

    printf("Digite o tamanho N do tabuleiro(min 2 max 6): ");
    scanf("%d", &N);
.\racha_cuca.exe
   
    if (N < 2 || N > MAX_SUP) {
        printf("Erro: N deve estar entre 2 e %d.\n", MAX_SUP);
        return 1;
    }

   
    if (!FileExists(caminho)) {
        printf("Erro: Arquivo de imagem '%s' nao encontrado!\n", caminho);
        return 1;
    }

    Tabuleiro tab;
    inicializar_tabuleiro(&tab, N);
    embaralhar_tabuleiro(&tab, N * 5);

    if (!executar_testes_integridade(&tab)) {
        printf("Erro critico de integridade no tabuleiro!\n");
        return 1;
    }

   
    const int TAM_TABULEIRO_TELA = 600;
    const int ALTURA_CABECALHO = 80;
    const int ALTURA_RODAPE = 50;
    const int LARGURA_JANELA = TAM_TABULEIRO_TELA;
    const int ALTURA_JANELA = TAM_TABULEIRO_TELA + ALTURA_CABECALHO + ALTURA_RODAPE;

    InitWindow(LARGURA_JANELA, ALTURA_JANELA, "Racha Cuca"); //Essa função basicamente te livra de escrever 500 codigos pra pedir 
    //que o windows abra uma janela e pinte pixel por pixel,  a funçao faz isso sozinha enja joga na placa de video
    SetTargetFPS(60);

    Texture2D textura = LoadTexture(caminho); //Qndo escolhe a foto essa função le o arquivo e ja manda a imagem pronta direto pra memoria da placa de video
    int larg_peca_orig = textura.width / N;
    int alt_peca_orig = textura.height / N;

    int tam_celula_tela = TAM_TABULEIRO_TELA / N;

    int resolvendo_auto = 0;
    float temporizador_passo = 0.0f;
    const float INTERVALO_PASSO = 0.35f; 
    char status_texto[128] = "Clique na peca vizinha ao vazio ou use as SETAS para jogar!";

    while (!WindowShouldClose()) {
       
        if (IsKeyPressed(KEY_SPACE) && !tabuleiro_resolvido(&tab)) {
            resolvendo_auto = !resolvendo_auto;
            temporizador_passo = 0.0f;
            if (resolvendo_auto) {
                sprintf(status_texto, "Resolvendo passo a passo... (%d movimentos restantes)", tab.qtd_mov);
            } else {
                sprintf(status_texto, "Resolucao pausada. Continue jogando ou aperte ESPACO.");
            }
        }

      
        if (IsKeyPressed(KEY_E)) {
            resolvendo_auto = 0;
            embaralhar_tabuleiro(&tab, N * 5);
            sprintf(status_texto, "Tabuleiro embaralhado! (%d movimentos para resolver)", tab.qtd_mov);
        }

        if (resolvendo_auto) {
            temporizador_passo += GetFrameTime();
            if (temporizador_passo >= INTERVALO_PASSO) {
                temporizador_passo = 0.0f;

                if (tab.qtd_mov > 0) {
                  
                    Direcao ultimo = tab.historico[tab.qtd_mov - 1];
                    tab.qtd_mov--;
                    Direcao inverso = direcao_oposta(ultimo);
                    mover_vazio(&tab, inverso, 0);

                    sprintf(status_texto, "Passo: %s (Faltam %d)", nome_direcao(inverso), tab.qtd_mov);
                }

                if (tab.qtd_mov == 0 || tabuleiro_resolvido(&tab)) {
                    resolvendo_auto = 0;
                    sprintf(status_texto, "PARABENS! Imagem reconstruida com sucesso!");
                }
            }
        } else {
            
            int moveu = 0;
            Direcao dir_jogada;

            if (IsKeyPressed(KEY_UP))    { dir_jogada = BAIXO;    moveu = mover_vazio(&tab, dir_jogada, 1); }
            if (IsKeyPressed(KEY_DOWN))  { dir_jogada = CIMA;     moveu = mover_vazio(&tab, dir_jogada, 1); }
            if (IsKeyPressed(KEY_LEFT))  { dir_jogada = DIREITA;  moveu = mover_vazio(&tab, dir_jogada, 1); }
            if (IsKeyPressed(KEY_RIGHT)) { dir_jogada = ESQUERDA; moveu = mover_vazio(&tab, dir_jogada, 1); }

          if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mouse = GetMousePosition();
                if (mouse.y >= ALTURA_CABECALHO && mouse.y < ALTURA_CABECALHO + TAM_TABULEIRO_TELA) {
                    int col_clicada = (int)(mouse.x / tam_celula_tela);
                    int lin_clicada = (int)((mouse.y - ALTURA_CABECALHO) / tam_celula_tela);

                   
                    if (lin_clicada == tab.linha_vazia - 1 && col_clicada == tab.coluna_vazia) {
                        moveu = mover_vazio(&tab, CIMA, 1);
                    } else if (lin_clicada == tab.linha_vazia + 1 && col_clicada == tab.coluna_vazia) {
                        moveu = mover_vazio(&tab, BAIXO, 1);
                    } else if (lin_clicada == tab.linha_vazia && col_clicada == tab.coluna_vazia - 1) {
                        moveu = mover_vazio(&tab, ESQUERDA, 1);
                    } else if (lin_clicada == tab.linha_vazia && col_clicada == tab.coluna_vazia + 1) {
                        moveu = mover_vazio(&tab, DIREITA, 1);
                    }
                }
            }

            if (moveu) {
                if (tabuleiro_resolvido(&tab)) {
                    sprintf(status_texto, "PARABENS! Voce montou o Racha Cuca!");
                } else {
                    sprintf(status_texto, "Jogada valida! Distancia atual da solucao: %d passos", tab.qtd_mov);
                }
            }
        }

  
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawRectangle(0, 0, LARGURA_JANELA, ALTURA_CABECALHO, (Color){30, 41, 59, 255});
        DrawText(TextFormat("Tabuleiro %dx%d | Arquivo: %s", N, N, caminho), 15, 12, 20, WHITE);
        DrawText(status_texto, 15, 45, 16, (Color){148, 163, 184, 255});

      
        for (int lin = 0; lin < N; lin++) {
            for (int col = 0; col < N; col++) {
                int id_peca = tab.grade[lin][col];
                Rectangle destino = {
                    (float)(col * tam_celula_tela),
                    (float)(ALTURA_CABECALHO + lin * tam_celula_tela),
                    (float)tam_celula_tela,
                    (float)tam_celula_tela
                };

                if (id_peca == -1) {
                   
                    DrawRectangleRec(destino, WHITE);
                } else {
                    int orig_lin = id_peca / N;
                    int orig_col = id_peca % N;

                    Rectangle origem = {
                        (float)(orig_col * larg_peca_orig),
                        (float)(orig_lin * alt_peca_orig),
                        (float)larg_peca_orig,
                        (float)alt_peca_orig
                    };

                    DrawTexturePro(textura, origem, destino, (Vector2){0, 0}, 0.0f, WHITE); //É o "cortador" inteligente das peças. Em vez de criar vários arquivos de imagem separados para cada pecinha, o jogo pega a imagem inteira na memória e só "recorta"
                }

               
                DrawRectangleLinesEx(destino, 2.0f, BLACK);
            }
        }

        int y_rodape = ALTURA_CABECALHO + TAM_TABULEIRO_TELA;
        DrawRectangle(0, y_rodape, LARGURA_JANELA, ALTURA_RODAPE, (Color){241, 245, 249, 255});
        DrawText("[MOUSE / SETAS] Mover peca   |   [ESPACO] Resolver Passo a Passo   |   [E] Embaralhar", 15, y_rodape + 17, 14, DARKGRAY);

        EndDrawing();
    }

    UnloadTexture(textura);
    CloseWindow();
    return 0;
}