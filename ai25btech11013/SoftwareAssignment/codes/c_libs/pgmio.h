#ifndef PGMIO_H
#define PGMIO_H

unsigned char **read_pgm(const char *filename, int *width, int *height);
void write_pgm(const char *filename, unsigned char **img, int width, int height);
void free_pgm_image(unsigned char **img, int height);

#endif