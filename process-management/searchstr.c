#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <err.h>

int
main(int argc, char *argv[])
{
    int i;
    
    if ((argc<3) || (argc%2==0)) {
        fprintf(stderr, "error: bad number of arguments\n"); 
        exit(EXIT_FAILURE);
    }

    argc--;
    argv++;

    for (i=0;i<argc;i++) 
    {
        switch (fork())
        {
        case -1:
            err(EXIT_FAILURE, "fork failed");
        
        case 0:
            execl("/usr/bin/grep", "grep", argv[i+1], argv[i], NULL);
            err(EXIT_FAILURE, "execl failed");
        }
        printf("Argument %d: %s\n", i, argv[i]);
    }

    exit(EXIT_SUCCESS);
}
