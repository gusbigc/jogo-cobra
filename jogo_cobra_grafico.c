//ignore erros, não esta 100% finalizado
//necessário ter o raylib instalado para compilar

#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <stdlib.h>
#include "raylib.h"

#define altura 15
#define largura 35
#define max_cobra 200
#define tamanhoHUD 80

struct jogo{
    int mapa[altura][largura];
    int cobraX[max_cobra];
    int cobraY[max_cobra];
    int comidaX;
    int comidaY;
    int tam_cobra;
    int pontuacao;
    bool saiu_mapa;
    int tamanho_pixel;
    char direcao;
};

void inicializar_matriz(struct jogo *cobra){
    for(int i = 0; i < altura; i++){
        for(int j = 0; j < largura; j++){
            cobra->mapa[i][j] = 0;
        }
    }
}

void atualizar_mapa(struct jogo * cobra){
    for(int i = 0; i < altura; i++){
        for(int j = 0; j < largura; j++){
            cobra->mapa[i][j] = 0;
        }
    }

    for(int i = 0; i < cobra->tam_cobra; i++){
            int x = cobra->cobraX[i];
            int y = cobra->cobraY[i];
            cobra->mapa[y][x] = 1;
        }
    cobra->mapa[cobra->comidaY][cobra->comidaX] = 2;
}

void criar_cobra(struct jogo *cobra){
    cobra->tam_cobra = 1;
    cobra->cobraX[0] = largura / 2;
    cobra->cobraY[0] = altura / 2;
    cobra->mapa[altura / 2][largura / 2] = 1;
}

bool saiu(int novaX, int novaY){
    return novaX < 0 || novaX >= largura || novaY < 0 || novaY >= altura;
}
bool auto_colisao(int novaX, int novaY, struct jogo *cobra){
    for(int i = 1; i < cobra->tam_cobra; i++){
        if(novaX == cobra->cobraX[i] && novaY== cobra->cobraY[i]){
            return true;
        }
    }
    if(novaX == cobra->cobraX[0] && novaY == cobra->cobraY[0]) return false;
    return false;
}

bool mover_direita(struct jogo *cobra){
    int novaX = cobra->cobraX[0] + 1;
    int novaY = cobra->cobraY[0];

    if(saiu(novaX, novaY)){
        cobra->saiu_mapa = true;
        return false;
    }
    if(auto_colisao(novaX, novaY, cobra)){
        cobra->saiu_mapa = true;
        return false;
    }
    for(int i = cobra->tam_cobra - 1; i > 0; i--){
        cobra->cobraX[i] = cobra->cobraX[i-1];
        cobra->cobraY[i] = cobra->cobraY[i-1];
    }
    cobra->cobraX[0] = novaX;
    return true;
}

bool mover_esquerda(struct jogo *cobra){

    int novaX = cobra->cobraX[0] - 1;
    int novaY = cobra->cobraY[0];
    
    if(saiu(novaX, novaY)){
        cobra->saiu_mapa = true;
        return false;
    }
    
    if(auto_colisao(novaX, novaY, cobra)){
        cobra->saiu_mapa = true;
        return false;
    }

    for(int i = cobra->tam_cobra - 1; i > 0; i--){
        cobra->cobraX[i] = cobra->cobraX[i-1];
        cobra->cobraY[i] = cobra->cobraY[i -1];
    }
    cobra->cobraX[0] = novaX;
    
    return true;
}

bool mover_cima(struct jogo *cobra){

    int novaX = cobra->cobraX[0];
    int novaY = cobra->cobraY[0] - 1;

    if(saiu(novaX, novaY)){
        cobra->saiu_mapa = true;
        return false;
    }
    
    if(auto_colisao(novaX, novaY, cobra)){
        cobra->saiu_mapa = true;
        return false;
    }

    for(int i = cobra->tam_cobra - 1; i > 0; i--){
        cobra->cobraX[i] = cobra->cobraX[i - 1];
        cobra->cobraY[i] = cobra->cobraY[i - 1];
    }
    
    cobra->cobraY[0] = novaY;
    return true;
}

