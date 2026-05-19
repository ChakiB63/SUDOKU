#include <stdio.h>
#include <time.h>
#define N 9

int remplis, vide, n, m, cl, bc, bl, duree;
int grille[N][N];
int cles[40][2];
long long score1[5]={100000000000,100000000000,100000000000,100000000000,100000000000};
char score2[5][10];

void Niveau()
{
    int level=0;

    while (level!=1 &&level!=2&&level!=3)
    {
        printf("\nChoisissez le niveau du sudoku en indiquant le nombre d'etoile(*=Facile,**=Intermediare,***=Difficile).");
        scanf("%d",&level);
        switch (level)
        {
            case 1:
                remplis=40;
                break;
            case 2:
                remplis=31;
                break;
            case 3:
                remplis=22;
                break;
            default:
                printf("\nLes donnees sont erronees!");
        }
    }
    vide=81-remplis;
}


void vider_case()
{
    int i, j;
    int cpt, itr;
    int element=0;

    for (int k=0; k<3; k++)
    {
        for (int l=0; l<3; l++)
        {
            cpt=0;
            itr=0;
            while(cpt<(vide/9) && itr<10)
            {
                itr++;
                i=rand()%3+3*k;
                j=rand()%3+3*l;
                if (grille[i][j]!=0)
                {
                    grille[i][j]=0;
                    cpt++;
                    element++;
                }
            }
        }
    }
    while(element<vide)
        {
            i=rand()%9;
            j=rand()%9;
            if (grille[i][j]!=0)
            {
                grille[i][j]=0;
                element++;
            }
        }
}



void afficher(int tab[N][N])
{
    int i, j;
    char*ligne;

    ligne="---------------------";
    for (i=0; i<N; i++)
    {
        for (j=0; j<N; j++)
        {
           if (j==2 || j==5)
           {
               printf("%d | ", tab[i][j]);
           }
           else if (j==8)
           {
               if (i==2 || i==5)
               {
                    printf("%d\n%s\n", tab[i][j],ligne);
               }
               else
               {
                   printf("%d\n", tab[i][j]);
               }
           }
           else
           {
               printf("%d ", tab[i][j]);
           }
        }
    }
}

void permutation_ligne()
	{
	int N1, N2;
	int tab_inter[9];


    for (int k=0; k<(n%10+m); k++)
    {
        for(int j=0; j<3; j++)
        {
            N1=rand()%3+k;
            N2=rand()%3+k;
            if (N1=!N2)
    	    {
    	        for (int i=0; i<9; i++)
    		    {
    			    tab_inter[i]=grille[N1][i];
    			    grille[N1][i]=grille[N2][i];
    			    grille[N2][i]=tab_inter[i];
    	    	}
    	    }
        }
    }

	}

void permutation_colonne()
	{
	int N1, N2;
	int tab_inter[9];

    for (int k=0; k<(n%10+m); k++)
    {
        for(int j=0; j<3; j++)
        {
            N1=rand()%3+k;
            N2=rand()%3+k;
            if (N1=!N2)
    	    {
    	        for (int i=0; i<9; i++)
    		    {
    			    tab_inter[i]=grille[i][N1];
    			    grille[i][N1]=grille[i][N2];
    			    grille[i][N2]=tab_inter[i];
    	    	}
    	    }
        }
    }
	}






void permutation_chiffre()
	{
	for (int k=0; k<(n%10+m); k++)
	{
	    for (int i=0; i<9; i++)
    	{
	    	for (int j=0; j<9; j++)
		    {
	        	if (grille[i][j]==9)
		   	    {
		    	    grille[i][j]=1;
			    }
	        	else
			    {
	    	    	grille[i][j]++;
			    }
	    	}
	    }
	}
	}

void generer()
{
    int cpt=0;

    for (int i=0; i<N; i++)
    {
       for (int j=0; j<N; j++)
       {
               if (grille[i][j]!=0)
               {
                   cles[cpt][0]=i;
                   cles[cpt][1]=j;
                   cpt++;

                }
        }
    }
}

int saisir()
{
    int i, j, v;

    printf("\nSaisissez la ligne de la case a remplir:");
    scanf("%d", &i);
    printf("\nSaisissez la colonne de la case a remplir:");
    scanf("%d",&j);
    printf("\nSaisissez la valeur de la case a remplir:");
    scanf("%d",&v);
    if (i>9 || i<1 || j>9 || j<1 || v>9 || v<1)
    {
        printf("\nLes donnees sont erronees!");
        return 0;
    }
    for (int k=0; k<remplis; k++)
    {
        if (i-1==cles[k][0] && j-1==cles[k][1])
        {
            printf("\nVous n'avez pas le droit de modifier cette case, c'est une case clef!\n");
            return 0;
        }
    }
    if(grille[i-1][j-1]==0) vide--;
    grille[i-1][j-1]=v;
    return 1;
}

int comp(int u[9], int v[9])
{
    for(int i=0; i<9; i++)
    {
        if(u[i]!=v[i]) return 0;
    }
    return 1;
}


