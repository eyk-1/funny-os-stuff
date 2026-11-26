#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void memdump(char *fmt, char *data, int len);

int
main(int argc, char *argv[])
{
  if (argc == 1) {
    printf("Example 1:\n");
    int a[2] = {61810, 2026};
    memdump("ii", (char *)a, sizeof(a));
    printf("Reached Example 2\n");

    printf("Example 2:\n");
    memdump("S", "a string", sizeof("a string"));

    printf("Example 3:\n");
    char *s = "another";
    memdump("s", (char *)&s, sizeof(s));

    struct sss {
      char *ptr;
      int num1;
      short num2;
      char byte;
      char bytes[8];
    } example;

    example.ptr = "hello";
    example.num1 = 1819438967;
    example.num2 = 100;
    example.byte = 'z';
    strcpy(example.bytes, "xyzzy");

    printf("Example 4:\n");
    memdump("pihcS", (char *)&example, sizeof(example));

    printf("Example 5:\n");
    memdump("sccccc", (char *)&example, sizeof(example));
  } else if (argc == 2) {
    // format in argv[1], up to 512 bytes of data from standard input.
    char data[512];
    int n = 0;
    memset(data, '\0', sizeof(data));
    while (n < sizeof(data)) {
      int nn = read(0, data + n, sizeof(data) - n);
      if (nn <= 0)
        break;
      n += nn;
    }
    memdump(argv[1], data, n);
  } else {
    printf("Usage: memdump [format]\n");
    exit(1);
  }
  exit(0);
}

void
memdump(char *fmt, char *data, int len)
{
  // Your code here.  `data` holds `len` valid bytes.
  char c;
  int n = 0; // iterator for data.
  for (int i = 0; i < strlen(fmt); i++) {
    c = fmt[i];
    switch (c) {
    case 'i':
      if (n + 4 > len) {
        printf("memdump: not enough data for '%c'", c);
        exit(1);
      }
      uint num;
      memcpy(&num, &data[n], 4);
      printf("%u\n", num);
      n = n + 4;
      break;
    case 'p':
      if (n + 8 > len) {
        printf("memdump: not enough data for '%c'", c);
        exit(1);
      }
      uint64 num1;
      memcpy(&num1, &data[n], 8);
      printf("%lx\n", num1);
      n = n + 8;
      break;
    case 'h':
      if (n + 2 > len) {
        printf("memdump: not enough data for '%c'", c);
        exit(1);
      }
      ushort num2;
      memcpy(&num2, &data[n], 2);
      n = n + 2;
      printf("%d\n", num2);
      break;
    case 'c':
      if (n + 1 > len) {
        printf("memdump: not enough data for '%c'", c);
        exit(1);
      }
      char chr;
      memcpy(&chr, &data[n], 1);
      n++;
      printf("%c\n", chr);
      break;
    case 's':
      if (n + 8 > len) {
        printf("memdump: not enough data for '%c'", c);
        exit(1);
      }
      uint64 buf;
      memcpy(&buf, &data[n], 8);
      n = n + 8;
      printf("%s\n", (char *)buf);
      break;
    case 'S':
      for (; n < len; n++) {
        printf("%c", data[n]);
      }
      printf("\n");
      break;

    default:
      break;
    }
  }
}
