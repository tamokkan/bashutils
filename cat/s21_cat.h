#ifndef S21_CAT_H
#define S21_CAT_H

#include <getopt.h>
#include <stdio.h>

struct Flags {
  int b;
  int n;
  int s;
  int t;
  int e;
  int v;
};
typedef struct Flags Flags;

int parse_flags(int argc, char **argv, Flags *flags);
void parse_files(int argc, char **argv, Flags *flags);
void print_args(int argc, char **argv);
void try_open_file(char *filename, Flags *flags);
void print_file(FILE *file, Flags *flags);
int num(char c, int condition);
void squeeze(char *c);
void modify_tab(char *c);
void modify_end(char *c, int numbered);
void show_non_print(char *c);
#endif