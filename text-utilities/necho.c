#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Comprueba si la cadena representa un número entero válido (puede ser negativo)
int
is_valid_number(const char *str)
{
	int i;

	if (str[0] == '\0') {
		return 0;
	}

	for (i = 0; str[i] != '\0'; i++) {
		// Permite un '-' solo en la primera posición y si hay más caracteres
		if (i == 0 && str[i] == '-' && str[1] != '\0') {
			continue;
		}
		if (!isdigit((unsigned char)str[i])) {
			return 0;
		}
	}
	return 1;
}

// Imprime la palabra truncada a 'l' caracteres como máximo
void
printstr(const char *str, int l)
{
	int i;
	size_t len = strlen(str);

	for (i = 0; (i < (int)len) && (i < l); i++) {
		printf("%c", str[i]);
	}
	printf("\n");
}

int
main(int argc, char *argv[])
{
	int n;
	int l;
	int i;
	int start;

	if (argc < 3) {
		fprintf(stderr, "usage: %s N L [word ...]\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	// Validación de los argumentos N y L
	if (!is_valid_number(argv[1])) {
		fprintf(stderr, "error: bad value \"%s\"\n", argv[1]);
		exit(EXIT_FAILURE);
	}

	if (!is_valid_number(argv[2])) {
		fprintf(stderr, "error: bad value \"%s\"\n", argv[2]);
		exit(EXIT_FAILURE);
	}

	n = atoi(argv[1]);
	if (n < 0) {
		fprintf(stderr, "error: bad value \"%s\"\n", argv[1]);
		exit(EXIT_FAILURE);
	}

	l = atoi(argv[2]);
	if (l < 0) {
		fprintf(stderr, "error: bad value \"%s\"\n", argv[2]);
		exit(EXIT_FAILURE);
	}
	// Ajusta argv y argc para que apunten solo a las palabras
	argv += 3; 
	argc -= 3; 

	// Calcula desde qué palabra empezar a imprimir
	start = argc - n;
	if (start < 0) {
		start = 0;
	}
	// Imprime las N últimas palabras truncadas a L caracteres
	for (i = start; i < argc; i++) {
		printstr(argv[i], l);
	}

	exit(EXIT_SUCCESS);
}
