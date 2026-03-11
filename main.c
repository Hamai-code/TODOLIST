#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "taches.txt"

typedef struct {
    int id;
    char description[200];
    char dateLimite[20];
    int etat;
} Tache;

int getNextId() {
    FILE *f = fopen(FILE_NAME,"r");
    Tache t;
    int id = 1;

    if(f == NULL)
        return 1;

    while(fscanf(f,"%d|%[^|]|%[^|]|%d\n",&t.id,t.description,t.dateLimite,&t.etat)==4){
        id = t.id + 1;
    }

    fclose(f);
    return id;
}

void ajouterTache(char description[], char date[]) {

    FILE *f = fopen(FILE_NAME,"a");

    if(f == NULL){
        printf("Erreur fichier\n");
        return;
    }

    int id = getNextId();

    fprintf(f,"%d|%s|%s|0\n",id,description,date);

    fclose(f);
}

void listerTaches(){

    FILE *f = fopen(FILE_NAME,"r");

    if(f == NULL){
        printf("[]");
        return;
    }

    Tache t;

    printf("[");
    int first = 1;

    while(fscanf(f,"%d|%[^|]|%[^|]|%d\n",&t.id,t.description,t.dateLimite,&t.etat)==4){

        if(!first) printf(",");
        first = 0;

        printf("{\"id\":%d,\"description\":\"%s\",\"date\":\"%s\",\"etat\":%d}",
        t.id,t.description,t.dateLimite,t.etat);
    }

    printf("]");

    fclose(f);
}

void marquerFaite(int id){

    FILE *f = fopen(FILE_NAME,"r");
    FILE *tmp = fopen("temp.txt","w");

    Tache t;

    while(fscanf(f,"%d|%[^|]|%[^|]|%d\n",&t.id,t.description,t.dateLimite,&t.etat)==4){

        if(t.id == id)
            t.etat = 1;

        fprintf(tmp,"%d|%s|%s|%d\n",t.id,t.description,t.dateLimite,t.etat);
    }

    fclose(f);
    fclose(tmp);

    remove(FILE_NAME);
    rename("temp.txt",FILE_NAME);
}

void supprimerTache(int id){

    FILE *f = fopen(FILE_NAME,"r");
    FILE *tmp = fopen("temp.txt","w");

    Tache t;

    while(fscanf(f,"%d|%[^|]|%[^|]|%d\n",&t.id,t.description,t.dateLimite,&t.etat)==4){

        if(t.id != id)
            fprintf(tmp,"%d|%s|%s|%d\n",t.id,t.description,t.dateLimite,t.etat);
    }

    fclose(f);
    fclose(tmp);

    remove(FILE_NAME);
    rename("temp.txt",FILE_NAME);
}

int main(int argc,char *argv[]){

    if(argc < 2){
        printf("Usage\n");
        return 0;
    }

    if(strcmp(argv[1],"add")==0){
        ajouterTache(argv[2],argv[3]);
    }

    if(strcmp(argv[1],"list")==0){
        listerTaches();
    }

    if(strcmp(argv[1],"done")==0){
        marquerFaite(atoi(argv[2]));
    }

    if(strcmp(argv[1],"delete")==0){
        supprimerTache(atoi(argv[2]));
    }

    return 0;
}
