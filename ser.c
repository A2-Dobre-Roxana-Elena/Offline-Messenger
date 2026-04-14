/* servTCPConcTh2.c - Exemplu de server TCP concurent care deserveste clientii
   prin crearea unui thread pentru fiecare client.
   Asteapta un numar de la clienti si intoarce clientilor numarul incrementat.
	Intoarce corect identificatorul din program al thread-ului.
  
   
   Autor: Lenuta Alboaie  <adria@info.uaic.ro> (c)
*/

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <pthread.h>
#include <stdint.h>
#include<stdio.h>
#include<signal.h>
#include<unistd.h>


/* portul folosit */
#define PORT 8080

/* codul de eroare returnat de anumite apeluri */
extern int errno;

////////

char intToChar(int num) {
  char strNum[2]; 

    
  sprintf(strNum, "%d", num);

    
  return strNum[0];
}

struct Utilizator{
    char nume[50];
    char parola[50];
    int conectat;
    int clientS;
} ;

int existaUtilizator(char n[50], int *indexUtilizatori, struct Utilizator *utilizatori)
{
    for(int i = 0; i < *indexUtilizatori; i++)
    {
      if(strcmp(utilizatori[i].nume, n) == 0)
        return i;                   ///returneaza id-ul acelui nume
    }
    return -1;                      ///-1 daca nu exista utilizatorul
}

int adaugaUtilizator(char n[50],char p[50], int c, int *indexUtilizatori, struct Utilizator *utilizatori)
{
    if(existaUtilizator(n, indexUtilizatori, utilizatori) == -1)
    {
      strcpy(utilizatori[*indexUtilizatori].nume, n );
      strcpy(utilizatori[*indexUtilizatori].parola, p);
      utilizatori[*indexUtilizatori].conectat = c;
    
      *indexUtilizatori = *indexUtilizatori + 1;

      return *indexUtilizatori-1;                  ////returneaza id-ul personal daca s a adaugat cu succes
    }
    return -1;                                      ///// 1 daca exista deja un utilizator cu acel nume      
}

void afiseazaUtilizatori(int * indexUtilizatori, struct Utilizator *utilizatori)
{
    for(int i = 0; i < *indexUtilizatori; i++)
    {
        printf("Nume: %s.\n", utilizatori[i].nume);
        fflush(stdout);
        printf("Parola: %s.\n",utilizatori[i].parola);
        fflush(stdout);
        if(utilizatori[i].conectat == 0)
        {
            printf("NU este conectat.\n");
            fflush(stdout);
        }
        else
            if(utilizatori[i].conectat == 1)
            {
                printf("Este conectat.\n");
                fflush(stdout);
            }
            else
            {
                printf("Aici e o problema.\n");
                fflush(stdout);
            }
        printf("Client Server: %d.\n",utilizatori[i].clientS);

        printf("--- \n");
    }
}

void afiseazaUnUtilizator(int id, int * indexUtilizatori, struct Utilizator *utilizatori)
{
    if( id >= *indexUtilizatori )
    {
        printf("Acest utilizator nu exista\n");
        fflush(stdout);
    }
    else
    {
        printf("Nume: %s.\n", utilizatori[id].nume);
        fflush(stdout);
        printf("Parola: %s.\n",utilizatori[id].parola);
        fflush(stdout);
        if(utilizatori[id].conectat == 0)
        {
            printf("NU este conectat\n");
            fflush(stdout);
        }
        else
            if(utilizatori[id].conectat == 1)
            {
                printf("Este conectat\n");
                fflush(stdout);
            }
            else
            {
                printf("Aici e o problema\n");
                fflush(stdout);
            }
        printf("Client Server: %d.\n",utilizatori[id].clientS);

        printf("--- \n");
    }
}

