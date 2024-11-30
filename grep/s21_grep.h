#ifndef S21_GREP_H
#define S21_GREP_H

#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

struct Flags {
  char **e;
  int en;
  int i;
  int v;
  int c;
  int l;
  int n;
  int h;
  int s;
  int o;
};
typedef struct Flags Flags;

int parse_flags(int argc, char **argv, Flags *flags);
int patterns_from_file(Flags *flags);
int parse_files(int argc, char **argv, Flags *flags);
int try_open_file(char *filename, Flags flags, int is_several_files);
int read_line(char **line, FILE *stream, int append_n);
void print_file(FILE *file, char *filename, Flags flags, int is_several_files);
int regex_match(char *pattern, int reg_flags, char *input, char ***matches,
                int *matches_count, int is_global_match);
char *combine_patterns(Flags flags);
int compile_pattern(regex_t *regex, char *pattern, int flags);
void free_array(char **array, int array_count);
void add_pattern(Flags *flags, char *str);
#endif