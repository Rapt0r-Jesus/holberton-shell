#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    int i;
    pid_t pid;

    for (i = 0; i < 5; i++)   // On veut créer 5 enfants
    {
        pid = fork();          // Crée un nouveau processus

        if (pid < 0)           // Si erreur à la création du processus
        {
            perror("fork");
            exit(EXIT_FAILURE);
        }
        else if (pid == 0)     // Code exécuté par l'enfant
        {
            // Exécute la commande ls -l /tmp
            execl("/bin/ls", "ls", "-l", "/tmp", NULL);

            // Si execl retourne, il y a une erreur
            perror("execl");
            exit(EXIT_FAILURE);
        }
        else                   // Code exécuté par le père
        {
            wait(NULL);        // Attend que l'enfant termine avant de continuer
        }
    }

    return 0;
}
