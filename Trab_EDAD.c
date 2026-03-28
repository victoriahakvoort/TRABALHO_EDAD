#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define max 50
#define inv -1

typedef char Tipo_Chave[50];

//STRUCTS

typedef struct{
    char disciplina[50];
}Disciplina;

typedef struct{
    int matricula;
    char nomeAluno[50];
    Disciplina disciplina;
} Registro;

typedef struct{
    Registro R;
    int proximo;
}Elemento;

typedef struct{
    Elemento V[max];
    int inicio;
    int disponivel;
}Lista;

//LISTA

void Iniciar_Lista(Lista *L){
    for(int i=0; i<max-1; i++)
        L->V[i].proximo=i+1;

    L->V[max-1].proximo=inv;
    L->inicio=inv;
    L->disponivel=0;
}

int Obtencao_do_NO(Lista *L){
    int resultado=L->disponivel;

    if(L->disponivel!=inv)
        L->disponivel=L->V[L->disponivel].proximo;

    return resultado;
}

void Devolver_No_Disponivel_Lista(Lista *L,int i){
    L->V[i].proximo=L->disponivel;
    L->disponivel=i;
}

// ------------------ INSERÇÃO ------------------

bool Inserir(Lista *L, Registro R){
    if(L->disponivel==inv)
        return false;

    int anterior=inv;
    int i=L->inicio;

    // ordena por matrícula
    while(i!=inv && L->V[i].R.matricula < R.matricula){
        anterior=i;
        i=L->V[i].proximo;
    }

    i=Obtencao_do_NO(L);
    L->V[i].R=R;

    if(anterior==inv){
        L->V[i].proximo=L->inicio;
        L->inicio=i;
    } else {
        L->V[i].proximo=L->V[anterior].proximo;
        L->V[anterior].proximo=i;
    }

    return true;
}

// ------------------ IMPRESSÕES ------------------

// todos os alunos
void Imprimir_Lista(Lista *L){
    int i=L->inicio;

    printf("\nLista de Alunos:\n");

    while(i!=inv){
        printf("Matricula: %d | Nome: %s | Disciplina: %s\n",
            L->V[i].R.matricula,
            L->V[i].R.nomeAluno,
            L->V[i].R.disciplina.disciplina);

        i=L->V[i].proximo;
    }
}

// busca por disciplina
void Buscar_Por_Disciplina(Lista *L, char disc[]){
    int i=L->inicio;
    int encontrou=0;

    printf("\nMatriculados em %s:\n", disc);

    while(i!=inv){
        if(strcmp(L->V[i].R.disciplina.disciplina, disc)==0){
            printf("%s (Matricula: %d)\n",
                L->V[i].R.nomeAluno,
                L->V[i].R.matricula);
            encontrou=1;
        }
        i=L->V[i].proximo;
    }

    if(!encontrou)
        printf("Nenhum aluno encontrado.\n");
}

int main(){
    Lista L;
    Iniciar_Lista(&L);

    int op;
    Registro R;

    do{
        printf("\n1 - Inserir aluno\n");
        printf("2 - Imprimir lista\n");
        printf("3 - Buscar por disciplina\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &op);
        getchar();

        switch(op){

        case 1:
            printf("Nome: ");
            fgets(R.nomeAluno,50,stdin);
            R.nomeAluno[strcspn(R.nomeAluno,"\n")] = 0;

            printf("Matricula: ");
            scanf("%d",&R.matricula);
            getchar();

            printf("Disciplina: ");
            fgets(R.disciplina.disciplina,50,stdin);
            R.disciplina.disciplina[strcspn(R.disciplina.disciplina,"\n")] = 0;

            if(Inserir(&L,R))
                printf("Aluno inserido!\n");
            else
                printf("Lista cheia!\n");

            break;

        case 2:
            Imprimir_Lista(&L);
            break;

        case 3:{
            char disc[50];
            printf("Digite a disciplina: ");
            fgets(disc,50,stdin);
            disc[strcspn(disc,"\n")] = 0;

            Buscar_Por_Disciplina(&L,disc);
            break;
        }

        }

    }while(op!=0);

    return 0;
}