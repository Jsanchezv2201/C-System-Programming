#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <err.h>

enum {
	BufSz = 1024,
	PidColumn = 1,
};

int
find_pid_in_stream(FILE *fp, char *target_pid)
{
	char buf[BufSz];
	char *token;
	char *saveptr;
	int col;

	while (fgets(buf, BufSz, fp) != NULL) {
		buf[strcspn(buf, "\n")] = '\0';

		col = 0;
		token = strtok_r(buf, " \t", &saveptr);

		while (token != NULL) {
			if (col == PidColumn) {
				if (strcmp(token, target_pid) == 0) {
					return 0;
				}
				break;
			}
			token = strtok_r(NULL, " \t", &saveptr);
			col++;
		}
	}
	return 1;
}

int
main(int argc, char *argv[])
{
	int fd[2];
	pid_t pid_ps, pid_grep;
	pid_t wpid;
	int status;
	int exit_code = 1;
	FILE *fp;

	if (argc != 2) {
		errx(EXIT_FAILURE, "usage: %s pid", argv[0]);
	}

	if (pipe(fd) == -1) {
		err(EXIT_FAILURE, "pipe failed");
	}

	switch (pid_ps = fork()) {
	case -1:
		err(EXIT_FAILURE, "fork failed");
	case 0:
		close(fd[0]);
		if (dup2(fd[1], STDOUT_FILENO) == -1) {
			err(EXIT_FAILURE, "dup2 failed");
		}
		close(fd[1]);

		execl("/bin/ps", "ps", "aux", NULL);
		err(EXIT_FAILURE, "exec failed");
	}

	switch (pid_grep = fork()) {
	case -1:
		err(EXIT_FAILURE, "fork failed");
	case 0:
		close(fd[1]);

		fp = fdopen(fd[0], "r");
		if (fp == NULL) {
			err(EXIT_FAILURE, "fdopen failed");
		}

		exit_code = find_pid_in_stream(fp, argv[1]);

		fclose(fp);
		exit(exit_code);
	}

	close(fd[0]);
	close(fd[1]);

	while ((wpid = wait(&status)) != -1) {
		if (wpid == pid_grep) {
			if (WIFEXITED(status)) {
				exit_code = WEXITSTATUS(status);
			}
		}
	}

	return exit_code;
}