bool mover_baixo(struct jogo *cobra){

    int novaX = cobra->cobraX[0];
    int novaY = cobra->cobraY[0] + 1;
    
    if(saiu(novaX, novaY)){
        cobra->saiu_mapa = true;
        return false;
    }
    if(auto_colisao(novaX, novaY, cobra)){
        cobra->saiu_mapa = true;
        return false;
    }
    for(int i = cobra->tam_cobra - 1; i > 0; i--){
        cobra->cobraX[i] = cobra->cobraX[i - 1];
        cobra->cobraY[i] = cobra->cobraY[i - 1];
    }
    cobra->cobraY[0] = novaY;
    return true;
}


void input_teclado(struct jogo *cobra){
    if(IsKeyPressed(KEY_W)) cobra->direcao = 'w';
    if(IsKeyPressed(KEY_D)) cobra->direcao = 'd';
    if(IsKeyPressed(KEY_A)) cobra->direcao = 'a';
    if(IsKeyPressed(KEY_S)) cobra->direcao = 's';
}

void mover_cobra(struct jogo *cobra){
    switch(cobra->direcao){
        case 'd':
            mover_direita(cobra);
            break;
        case 'a':
            mover_esquerda(cobra);
            break;
        case 'w':
            mover_cima(cobra);
            break;
        case 's':
            mover_baixo(cobra);
            break;
        case 'q':
            break;
    }
}

void gerar_maca(struct jogo *cobra){
    do {
        cobra->comidaX = rand() % largura - 1;
        cobra->comidaY = rand() % altura - 1;
    } while(cobra->mapa[cobra->comidaY][cobra->comidaX] != 0);
    cobra->mapa[cobra->comidaY][cobra->comidaX] = 2;
}

void pontuacao(struct jogo *cobra){
    if(cobra->cobraX[0] == cobra->comidaX && cobra->cobraY[0] == cobra->comidaY){
        cobra->pontuacao += 10;
        if(cobra->tam_cobra < 6){
            cobra->cobraX[cobra->tam_cobra] = cobra->cobraX[cobra->tam_cobra - 1];
            cobra->cobraY[cobra->tam_cobra] = cobra->cobraY[cobra->tam_cobra - 1];
            cobra->tam_cobra++;
        }
        gerar_maca(cobra);
    }
}
void desenhar_mapa(struct jogo *cobra){
    for(int i = 0; i < altura; i++){
        for(int j = 0; j < largura; j++){
            if(cobra->mapa[i][j] == 1){
                DrawRectangle(j * cobra->tamanho_pixel, i * cobra->tamanho_pixel + tamanhoHUD, cobra->tamanho_pixel, cobra->tamanho_pixel, GREEN);
            }
            else if(cobra->mapa[i][j] == 2){
                DrawRectangle(j * cobra->tamanho_pixel, i * cobra->tamanho_pixel + tamanhoHUD, cobra->tamanho_pixel, cobra->tamanho_pixel, RED);
            }
        }
    }
}


void desenhar_HUD(struct jogo *cobra){
    char pontos[50];
    char tempo[50];
    sprintf(pontos, "Pontuacao: %d", cobra->pontuacao);
    int t = (int)GetTime();
    sprintf(tempo, "Tempo: %d", t);
    DrawText(pontos, 10 , 5, 30, WHITE);
    DrawText(tempo, 10, 30, 30, WHITE);
}

void desenho_gameover(struct jogo *cobra){
    if(cobra->saiu_mapa){
        DrawRectangle(1, 1, largura * 40, altura * 40 + tamanhoHUD, BLACK);
        DrawText("Game Over", largura * 30 / 2, altura * 40 / 2, 60, RED);
    }
}


void desenha_janela(struct jogo *cobra){
    BeginDrawing();
        ClearBackground(BLACK);
        desenhar_HUD(cobra);
        desenhar_mapa(cobra);
    EndDrawing();
}


int main(){
    srand(time(NULL));
    SetTargetFPS(6);
    struct jogo cobra; 

    InitWindow(largura * 40, altura * 40 + tamanhoHUD, "Jogo da Cobrinha");

    cobra.saiu_mapa = false;
    cobra.tamanho_pixel = 40;
    cobra.pontuacao = 0;
    inicializar_matriz(&cobra);
    criar_cobra(&cobra);
    gerar_maca(&cobra);
    
    while(!WindowShouldClose()){
        
        input_teclado(&cobra);
        if(!cobra.saiu_mapa){
            mover_cobra(&cobra);
            pontuacao(&cobra);
            atualizar_mapa(&cobra);
        }
        desenha_janela(&cobra);
        if(cobra.saiu_mapa) desenho_gameover(&cobra);
    }
    CloseWindow();
    return 0;
}