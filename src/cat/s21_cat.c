#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int b;
  int e;
  int n;
  int s;
  int t;
  int v;
  int E;
  int T;
  int A;
} Flags;

void printUsage() {
  printf(
      "Usage: cat [OPTION]... [FILE]...\n"
      "Concatenate FILE(s) to standard output.\n\n"
      "Options:\n"
      "  -b, --number-nonblank    number nonempty output lines\n"
      "  -e                       equivalent to -vE\n"
      "  -E, --show-ends          display $ at end of each line\n"
      "  -n, --number             number all output lines\n"
      "  -s, --squeeze-blank      suppress repeated empty output lines\n"
      "  -t                       equivalent to -vT\n"
      "  -T, --show-tabs          display TAB characters as ^I\n"
      "  -v                       display nonprinting characters as ^ and M-\n"
      "  -A, --show-all           equivalent to -vET\n"
      "  --help                   display this help and exit\n"
      "  --version                output version information and exit\n");
  exit(0);
}

void printVersion() {
  printf("cat (S21) 1.0\n");
  exit(0);
}

Flags parseFlags(int argc, char **argv) {
  Flags flags = {0};
  for (int i = 1; i < argc; i++) {
    if (argv[i][0] != '-') continue;

    if (strcmp(argv[i], "--number-nonblank") == 0) {
      flags.b = 1;
      continue;
    }
    if (strcmp(argv[i], "--number") == 0) {
      flags.n = 1;
      continue;
    }
    if (strcmp(argv[i], "--squeeze-blank") == 0) {
      flags.s = 1;
      continue;
    }
    if (strcmp(argv[i], "--show-ends") == 0) {
      flags.E = 1;
      continue;
    }
    if (strcmp(argv[i], "--show-tabs") == 0) {
      flags.T = 1;
      continue;
    }
    if (strcmp(argv[i], "--show-all") == 0) {
      flags.A = 1;
      continue;
    }
    if (strcmp(argv[i], "--help") == 0) {
      printUsage();
    }
    if (strcmp(argv[i], "--version") == 0) {
      printVersion();
    }

    if (argv[i][1] == '-') {
      fprintf(stderr, "cat: unrecognized option '%s'\n", argv[i]);
      exit(1);
    }

    for (size_t j = 1; j < strlen(argv[i]); j++) {
      switch (argv[i][j]) {
        case 'b':
          flags.b = 1;
          break;
        case 'e':
          flags.e = flags.v = flags.E = 1;
          break;
        case 'E':
          flags.E = 1;
          break;
        case 'n':
          flags.n = 1;
          break;
        case 's':
          flags.s = 1;
          break;
        case 't':
          flags.t = flags.v = flags.T = 1;
          break;
        case 'T':
          flags.T = 1;
          break;
        case 'v':
          flags.v = 1;
          break;
        case 'A':
          flags.A = flags.v = flags.E = flags.T = 1;
          break;
        default:
          fprintf(stderr, "cat: invalid option -- '%c'\n", argv[i][j]);
          exit(1);
      }
    }
  }
  return flags;
}

void printChar(char ch, Flags *flags) {
  if (flags->T && ch == '\t') {
    printf("^I");
    return;
  }
  if (flags->v && ch < 32 && ch != '\n' && ch != '\t') {
    printf("^%c", ch + 64);
    return;
  }
  if (flags->v && ch == 127) {
    printf("^?");
    return;
  }
  putchar(ch);
}

void processFile(FILE *file, Flags *flags, int *lineNum, int *prev,
                 int *emptyLine) {
  int ch;
  while ((ch = fgetc(file)) != EOF) {
    if (flags->s && ch == '\n' && *prev == '\n') {
      (*emptyLine)++;
      if (*emptyLine > 1) continue;
    } else {
      *emptyLine = 0;
    }

    if (*prev == '\n') {
      if ((flags->b && ch != '\n') || (flags->n && !flags->b)) {
        printf("%6d\t", (*lineNum)++);
      }
    }

    if ((flags->e || flags->E) && ch == '\n') {
      printf("$");
    }

    printChar(ch, flags);
    *prev = ch;
  }
}

int main(int argc, char **argv) {
  Flags flags = parseFlags(argc, argv);
  int fileCount = 0;
  int lineNum = 1;
  int prev = '\n';
  int emptyLine = 0;

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') continue;

    FILE *file = fopen(argv[i], "r");
    if (!file) {
      fprintf(stderr, "cat: %s: %s\n", argv[i], strerror(errno));
      continue;
    }

    processFile(file, &flags, &lineNum, &prev, &emptyLine);
    fclose(file);
    fileCount++;
  }

  if (fileCount == 0) {
    processFile(stdin, &flags, &lineNum, &prev, &emptyLine);
  }

  return 0;
}