#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

static char miscari[6] = "FBUDRL";//miscarile le declar global si static
//A NU SE MODIFICA ORDINEA LITERELOR FBUDLR CA STRCA FUNCTIA POSOPP
static char tip[3] = "' 2"; //prim, nimic sau 2

int posopp(int p)//fetele opuse, le verific sa nu miscam consecutiv fete opuse pt o amestecare mai sigura
{
    switch(p)
    {
        case 0:
        return 1;
        case 1:
        return 0;
        case 2:
        return 3;
        case 3:
        return 2;
        case 4:
        return 5;
        case 5:
        return 4;
        default:
        // printf("Ceva n-a mers bine! functia posopp a primit o pozitie invalida in afara intervalului 0-5\n");
        // motivul pt care am comentat eroarea este ca la inceput ii da un parametru -1 ca aia e posprev initiala
        break;
    }
    return -1;
}

char *amestecare(void)
{
    srand(time(NULL));
    char *returnn;
    int max=5;// in medie fiecare fata ar trebui miscata de 4 ori, iar ca sa evitam sa o miscam prea mult am decis sa fac un maxim de 5
    //int fc=0,bc=0,uc=0,dc=0,rc=0,lc=0;// numaram de care ori am miscat fiecare fata ca sa fim siguri la final ca niciuna nu e 0, ba chiar minim 2
    int counter[6]={0,0,0,0,0,0};// mi-am dat seama ca e mai usor cu vector decat ce facusem mai sus, doar sa stiu ca pozitiile sunt aceleasi cu cele din vectorul  de miscari
    int min=2;
    int cate=20+(rand()%6);//intre 20 si 25 de mutari dupa standardul wca
    returnn = malloc(sizeof(char)*3*(cate));//3 caractere per miscare explic mai jos de ce
    // structura va fi ceva de genul F'\tB \tD2\t, adica primul caracter e litera din vectorul miscari, al doilea e caracterul din vectorul tip, care e prim nimic sau 2 si a 3-a e mereu tab
    //char prev='t';//litera random nu conteaza cu ce o initializez atata timp cat nu e in vectorul miscari
    int posprev=-1;//am decis sa-l fac int si sa iau pozitia ca e mai usor
    for(int i=0; i<cate*3; i++)
    {
        switch(i%3)
        {
            case 0:
            char miscare='o';
            int pos=-1;
            while(1){
                //miscare=miscari[rand()%6];
                pos=rand()%6;
                if(counter[pos]<=max&&pos!=posprev&&pos!=posopp(posprev))
                {
                    counter[pos]++;
                    posprev=pos;
                    miscare=miscari[pos];
                    break;
                }
            }
            returnn[i]=miscare;
            break;
            case 1:
            returnn[i]=tip[rand()%3];//aici nu ne intereseaza altceva decat sa fie una aleatoare dintre ele
            break;
            case 2:
            if(i==(cate*3)-1) returnn[i]='\n';
            else returnn[i]='\t';
            break;
            default:
            printf("N-ai cum sa vezi eroarea asta wtf\n");
            break;
        }
    }
    if(counter[0]<min||counter[1]<min||counter[2]<min||counter[3]<min||counter[4]<min||counter[5]<min)//n-am vrut sa trebuiasca sa rulez de mai multe ori dar mi-e lene sa implementez altfel minimul si oricum ruleaza relativ instant nu e o problema eficienta
    {
        amestecare();
    }
    return returnn;
}

int main()
{
    printf("%s", amestecare());
    return 0;
}