int conectareUtilizator(char n[50], char p[50], int * indexUtilizatori, struct Utilizator *utilizatori)
{
    int r = existaUtilizator(n, indexUtilizatori, utilizatori);
    if(r == -1)
    {
        printf("Nu s a gasit un utilizator cu numele /%s/\n", n);
        fflush(stdout);
        return -1;  ///nu exista utilizatorul respectiv, nume eronat
    }
    else            ///exista, verficam parola
    {
        //printf("Se va compara parola data /%s/ cu parola din baza /%s/\n", p, utilizatori[r].parola);
        if(strcmp(utilizatori[r].parola,p) == 0)
        {
          utilizatori[r].conectat = 1;
          printf("Ne conectam cu succes.\n");
          fflush(stdout);
          return r; /// s-a conectat cu succes
        }
        else
        {   
          printf("Parola e gresita.\n");
          fflush(stdout);
          return -2;  ///parola gresita
        }
    }
    
}

void deconectareUtilizator(int id, int * indexUtilizatori, struct Utilizator *utilizatori)
{
    printf("Se deconecteaza utilizatorul /%i/\n", id);
    fflush(stdout);
    utilizatori[id].conectat = 0;
}

struct Mesaj{
    int id;
    char destinatar[50];
    char emitator[50];
    char mesaj[300];
    int trimis;
    int r;
    int idR;
};

void adaugaMesaj(char d[50],char e[50], char m[300],int t, int idRR, int *indexMesaje, struct Mesaj *istoric)
{
  printf("Mesajul e: /%s/.\n", m);
  fflush(stdout);

  istoric[*indexMesaje].id = *indexMesaje;

  strcpy(istoric[*indexMesaje].destinatar, d);
  strcpy(istoric[*indexMesaje].emitator, e);
  strcpy(istoric[*indexMesaje].mesaj, m);

  istoric[*indexMesaje].trimis = t;
  istoric[*indexMesaje].idR = idRR;

  *indexMesaje = *indexMesaje + 1;
}

void afiseazaIstoric( int *indexMesaje, struct Mesaj *istoric)
{
    for(int i = 0; i < *indexMesaje; i++)
    {
        printf("idMesaj: %d\n",istoric[i].id);
        fflush(stdout);

        printf("Destinatar: %s\n",istoric[i].destinatar);
        fflush(stdout);

        printf("Emitator: %s\n",istoric[i].emitator);
        fflush(stdout);

        printf("Mesaj: %s\n",istoric[i].mesaj);
        fflush(stdout);

        if(istoric[i].idR != -1)
        {
            printf("Este raspunsul la mesajul: %s", istoric[istoric[i].idR].mesaj);
            fflush(stdout);
        }

        if(istoric[i].trimis == 0)
        {
            printf("Mesajul nu a fost primit.\n");
            fflush(stdout);
        }
        else
        {
            printf("Mesajul a fost primit.\n");
            fflush(stdout);
        }

        printf("--- \n");
        fflush(stdout);
    }
}

///////

typedef struct thData{
	int idThread; //id-ul thread-ului tinut in evidenta de acest program
	int cl;       //descriptorul intors de accept
  int idUtilizator;

  struct Utilizator *pointerVector;
  int *pointerNumarElemente;

  struct Mesaj *pointerMesaje;
  int *pointerNumarMesaje;


}thData;

static void *treat(void *); /* functia executata de fiecare thread ce realizeaza comunicarea cu clientii */
int raspunde(void *);
 int varPartajata = 0;

