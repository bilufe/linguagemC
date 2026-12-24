#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int dificuldade;
    int valor1;
    int valor2;
    int operacao;
    int resultado;
} Calcular;

// Declaração de funções
void jogar();
void mostrarInfo(Calcular calc);
int verificarResposta(int resposta, Calcular calc);
int somar(int resposta, Calcular calc);
int diminuir(int resposta, Calcular calc);
int multiplicar(int resposta, Calcular calc);


// Variáveis globais
int pontos = 0;
int tentativas = 5;



// ******** FUNÇÃO PRINCIPAL *******

int main(int argc, char **argv){
    
    // Deve ser chamado apenas uma vez
    // Inicializa a geração de números aleatórios
    srand(time(NULL));
    
    while(tentativas != 0){
        jogar();
        tentativas--;
    }
    
    if (tentativas == 0){
        printf("\n\n*** FIM DE JOGO ***\n\n");
        printf("Você fez %d ponto(s)\n", pontos);
        printf("Obrigado por jogar!\n\n");
    }
    
    return 0;
    
}

// ****** FUNÇÕES E MÉTODOS SECUNDÁRIOS *****

void jogar(){
    Calcular calc;
    
    printf("Informe o nível de dificuldade [1-4]: ");
    scanf("%d", &calc.dificuldade);
    
    calc.operacao = rand() % 3; // gera um inteiro randômico entre 0 e 2
    
    if(calc.dificuldade == 1){
        calc.valor1 = rand() % 11; // gera um valor randômico entre 0 e 10
        calc.valor2 = rand() % 11;
    } else if(calc.dificuldade == 2){
        calc.valor1 = rand() % 21; // gera um valor randômico entre 0 e 20
        calc.valor2 = rand() % 21;
    } else if(calc.dificuldade == 3){
        calc.valor1 = rand() % 41; // gera um valor randômico entre 0 e 41
        calc.valor2 = rand() % 41;
    } else if(calc.dificuldade == 4){
        calc.valor1 = rand() % 51;
        calc.valor2 = rand() % 51;
    } else {
        // nível ultra
        calc.valor1 = rand() % 1001; // gera um valor randômico entre 0 e 1000
        calc.valor2 = rand() % 1001;
    }
    
    int resposta;
    printf("Informe o resultado para a seguinte operação:\n");
    if(calc.operacao == 0){
        printf("Sua resposta: %d + %d = ", calc.valor1, calc.valor2);
        scanf("%d", &resposta);
        
        if(somar(resposta, calc)){
            pontos++;
            printf("Você tem %d pontos.\n", pontos);
        }
        
    } else if(calc.operacao == 1){
        printf("Sua resposta: %d - %d = ", calc.valor1, calc.valor2);
        scanf("%d", &resposta);
        
        if(diminuir(resposta, calc)){
            pontos++;
            printf("Você tem %d pontos.\n", pontos);
        }
        
    } else if(calc.operacao == 2){
        printf("Sua resposta: %d x %d = ", calc.valor1, calc.valor2);
        scanf("%d", &resposta);
        
        if(multiplicar(resposta, calc)){
            pontos++;
            printf("Você tem %d pontos.\n", pontos);
        }
    }
    
    
    
}

void mostrarInfo(Calcular calc){
    char op[25];
    if(calc.operacao == 0){
        sprintf(op, "Somar");
    } else if(calc.operacao == 1){
        sprintf(op, "Diminuir");
    } else if(calc.operacao == 2){
        sprintf(op, "Multiplicar");
    } else {
        sprintf(op, "Operação desconhecida");
    }
    printf("Valor 1: %d\nValor2: %d\nDificuldade: %d\nOperação: %s\n",
                calc.valor1,
                calc.valor2,
                calc.dificuldade,
                op
    );
}

int somar(int resposta, Calcular calc){
    calc.resultado = calc.valor1 + calc.valor2;
    printf("Resposta correta: %d + %d = %d\n", calc.valor1, calc.valor2, calc.resultado);
    return verificarResposta(resposta, calc);
}

int diminuir(int resposta, Calcular calc){
    calc.resultado = calc.valor1 - calc.valor2;
    printf("Resposta correta: %d - %d = %d\n", calc.valor1, calc.valor2, calc.resultado);
    return verificarResposta(resposta, calc);
}

int multiplicar(int resposta, Calcular calc){
    calc.resultado = calc.valor1 * calc.valor2;
    printf("Resposta correta: %d x %d = %d\n", calc.valor1, calc.valor2, calc.resultado);
    return verificarResposta(resposta, calc);
}

int verificarResposta(int resposta, Calcular calc){
    if(resposta == calc.resultado){
        printf("Resposta correta.\n");
        return 1;
    } else {
        printf("Resposta errada.\n");
    }
    return 0;
}
