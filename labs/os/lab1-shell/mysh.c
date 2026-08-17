/*
 * mysh: a small Unix shell.
 *
 * Provided: main loop, tokenizer, data structures, exit builtin.
 * You implement: parse_pipeline(), run_pipeline(), install_signal_handlers().
 *
 * See README.md for the behavior contract the tests check.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_TOKENS 128
#define MAX_STAGES 16

/* One stage of a pipeline: argv for exec, plus optional redirections. */
struct stage {
    char *argv[MAX_TOKENS];  /* NULL-terminated argument vector */
    char *in_file;           /* "< file" on this stage, or NULL  */
    char *out_file;          /* "> file" on this stage, or NULL  */
};

struct pipeline {
    struct stage stages[MAX_STAGES];
    int n_stages;
    int background;          /* trailing '&' present */
};

/*
 * Split line on whitespace, in place. Fills tokens[], returns the count.
 * Operators (| < > &) must already be whitespace-separated words.
 */
static int tokenize(char *line, char **tokens, int max)
{
    int n = 0;
    char *save = NULL;
    for (char *t = strtok_r(line, " \t", &save);
         t && n < max - 1;
         t = strtok_r(NULL, " \t", &save))
        tokens[n++] = t;
    tokens[n] = NULL;
    return n;
}

/*
 * Build a struct pipeline from the token array.
 * Return 0 on success, -1 on syntax error (message to stderr).
 *
 * Grammar (informal):
 *   pipeline := stage ( '|' stage )* [ '&' ]
 *   stage    := word+ ( '<' word | '>' word )*
 */
static int parse_pipeline(char **tokens, int ntok, struct pipeline *pl)
{
    memset(pl, 0, sizeof *pl);
    /* TODO:
     *  - walk tokens left to right
     *  - '|' starts a new stage (error if current stage has no argv yet)
     *  - '<' / '>' consume the NEXT token as the filename
     *  - '&' is only legal as the last token; set pl->background
     *  - anything else: append to the current stage's argv
     */
    (void)tokens;
    (void)ntok;
    fprintf(stderr, "parse_pipeline: TODO\n");
    return -1;
}

/*
 * Execute one parsed pipeline.
 *
 * Builtin cd runs here, in the shell process (no fork).
 * External stages: create n_stages-1 pipes, fork each stage, wire fds
 * with dup2, close everything, wait for all stage pids unless background.
 */
static void run_pipeline(struct pipeline *pl)
{
    /* Builtin: cd (must affect the shell process itself). */
    if (pl->n_stages == 1 && pl->stages[0].argv[0] &&
        strcmp(pl->stages[0].argv[0], "cd") == 0) {
        /* TODO: chdir to argv[1] (error to stderr on failure), return. */
        fprintf(stderr, "cd: TODO\n");
        return;
    }

    /* TODO external pipeline:
     *  1. int pipes[MAX_STAGES - 1][2]; create pl->n_stages - 1 pipes
     *  2. fork each stage i:
     *       child:
     *         - signal(SIGINT, SIG_DFL)
     *         - stdin  <- pipes[i-1][0]  (unless first stage)
     *         - stdout -> pipes[i][1]    (unless last stage)
     *         - apply in_file/out_file redirections (open + dup2);
     *           out: O_WRONLY|O_CREAT|O_TRUNC, mode 0644
     *         - close ALL pipe fds (every stage, both ends)
     *         - execvp(argv[0], argv); on failure perror + _exit(127)
     *  3. parent: close all pipe fds
     *  4. if !pl->background: waitpid each stage pid
     *     (waitpid returning -1 with errno == ECHILD means the SIGCHLD
     *      handler already reaped it; that is fine)
     */
    fprintf(stderr, "run_pipeline: TODO\n");
}

/*
 * Shell signal setup:
 *   - shell ignores SIGINT (ctrl-C at the prompt must not kill it)
 *   - SIGCHLD handler reaps zombies: waitpid(-1, NULL, WNOHANG) in a loop,
 *     saving and restoring errno
 */
static void install_signal_handlers(void)
{
    /* TODO */
}

int main(void)
{
    char *line = NULL;
    size_t cap = 0;
    int interactive = isatty(STDIN_FILENO);

    install_signal_handlers();

    for (;;) {
        if (interactive) {
            printf("mysh> ");
            fflush(stdout);
        }

        ssize_t len = getline(&line, &cap, stdin);
        if (len < 0)                    /* EOF */
            break;
        if (len > 0 && line[len - 1] == '\n')
            line[len - 1] = '\0';

        char *tokens[MAX_TOKENS];
        int ntok = tokenize(line, tokens, MAX_TOKENS);
        if (ntok == 0)
            continue;

        if (strcmp(tokens[0], "exit") == 0)
            break;

        struct pipeline pl;
        if (parse_pipeline(tokens, ntok, &pl) == 0)
            run_pipeline(&pl);
    }

    free(line);
    return 0;
}
