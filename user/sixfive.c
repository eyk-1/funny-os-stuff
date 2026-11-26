#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int fd;

  if (argc == 1) {
    fd = 0; // stdin
    int n;
    char c;
    char *delimiters = " -\r\t\n./,"; // delimiters for check
    int num = 0;
    int has_digits = 0;
    while ((n = read(fd, &c, 1)) > 0) {
      if (strchr(delimiters, c) == 0) {
        if (c >= '0' && c <= '9') {
          num = num * 10 + (c - '0');
          has_digits = 1;
        }
      } else {
        if (has_digits) {
          if (num % 5 == 0 || num % 6 == 0) {
            printf("%d\n", num);
          }
        }
        num = 0;
        has_digits = 0;
      }
    }
    if (has_digits) {
      if (num % 5 == 0 || num % 6 == 0) {
        printf("%d\n", num);
      }
    }
  } else {
    for (int i = 1; i < argc; i++) {
      fd = open(argv[i], 0);
      if (fd < 0) {
        printf("cannot open %s \n", argv[1]);
        exit(1);
      }
      int n;
      char c;
      char *delimiters = " -\r\t\n./,"; // delimiters for check
      int num = 0;
      int has_digits = 0;
      while ((n = read(fd, &c, 1)) > 0) {
        if (strchr(delimiters, c) == 0) {
          if (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            has_digits = 1;
          }
        } else {
          if (has_digits) {
            if (num % 5 == 0 || num % 6 == 0) {
              printf("%d\n", num);
            }
          }
          num = 0;
          has_digits = 0;
        }
      }
      if (has_digits) {
        if (num % 5 == 0 || num % 6 == 0) {
          printf("%d\n", num);
        }
      }
      close(fd);
    }
  }

  exit(0);
}