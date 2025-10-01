#include "s21_grep.h"

int main(int argc, char *argv[]) {
  grep_options options = {0};
  parse_options(argc, argv, &options);

  if (options.pattern_count == 0 && !options.f && optind < argc) {
    add_pattern(&options, argv[optind++]);
  }

  if (optind >= argc) {
    process_file("-", &options, argc);
  } else {
    for (int i = optind; i < argc; i++) {
      process_file(argv[i], &options, argc);
    }
  }

  return 0;
}

void parse_options(int argc, char *argv[], grep_options *options) {
  int opt;
  while ((opt = getopt(argc, argv, "e:ivclnhsf:o")) != -1) {
    switch (opt) {
      case 'e':
        options->e = 1;
        add_pattern(options, optarg);
        break;
      case 'i':
        options->i = 1;
        break;
      case 'v':
        options->v = 1;
        break;
      case 'c':
        options->c = 1;
        break;
      case 'l':
        options->l = 1;
        break;
      case 'n':
        options->n = 1;
        break;
      case 'h':
        options->h = 1;
        break;
      case 's':
        options->s = 1;
        break;
      case 'f':
        options->f = 1;
        read_patterns_from_file(options, optarg);
        break;
      case 'o':
        options->o = 1;
        break;
      default:
        fprintf(stderr, "Usage: %s [-eivclnhsfo] [pattern] [file...]\n",
                argv[0]);
        exit(EXIT_FAILURE);
    }
  }
}

void add_pattern(grep_options *options, const char *pattern) {
  if (options->pattern_count < MAX_PATTERNS) {
    strncpy(options->patterns[options->pattern_count], pattern,
            MAX_LINE_LENGTH - 1);
    options->patterns[options->pattern_count][MAX_LINE_LENGTH - 1] = '\0';
    options->pattern_count++;
  }
}

void read_patterns_from_file(grep_options *options, const char *filename) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    if (!options->s) {
      fprintf(stderr, "s21_grep: %s: No such file or directory\n", filename);
    }
    return;
  }

  char line[MAX_LINE_LENGTH];
  while (fgets(line, sizeof(line), file)) {
    line[strcspn(line, "\n")] = '\0';
    if (line[0] != '\0') {
      add_pattern(options, line);
    }
  }

  fclose(file);
}

void process_file(const char *filename, grep_options *options, int argc) {
  FILE *file;
  if (strcmp(filename, "-") == 0) {
    file = stdin;
  } else {
    file = fopen(filename, "r");
    if (!file) {
      if (!options->s) {
        fprintf(stderr, "s21_grep: %s: No such file or directory\n", filename);
      }
      return;
    }
  }

  char line[MAX_LINE_LENGTH];
  int line_num = 0;
  int match_count = 0;
  int flags = 0;
  regex_t regex;
  int reti;

  if (options->i) {
    flags |= REG_ICASE;
  }

  int regex_compiled = 0;
  if (options->pattern_count > 0) {
    char combined_pattern[MAX_LINE_LENGTH * MAX_PATTERNS] = "";
    for (int i = 0; i < options->pattern_count; i++) {
      if (i > 0) strcat(combined_pattern, "|");
      strcat(combined_pattern, options->patterns[i]);
    }
    reti = regcomp(&regex, combined_pattern, flags);
    if (reti) {
      fprintf(stderr, "Could not compile regex\n");
      if (file != stdin) fclose(file);
      return;
    }
    regex_compiled = 1;
  }

  while (fgets(line, sizeof(line), file)) {
    line_num++;
    line[strcspn(line, "\n")] = '\0';

    int match = 0;
    if (regex_compiled) {
      reti = regexec(&regex, line, 0, NULL, 0);
      match = (reti == 0) ? 1 : 0;
    }

    if (options->v) match = !match;

    if (match) {
      match_count++;
      if (!options->c && !options->l) {
        print_match(filename, line_num, line, options, argc);
      }
    }
  }

  if (options->c) {
    print_count(filename, match_count, options, argc);
  }
  if (options->l && match_count > 0) {
    print_filename(filename);
  }

  if (regex_compiled) {
    regfree(&regex);
  }
  if (file != stdin) {
    fclose(file);
  }
}

void print_match(const char *filename, int line_num, const char *line,
                 grep_options *options, int argc) {
  if (!options->h && optind < argc - 1 && strcmp(filename, "-") != 0) {
    printf("%s:", filename);
  }
  if (options->n) {
    printf("%d:", line_num);
  }

  if (options->o) {
    regex_t regex;
    regmatch_t match;
    int flags = options->i ? REG_ICASE : 0;

    for (int i = 0; i < options->pattern_count; i++) {
      if (regcomp(&regex, options->patterns[i], flags) == 0) {
        const char *ptr = line;
        while (regexec(&regex, ptr, 1, &match, 0) == 0) {
          if (match.rm_so == match.rm_eo) {
            break;
          }
          if (!options->h && optind < argc - 1 && strcmp(filename, "-") != 0) {
            printf("%s:", filename);
          }
          if (options->n) {
            printf("%d:", line_num);
          }
          printf("%.*s\n", (int)(match.rm_eo - match.rm_so), ptr + match.rm_so);
          ptr += match.rm_eo;
        }
        regfree(&regex);
      }
    }
  } else {
    printf("%s\n", line);
  }
}

void print_count(const char *filename, int count, grep_options *options,
                 int argc) {
  if (!options->h && optind < argc - 1 && strcmp(filename, "-") != 0) {
    printf("%s:", filename);
  }
  printf("%d\n", count);
}

void print_filename(const char *filename) { printf("%s\n", filename); }