int main ()
{
  // signal(SIGINT,sig_handler); // Register signal handler

  struct sockaddr_in server;	// structura folosita de server
  struct sockaddr_in from;	
  int nr;		              //mesajul primit de trimis la client 
  char comanda[1024] ={0};    //mesajul primit de trimis la client 
  int sd;		             //descriptorul de socket 
  int pid;
  pthread_t th[100];    //Identificatorii thread-urilor care se vor crea
	int i = 0;

  int* commonData = (int*)malloc(sizeof(int));
  *commonData = 0; 

  // // Declarați un vector de 100 de elemente de tip Utilizator
  // struct Utilizator vectorUtilizatori[100];

  // // Declarați un pointer către vectorul de Utilizatori
  // struct Utilizator *pointerVectorMain = vectorUtilizatori;

  struct Utilizator *vectorUtilizatori = (struct Utilizator *)malloc(100 * sizeof(struct Utilizator));

  int *pointerNumarElemente = (int *)malloc(sizeof(int));
  
  *pointerNumarElemente = 0;  // Inițializăm numărul de elemente la 100

  struct Mesaj *vectorMesaje = (struct Mesaj *)malloc(100 * sizeof(struct Mesaj));

  int *pointerNumarMesaje = (int *)malloc(sizeof(int));
  
  *pointerNumarMesaje = 0;  // Inițializăm numărul de elemente la 100

 
  /* crearea unui socket */
  if ((sd = socket (AF_INET, SOCK_STREAM, 0)) == -1)
  {
    perror ("[server]Eroare la socket().\n");
    return errno;
  }

  /* utilizarea optiunii SO_REUSEADDR */
  int on = 1;
  setsockopt(sd,SOL_SOCKET,SO_REUSEADDR,&on,sizeof(on));
  
  /* pregatirea structurilor de date */
  bzero (&server, sizeof (server));
  bzero (&from, sizeof (from));
  
  /* umplem structura folosita de server */
  /* stabilirea familiei de socket-uri */
  server.sin_family = AF_INET;	

  /* acceptam orice adresa */
  server.sin_addr.s_addr = htonl (INADDR_ANY);

  /* utilizam un port utilizator */
  server.sin_port = htons (PORT);
  
  /* atasam socketul */
  if (bind (sd, (struct sockaddr *) &server, sizeof (struct sockaddr)) == -1)
  {
    perror ("[server]Eroare la bind().\n");
    return errno;
  }

  /* punem serverul sa asculte daca vin clienti sa se conecteze */
  if (listen (sd, 2) == -1)
  {
    perror ("[server]Eroare la listen().\n");
    return errno;
  }
  
  /* servim in mod concurent clientii...folosind thread-uri */
  while (1)
  {
    int client;
    thData * td; //parametru functia executata de thread     
    int length = sizeof(from);

    printf ("[server]Asteptam la portul %d...\n",PORT);
    fflush (stdout);

    // client= malloc(sizeof(int));
    /* acceptam un client (stare blocanta pina la realizarea conexiunii) */
    if ( (client = accept (sd, (struct sockaddr *) &from, &length)) < 0)
	  {
	    perror ("[server]Eroare la accept().\n");
	    continue;
	  }

    // close(client);
	
    /* s-a realizat conexiunea, se astepta mesajul */
    
	  // int idThread; //id-ul threadului
	  // int cl; //descriptorul intors de accept

   	td = (struct thData*)malloc(sizeof(struct thData));	
	  td->idThread = i++;
	  td->cl = client;
    td->pointerVector = vectorUtilizatori;
    td->pointerNumarElemente = pointerNumarElemente;
    td->idUtilizator = -2;
    td->pointerMesaje = vectorMesaje;
    td->pointerNumarMesaje = pointerNumarMesaje;

	  pthread_create(&th[i], NULL, &treat, td);	      
				
	}//while 

};	

static void *treat(void * arg)
{		
  int quit = 0;

  struct thData * tdL; 
	tdL = (struct thData*)arg;	

  pthread_detach(pthread_self());	

  do 
  {		
    printf ("[thread]- %d - Astept comanda...\n", tdL->idThread);
		fflush (stdout);		 
			
		quit = raspunde((struct thData*)arg);

  } while (quit != 1);

  /* am terminat cu acest client, inchidem conexiunea */
	close (tdL->cl);
  printf ("[thread]- %d - SE INCHIDE THREADUL...\n", tdL->idThread);
	
  return(NULL);		
};


