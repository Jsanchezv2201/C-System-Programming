#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int
main(int argc, char *argv[])
{
	/* Punteros principales */
	char *path_env, *path_copy, *token, *saveptr, *result_path = NULL;
	int find_shortest = 0;	/* 0 = más largo, 1 = más corto */
	size_t target_len;

	/* Verificar argumentos */
	if (argc > 2) {
		fprintf(stderr, "usage: %s [-s]\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	if (argc == 2) {
		if (strcmp(argv[1], "-s") != 0) {
			fprintf(stderr, "usage: %s [-s]\n", argv[0]);
			exit(EXIT_FAILURE);
		}
		find_shortest = 1;
	}

	/* Obtener PATH (no modificar ni liberar) */
	path_env = getenv("PATH");
	if (path_env == NULL || path_env[0] == '\0') {
		fprintf(stderr,
			"PATH environment variable is not set or empty\n");
		exit(EXIT_FAILURE);
	}

	/* Inicializar búsqueda */
	target_len = find_shortest ? (size_t)-1 : 0;

	/* Trabajar sobre una copia porque strtok_r modifica la cadena */
	path_copy = strdup(path_env);
	if (path_copy == NULL) {
		fprintf(stderr, "strdup failed\n");
		exit(EXIT_FAILURE);
	}

	token = strtok_r(path_copy, ":", &saveptr);
	while (token != NULL) {
		size_t current_len = strlen(token);

		if (current_len > 0) {
			if (find_shortest) {
				if (current_len < target_len) {
					target_len = current_len;
					free(result_path);
					result_path = strdup(token);
					if (result_path == NULL) {
						fprintf(stderr,
							"strdup failed\n");
						exit(EXIT_FAILURE);
					}
				}
			} else {
				if (current_len > target_len) {
					target_len = current_len;
					free(result_path);
					result_path = strdup(token);
					if (result_path == NULL) {
						fprintf(stderr,
							"strdup failed\n");
						exit(EXIT_FAILURE);
					}
				}
			}
		}

		token = strtok_r(NULL, ":", &saveptr);
	}

	if (result_path != NULL) {
		printf("%s\n", result_path);
	}

	free(path_copy);
	free(result_path);

	return EXIT_SUCCESS;
}
