#include <stdio.h>
#include <stdlib.h>
#include <err.h>
#include <string.h>

enum {
	BufSz = 8 * 1024,
};

int
main(int argc, char *argv[])
{
	FILE *f;
	char buf[BufSz];
	char maxline[BufSz] = "";
	int n;
	int max = -1;

	if (argc != 2) {
		errx(EXIT_FAILURE, "Usage: %s file", argv[0]);
	}

	f = fopen(argv[1], "r");
	if (f == NULL) {
		err(EXIT_FAILURE, "%s: open error", argv[1]);
	}

	while (fgets(buf, BufSz, f) != NULL) {
		n = 0;

		while (buf[n] == '\t') {
			n++;
		}

		if (n >= max) {
			max = n;
			strcpy(maxline, buf);
		}
	}

	if (max == -1) {
		max = 0;
	}

	printf("%d:%s", max, maxline);

	fclose(f);
	exit(EXIT_SUCCESS);
}
