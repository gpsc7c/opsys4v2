#include <stdio.h>
//this file is a quick and dirty line counter, It is not to be implemented until the main program is completely implemented.
#define BUFSIZE 6000000

int countLines(FILE* file)
{
    char buf[BUF_SIZE];
    int lines = 0;
    for(;;)
    {
        size_t res = fread(buf, 1, BUF_SIZE, file);
        if (ferror(file)){return -1}
        for(int i = 0; i < res; i++)
            if (buf[i] == '\n')
                lines++;
        if (feof(file))
            break;
    }
    return lines;
}