int verif_l()
{
    int nul[9]={0,0,0,0,0,0,0,0,0};
    int inter[9]={1,2,3,4,5,6,7,8,9};

    for (int j=0; j<9; j++)
    {
        for (int t=0; t<9; t++)
        {

            if (grille[cl][j]==inter[t])
            {
                inter[t]=0;
                break;
            }
        }
    }
    if (comp(inter,nul)==0) return 0;
    else
    {
        return 1;
    }
}

int verif_c()
{
    int nul[9]={0,0,0,0,0,0,0,0,0};
    int inter[9]={1,2,3,4,5,6,7,8,9};

    for (int i=0; i<9; i++)
    {
        for (int t=0; t<9; t++)
        {

            if (grille[i][cl]==inter[t])
            {
                inter[t]=0;
                break;
            }
        }
    }
    if (comp(inter,nul)==0) return 0;
    else
    {
        return 1;
    }
}

int verifier_b()
{
    int i, j, t;
    int tab_inter[9]={1,2,3,4,5,6,7,8,9};
    int tab_nul[9]={0,0,0,0,0,0,0,0,0};
    for (i=(3*bl); i<(3*(bl+1)); i++)
    {
        for (j=3*bc; j<3*(bc+1); j++)
        {
            for (t=0; t<9; t++)
            {
                if (grille[i][j]==tab_inter[t])
                {
                    tab_inter[t]=0;
                    break;
                }
            }
        }
    }
    if (comp(tab_inter,tab_nul)==0) return 0 ;
    else
    {
        return 1;
    }
}





int verify()
{
    for (cl=0; cl<9; cl++)
        {
            if (verif_c()==0) return 0;
            if (verif_c()==0) return 0;
        }
    for(bl=0; bl<3; bl++)
    {
        for(bc=0; bc<3; bc++)
        {
            if (verifier_b()==0) return 0;
        }
    }
}

void num()
{
    switch (n)
    {
        case 0 :
            printf("\nFun Fact: In the world-famous tennis game, score zero is referred to as using the word: love.\n\n");
            break;
        case 1 :
            printf("\nFun Fact: In ancient Greeks, one is not even considered as a number. Instead, the number system began at Two.\n\n");
            break;
        case 2 :
            printf("\nFun Fact: Phobos and Deimos are the two moons of Mars, named after mythological characters.\n\n");
            break;
        case 3 :
            printf("\nFun Fact: Three angles form a triangle, which is a geometrical figure. Also, primary colors are three – red, yellow and blue.\n\n");
            break;
        case 4 :
            printf("\nFun Fact: The fear for this number is known as tetraphobia mainly in China, Taiwan, Singapore, Japan, and Korea.\n\n");
            break;
        case 5 :
            printf("\nFun Fact: The Olympic symbol is five interlocking rings – blue, yellow, black, green, and red colors on a white field.\n\n");
            break;
        case 6 :
            printf("\nFun Fact: An interesting quote from Abraham Lincoln is:((Give me six hours to chop down a tree and I will spend the first four sharpening the ax)).\n\n");
            break;
        case 7 :
            printf("\nFun Fact: There are 7 colors in a rainbow, 7 continents in the universe, 7 layers in Open Systems Interconnection (OSI) model and 7 musical notes.\n\n");
            break;
        case 8 :
            printf("\nFun Fact: The element oxygen has atomic number eight. Also on the computer, 8 bits make a byte.\n\n");
            break;
        case 9 :
            printf("\nFun Fact: World Trade Center terrorist attack in New York, which killed almost 3,000 people happened on 9/11.\n\n");
            break;
        default: printf("\nFaites attention! Il y a une difference entre une chiffre et un nombre.\n\n");
    }
}

void name_duree(int duree)
{
    for(int i=0; i<5; i++)
    {
        if (duree<score1[i])
        {
            score1[i]=duree;
            printf("\nQuel est votre nom?");
            scanf("%s",score2[i]);
            printf("\nBravo %s! Votre classement est: %d", score2[i], i+1);
        }
    }
}



void main()
    {
        time_t begin, end;
        int o;

        Niveau();
        for(int j=0;j<9; ++j)
        {
            for(int i=0; i<9; ++i)
                grille[j][i] = (i + j*3 +j /3) %9 +1 ;
        }
        printf("\nQuel est votre numero prefere? ");
        scanf("%d",&n);
        num();
        printf("\nCette partie est laquelle? ");
        scanf("%d",&m);
        permutation_ligne();
        permutation_colonne();
        permutation_chiffre();
        vider_case();
        generer();
        afficher(grille);
        time(&begin);
        printf("\nIl vous reste %d cases a remplir. Courage!\n\n",vide);
        o=saisir();
        printf("\nIl vous reste %d cases a remplir. Courage!\n\n",vide);
        while (vide>0 || verify()==0)
        {
            printf("\n");
            sleep(1);
            afficher(grille);
            o=saisir();
            printf("\nIl vous reste %d cases a remplir. Courage!\n\n",vide);
        }
        afficher(grille);
        time(&end);
        duree=difftime(end,begin);
        printf("\nDUREE: %dmin %ds",duree/60,duree%60 );
        name_duree(duree);
    }






















