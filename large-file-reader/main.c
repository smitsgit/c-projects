#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define STEPSIZE 100

char **loadfile(char *filename, int *length) {
  FILE *fptr = NULL;

  fptr = fopen(filename, "r");

  if (!fptr) {
    fprintf(stderr, "Failed to open the file %s", filename);
    return NULL;
  }

  char **lines = (char **)malloc(STEPSIZE * sizeof(char *));
  char buf[1000];
  int index = 0;

  int array_length = STEPSIZE;

  while (fgets(buf, 1000, fptr)) {

    if (index == array_length) {
      array_length += STEPSIZE;
      char **new_lines = realloc(lines, array_length * sizeof(char *));
      if (new_lines == NULL) {
        fprintf(stderr, "Unable to allocate memory");
        exit(1);
      }
      lines = new_lines;
    }

    // skip the newlinecharacter
    buf[strlen(buf)] = '\0';
    int buf_len = strlen(buf);

    // Allocate space for the string
    char *line_str = (char *)malloc((buf_len + 1) * sizeof(char));

    // Copy string from buf to struct
    strcpy(line_str, buf);

    lines[index] = line_str;
    index = index + 1;
  }

  *length = index;
  return lines;
}

int main(int argc, char *argv[]) {

  if (argc == 1) {
    fprintf(stderr, "Must Supply filename to read\n");
    exit(1);
  }

  int length = 0;
  char **data = loadfile(argv[1], &length);

  // Display first 100 lines
  for (int i = 0; i <= 50; i++) {
    printf("%s", data[i]);
  }

  return 0;
}
