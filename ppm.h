// ppm.h
// Řešení IJC-DU1, příklad b), 9.3.2025
// Autor: Andrej Vadovsky,xvadova00, FIT
#ifndef PPM_H
#define PPM_H

typedef struct ppm {
    unsigned xsize;
    unsigned ysize;
    char data[];    
 }ppm;

 struct ppm *ppm_read(const char * filename);

 void ppm_free(struct ppm *p);

 #endif
 