int raspunde(void *arg)
{
  int nr, i = 0, quit = 0;
  char comanda[1024] = {0};
  char raspuns[1024] = {0};
	struct thData * tdL; 
	tdL = (struct thData*)arg;

	if (read (tdL->cl, comanda, sizeof(comanda)) <= 0)
	{
		printf("[Thread %d]\n", tdL->idThread);
    fflush (stdout);
	  perror ("Eroare la read() de la client.\n");

    return 1;
	}
	
	printf ("[Thread %d]Comanda este.../%s/\n",tdL->idThread, comanda);
  fflush (stdout);

  //////////

  if(comanda[0] == '1')
  {
    strcpy(raspuns, "comanda sign-in");
    //// scoatem numele si parola din comanda

    int idCuvant = 0;
    char numele[50], parola[50], *p;

    numele[0] = NULL;
    parola[0] = NULL;

    p = strtok(comanda, "-");   

    while(p != NULL)
    {
      
      // printf("Avem cuvantul cu id ul %i si este /%s/\n", idCuvant, p);
      // fflush(stdout);

      if(idCuvant == 1)
      {
        strcpy(numele, p);
        // printf("Avem cuvantul cu id ul %i si este numele /%s/\n", idCuvant, numele);
        // fflush(stdout);
      }

      if(idCuvant == 2)
      {
        strcpy(parola, p);
        // printf("Avem cuvantul cu id ul %i si este numele /%s/\n", idCuvant, parola);
        // fflush(stdout);
      }
                    
        idCuvant++;
        p = strtok(NULL, "-");
    }

    // printf("Deci avem este /%s/ iar parola /%s/\n", numele, parola);
    // fflush(stdout);

    ///daca nu exista un astfel de utilizator, il adaug pe cel curent si il facem conectat

    tdL->idUtilizator= adaugaUtilizator(numele, parola, 1, tdL->pointerNumarElemente, tdL->pointerVector);

    tdL->pointerVector[tdL->idUtilizator].clientS = tdL->cl;

    if( tdL->idUtilizator == -1 )
    {
      strcpy(raspuns, "Alegeti un alt nume utilizator.");
      printf ("[Thread %d]A incercat sa creeze un cont cu un nume utilizator folosit.\n",tdL->idThread);
    }
    else
    {
      strcpy(raspuns,"V ati conectat cu succes.");
      printf ("[Thread %d]S-a conectat cu succes cu id: /%d/\n",tdL->idThread, tdL->idUtilizator);
    }

    printf("Utilizatorii acum sunt:\n");
    fflush(stdout);

    afiseazaUtilizatori(tdL->pointerNumarElemente, tdL->pointerVector);

  }        

  if(comanda[0] == '2')
  {
    strcpy(raspuns, "comanda login");            
    //luom parola si nuvmele din comanda data
    int idCuvant = 0;
    char numele[50], parola[50], *p;

    numele[0] = NULL;
    parola[0] = NULL;

    p = strtok(comanda, "-");   

    while(p != NULL)
    {
      // printf("Avem cuvantul cu id ul %i si este /%s/\n", idCuvant, p);
      // fflush(stdout);

      if(idCuvant == 1)
      {
        strcpy(numele, p);
        // printf("Avem cuvantul cu id ul %i si este numele /%s/\n", idCuvant, numele);
        // fflush(stdout);
      }

      if(idCuvant == 2)
      {
        strcpy(parola, p);
        // printf("Avem cuvantul cu id ul %i si este numele /%s/\n", idCuvant, parola);
        // fflush(stdout);
      }
                    
      idCuvant++;
      p = strtok(NULL, "-");
    }

    // printf("Deci avem este /%s/ iar parola /%s/\n", numele, parola);
    // fflush(stdout);

    ///afiseazaUtilizatori();

    int r = conectareUtilizator(numele, parola, tdL->pointerNumarElemente, tdL->pointerVector);

    if(r == -1)
    {
      printf("Ati introdus gresit numele utilizator\n");
      fflush(stdout);

      strcpy(raspuns,"Ati introdus gresit numele utilizator");
    }
    else
      if(r == -2)
        {
          printf("Ati introdus gresit parola pentru numele utilizator introdus\n");
          fflush(stdout);

          strcpy(raspuns,"Ati introdus gresit parola pentru numele utilizator introdus");
        }
      else
        {
          strcpy(raspuns,"Bine ati revenit! Sunteti conectat.");

          tdL->idUtilizator = r;
                    
          printf("S-a conectat /%s/.\n", tdL->pointerVector[tdL->idUtilizator].nume);
          fflush(stdout);
        }

    printf("Utilizatorii acum sunt:\n");
    fflush(stdout);

    afiseazaUtilizatori(tdL->pointerNumarElemente, tdL->pointerVector);

    printf("Istoricul este :\n");
    fflush(stdout);
    afiseazaIstoric(tdL->pointerNumarMesaje,tdL->pointerMesaje);

    int k = 0;

    for(k = 0; k < *tdL->pointerNumarMesaje; k++)
    {
      if(tdL->pointerMesaje[k].trimis == 0 && strcmp(tdL->pointerVector[tdL->idUtilizator].nume, tdL->pointerMesaje[k].emitator) != 0)
      {
        if (write(tdL->cl, tdL->pointerMesaje[k].emitator, strlen(tdL->pointerMesaje[k].emitator)) <= 0)
	      {
		      printf("[Thread %d] ",tdL->idThread);
		      perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	      }

        if (write(tdL->cl, ":", strlen(":")) <= 0)
	      {
		      printf("[Thread %d] ",tdL->idThread);
		      perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	      }

        if (write(tdL->cl, tdL->pointerMesaje[k].mesaj, strlen(tdL->pointerMesaje[k].mesaj)) <= 0)
	      {
		      printf("[Thread %d] ",tdL->idThread);
		      perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	      }

        if(tdL->pointerMesaje[k].idR != -1)
        {
          if (write(tdL->cl, "e raspuns la mesajul:", strlen("e raspuns la mesajul:")) <= 0)
	        {
		        printf("[Thread %d] ",tdL->idThread);
            perror ("[Thread]Eroare la write() catre client.\n");

            quit = 1;
	        }

          if (write(tdL->cl, tdL->pointerMesaje[tdL->pointerMesaje[k].idR].mesaj, strlen(tdL->pointerMesaje[tdL->pointerMesaje[k].idR].mesaj)) <= 0)
	        {
		        printf("[Thread %d] ",tdL->idThread);
            perror ("[Thread]Eroare la write() catre client.\n");

            quit = 1;
	        }

          if (write(tdL->cl, "-", strlen("-")) <= 0)
	        {
		      printf("[Thread %d] ",tdL->idThread);
          perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	       }
        }

        if (write(tdL->cl, " - ", strlen(" - ")) <= 0)
	        {
		        printf("[Thread %d] ",tdL->idThread);
            perror ("[Thread]Eroare la write() catre client.\n");

            quit = 1;
	        }

        tdL->pointerMesaje[k].trimis = 1;
      }
    }

    printf("Istoricul este :\n");
    fflush(stdout);

    afiseazaIstoric(tdL->pointerNumarMesaje,tdL->pointerMesaje);

  }

  if(comanda[0]=='3')
  {
    strcpy(raspuns, "comanda mesaj");

    if ( tdL->pointerVector[tdL->idUtilizator].conectat == 0 || tdL->idUtilizator == -2)
    {
      strcpy(raspuns,"NU puteti trimite mesaje daca nu sunteti logat!" );

      printf("NU puteti trimite mesaje daca nu sunteti logat!");
      fflush(stdout);
    }
    else
    {
      //printf("intra in else");
      int id = 0;

      ///luom parola si numele din comanda data
      char destinatar[50], emitator[50], mesaj[300], *p;

      destinatar[0] = NULL;
      emitator[0] = NULL;
      mesaj[0] = NULL;

      strcpy(emitator, tdL->pointerVector[tdL->idUtilizator].nume);

      p = strtok(comanda, "-");         
      while(p!=NULL)
      {
        //printf("/%s/\n",p);
        fflush(stdout);

        if(id == 1)
        {
          strcpy(destinatar, p);
        }

        if(id == 2)
        {
          strcpy(mesaj, p);
          //mesaj[strlen(mesaj)-1] = NULL;  //de vazut aici totusi cum va fi conectarea
        }
        
        id++;
        p = strtok(NULL, "-");
      }

      printf("Destinatarul este %s iar mesajul e %s iar eu sunt %s.\n.", destinatar, mesaj, emitator);
      fflush(stdout);

      int idDestinatar = existaUtilizator(destinatar, tdL->pointerNumarElemente, tdL->pointerVector);

      if(idDestinatar == -1)   ///nu exista utilizatorul
      {
        printf("Destinatarul dorit nu exista.\n.");
        fflush(stdout);

        strcpy(raspuns, "Destinatarul dorit nu exista");
      }
      else
      {
        if(tdL->pointerVector[idDestinatar].clientS == -1)
        {
          printf("E o problema.\n.");
          fflush(stdout);

          strcpy(raspuns, "S a produs o eroare");
        }

        if(tdL->pointerVector[idDestinatar].clientS >= 0)
        {
          if(tdL->pointerVector[idDestinatar].conectat == 1)
          {
            if (write(tdL->pointerVector[idDestinatar].clientS, tdL->pointerVector[tdL->idUtilizator].nume, strlen(tdL->pointerVector[tdL->idUtilizator].nume)) <= 0)
	          {
		          printf("[Thread %d] ",tdL->idThread);
		          perror ("[Thread]Eroare la write() catre client.\n");

              quit = 1;
	          }

            if (write(tdL->pointerVector[idDestinatar].clientS, ":", strlen(":")) <= 0)
	          {
		          printf("[Thread %d] ",tdL->idThread);
		          perror ("[Thread]Eroare la write() catre client.\n");

              quit = 1;
	          }

            if (write(tdL->pointerVector[idDestinatar].clientS, mesaj, strlen(mesaj)) <= 0)
	          {
		          printf("[Thread %d] ",tdL->idThread);
		          perror ("[Thread]Eroare la write() catre client.\n");

              quit = 1;
	          }

            adaugaMesaj(destinatar, emitator,mesaj, 1, -1, tdL->pointerNumarMesaje, tdL->pointerMesaje);
            afiseazaIstoric(tdL->pointerNumarMesaje, tdL->pointerMesaje);
          }
          else
          {
            adaugaMesaj(destinatar, emitator,mesaj, 0, -1, tdL->pointerNumarMesaje, tdL->pointerMesaje);
            afiseazaIstoric(tdL->pointerNumarMesaje, tdL->pointerMesaje);
          }
        }
      }
    }
  }

  if(comanda[0] == '4')
  {
    strcpy(raspuns, "comanda istoric");

    int idCuvant = 0;
    char destinatar[50], *p;

    destinatar[0] = NULL;

    p = strtok(comanda, "-");   

    while(p != NULL)
    {
      // printf("Avem cuvantul cu id ul %i si este /%s/\n", idCuvant, p);
      // fflush(stdout);

      if(idCuvant == 1)
      {
        strcpy(destinatar, p);
        // printf("Avem cuvantul cu id ul %i si este numele /%s/\n", idCuvant, numele);
        // fflush(stdout);
      }
                    
      idCuvant++;
      p = strtok(NULL, "-");
    }

    char* strNum = (char*)malloc(12); 

    for(int i = 0; i < *tdL->pointerNumarMesaje; i++)
    {
      if( (strcmp(tdL->pointerMesaje[i].destinatar, destinatar) == 0 && 
           strcmp(tdL->pointerVector[tdL->idUtilizator].nume, tdL->pointerMesaje[i].emitator) == 0 ) ||
          ( strcmp(tdL->pointerVector[tdL->idUtilizator].nume, tdL->pointerMesaje[i].destinatar) == 0 && 
            strcmp(destinatar, tdL->pointerMesaje[i].emitator) == 0  ) )
      {

        sprintf(strNum, "%d", tdL->pointerMesaje[i].id);

        if (write(tdL->cl, strNum, strlen(strNum)) <= 0)
	      {
		      printf("[Thread %d] ",tdL->idThread);
          perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	      }

        if (write(tdL->cl, "-", strlen("-")) <= 0)
	      {
		      printf("[Thread %d] ",tdL->idThread);
          perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	      }

        if (write(tdL->cl, tdL->pointerMesaje[i].emitator, strlen(tdL->pointerMesaje[i].emitator)) <= 0)
	      {
		      printf("[Thread %d] ",tdL->idThread);
          perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	      }

        if (write(tdL->cl, "-", strlen("-")) <= 0)
	      {
		      printf("[Thread %d] ",tdL->idThread);
          perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	      }

        if (write(tdL->cl, tdL->pointerMesaje[i].destinatar, strlen(tdL->pointerMesaje[i].destinatar)) <= 0)
	      {
		      printf("[Thread %d] ",tdL->idThread);
          perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	      }

        if (write(tdL->cl, "-", strlen("-")) <= 0)
	      {
		      printf("[Thread %d] ",tdL->idThread);
          perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	      }

        if (write(tdL->cl, tdL->pointerMesaje[i].mesaj, strlen(tdL->pointerMesaje[i].mesaj)) <= 0)
	      {
		      printf("[Thread %d] ",tdL->idThread);
          perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	      }

        if (write(tdL->cl, "-", strlen("-")) <= 0)
	      {
		      printf("[Thread %d] ",tdL->idThread);
          perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	      }
      
        if(tdL->pointerMesaje[i].idR != -1)
        {
          if (write(tdL->cl, "e raspuns la mesajul:", strlen("e raspuns la mesajul:")) <= 0)
	        {
		        printf("[Thread %d] ",tdL->idThread);
            perror ("[Thread]Eroare la write() catre client.\n");

            quit = 1;
	        }

          if (write(tdL->cl, tdL->pointerMesaje[tdL->pointerMesaje[i].idR].mesaj, strlen(tdL->pointerMesaje[tdL->pointerMesaje[i].idR].mesaj)) <= 0)
	        {
		        printf("[Thread %d] ",tdL->idThread);
            perror ("[Thread]Eroare la write() catre client.\n");

            quit = 1;
	        }

          if (write(tdL->cl, "-", strlen("-")) <= 0)
	        {
		      printf("[Thread %d] ",tdL->idThread);
          perror ("[Thread]Eroare la write() catre client.\n");
          quit = 1;
	       }
        }
      
        if(tdL->pointerMesaje[i].trimis == 0)
        {
          if (write(tdL->cl, "mesaj neprimit.", strlen("mesaj neprimit.")) <= 0)
	        {
		        printf("[Thread %d] ",tdL->idThread);
            perror ("[Thread]Eroare la write() catre client.\n");

            quit = 1;
	        };
        }
        else
        {
          if (write(tdL->cl, "mesaj primit.", strlen("mesaj primit.")) <= 0)
	        {
		        printf("[Thread %d] ",tdL->idThread);
            perror ("[Thread]Eroare la write() catre client.\n");

            quit = 1;
	        };
        }

        if (write(tdL->cl, "\n", strlen("\n")) <= 0)
	      {
		      printf("[Thread %d] ",tdL->idThread);
          perror ("[Thread]Eroare la write() catre client.\n");

          quit = 1;
	      }
      }
    }
  }

  if(comanda[0]=='5')
  {
    strcpy(raspuns, "comanda raspuns");

    if ( tdL->pointerVector[tdL->idUtilizator].conectat == 0 || tdL->idUtilizator == -2)
    {
      strcpy(raspuns,"NU puteti trimite mesaje daca nu sunteti logat!" );

      printf("NU puteti trimite mesaje daca nu sunteti logat!");
      fflush(stdout);
    }
    else
    {
      //printf("intra in else");
      int id = 0;

      ///luom parola si numele din comanda data
      char destinatar[50], emitator[50], mesaj[300], idMesRasp[50], *p;

      destinatar[0] = NULL;
      emitator[0] = NULL;
      mesaj[0] = NULL;

      int idMesajRaspuns = -1;

      strcpy(emitator, tdL->pointerVector[tdL->idUtilizator].nume);

      p = strtok(comanda, "-");         
      while(p!=NULL)
      {
        //printf("/%s/\n",p);
        fflush(stdout);

        if(id == 1)
        {
          strcpy(destinatar, p);
        }

        if(id == 2)
        {
          strcpy(idMesRasp, p);
          idMesajRaspuns = atoi(p);

          //mesaj[strlen(mesaj)-1] = NULL;  //de vazut aici totusi cum va fi conectarea
        }

        if(id == 3)
        {
          strcpy(mesaj, p);
          //mesaj[strlen(mesaj)-1] = NULL;  //de vazut aici totusi cum va fi conectarea
        }
        
        id++;
        p = strtok(NULL, "-");
      }

      printf("Destinatarul este %s iar mesajul e %s iar eu sunt %s.\n.", destinatar, mesaj, emitator);
      fflush(stdout);

      int idDestinatar = existaUtilizator(destinatar, tdL->pointerNumarElemente, tdL->pointerVector);

      if(idDestinatar == -1)   ///nu exista utilizatorul
      {
        printf("Destinatarul dorit nu exista.\n.");
        fflush(stdout);

        strcpy(raspuns, "Destinatarul dorit nu exista");
      }
      else
      {
        if(tdL->pointerVector[idDestinatar].clientS == -1)
        {
          printf("E o problema.\n.");
          fflush(stdout);

          strcpy(raspuns, "S a produs o eroare");
        }

        if(tdL->pointerVector[idDestinatar].clientS >= 0)
        {

          if(tdL->pointerVector[idDestinatar].conectat == 1)
          {
            if (write(tdL->pointerVector[idDestinatar].clientS, tdL->pointerVector[tdL->idUtilizator].nume, strlen(tdL->pointerVector[tdL->idUtilizator].nume)) <= 0)
	          {
		          printf("[Thread %d] ",tdL->idThread);
		          perror ("[Thread]Eroare la write() catre client.\n");

              quit = 1;
	          }

            if (write(tdL->pointerVector[idDestinatar].clientS, ": a raspuns la mesaj cu id: ", strlen(": a raspuns la mesaj cu id: ")) <= 0)
	          {
		          printf("[Thread %d] ",tdL->idThread);
		          perror ("[Thread]Eroare la write() catre client.\n");

              quit = 1;
	          }

            if (write(tdL->pointerVector[idDestinatar].clientS, idMesRasp, strlen(idMesRasp)) <= 0)
	          {
		          printf("[Thread %d] ",tdL->idThread);
		          perror ("[Thread]Eroare la write() catre client.\n");

              quit = 1;
	          }

            if (write(tdL->pointerVector[idDestinatar].clientS, ": a raspuns la mesaj cu id: ", strlen(": a raspuns la mesaj cu id: ")) <= 0)
	          {
		          printf("[Thread %d] ",tdL->idThread);
		          perror ("[Thread]Eroare la write() catre client.\n");

              quit = 1;
	          }

            if (write(tdL->pointerVector[idDestinatar].clientS, mesaj, strlen(mesaj)) <= 0)
	          {
		          printf("[Thread %d] ",tdL->idThread);
		          perror ("[Thread]Eroare la write() catre client.\n");

              quit = 1;
	          }

            adaugaMesaj(destinatar, emitator,mesaj, 1, idMesajRaspuns, tdL->pointerNumarMesaje, tdL->pointerMesaje);
            afiseazaIstoric(tdL->pointerNumarMesaje, tdL->pointerMesaje);
          }
          else
          {
            adaugaMesaj(destinatar, emitator,mesaj, 0, idMesajRaspuns, tdL->pointerNumarMesaje, tdL->pointerMesaje);
            afiseazaIstoric(tdL->pointerNumarMesaje, tdL->pointerMesaje);
          }
        }
      }
    }
  }

  if(comanda[0]=='6')
  {
    strcpy(raspuns, "comanda logout");

    if(tdL->idUtilizator < 0)
    {
      strcpy(raspuns,"Nu va puteti deconecta fara ca inainte sa va fi conectat." );
                
      printf("Nu va puteti deconecta fara ca inainte sa va fi conectat.\n");
      fflush(stdout);
    }
    else
    {
      deconectareUtilizator(tdL->idUtilizator, tdL->pointerNumarElemente, tdL->pointerVector);

      strcpy(raspuns,"V ati deconectat cu succes!");
    }

    printf("Utilizatorii sunt \n");
    fflush(stdout);

    afiseazaUtilizatori(tdL->pointerNumarElemente, tdL->pointerVector);
  }

  if(comanda[0]=='7')
  {
    quit = 1;

    strcpy(raspuns,"7");  
  }
        
  
  raspuns[strlen(raspuns)]= NULL;

  ////////

	// printf("[Thread %d]Trimitem mesajul inapoi.../%s/\n",tdL->idThread, raspuns);
  // fflush(stdout);
		      
	/* returnam mesajul clientului */
	if (write(tdL->cl, raspuns, strlen(raspuns)) <= 0)
	{
		printf("[Thread %d] ",tdL->idThread);
		perror ("[Thread]Eroare la write() catre client.\n");

    quit = 1;
	}
	else
  {
    printf ("[Thread %d]Mesajul trimis e: /%s/.\n",tdL->idThread, raspuns);	
  }

  return quit;
}
