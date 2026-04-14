/* cliTCPIt.c - Exemplu de client TCP
   Trimite un numar la server; primeste de la server numarul incrementat.
         
   Autor: Lenuta Alboaie  <adria@info.uaic.ro> (c)
*/
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <string.h>
#include <pthread.h>

/* codul de eroare returnat de anumite apeluri */
extern int errno;

/* portul de conectare la server*/
int port;

void functieRead(int sd) {
  int quit = 0;
  char raspuns[1024] = {0};
  int raspunsLenght = 0;
  
  do{
    /* citirea raspunsului dat de server 
    (apel blocant pina cind serverul raspunde) */
    raspunsLenght = read (sd, raspuns, sizeof(raspuns));
    if (raspunsLenght < 0)
    {
      perror ("[client]Eroare la read() de la server.\n");
      return errno;
    }
    /* afisam mesajul primit */
    raspuns[raspunsLenght] = NULL;
    printf ("%s\n", raspuns);

    if(raspuns[0] == '7')
      quit = 1;

  }while(quit != 1);
    
  // Returnează ceva (în mod normal ar trebui să returnezi un pointer către ceva)

}

int main (int argc, char *argv[])
{
  int sd;			// descriptorul de socket
  struct sockaddr_in server;	// structura folosita pentru conectare 
  		
  // mesajul trimis
  int nr = 0;

  char buffer[1024];

  /* exista toate argumentele in linia de comanda? */
  if (argc != 3)
  {
    printf ("Sintaxa: %s <adresa_server> <port>\n", argv[0]);
    return -1;
  }

  /* stabilim portul */
  port = atoi (argv[2]);

  /* cream socketul */
  if ((sd = socket (AF_INET, SOCK_STREAM, 0)) == -1)
  {
    perror ("Eroare la socket().\n");
    return errno;
  }

  /* umplem structura folosita pentru realizarea conexiunii cu serverul */
  /* familia socket-ului */
  server.sin_family = AF_INET;

  /* adresa IP a serverului */
  server.sin_addr.s_addr = inet_addr(argv[1]);

  /* portul de conectare */
  server.sin_port = htons (port);
  
  /* ne conectam la server */
  if (connect (sd, (struct sockaddr *) &server, sizeof (struct sockaddr)) == -1)
  {
    perror ("[client]Eroare la connect().\n");
    return errno;
  }

  int quit = 0;

  printf("Bine ati venit in aplicatia Offline Messenger! \n");
  printf("Meniul principal: \n");
  printf("1. signin --> 1-nume_utilizator-parola \n");
  printf("2. login  --> 2-nume_utilizator-parola \n");
  printf("3. mesaj  --> 3-destinatar-text_mesaj \n");
  printf("4. istoric--> 4-nume_destinatar \n");
  printf("5. raspuns--> 5-nume_destinatar-id_mesaj-mesaj \n");
  printf("6. logout --> 6 \n");
  printf("7. quit   --> 7 \n");

  pthread_t unu;
  
  // Creează un nou thread și rulează funcțiaThread
  if (pthread_create(&unu, NULL, functieRead, sd) != 0) 
  {
    fprintf(stderr, "Eroare la crearea thread-ului.\n");
  }

  do{
    int bufLenght = 0;

    /* citirea mesajului */
    printf ("Introduceti comanda: \n");
    fflush (stdout);

    // bufLenght = read (0, buf, sizeof(buf));
    scanf("%s", buffer);
    buffer[strlen(buffer)] = NULL;

    // printf("[client] Am citit /%s/\n",buffer);

    /* trimiterea mesajului la server */
    if (write (sd, buffer, sizeof(buffer)) <= 0)
    {
      perror ("[client]Eroare la write() spre server.\n");
      return errno;
    }

    if(buffer[0] == '7')
      quit = 1;
  }while(quit != 1);

  /* inchidem conexiunea, am terminat */
  close (sd);

}