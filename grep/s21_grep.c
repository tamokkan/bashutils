#include "s21_grep.h"

int main(int argc, char **argv) {
  Flags flags = {NULL, 0, REG_EXTENDED, 0, 0, 0, 0, 0, 0, 0};
  int error = 0;
  error = parse_flags(argc, argv, &flags);
  if (!error) error = parse_files(argc, argv, &flags);

  free_array(flags.e, flags.en);
  return error;
}

int parse_flags(int argc, char **argv, Flags *flags) {
  int opt;
  int error = 0;
  while ((opt = getopt_long(argc, argv, "e:ivclnhsf:o", NULL, NULL)) != -1) {
    switch (opt) {
      case 'e':
        add_pattern(flags, optarg);
        break;
      case 'i':
        flags->i = REG_ICASE | REG_EXTENDED;
        break;
      case 'v':
        flags->v = 1;
        break;
      case 'c':
        flags->c = 1;
        break;
      case 'l':
        flags->l = 1;
        break;
      case 'n':
        flags->n = 1;
        break;
      case 'h':
        flags->h = 1;
        break;
      case 's':
        flags->s = 1;
        break;
      case 'f':
        error = patterns_from_file(flags);
        break;
      case 'o':
        flags->o = 1;
        break;
      case '?':
        error = 1;
        break;
    }
  }
  return error;
}

int patterns_from_file(Flags *flags) {
  int error = 0;
  char *line = NULL;
  FILE *file = fopen(optarg, "r");
  if (file != NULL) {
    while (read_line(&line, file, 0)) {
      add_pattern(flags, line);
      free(line);
    }
    free(line);
    fclose(file);
  } else {
    printf("%s: No such file or directory\n", optarg);
    error = 1;
  }
  return error;
}

int parse_files(int argc, char **argv, Flags *flags) {
  int error = 0;
  int is_several_files = 0;

  for (int i = optind; i < argc; i++) {
    if (*argv[i] != '-') {
      if (i == optind) {
        if (flags->e == NULL) {
          add_pattern(flags, argv[optind]);
          i++;
        }
        for (int j = 0; j < flags->en; j++) {
          error = regex_match(*(flags->e + j), flags->i, NULL, NULL, NULL, 0);
        }
        is_several_files = argc - (i + 1);
      }
      if (!error) error = try_open_file(argv[i], *flags, is_several_files);
    }
  }
  return error;
}

int try_open_file(char *filename, Flags flags, int is_several_files) {
  FILE *file = fopen(filename, "r+");
  int error = 0;
  if (file != NULL) {
    print_file(file, filename, flags, is_several_files);
    fclose(file);
  } else {
    error = 1;
    if (!flags.s) printf("%s: No such file or directory\n", filename);
  }
  return error;
}

int read_line(char **line, FILE *stream, int append_n) {
  char replace_char = '\0';
  if (append_n) replace_char = '\n';
  char c = fgetc(stream);
  int buffer_size = 128;
  char *buffer = malloc(buffer_size * sizeof(char));
  int cn = 0;
  int result = 1;
  while (c != EOF && c != '\n') {
    if (buffer_size - 2 <= cn) {
      buffer_size *= 2;
      buffer = realloc(buffer, buffer_size * sizeof(char));
    }

    *(buffer + cn) = c;
    cn++;

    c = fgetc(stream);
  }
  *(buffer + cn) = replace_char;
  *(buffer + cn + 1) = '\0';
  if (cn == 0 && c == EOF) {
    result = 0;
  }

  *line = buffer;
  return result;
}

