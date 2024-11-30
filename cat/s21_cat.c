#include "s21_cat.h"

int main(int argc, char **argv) {
  Flags flags = {0, 0, 0, 0, 0, 0};
  parse_flags(argc, argv, &flags);
  parse_files(argc, argv, &flags);
  return 0;
}

int parse_flags(int argc, char **argv, Flags *flags) {
  int opt;
  int error = 0;

  static struct option long_options[] = {
      {"number-nonblank", no_argument, NULL, 'b'},
      {"number", no_argument, NULL, 'n'},
      {"squeeze-blank", no_argument, NULL, 's'},
      {0, 0, 0, 0}};

  while ((opt = getopt_long(argc, argv, "benstET", long_options, NULL)) != -1) {
    switch (opt) {
      case 'b':
        flags->b = 1;
        break;
      case 'e':
        flags->e = 1;
        flags->v = 1;
        break;
      case 'n':
        flags->n = 1;
        break;
      case 's':
        flags->s = 1;
        break;
      case 't':
        flags->t = 1;
        flags->v = 1;
        break;
      case 'E':
        flags->e = 1;
        break;
      case 'T':
        flags->t = 1;
        break;
      case '?':
        error = 1;
        break;
    }
  }
  if (flags->b == 1) flags->n = 0;

  return error;
}

void parse_files(int argc, char **argv, Flags *flags) {
  for (int i = 1; i < argc; i++) {
    if (*argv[i] != '-') {
      try_open_file(argv[i], flags);
    }
  }
}

void print_args(int argc, char **argv) {
  printf("Args:");
  for (int i = 1; i < argc; i++) {
    printf("%s ", *(argv + i));
  }
  printf("\n");
}

void try_open_file(char *filename, Flags *flags) {
  FILE *file = fopen(filename, "r");
  if (file != NULL) {
    print_file(file, flags);
    fclose(file);
  } else {
    printf("No file");
  }
}

void print_file(FILE *file, Flags *flags) {
  char c = fgetc(file);

  while (1) {
    if (flags->v) show_non_print(&c);
    if (flags->s) squeeze(&c);

    int numbered = 1;
    if (flags->n) numbered = num(c, 1);
    if (flags->b) numbered = num(c, c != '\n');

    if (flags->e) modify_end(&c, numbered);
    if (flags->t) modify_tab(&c);

    if (c == EOF) break;
    if (c != '\0') printf("%c", c);

    c = fgetc(file);
  }
}

int num(char c, int condition) {
  int result = 0;
  static int count = 1;
  static int prev_n = 1;

  if (c != '\0') {
    if (c == EOF) {
      count = 1;
      prev_n = 1;
    } else if (prev_n && condition) {
      printf("%6d\t", count);
      prev_n = 0;
      count++;
      result = 1;
    }

    if (c == '\n') {
      prev_n = 1;
    }
  }
  return result;
}

void squeeze(char *c) {
  static int prev_n = 1;
  if (*c == '\n') {
    prev_n++;
    if (prev_n > 2) {
      *c = '\0';
    }
  } else {
    prev_n = 0;
  }
}

void modify_tab(char *c) {
  if (*c == '\t') {
    printf("^I");
    *c = '\0';
  }
}

void modify_end(char *c, int numbered) {
  static int prev_n = 1;
  if (*c == '\n') {
    if (prev_n && !numbered) {
      printf("      \t%c", '$');
    } else {
      printf("$");
    }
    *c = '\n';
  }
  if (prev_n) prev_n = 0;
  if (*c == '\n') {
    prev_n = 1;
  }
  if (*c == EOF) {
    prev_n = 1;
  }
}

void show_non_print(char *c) {
  if (*c != EOF) {
    unsigned char uc = (unsigned char)*c;
    if (uc > 127 && uc < 160) printf("M-^");
    if ((uc < 32 && uc != '\n' && uc != '\t') || uc == 127) printf("^");
    if ((uc < 32 || (uc > 126 && uc < 160)) && uc != '\n' && uc != '\t') {
      if (uc > 126) {
        uc = uc - 128 + 64;
      } else {
        uc = uc + 64;
      }
    }
    *c = (char)uc;
  }
}