void print_file(FILE *file, char *filename, Flags flags, int is_several_files) {
  char *line = NULL;
  int lines_count = 1;
  int lines_match_count = 0;

  int condition = 0;
  if (flags.v) {
    condition = REG_NOMATCH;
    flags.o = 0;
  }

  while (read_line(&line, file, 0)) {
    char **matches = NULL;
    int matches_count = 0;
    char *pattern = combine_patterns(flags);
    int match_result =
        regex_match(pattern, flags.i, line, &matches, &matches_count, !flags.o);
    free(pattern);
    if (match_result == condition) {
      if (!flags.c && !flags.l) {
        if (!flags.o) matches_count = 1;
        for (int i = 0; i < matches_count; i++) {
          if (is_several_files && !flags.h) printf("%s:", filename);
          if (flags.n) printf("%d:", lines_count);
          if (flags.v)
            printf("%s\n", line);
          else {
            printf("%s\n", *(matches + i));
          }
        }
      }
      lines_match_count++;
      if (flags.l) lines_match_count = 1;
    }

    lines_count++;
    free(line);
    free_array(matches, matches_count);
  }
  free(line);

  if (flags.c) {
    if (is_several_files && !flags.h) printf("%s:", filename);
    printf("%d\n", lines_match_count);
  }
  if (flags.l && lines_match_count) {
    printf("%s\n", filename);
  }
}

int regex_match(char *pattern, int reg_flags, char *input, char ***matches,
                int *matches_count, int is_global_match) {
  regex_t regex;
  regmatch_t regmatch[1];
  int error = 0;
  int count = 0;
  if (matches_count != NULL) count = *matches_count;
  int has_match = 0;
  int offset = 0;

  error = compile_pattern(&regex, pattern, reg_flags);
  if (!error && input != NULL) {
    while ((error = regexec(&regex, input + offset, 1, regmatch, 0)) == 0) {
      has_match = 1;
      count++;

      int start_match = regmatch[0].rm_so;
      int end_match = regmatch[0].rm_eo;
      if (is_global_match) {
        start_match = 0;
        end_match = strlen(input);
      }
      int match_length = end_match - start_match;

      char *line_buffer = NULL;
      line_buffer = realloc(line_buffer, (match_length + 1) * sizeof(char));
      for (int i = 0; i < match_length; i++) {
        *(line_buffer + i) = *(input + offset + start_match + i);
      }
      *(line_buffer + match_length) = '\0';

      *matches = realloc(*matches, count * sizeof(char *));
      *(*matches + count - 1) = line_buffer;

      offset = offset + end_match;
    }
    if (error == REG_NOMATCH) {
      error = !has_match;
    } else {
      printf("Could not execute regex\n");
    }
  }

  if (matches_count != NULL) *matches_count = count;
  regfree(&regex);
  return error;
}

char *combine_patterns(Flags flags) {
  char *buffer = NULL;
  int buffer_size = 0;
  int offset = 0;
  for (int i = 0; i < flags.en; i++) {
    int str_length = strlen(*(flags.e + i));
    buffer_size += str_length + 1;
    buffer = realloc(buffer, buffer_size * sizeof(char *));
    int j = 0;
    for (j = 0; j < str_length; j++) {
      *(buffer + offset + j) = *(*(flags.e + i) + j);
    }
    offset += j;
    if (i == flags.en - 1) {
      *(buffer + offset) = '\0';
    } else {
      *(buffer + offset) = '|';
    }
    offset++;
  }

  return buffer;
}

void free_array(char **array, int array_count) {
  if (array != NULL) {
    for (int i = 0; i < array_count; i++) {
      free(*(array + i));
    }
    free(array);
  }
}

int compile_pattern(regex_t *regex, char *pattern, int flags) {
  int error = regcomp(regex, pattern, flags);
  if (error) {
    printf("Could not compile regex\n");
  }
  return error;
}

void add_pattern(Flags *flags, char *str) {
  flags->e = realloc(flags->e, (flags->en + 1) * sizeof(flags->e));
  int str_length = strlen(str);
  char *line_buffer = NULL;
  line_buffer = realloc(line_buffer, (str_length + 1) * sizeof(char));
  int i;
  for (i = 0; i < str_length; i++) {
    *(line_buffer + i) = *(str + i);
  }
  *(line_buffer + i) = '\0';
  *(flags->e + flags->en) = line_buffer;
  flags->en += 1;
}